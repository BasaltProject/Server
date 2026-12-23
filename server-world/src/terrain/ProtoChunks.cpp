#include <basalt/server/world/terrain/ProtoChunks.hpp>
#include <basalt/server/world/terrain/ProtoRegion.hpp>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <thread>
#include <tuple>
#include <utility>

namespace basalt::server::world::terrain {
namespace {

[[nodiscard]] std::int32_t xOf(const std::int64_t key) { return static_cast<std::int32_t>(key); }

[[nodiscard]] std::int32_t zOf(const std::int64_t key) { return static_cast<std::int32_t>(key >> 32); }

[[nodiscard]] std::int32_t distance(const std::int64_t first, const std::int64_t second) {
    return std::max(std::abs(xOf(first) - xOf(second)), std::abs(zOf(first) - zOf(second)));
}

constexpr std::chrono::milliseconds kWaitPoll{1};

// Past this many blocked decorations the ones behind them wait for the front to clear.
constexpr std::size_t kBlockedWindow = 1024;

} // namespace

struct ProtoChunks::Entry {
    std::unique_ptr<realTerrainGenerator::GeneratedTerrain> terrain;
    ChunkStage stage = ChunkStage::Terrain;
    bool touched = false;
    std::uint64_t used = 0;
};

struct ProtoChunks::Request {
    std::int32_t priority = 0;
    bool resolved = false;
    bool waited = false;
    /// Part of an area, which schedules the decorations of all its members as one.
    bool member = false;
};

struct ProtoChunks::Task {
    enum class Kind : std::uint8_t { Resolve, Terrain, Decorate, Finish };
    Kind kind = Kind::Terrain;
    std::int64_t key = 0;
    std::array<Chunk*, 9> region{};
    realTerrainGenerator::GeneratedTerrain* decorating = nullptr;
    std::optional<Stored> stored;
    std::unique_ptr<realTerrainGenerator::GeneratedTerrain> made;
    std::optional<Chunk> finishing;
};

std::int64_t ProtoChunks::key(const std::int32_t chunkX, const std::int32_t chunkZ) {
    return (static_cast<std::int64_t>(chunkX) & 0xFFFFFFFFLL) | (static_cast<std::int64_t>(chunkZ) << 32);
}

ProtoChunks::ProtoChunks(Hooks hooks, const std::size_t capacity) : hooks_(std::move(hooks)), capacity_(capacity) {}

ProtoChunks::~ProtoChunks() = default;

void ProtoChunks::demand(const std::int32_t chunkX, const std::int32_t chunkZ, const std::int32_t priority) {
    const std::lock_guard lock{inboxMutex_};
    inbox_.push_back(Demand{key(chunkX, chunkZ), priority});
    inboxSize_.store(inbox_.size(), std::memory_order_release);
}

void ProtoChunks::drainInbox() {
    if (inboxSize_.load(std::memory_order_acquire) == 0) {
        return;
    }
    std::vector<Demand> taken;
    {
        const std::lock_guard lock{inboxMutex_};
        taken.swap(inbox_);
        inboxSize_.store(0, std::memory_order_release);
    }
    for (const Demand& demand : taken) {
        lowerRequest(demand.at, demand.priority, false);
    }
}

void ProtoChunks::lowerRequest(const std::int64_t at, const std::int32_t priority, const bool member) {
    const auto [request, inserted] = requests_.try_emplace(at, Request{.priority = priority, .member = member});
    if (inserted) {
        unresolved_.insert(at);
        resolveQueue_.emplace(priority, at);
        return;
    }
    if (priority >= request->second.priority) {
        return;
    }
    if (!request->second.resolved) {
        resolveQueue_.erase({request->second.priority, at});
        resolveQueue_.emplace(priority, at);
    } else if (!request->second.member) {
        addUnit(priority, at, 0, 0);
    }
    request->second.priority = priority;
}

void ProtoChunks::resolved(const std::int64_t at) {
    const auto request = requests_.find(at);
    if (request == requests_.end() || request->second.resolved) {
        return;
    }
    request->second.resolved = true;
    unresolved_.erase(at);
    resolveQueue_.erase({request->second.priority, at});
    const auto entry = entries_.find(at);
    if (entry != entries_.end() && entry->second->stage == ChunkStage::Decorated) {
        finishable_.insert(at);
    }
    if (!request->second.member) {
        addUnit(request->second.priority, at, 0, 0);
    }
    addReadyAreas(at);
}

void ProtoChunks::requestGone(const std::int64_t at) {
    const auto request = requests_.find(at);
    if (request == requests_.end()) {
        return;
    }
    resolveQueue_.erase({request->second.priority, at});
    finishable_.erase(at);
    const bool waiting = unresolved_.erase(at) != 0;
    requests_.erase(request);
    if (waiting) {
        addReadyAreas(at);
    }
}

void ProtoChunks::addReadyAreas(const std::int64_t at) {
    if (areas_.empty()) {
        return;
    }
    for (std::int32_t dx = -widestArea_; dx <= widestArea_; ++dx) {
        for (std::int32_t dz = -widestArea_; dz <= widestArea_; ++dz) {
            const auto area = areas_.find(key(xOf(at) + dx, zOf(at) + dz));
            if (area != areas_.end() && distance(at, area->first) <= area->second.fullRadius) {
                addArea(area->first, area->second);
            }
        }
    }
}

void ProtoChunks::addArea(const std::int64_t at, const Area& area) {
    for (std::int32_t dx = -area.fullRadius; dx <= area.fullRadius; ++dx) {
        for (std::int32_t dz = -area.fullRadius; dz <= area.fullRadius; ++dz) {
            if (unresolved_.contains(key(xOf(at) + dx, zOf(at) + dz))) {
                return;
            }
        }
    }
    addUnit(area.priority, at, area.fullRadius, area.decorateRadius);
}

void ProtoChunks::demandArea(const std::int32_t chunkX, const std::int32_t chunkZ, const std::int32_t fullRadius,
                             const std::int32_t decorateRadius, const std::int32_t priority) {
    const std::lock_guard lock{mutex_};
    drainInbox();
    const Area area{.priority = priority, .fullRadius = fullRadius, .decorateRadius = decorateRadius};
    areas_.insert_or_assign(key(chunkX, chunkZ), area);
    widestArea_ = std::max(widestArea_, fullRadius);
    for (std::int32_t dx = -fullRadius; dx <= fullRadius; ++dx) {
        for (std::int32_t dz = -fullRadius; dz <= fullRadius; ++dz) {
            const std::int64_t at = key(chunkX + dx, chunkZ + dz);
            if (full_.contains(at)) {
                continue;
            }
            lowerRequest(at, priority, true);
        }
    }
    addArea(key(chunkX, chunkZ), area);
}

void ProtoChunks::releaseArea(const std::int32_t chunkX, const std::int32_t chunkZ) {
    const std::lock_guard lock{mutex_};
    drainInbox();
    const auto area = areas_.find(key(chunkX, chunkZ));
    if (area == areas_.end()) {
        return;
    }
    const std::int32_t radius = area->second.fullRadius;
    areas_.erase(area);
    for (std::int32_t dx = -radius; dx <= radius; ++dx) {
        for (std::int32_t dz = -radius; dz <= radius; ++dz) {
            if (const auto member = requests_.find(key(chunkX + dx, chunkZ + dz)); member != requests_.end()) {
                member->second.member = false;
            }
        }
    }
    wantsStale_ = true;
}

std::size_t ProtoChunks::retainWhere(const std::function<bool(std::int32_t, std::int32_t)>& keep) {
    const std::lock_guard lock{mutex_};
    drainInbox();
    const std::size_t before = requests_.size();
    std::erase_if(requests_, [&](const auto& entry) {
        const bool drop = !entry.second.waited && !entry.second.member && !busy_.contains(entry.first) &&
                          !keep(xOf(entry.first), zOf(entry.first));
        if (drop) {
            resolveQueue_.erase({entry.second.priority, entry.first});
            unresolved_.erase(entry.first);
            finishable_.erase(entry.first);
        }
        return drop;
    });
    if (requests_.size() != before) {
        wantsStale_ = true;
    }
    return before - requests_.size();
}

void ProtoChunks::clearDemands() {
    const std::lock_guard lock{mutex_};
    drainInbox();
    // A waited request has a caller inside `generateNow`, which only returns once the chunk is made.
    std::erase_if(requests_, [this](const auto& entry) {
        const bool drop = !entry.second.waited && !busy_.contains(entry.first);
        if (drop) {
            resolveQueue_.erase({entry.second.priority, entry.first});
            unresolved_.erase(entry.first);
            finishable_.erase(entry.first);
        }
        return drop;
    });
    areas_.clear();
    wantsStale_ = true;
}

std::unordered_set<std::int64_t> ProtoChunks::pendingKeys() const {
    const std::lock_guard lock{mutex_};
    std::unordered_set<std::int64_t> keys;
    for (const auto& [at, request] : requests_) {
        keys.insert(at);
    }
    for (const Finished& done : finished_) {
        keys.insert(done.key);
    }
    const std::lock_guard inboxLock{inboxMutex_};
    for (const Demand& demand : inbox_) {
        keys.insert(demand.at);
    }
    return keys;
}

std::size_t ProtoChunks::pendingCount() const {
    if (std::unique_lock lock{mutex_, std::try_to_lock}; lock.owns_lock()) {
        knownPending_.store(requests_.size() + finished_.size(), std::memory_order_relaxed);
    }
    return knownPending_.load(std::memory_order_relaxed) + inboxSize_.load(std::memory_order_acquire);
}

std::size_t ProtoChunks::protoCount() const {
    const std::lock_guard lock{mutex_};
    return entries_.size();
}

bool ProtoChunks::busy() const {
    const std::lock_guard lock{mutex_};
    return !busy_.empty();
}

void ProtoChunks::refreshWants() {
    if (!wantsStale_) {
        return;
    }
    wantsStale_ = false;
    decorationWants_.clear();
    decorationQueue_.clear();
    terrainWants_.clear();
    terrainQueue_.clear();
    for (const auto& [at, request] : requests_) {
        if (request.resolved && !request.member) {
            addUnit(request.priority, at, 0, 0);
        }
    }
    for (const auto& [at, area] : areas_) {
        addArea(at, area);
    }
}

// Each chunk the unit needs full brings its own 3x3, x outermost, and then the unit's outer rings.
void ProtoChunks::addUnit(const std::int32_t priority, const std::int64_t at, const std::int32_t full,
                          const std::int32_t outer) {
    const std::int32_t reach = std::max(full + 1, outer);
    const std::int32_t side = 2 * reach + 1;
    std::vector<std::uint8_t> seen(static_cast<std::size_t>(side) * static_cast<std::size_t>(side), 0);
    std::int32_t sequence = 0;
    const auto wantOnce = [&](std::int32_t dx, std::int32_t dz) {
        std::uint8_t& mark = seen[static_cast<std::size_t>((dx + reach) * side + dz + reach)];
        if (mark != 0) {
            return;
        }
        mark = 1;
        wantDecoration(key(xOf(at) + dx, zOf(at) + dz),
                       Order{.priority = priority, .x = xOf(at), .z = zOf(at), .sequence = sequence++});
    };
    for (std::int32_t fx = -full; fx <= full; ++fx) {
        for (std::int32_t fz = -full; fz <= full; ++fz) {
            for (std::int32_t dx = -1; dx <= 1; ++dx) {
                for (std::int32_t dz = -1; dz <= 1; ++dz) {
                    wantOnce(fx + dx, fz + dz);
                }
            }
        }
    }
    for (std::int32_t dx = -outer; dx <= outer; ++dx) {
        for (std::int32_t dz = -outer; dz <= outer; ++dz) {
            wantOnce(dx, dz);
        }
    }
}

void ProtoChunks::wantDecoration(const std::int64_t at, const Order& order) {
    if (full_.contains(at)) {
        return;
    }
    const auto entry = entries_.find(at);
    if (entry != entries_.end() && entry->second->stage == ChunkStage::Decorated) {
        return;
    }
    const auto [want, inserted] = decorationWants_.try_emplace(at, order);
    if (!inserted) {
        if (!(order < want->second)) {
            return;
        }
        decorationQueue_.erase({want->second, at});
        want->second = order;
    }
    decorationQueue_.emplace(order, at);
    for (std::int32_t dx = -1; dx <= 1; ++dx) {
        for (std::int32_t dz = -1; dz <= 1; ++dz) {
            wantTerrain(key(xOf(at) + dx, zOf(at) + dz), order.priority);
        }
    }
}

void ProtoChunks::wantTerrain(const std::int64_t at, const std::int32_t priority) {
    if (entries_.contains(at) || full_.contains(at)) {
        return;
    }
    const auto [want, inserted] = terrainWants_.try_emplace(at, priority);
    if (!inserted) {
        if (priority >= want->second) {
            return;
        }
        terrainQueue_.erase({want->second, xOf(at), zOf(at)});
        want->second = priority;
    }
    terrainQueue_.emplace(priority, xOf(at), zOf(at));
}

void ProtoChunks::dropDecorationWant(const std::int64_t at) {
    if (const auto want = decorationWants_.find(at); want != decorationWants_.end()) {
        decorationQueue_.erase({want->second, at});
        decorationWants_.erase(want);
    }
}

void ProtoChunks::dropTerrainWant(const std::int64_t at) {
    if (const auto want = terrainWants_.find(at); want != terrainWants_.end()) {
        terrainQueue_.erase({want->second, xOf(at), zOf(at)});
        terrainWants_.erase(want);
    }
}

bool ProtoChunks::decorationMayRun(const std::int64_t chunk, const std::unordered_set<std::int64_t>& earlier) const {
    const auto entry = entries_.find(chunk);
    if (entry == entries_.end() || entry->second->stage != ChunkStage::Terrain || busy_.contains(chunk)) {
        return false;
    }
    for (std::int32_t dx = -2; dx <= 2; ++dx) {
        for (std::int32_t dz = -2; dz <= 2; ++dz) {
            const std::int64_t around = key(xOf(chunk) + dx, zOf(chunk) + dz);
            const bool adjacent = std::abs(dx) <= 1 && std::abs(dz) <= 1;
            if (adjacent && !entries_.contains(around) && !full_.contains(around)) {
                return false;
            }
            if ((dx != 0 || dz != 0) && (decorating_.contains(around) || earlier.contains(around))) {
                return false;
            }
        }
    }
    constexpr std::int32_t kReach = 3;
    constexpr std::size_t kSquare = (2 * kReach + 1) * (2 * kReach + 1);
    if (unresolved_.size() <= kSquare) {
        return std::ranges::none_of(unresolved_,
                                    [chunk](const std::int64_t at) { return distance(at, chunk) <= kReach; });
    }
    for (std::int32_t dx = -kReach; dx <= kReach; ++dx) {
        for (std::int32_t dz = -kReach; dz <= kReach; ++dz) {
            if (unresolved_.contains(key(xOf(chunk) + dx, zOf(chunk) + dz))) {
                return false;
            }
        }
    }
    return true;
}

bool ProtoChunks::finishMayRun(const std::int64_t at) const {
    for (std::int32_t dx = -1; dx <= 1; ++dx) {
        for (std::int32_t dz = -1; dz <= 1; ++dz) {
            const std::int64_t around = key(xOf(at) + dx, zOf(at) + dz);
            if (full_.contains(around)) {
                continue;
            }
            const auto neighbour = entries_.find(around);
            if (neighbour == entries_.end() || neighbour->second->stage != ChunkStage::Decorated) {
                return false;
            }
        }
    }
    return true;
}

std::optional<ProtoChunks::Task> ProtoChunks::pickFinish() {
    for (const std::int64_t at : finishable_) {
        const auto entry = entries_.find(at);
        if (busy_.contains(at) || entry == entries_.end() || !finishMayRun(at)) {
            continue;
        }
        Task task{.kind = Task::Kind::Finish, .key = at};
        task.finishing.emplace(std::move(entry->second->terrain->chunk()));
        entries_.erase(entry);
        full_.insert(at);
        dropDecorationWant(at);
        finishable_.erase(at);
        busy_.insert(at);
        return task;
    }
    return std::nullopt;
}

std::optional<ProtoChunks::Task> ProtoChunks::pickDecoration() {
    std::unordered_set<std::int64_t> earlier;
    for (const auto& [order, at] : decorationQueue_) {
        if (!decorationMayRun(at, earlier)) {
            earlier.insert(at);
            if (earlier.size() >= kBlockedWindow) {
                break;
            }
            continue;
        }
        Task task{.kind = Task::Kind::Decorate, .key = at};
        for (std::int32_t dx = -1; dx <= 1; ++dx) {
            for (std::int32_t dz = -1; dz <= 1; ++dz) {
                const auto neighbour = entries_.find(key(xOf(at) + dx, zOf(at) + dz));
                Chunk* chunk = nullptr;
                if (neighbour != entries_.end()) {
                    chunk = &neighbour->second->terrain->chunk();
                    neighbour->second->used = ++clock_;
                }
                task.region[static_cast<std::size_t>(((dx + 1) * 3) + dz + 1)] = chunk;
            }
        }
        task.decorating = entries_.at(at)->terrain.get();
        busy_.insert(at);
        decorating_.insert(at);
        return task;
    }
    return std::nullopt;
}

std::optional<ProtoChunks::Task> ProtoChunks::pick() {
    if (std::optional<Task> finish = pickFinish()) {
        return finish;
    }
    refreshWants();
    if (std::optional<Task> decoration = pickDecoration()) {
        return decoration;
    }

    for (auto at = resolveQueue_.begin(); at != resolveQueue_.end();) {
        const std::int64_t chunk = at->second;
        ++at;
        if (busy_.contains(chunk) || persisting_.contains(chunk)) {
            continue;
        }
        if (entries_.contains(chunk)) {
            resolved(chunk);
            continue;
        }
        busy_.insert(chunk);
        return Task{.kind = Task::Kind::Resolve, .key = chunk};
    }

    for (const auto& [priority, x, z] : terrainQueue_) {
        const std::int64_t at = key(x, z);
        if (busy_.contains(at) || persisting_.contains(at) || entries_.contains(at)) {
            continue;
        }
        busy_.insert(at);
        return Task{.kind = Task::Kind::Terrain, .key = at};
    }
    return std::nullopt;
}

void ProtoChunks::runTask(Task& task) {
    const std::int32_t chunkX = xOf(task.key);
    const std::int32_t chunkZ = zOf(task.key);
    switch (task.kind) {
    case Task::Kind::Resolve:
    case Task::Kind::Terrain:
        if (hooks_.load) {
            task.stored = hooks_.load(chunkX, chunkZ);
        }
        if (task.stored.has_value() && task.stored->stage == ChunkStage::Full) {
            if (task.kind == Task::Kind::Resolve && hooks_.finish) {
                hooks_.finish(task.stored->chunk, false);
            }
        } else if (task.stored.has_value()) {
            task.made =
                std::make_unique<realTerrainGenerator::GeneratedTerrain>(hooks_.adopt(std::move(task.stored->chunk)));
            task.made->chunk().setStage(task.stored->stage);
        } else if (task.kind == Task::Kind::Terrain) {
            const std::shared_ptr<const blending::Blender> blender =
                hooks_.blender ? hooks_.blender(chunkX, chunkZ) : nullptr;
            task.made =
                std::make_unique<realTerrainGenerator::GeneratedTerrain>(hooks_.terrain(chunkX, chunkZ, blender.get()));
            task.made->chunk().setStage(ChunkStage::Terrain);
        }
        break;
    case Task::Kind::Decorate: {
        ProtoRegion region{chunkX, chunkZ, task.region};
        hooks_.decorate(*task.decorating, region);
        task.decorating->chunk().setStage(ChunkStage::Decorated);
        task.decorating->releaseWorkingSet();
        break;
    }
    case Task::Kind::Finish:
        task.finishing->setStage(ChunkStage::Full);
        task.finishing->markFresh();
        if (hooks_.finish) {
            hooks_.finish(*task.finishing, true);
        }
        break;
    }
}

bool ProtoChunks::step() {
    std::optional<Task> task;
    {
        const std::lock_guard lock{mutex_};
        drainInbox();
        task = pick();
    }
    if (!task.has_value()) {
        return false;
    }
    runTask(*task);
    std::vector<Chunk> leaving;
    {
        const std::lock_guard lock{mutex_};
        drainInbox();
        busy_.erase(task->key);
        const auto request = requests_.find(task->key);
        switch (task->kind) {
        case Task::Kind::Resolve:
            if (task->stored.has_value() && task->stored->stage == ChunkStage::Full) {
                full_.insert(task->key);
                dropDecorationWant(task->key);
                dropTerrainWant(task->key);
                unclaimed_.store(true, std::memory_order_release);
                finished_.push_back(Finished{.key = task->key,
                                             .chunk = std::move(task->stored->chunk),
                                             .waited = request != requests_.end() && request->second.waited});
                requestGone(task->key);
                break;
            }
            if (full_.erase(task->key) != 0) {
                wantsStale_ = true;
            }
            if (task->made != nullptr) {
                const ChunkStage stage = task->stored->stage;
                entries_.emplace(task->key, std::make_unique<Entry>(Entry{
                                                .terrain = std::move(task->made), .stage = stage, .used = ++clock_}));
                dropTerrainWant(task->key);
                if (stage == ChunkStage::Decorated) {
                    dropDecorationWant(task->key);
                }
            }
            resolved(task->key);
            break;
        case Task::Kind::Terrain:
            dropTerrainWant(task->key);
            if (task->made == nullptr) {
                full_.insert(task->key);
                dropDecorationWant(task->key);
            } else {
                const ChunkStage stage = task->made->chunk().stage();
                entries_.emplace(task->key, std::make_unique<Entry>(Entry{
                                                .terrain = std::move(task->made), .stage = stage, .used = ++clock_}));
                if (stage == ChunkStage::Decorated) {
                    dropDecorationWant(task->key);
                    if (request != requests_.end() && request->second.resolved) {
                        finishable_.insert(task->key);
                    }
                }
            }
            break;
        case Task::Kind::Decorate:
            decorating_.erase(task->key);
            entries_.at(task->key)->stage = ChunkStage::Decorated;
            dropDecorationWant(task->key);
            if (request != requests_.end() && request->second.resolved) {
                finishable_.insert(task->key);
            }
            for (std::int32_t dx = -1; dx <= 1; ++dx) {
                for (std::int32_t dz = -1; dz <= 1; ++dz) {
                    if (const auto neighbour = entries_.find(key(xOf(task->key) + dx, zOf(task->key) + dz));
                        neighbour != entries_.end()) {
                        neighbour->second->touched = true;
                    }
                }
            }
            break;
        case Task::Kind::Finish:
            unclaimed_.store(true, std::memory_order_release);
            finished_.push_back(Finished{.key = task->key,
                                         .chunk = std::move(*task->finishing),
                                         .waited = request != requests_.end() && request->second.waited});
            requestGone(task->key);
            break;
        }
        leaving = evict();
    }
    persistOutside(std::move(leaving));
    return true;
}

std::vector<Chunk> ProtoChunks::evict() {
    if (entries_.size() <= capacity_ || entries_.size() < evictAt_) {
        return {};
    }
    refreshWants();
    std::unordered_set<std::int64_t> needed;
    const auto around = [&needed](const std::int64_t at) {
        for (std::int32_t dx = -1; dx <= 1; ++dx) {
            for (std::int32_t dz = -1; dz <= 1; ++dz) {
                needed.insert(key(xOf(at) + dx, zOf(at) + dz));
            }
        }
    };
    for (const auto& [at, request] : requests_) {
        around(at);
    }
    for (const auto& [at, priority] : decorationWants_) {
        around(at);
    }
    for (const std::int64_t at : decorating_) {
        around(at);
    }
    for (const auto& [at, area] : areas_) {
        const std::int32_t reach = std::max(area.fullRadius + 1, area.decorateRadius) + 1;
        for (std::int32_t dx = -reach; dx <= reach; ++dx) {
            for (std::int32_t dz = -reach; dz <= reach; ++dz) {
                needed.insert(key(xOf(at) + dx, zOf(at) + dz));
            }
        }
    }
    std::vector<std::pair<std::uint64_t, std::int64_t>> spare;
    for (const auto& [at, entry] : entries_) {
        if (busy_.contains(at) || needed.contains(at)) {
            continue;
        }
        spare.emplace_back(entry->used, at);
    }
    std::ranges::sort(spare);
    const std::size_t target = capacity_ - (capacity_ / 8);
    std::vector<Chunk> leaving;
    for (const auto& [used, at] : spare) {
        if (entries_.size() <= target) {
            break;
        }
        const auto entry = entries_.find(at);
        if (entry->second->stage == ChunkStage::Decorated || entry->second->touched) {
            Chunk chunk = std::move(entry->second->terrain->chunk());
            chunk.setStage(entry->second->stage);
            leaving.push_back(std::move(chunk));
            persisting_.insert(at);
        }
        finishable_.erase(at);
        entries_.erase(entry);
    }
    // While everything held is needed, looking again after every task only stalls the other workers.
    evictAt_ = entries_.size() + (capacity_ / 8);
    return leaving;
}

void ProtoChunks::persistOutside(std::vector<Chunk> chunks) {
    if (chunks.empty()) {
        return;
    }
    std::vector<std::int64_t> keys;
    keys.reserve(chunks.size());
    for (const Chunk& chunk : chunks) {
        keys.push_back(key(chunk.chunkX(), chunk.chunkZ()));
    }
    if (hooks_.persist) {
        hooks_.persist(std::move(chunks));
    }
    const std::lock_guard lock{mutex_};
    for (const std::int64_t at : keys) {
        persisting_.erase(at);
    }
}

void ProtoChunks::persistAll() {
    std::vector<Chunk> leaving;
    {
        std::unique_lock lock{mutex_};
        // A decoration writes into its neighbours, so none may still run on a caller's thread when they leave.
        while (!busy_.empty() ||
               std::ranges::any_of(requests_, [](const auto& entry) { return entry.second.waited; })) {
            lock.unlock();
            std::this_thread::sleep_for(kWaitPoll);
            lock.lock();
        }
        for (auto at = entries_.begin(); at != entries_.end();) {
            Entry& entry = *at->second;
            if (busy_.contains(at->first) || (entry.stage != ChunkStage::Decorated && !entry.touched)) {
                ++at;
                continue;
            }
            Chunk chunk = std::move(entry.terrain->chunk());
            chunk.setStage(entry.stage);
            leaving.push_back(std::move(chunk));
            persisting_.insert(at->first);
            finishable_.erase(at->first);
            at = entries_.erase(at);
        }
        wantsStale_ = true;
    }
    persistOutside(std::move(leaving));
}

std::vector<Chunk> ProtoChunks::takeFinished() {
    const std::lock_guard lock{mutex_};
    unclaimed_.store(false, std::memory_order_release);
    std::vector<Chunk> taken;
    for (auto at = finished_.begin(); at != finished_.end();) {
        if (at->waited) {
            ++at;
            continue;
        }
        taken.push_back(std::move(at->chunk));
        at = finished_.erase(at);
    }
    return taken;
}

std::optional<Chunk> ProtoChunks::generateNow(const std::int32_t chunkX, const std::int32_t chunkZ,
                                              const std::function<void()>& requested) {
    const std::int64_t at = key(chunkX, chunkZ);
    {
        const std::lock_guard lock{mutex_};
        drainInbox();
        if (full_.contains(at) && !requests_.contains(at) &&
            std::ranges::none_of(finished_, [at](const Finished& done) { return done.key == at; })) {
            return std::nullopt;
        }
        lowerRequest(at, kImmediate, false);
        requests_.at(at).waited = true;
        for (Finished& done : finished_) {
            if (done.key == at) {
                done.waited = true;
            }
        }
    }
    if (requested) {
        requested();
    }
    while (true) {
        {
            const std::lock_guard lock{mutex_};
            drainInbox();
            const auto done =
                std::ranges::find_if(finished_, [at](const Finished& finished) { return finished.key == at; });
            if (done != finished_.end()) {
                Chunk chunk = std::move(done->chunk);
                finished_.erase(done);
                return chunk;
            }
            if (!requests_.contains(at)) {
                return std::nullopt;
            }
        }
        if (!step()) {
            std::this_thread::sleep_for(kWaitPoll);
        }
    }
}

} // namespace basalt::server::world::terrain
