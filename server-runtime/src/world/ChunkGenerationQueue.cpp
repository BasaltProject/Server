#include <basalt/server/runtime/world/ChunkGenerationQueue.hpp>
#include <basalt/server/world/terrain/ProtoChunks.hpp>
#include <basalt/wire/common/timings/NativeSampler.hpp>
#include <basalt/wire/io/Platform.hpp>

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <limits>
#include <utility>

namespace basalt::server::runtime::world {
namespace {

using server::world::Chunk;
namespace terrain = server::world::terrain;

constexpr std::int32_t kFallbackCores = 4;
constexpr std::int32_t kReservedCores = 2;

// Past this, region writes and the send budget limit exploration, not the pool.
constexpr std::int32_t kMaxWorkers = 20;

constexpr std::chrono::milliseconds kIdlePoll{1};
constexpr std::chrono::milliseconds kAwaitPoll{10};
constexpr std::chrono::milliseconds kIdleSafetyWait{200};

[[nodiscard]] bool rasterBefore(const std::int64_t key, const std::int64_t other) {
    const std::int32_t x = ChunkGenerationQueue::unpackX(key);
    const std::int32_t otherX = ChunkGenerationQueue::unpackX(other);
    if (x != otherX) {
        return x < otherX;
    }
    return ChunkGenerationQueue::unpackZ(key) < ChunkGenerationQueue::unpackZ(other);
}

} // namespace

std::int32_t ChunkGenerationQueue::defaultWorkers() {
    const std::int32_t cores = static_cast<std::int32_t>(wire::io::cpuCoreCount().value_or(kFallbackCores));
    return std::clamp(cores - kReservedCores, 1, kMaxWorkers);
}

std::int64_t ChunkGenerationQueue::pack(std::int32_t chunkX, std::int32_t chunkZ) {
    return (static_cast<std::int64_t>(chunkX) & 0xFFFFFFFFLL) | (static_cast<std::int64_t>(chunkZ) << 32);
}

std::int32_t ChunkGenerationQueue::unpackX(std::int64_t key) { return static_cast<std::int32_t>(key); }

std::int32_t ChunkGenerationQueue::unpackZ(std::int64_t key) { return static_cast<std::int32_t>(key >> 32); }

ChunkGenerationQueue::ChunkGenerationQueue(WorldState& world, std::string dimension, std::int32_t workerCount,
                                           std::int64_t awaitTimeoutMillis)
    : awaitTimeoutMillis_(awaitTimeoutMillis), world_(&world), dimension_(std::move(dimension)) {
    live_->queue = this;
    workers_.reserve(static_cast<std::size_t>(std::max(workerCount, 0)));
    for (std::int32_t worker = 0; worker < workerCount; ++worker) {
        workers_.emplace_back([this] { runWorker(); });
    }
}

void ChunkGenerationQueue::markInstalled(const std::int64_t key) {
    const std::lock_guard<std::mutex> lock{progressMutex_};
    inProgress_.erase(key);
}

ChunkGenerationQueue::~ChunkGenerationQueue() {
    {
        const std::lock_guard<std::mutex> lock{live_->mutex};
        live_->queue = nullptr;
    }
    stop();
    joinWorkers();
}

void ChunkGenerationQueue::joinWorkers() {
    stop();
    workers_.clear();
}

void ChunkGenerationQueue::runWorker() {
    wire::common::nameCurrentThread("Chunk worker");
    // The tick comes first: with every core generating, a late tick costs players more than a late chunk.
    wire::io::lowerCurrentThreadPriority();
    while (running_.load()) {
        const std::uint64_t seen = wakeEpoch_.load();
        bool generated = false;
        // Caught, or one bad chunk ends this worker and the pool silently shrinks.
        try {
            generated = generateNext();
        } catch (const std::exception& failure) {
            logger_.error([&failure] { return std::string{"A chunk failed to generate: "} + failure.what(); });
        }
        if (!generated) {
            std::unique_lock<std::mutex> lock{wakeMutex_};
            sleepers_.fetch_add(1);
            wake_.wait_for(lock, kIdleSafetyWait,
                           [this, seen] { return !running_.load() || wakeEpoch_.load() != seen; });
            sleepers_.fetch_sub(1);
            continue;
        }
        wakeWorkers();
    }
}

void ChunkGenerationQueue::wakeWorkers() {
    wakeEpoch_.fetch_add(1);
    if (sleepers_.load() > 0) {
        const std::lock_guard<std::mutex> lock{wakeMutex_};
        wake_.notify_all();
    }
}

void ChunkGenerationQueue::request(std::int32_t chunkX, std::int32_t chunkZ, std::int32_t priority) {
    const std::int64_t key = pack(chunkX, chunkZ);
    if (!running_.load() || world_->isLoaded(chunkX, chunkZ)) {
        return;
    }
    const std::lock_guard<std::mutex> lock{mutex_};
    if (std::lock_guard<std::mutex> progress{progressMutex_}; inProgress_.contains(key)) {
        return;
    }
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        if (pipeline->pendingCount() < kCapacity) {
            pipeline->demand(chunkX, chunkZ, priority);
            wakeWorkers();
        }
        return;
    }
    if (const auto existing = queued_.find(key); existing != queued_.end()) {
        // A closer player asking for the same chunk should move it up, never back.
        if (priority < existing->second) {
            existing->second = priority;
        }
        return;
    }
    if (queued_.size() >= kCapacity) {
        const auto worst = std::ranges::max_element(queued_, [](const auto& left, const auto& right) {
            if (left.second != right.second) {
                return left.second < right.second;
            }
            return rasterBefore(right.first, left.first);
        });
        if (worst == queued_.end() || worst->second <= priority) {
            return;
        }
        queued_.erase(worst);
    }
    queued_.emplace(key, priority);
    wakeWorkers();
}

void ChunkGenerationQueue::requestForced(std::int32_t chunkX, std::int32_t chunkZ) {
    // parity: level 31 leaves 33, full, two rings out, and the pyramid decorates three rings past that.
    constexpr std::int32_t kDecoratedRings = kForcedFullRings + 3;
    if (!running_.load()) {
        return;
    }
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        const std::lock_guard<std::mutex> lock{mutex_};
        pipeline->demandArea(chunkX, chunkZ, kForcedFullRings, kDecoratedRings, 0);
        wakeWorkers();
        return;
    }
    for (std::int32_t dx = -kForcedFullRings; dx <= kForcedFullRings; ++dx) {
        for (std::int32_t dz = -kForcedFullRings; dz <= kForcedFullRings; ++dz) {
            request(chunkX + dx, chunkZ + dz, 0);
        }
    }
}

void ChunkGenerationQueue::releaseForced(std::int32_t chunkX, std::int32_t chunkZ) {
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        pipeline->releaseArea(chunkX, chunkZ);
    }
}

std::size_t
ChunkGenerationQueue::retainWhere(const std::function<bool(std::int32_t chunkX, std::int32_t chunkZ)>& shouldKeep) {
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        return pipeline->retainWhere(shouldKeep);
    }
    const std::lock_guard<std::mutex> lock{mutex_};
    std::size_t forgotten = 0;
    for (auto at = queued_.begin(); at != queued_.end();) {
        if (shouldKeep(unpackX(at->first), unpackZ(at->first))) {
            ++at;
            continue;
        }
        at = queued_.erase(at);
        ++forgotten;
    }
    return forgotten;
}

std::size_t ChunkGenerationQueue::pendingCount() const {
    const std::lock_guard<std::mutex> lock{mutex_};
    const std::lock_guard<std::mutex> progress{progressMutex_};
    terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire);
    return queued_.size() + inProgress_.size() + (pipeline != nullptr ? pipeline->pendingCount() : 0);
}

std::unordered_set<std::int64_t> ChunkGenerationQueue::pendingKeys() const {
    const std::lock_guard<std::mutex> lock{mutex_};
    std::unordered_set<std::int64_t> keys;
    {
        const std::lock_guard<std::mutex> progress{progressMutex_};
        for (const auto& [key, priority] : inProgress_) {
            keys.insert(key);
        }
    }
    for (const auto& [key, priority] : queued_) {
        keys.insert(key);
    }
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        keys.merge(pipeline->pendingKeys());
    }
    return keys;
}

std::vector<server::world::Chunk*>
ChunkGenerationQueue::awaitAll(const std::vector<std::pair<std::int32_t, std::int32_t>>& positions,
                               const std::function<void()>& whileWaiting) {
    if (positions.empty()) {
        return {};
    }
    for (const auto& [chunkX, chunkZ] : positions) {
        request(chunkX, chunkZ, 0);
    }
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds{awaitTimeoutMillis_};
    // A stopped queue will never finish what was asked, and a server shutting down waits on this thread to end.
    while (running_.load() && world_->countMissing(positions) > 0 && std::chrono::steady_clock::now() < deadline) {
        if (sched::Owner* owner = world_->owner(); owner != nullptr && owner->isCurrent()) {
            static_cast<void>(owner->runPending());
        }
        if (whileWaiting) {
            whileWaiting();
        }
        wire::io::sleepFor(kAwaitPoll);
    }
    if (!running_.load()) {
        return {};
    }
    std::vector<Chunk*> ready;
    ready.reserve(positions.size());
    for (const auto& [chunkX, chunkZ] : positions) {
        if (!running_.load()) {
            return {};
        }
        ready.push_back(&world_->getOrGenerateChunk(chunkX, chunkZ));
    }
    return ready;
}

void ChunkGenerationQueue::stop() {
    running_.store(false);
    wakeWorkers();
    const std::lock_guard<std::mutex> lock{mutex_};
    queued_.clear();
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        pipeline->clearDemands();
    }
}

void ChunkGenerationQueue::awaitIdle(std::int64_t timeoutMillis) {
    // Measured on a clock: a one millisecond sleep lasts fifteen on Windows, so counted polls run long.
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds{timeoutMillis};
    while (std::chrono::steady_clock::now() < deadline) {
        {
            const std::lock_guard<std::mutex> lock{mutex_};
            const bool idle = [this] {
                const std::lock_guard<std::mutex> progress{progressMutex_};
                return inProgress_.empty();
            }();
            terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire);
            if (idle && (pipeline == nullptr || !pipeline->busy())) {
                return;
            }
        }
        // A finished chunk stays in progress until its owner installs it, and no tick runs during a shutdown.
        if (sched::Owner* owner = world_->owner(); owner != nullptr && owner->isCurrent()) {
            static_cast<void>(owner->runPending());
        }
        world_->installPending();
        wire::io::sleepFor(kIdlePoll);
    }
}

std::optional<std::int64_t> ChunkGenerationQueue::takeNext() {
    const std::lock_guard<std::mutex> lock{mutex_};
    if (queued_.empty()) {
        return std::nullopt;
    }
    std::int64_t bestKey = 0;
    std::int32_t bestPriority = std::numeric_limits<std::int32_t>::max();
    bool found = false;
    for (const auto& [key, priority] : queued_) {
        if (priority > bestPriority) {
            continue;
        }
        if (found && priority == bestPriority && !rasterBefore(key, bestKey)) {
            continue;
        }
        bestPriority = priority;
        bestKey = key;
        found = true;
    }
    if (!found) {
        return std::nullopt;
    }
    queued_.erase(bestKey);
    const std::lock_guard<std::mutex> progress{progressMutex_};
    inProgress_.emplace(bestKey, bestPriority);
    return bestKey;
}

bool ChunkGenerationQueue::generatePiped(terrain::ProtoChunks& pipeline) {
    const bool worked = pipeline.step();
    if (!pipeline.hasFinished()) {
        return worked;
    }
    std::vector<Chunk> finished;
    {
        const std::lock_guard<std::mutex> lock{mutex_};
        finished = pipeline.takeFinished();
        const std::lock_guard<std::mutex> progress{progressMutex_};
        for (const Chunk& chunk : finished) {
            inProgress_.emplace(pack(chunk.chunkX(), chunk.chunkZ()), 0);
        }
    }
    for (Chunk& chunk : finished) {
        const std::int64_t key = pack(chunk.chunkX(), chunk.chunkZ());
        world_->installLater(std::move(chunk), [live = live_, key]() {
            const std::lock_guard<std::mutex> lock{live->mutex};
            if (live->queue != nullptr) {
                live->queue->markInstalled(key);
            }
        });
    }
    return worked || !finished.empty();
}

bool ChunkGenerationQueue::generateNext() {
    if (terrain::ProtoChunks* const pipeline = pipeline_.load(std::memory_order_acquire); pipeline != nullptr) {
        return generatePiped(*pipeline);
    }
    const std::optional<std::int64_t> next = takeNext();
    if (!next.has_value()) {
        return false;
    }
    const std::int64_t key = *next;

    struct Finally {
        ChunkGenerationQueue* queue;
        std::int64_t key;
        bool handedOff = false;

        ~Finally() {
            if (handedOff) {
                return;
            }
            const std::lock_guard<std::mutex> lock{queue->progressMutex_};
            queue->inProgress_.erase(key);
        }
    } finish{this, key};

    std::optional<Chunk> chunk = world_->generateDetached(unpackX(key), unpackZ(key));
    if (!chunk.has_value()) {
        return true;
    }
    finish.handedOff = true;
    world_->installLater(*std::move(chunk), [live = live_, key]() {
        const std::lock_guard<std::mutex> lock{live->mutex};
        if (live->queue != nullptr) {
            live->queue->markInstalled(key);
        }
    });
    return true;
}

} // namespace basalt::server::runtime::world
