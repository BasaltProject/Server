#include <basalt/server/registry/BlockConnections.hpp>
#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/registry/Items.hpp>
#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/light/Light.hpp>
#include <basalt/server/world/terrain/ProtoRegion.hpp>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <utility>

namespace basalt::server::world {
namespace {

namespace registry = basalt::server::registry;

[[nodiscard]] bool matchesUncached(HeightmapType type, std::int32_t stateId) {
    switch (type) {
    case HeightmapType::WorldSurface:
        return !registry::blocks::isAir(stateId);
    case HeightmapType::OceanFloor:
        return registry::blockShapes::blocksMotion(stateId);
    case HeightmapType::MotionBlocking:
        return registry::blockShapes::blocksMotion(stateId) || registry::blockFluids::hasFluid(stateId);
    default:
        return !registry::blockConnections::isLeaves(stateId) &&
               (registry::blockShapes::blocksMotion(stateId) || registry::blockFluids::hasFluid(stateId));
    }
}

struct HeightmapTables {
    std::int32_t stateCount = 0;
    std::array<std::vector<bool>, kHeightmapCount> matches;
};

[[nodiscard]] const HeightmapTables& baseline() {
    static const HeightmapTables built = [] {
        HeightmapTables tables;
        tables.stateCount = registry::blocks::stateCount();
        for (std::size_t type = 0; type < kHeightmapCount; ++type) {
            tables.matches[type].resize(static_cast<std::size_t>(tables.stateCount));
            for (std::int32_t stateId = 0; stateId < tables.stateCount; ++stateId) {
                tables.matches[type][static_cast<std::size_t>(stateId)] =
                    matchesUncached(static_cast<HeightmapType>(type), stateId);
            }
        }
        return tables;
    }();
    return built;
}

// Replaced only when a pack is (re)loaded; a superseded table is kept, since a reader may still hold it.
std::atomic<const HeightmapTables*> installed{nullptr};
std::mutex retiredLock;
std::vector<std::unique_ptr<HeightmapTables>> retired;

[[nodiscard]] const HeightmapTables& tables() {
    const HeightmapTables* current = installed.load(std::memory_order_acquire);
    return current != nullptr ? *current : baseline();
}

/// parity: `LevelChunk.setBlockState`.
[[nodiscard]] bool changesBlock(std::int32_t oldStateId, std::int32_t newStateId) {
    if (oldStateId == newStateId) {
        return false;
    }
    const wire::common::Identifier* before = registry::blockStateDefinitions::blockOf(oldStateId);
    const wire::common::Identifier* after = registry::blockStateDefinitions::blockOf(newStateId);
    if (before == nullptr || after == nullptr) {
        return before != after;
    }
    // parity: `shouldChangedStateKeepBlockEntity`.
    return *before != *after && !registry::weathering::keepsBlockEntity(before->path(), after->path());
}

} // namespace

void useHeightmapBlockSets(const std::vector<bool>& blocksMotion, const std::vector<bool>& blocksMotionNoLeaves) {
    auto owned = std::make_unique<HeightmapTables>(baseline());
    HeightmapTables* built = owned.get();
    const auto fromSet = [&built](const std::vector<bool>& set, HeightmapType type) {
        for (std::int32_t stateId = 0; stateId < built->stateCount; ++stateId) {
            const bool member =
                static_cast<std::size_t>(stateId) < set.size() && set[static_cast<std::size_t>(stateId)];
            built->matches[static_cast<std::size_t>(type)][static_cast<std::size_t>(stateId)] =
                member || (type != HeightmapType::OceanFloor && registry::blockFluids::hasFluid(stateId));
        }
    };
    fromSet(blocksMotion, HeightmapType::OceanFloor);
    fromSet(blocksMotion, HeightmapType::MotionBlocking);
    fromSet(blocksMotionNoLeaves, HeightmapType::MotionBlockingNoLeaves);
    const std::scoped_lock guard{retiredLock};
    retired.push_back(std::move(owned));
    installed.store(built, std::memory_order_release);
}

bool heightmapMatches(HeightmapType type, std::int32_t stateId) {
    const HeightmapTables& built = tables();
    if (stateId < 0 || stateId >= built.stateCount) {
        return matchesUncached(type, stateId);
    }
    return built.matches[static_cast<std::size_t>(type)][static_cast<std::size_t>(stateId)];
}

Chunk::Chunk(std::int32_t chunkX, std::int32_t chunkZ, ChunkHeight bounds)
    : chunkX_(chunkX), chunkZ_(chunkZ), bounds_(bounds), sections_(static_cast<std::size_t>(bounds.sectionCount())) {
    if (!bounds.isValid()) {
        throw std::invalid_argument{"chunk bounds are not ones a chunk can be stored in"};
    }
    for (std::vector<std::int32_t>& map : heights_) {
        map.assign(16 * 16, bounds.minY());
    }
}

std::size_t Chunk::sectionIndexFor(std::int32_t y) const {
    if (y < bounds_.minY() || y > bounds_.maxY()) {
        throw std::out_of_range{"y out of world bounds"};
    }
    return static_cast<std::size_t>((y >> 4) - bounds_.minSection());
}

std::int32_t Chunk::blockStateId(std::int32_t x, std::int32_t y, std::int32_t z) const {
    return sections_[sectionIndexFor(y)].blockStateId(x, y & 15, z);
}

bool changesLight(std::int32_t before, std::int32_t after) {
    // Water running downhill, grass spreading and leaves decaying write blocks all the time and move no light.
    // parity: `LightEngine.hasDifferentLightProperties`.
    return before != after &&
           (light::skyLight::opacity(before) != light::skyLight::opacity(after) ||
            light::blockLight::emission(before) != light::blockLight::emission(after) ||
            registry::blockShapes::occludesLightByShape(before) || registry::blockShapes::occludesLightByShape(after));
}

bool Chunk::setBlockStateId(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId, const Light light) {
    ChunkSection& section = sections_[sectionIndexFor(y)];
    if (!blockWriteObserver_) {
        if (!blockEntities_.empty() && changesBlock(section.blockStateId(x, y & 15, z), stateId)) {
            removeBlockEntityAt(x, y, z);
        }
        const std::int32_t before = section.exchangeBlockStateId(x, y & 15, z, stateId);
        if (before == stateId) {
            return false;
        }
        dirty_ = true;
        updateHeights(x, y, z, stateId);
        if (light == Light::Drop && changesLight(before, stateId)) {
            invalidateLight();
        }
        return true;
    }

    const std::int32_t oldStateId = section.blockStateId(x, y & 15, z);
    section.setBlockStateId(x, y & 15, z, stateId);
    const bool changed = oldStateId != stateId;
    if (changed) {
        dirty_ = true;
        updateHeights(x, y, z, stateId);
        if (changesBlock(oldStateId, stateId)) {
            removeBlockEntityAt(x, y, z);
        }
    }
    blockWriteObserver_(x, y, z, oldStateId, stateId);
    if (changed && light == Light::Drop && changesLight(oldStateId, stateId)) {
        invalidateLight();
    }
    return changed;
}

void Chunk::replaceSectionStates(std::size_t sectionIndex, std::span<const std::int32_t> next, const Light light) {
    ChunkSection& section = sections_[sectionIndex];
    std::vector<std::int32_t> before(ChunkSection::kBlocks);
    section.copyBlockStateIdsInto(before);
    const std::int32_t baseY = (bounds_.minSection() + static_cast<std::int32_t>(sectionIndex)) << 4;
    bool lightChanged = false;
    std::int32_t lastBefore = -1;
    std::int32_t lastNext = -1;
    bool lastLight = false;
    for (std::size_t at = 0; at < ChunkSection::kBlocks; ++at) {
        if (before[at] == next[at]) {
            continue;
        }
        if (!lightChanged) {
            if (before[at] != lastBefore || next[at] != lastNext) {
                lastBefore = before[at];
                lastNext = next[at];
                lastLight = changesLight(lastBefore, lastNext);
            }
            lightChanged = lastLight;
        }
        if (!blockEntities_.empty() && changesBlock(before[at], next[at])) {
            removeBlockEntityAt(static_cast<std::int32_t>(at & 15), baseY + static_cast<std::int32_t>(at >> 8),
                                static_cast<std::int32_t>((at >> 4) & 15));
        }
    }
    section.setBlockStateIds(next);
    dirty_ = true;
    heightsValid_ = false;
    if (lightChanged && light == Light::Drop) {
        invalidateLight();
    }
    if (blockWriteObserver_) {
        for (std::size_t at = 0; at < ChunkSection::kBlocks; ++at) {
            if (before[at] != next[at]) {
                blockWriteObserver_(static_cast<std::int32_t>(at & 15), baseY + static_cast<std::int32_t>(at >> 8),
                                    static_cast<std::int32_t>((at >> 4) & 15), before[at], next[at]);
            }
        }
    }
}

void Chunk::removeBlockEntityAt(std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::int32_t removedKey = blockEntityKey(x, y, z);
    if (blockEntities_.erase(removedKey) != 0) {
        std::erase(blockEntityOrder_, removedKey);
    }
}

namespace {

std::uint64_t nextLightVersion() {
    static std::atomic<std::uint64_t> counter{0};
    return counter.fetch_add(1) + 1;
}

} // namespace

Chunk::VersionedLight Chunk::sharedSkyLight(const std::function<PackedLight()>& compute) {
    const std::lock_guard<std::mutex> guard{light_->lock};
    light_->touched.store(true);
    SharedLight held = light_->sky.load();
    if (held == nullptr || light_->staleSky.load()) {
        light_->staleSky.store(false);
        held = std::make_shared<const PackedLight>(compute());
        light_->sky.store(held);
        light_->hasSky.store(true, std::memory_order_release);
        light_->skyVersion = nextLightVersion();
    }
    return {std::move(held), light_->skyVersion};
}

Chunk::VersionedLight Chunk::sharedBlockLight(const std::function<PackedLight()>& compute) {
    const std::lock_guard<std::mutex> guard{light_->lock};
    light_->touched.store(true);
    SharedLight held = light_->block.load();
    if (held == nullptr || light_->staleBlock.load()) {
        light_->staleBlock.store(false);
        held = std::make_shared<const PackedLight>(compute());
        light_->block.store(held);
        light_->hasBlock.store(true, std::memory_order_release);
        light_->blockVersion = nextLightVersion();
    }
    return {std::move(held), light_->blockVersion};
}

Chunk::PackedLight Chunk::skyLight(const std::function<PackedLight()>& compute) {
    return *sharedSkyLight(compute).light;
}

Chunk::PackedLight Chunk::blockLight(const std::function<PackedLight()>& compute) {
    return *sharedBlockLight(compute).light;
}

Chunk::SharedLight Chunk::cachedSkyLight() const { return light_->sky.load(); }

Chunk::SharedLight Chunk::cachedBlockLight() const { return light_->block.load(); }

bool Chunk::lightIsStale() const { return light_->staleSky.load() || light_->staleBlock.load(); }

bool Chunk::lightIsStale(const bool sky) const { return (sky ? light_->staleSky : light_->staleBlock).load(); }

void Chunk::markLightStale() {
    light_->staleSky.store(true);
    light_->staleBlock.store(true);
}

bool Chunk::storeLightSection(bool sky, std::size_t section, std::span<const std::uint8_t> bytes) {
    const std::lock_guard<std::mutex> guard{light_->lock};
    light_->touched.store(true);
    AtomicSharedLight& layer = sky ? light_->sky : light_->block;
    const SharedLight held = layer.load();
    if (held == nullptr || section >= sectionCount()) {
        return false;
    }
    // A layer with nothing lit in it is kept as an empty list, which reads as dark everywhere.
    auto replaced = std::make_shared<PackedLight>(held->empty() ? PackedLight(sectionCount()) : *held);
    (*replaced)[section] = std::vector<std::uint8_t>{bytes.begin(), bytes.end()};
    layer.store(std::move(replaced));
    (sky ? light_->skyVersion : light_->blockVersion) = nextLightVersion();
    return true;
}

void Chunk::replaceLight(const bool sky, const SharedLight& base, SharedLight patched) {
    const std::lock_guard<std::mutex> guard{light_->lock};
    light_->touched.store(true);
    AtomicSharedLight& layer = sky ? light_->sky : light_->block;
    if (layer.load() != base) {
        (sky ? light_->staleSky : light_->staleBlock).store(true);
        return;
    }
    layer.store(std::move(patched));
    (sky ? light_->skyVersion : light_->blockVersion) = nextLightVersion();
}

void Chunk::invalidateLight() {
    // Generation writes every block through here, long before any light exists to drop.
    if (!light_->touched.load()) {
        return;
    }
    const std::lock_guard<std::mutex> guard{light_->lock};
    light_->hasSky.store(false, std::memory_order_release);
    light_->hasBlock.store(false, std::memory_order_release);
    light_->sky.store(nullptr);
    light_->block.store(nullptr);
    light_->staleSky.store(false);
    light_->staleBlock.store(false);
    light_->skyVersion = 0;
    light_->blockVersion = 0;
    light_->touched.store(false);
}

void Chunk::increaseInhabitedTime(std::int64_t delta) {
    if (delta < 0) {
        throw std::invalid_argument{"inhabited time cannot move backwards"};
    }
    if (delta == 0) {
        return;
    }
    // parity: `ChunkAccess.incrementInhabitedTime` adds and nothing else.
    inhabitedTime_ += delta;
}

void Chunk::restoreInhabitedTime(std::int64_t value) { inhabitedTime_ = std::max<std::int64_t>(value, 0); }

std::int32_t Chunk::biomeAt(std::int32_t x, std::int32_t y, std::int32_t z) const {
    const std::int32_t local = std::clamp(y, bounds_.minY(), bounds_.maxY()) - bounds_.minY();
    return sections_[static_cast<std::size_t>(local >> 4)].biomeId(x, local & 15, z);
}

void Chunk::setBiomeAt(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t biomeId) {
    if (y < bounds_.minY() || y > bounds_.maxY()) {
        throw std::out_of_range{"y out of world bounds"};
    }
    const std::int32_t local = y - bounds_.minY();
    sections_[static_cast<std::size_t>(local >> 4)].setBiomeId(x, local & 15, z, biomeId);
    dirty_ = true;
}

void Chunk::setCellBiomeId(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ, std::int32_t biomeId) {
    if (quartY < 0 || quartY >= bounds_.height() / 4) {
        throw std::out_of_range{"quartY out of world bounds"};
    }
    sections_[static_cast<std::size_t>(quartY >> 2)].setCellBiomeId(quartX, quartY & 3, quartZ, biomeId);
    dirty_ = true;
}

bool Chunk::hasBiome(std::int32_t biomeId) const {
    return std::ranges::any_of(sections_, [biomeId](const ChunkSection& section) {
        return section.mayContainBiome([biomeId](std::int32_t id) { return id == biomeId; });
    });
}

std::int32_t Chunk::cellBiomeId(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ) const {
    if (quartY < 0 || quartY >= bounds_.height() / 4) {
        throw std::out_of_range{"quartY out of world bounds"};
    }
    return sections_[static_cast<std::size_t>(quartY >> 2)].cellBiomeId(quartX, quartY & 3, quartZ);
}

std::vector<std::int32_t> Chunk::heightmap(HeightmapType type) const {
    if (!heightsValid_) {
        rebuildHeights();
    }
    return heights_[static_cast<std::size_t>(type)];
}

std::int32_t Chunk::heightAt(std::int32_t x, std::int32_t z, HeightmapType type) const {
    if (!heightsValid_) {
        rebuildHeights();
    }
    return heights_[static_cast<std::size_t>(type)][static_cast<std::size_t>(x + z * 16)];
}

std::optional<std::int32_t> Chunk::regionHeightAt(std::int32_t worldX, std::int32_t worldZ, HeightmapType type) const {
    const Chunk* owner = region_ == nullptr ? nullptr : region_->chunkAt(worldX >> 4, worldZ >> 4);
    return owner == nullptr ? std::nullopt : std::optional{owner->heightAt(worldX & 15, worldZ & 15, type)};
}

void Chunk::freezeWorldgenHeights() {
    if (!heightsValid_) {
        rebuildHeights();
    }
    worldgenHeights_ = heights_;
}

std::int32_t Chunk::worldgenHeightAt(std::int32_t x, std::int32_t z, HeightmapType type) const {
    if (!worldgenHeights_.has_value()) {
        return heightAt(x, z, type);
    }
    return (*worldgenHeights_)[static_cast<std::size_t>(type)][static_cast<std::size_t>(x + z * 16)];
}

void Chunk::invalidateHeightmaps() {
    heightsValid_ = false;
    invalidateLight();
}

void Chunk::setBlockEntity(ChunkBlockEntity blockEntity) {
    if (blockEntity.y() < bounds_.minY() || blockEntity.y() > bounds_.maxY()) {
        throw std::out_of_range{"block entity outside chunk bounds"};
    }
    const std::int32_t key = blockEntityKey(blockEntity.localX(), blockEntity.y(), blockEntity.localZ());
    if (blockEntities_.insert_or_assign(key, std::move(blockEntity)).second) {
        blockEntityOrder_.push_back(key);
    }
    dirty_ = true;
}

const ChunkBlockEntity* Chunk::blockEntityAt(std::int32_t localX, std::int32_t y, std::int32_t localZ) const {
    const auto found = blockEntities_.find(blockEntityKey(localX, y, localZ));
    return found == blockEntities_.end() ? nullptr : &found->second;
}

ChunkBlockEntity* Chunk::blockEntityAt(std::int32_t localX, std::int32_t y, std::int32_t localZ) {
    const auto found = blockEntities_.find(blockEntityKey(localX, y, localZ));
    return found == blockEntities_.end() ? nullptr : &found->second;
}

std::vector<ChunkBlockEntity> Chunk::blockEntities() const {
    std::vector<ChunkBlockEntity> all;
    all.reserve(blockEntities_.size());
    for (const std::int32_t key : blockEntityOrder_) {
        all.push_back(blockEntities_.at(key));
    }
    return all;
}

void Chunk::scheduleBlockTick(const ChunkScheduledTick& tick) { scheduleTick(blockTicks_, blockTickCells_, tick); }

void Chunk::scheduleFluidTick(const ChunkScheduledTick& tick) { scheduleTick(fluidTicks_, fluidTickCells_, tick); }

namespace {

[[nodiscard]] std::uint32_t tickCell(const ChunkScheduledTick& tick) {
    return (static_cast<std::uint32_t>(tick.localX & 15) << 28) | (static_cast<std::uint32_t>(tick.localZ & 15) << 24) |
           (static_cast<std::uint32_t>(tick.y) & 0xFFFFFFU);
}

} // namespace

void Chunk::scheduleTick(std::vector<ChunkScheduledTick>& ticks, TickCells& cells, const ChunkScheduledTick& tick) {
    if (tick.y < bounds_.minY() || tick.y > bounds_.maxY()) {
        throw std::out_of_range{"scheduled tick outside chunk bounds"};
    }
    std::vector<wire::common::Identifier>& pending = cells[tickCell(tick)];
    if (std::ranges::find(pending, tick.type) != pending.end()) {
        return;
    }
    pending.push_back(tick.type);
    ticks.push_back(tick);
    // parity: `LevelChunkTicks.schedule` does not mark the chunk unsaved.
}

void Chunk::advanceBlockTicks(std::vector<ChunkScheduledTick>& due) { advance(blockTicks_, blockTickCells_, due); }

void Chunk::advanceFluidTicks(std::vector<ChunkScheduledTick>& due) { advance(fluidTicks_, fluidTickCells_, due); }

void Chunk::openTurn() {
    for (ChunkScheduledTick& tick : blockTicks_) {
        tick.delay--;
    }
    for (ChunkScheduledTick& tick : fluidTicks_) {
        tick.delay--;
    }
}

void Chunk::advance(std::vector<ChunkScheduledTick>& pending, TickCells& cells, std::vector<ChunkScheduledTick>& due) {
    if (pending.empty()) {
        return;
    }
    std::size_t kept = 0;
    for (std::size_t index = 0; index < pending.size(); index++) {
        if (pending[index].delay <= 0) {
            if (const auto cell = cells.find(tickCell(pending[index])); cell != cells.end()) {
                std::vector<wire::common::Identifier>& types = cell->second;
                if (const auto type = std::ranges::find(types, pending[index].type); type != types.end()) {
                    types.erase(type);
                }
                if (types.empty()) {
                    cells.erase(cell);
                }
            }
            due.push_back(std::move(pending[index]));
        } else {
            if (kept != index) {
                pending[kept] = std::move(pending[index]);
            }
            kept++;
        }
    }
    pending.erase(pending.begin() + static_cast<std::ptrdiff_t>(kept), pending.end());
}

void Chunk::setSavedEntities(std::vector<wire::nbt::NbtCompound> entities) {
    if (savedEntities_.empty() && entities.empty()) {
        return;
    }
    savedEntities_ = std::move(entities);
    dirty_ = true;
}

std::vector<wire::nbt::NbtCompound> Chunk::takeSavedEntities() { return std::exchange(savedEntities_, {}); }

void Chunk::addGeneratedEntity(ChunkGeneratedEntity entity) {
    generatedEntities_.push_back(std::move(entity));
    dirty_ = true;
}

std::vector<ChunkGeneratedEntity>
Chunk::takeGeneratedEntitiesMatching(const std::function<bool(const ChunkGeneratedEntity&)>& predicate) {
    std::vector<ChunkGeneratedEntity> taken;
    for (const ChunkGeneratedEntity& entity : generatedEntities_) {
        if (predicate(entity)) {
            taken.push_back(entity);
        }
    }
    if (taken.empty()) {
        return taken;
    }
    std::erase_if(generatedEntities_, predicate);
    dirty_ = true;
    return taken;
}

std::size_t Chunk::residentBytes() const {
    std::size_t bytes = kHeightmapCount * 16 * 16 * sizeof(std::int32_t);
    for (const ChunkSection& section : sections_) {
        bytes += section.residentBytes();
    }
    return bytes;
}

void Chunk::addStructureStart(structure::StructureStartRecord start) {
    if (structures_.add(std::move(start))) {
        dirty_ = true;
    }
}

std::int32_t Chunk::blockEntityKey(std::int32_t x, std::int32_t y, std::int32_t z) const {
    return ((y - bounds_.minY()) << 8) | ((z & 15) << 4) | (x & 15);
}

void Chunk::updateHeights(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId) {
    if (!heightsValid_) {
        return;
    }
    // parity: Heightmap.update.
    const auto column = static_cast<std::size_t>((x & 15) + (z & 15) * 16);
    for (std::size_t i = 0; i < kHeightmapCount; ++i) {
        const auto type = static_cast<HeightmapType>(i);
        std::vector<std::int32_t>& map = heights_[i];
        const std::int32_t current = map[column];
        // Below the block under the surface neither branch can change the column.
        if (y < current - 1) {
            continue;
        }
        if (heightmapMatches(type, stateId)) {
            if (y >= current) {
                map[column] = y + 1;
            }
        } else if (y == current - 1) {
            std::int32_t scan = y - 1;
            while (scan >= bounds_.minY() && !heightmapMatches(type, blockStateId(x, scan, z))) {
                scan--;
            }
            map[column] = scan + 1;
        }
    }
}

void Chunk::rebuildHeights() const {
    constexpr std::uint32_t allPending = (1U << kHeightmapCount) - 1;
    for (std::vector<std::int32_t>& map : heights_) {
        std::ranges::fill(map, bounds_.minY());
    }
    for (std::int32_t z = 0; z < 16; ++z) {
        for (std::int32_t x = 0; x < 16; ++x) {
            const auto column = static_cast<std::size_t>(x + z * 16);
            std::uint32_t pending = allPending;
            std::int32_t y = bounds_.maxY();
            while (y >= bounds_.minY() && pending != 0) {
                const ChunkSection& section = sections_[static_cast<std::size_t>((y >> 4) - bounds_.minSection())];
                if (section.nonAirBlockCount() == 0) {
                    y = (y & ~15) - 1;
                    continue;
                }
                const std::int32_t stateId = section.blockStateId(x, y & 15, z);
                for (std::size_t i = 0; i < kHeightmapCount; ++i) {
                    if ((pending & (1U << i)) == 0) {
                        continue;
                    }
                    if (!heightmapMatches(static_cast<HeightmapType>(i), stateId)) {
                        continue;
                    }
                    heights_[i][column] = y + 1;
                    pending &= ~(1U << i);
                }
                y--;
            }
        }
    }
    heightsValid_ = true;
}

namespace {

template <typename Write>
[[nodiscard]] Write* findWrite(std::vector<Write>& writes, std::int32_t x, std::int32_t y, std::int32_t z) {
    for (Write& write : writes) {
        if (write.x == x && write.y == y && write.z == z) {
            return &write;
        }
    }
    return nullptr;
}

} // namespace

void Chunk::markFluidUpdate(std::int32_t worldX, std::int32_t y, std::int32_t worldZ) {
    fluidUpdates_.push_back(ChunkShapeUpdate{.x = worldX, .y = y, .z = worldZ});
}

void Chunk::markShapeUpdate(std::int32_t worldX, std::int32_t y, std::int32_t worldZ) {
    // parity: `level.getChunk(pos).markPosForPostProcessing`.
    if (region_ != nullptr && ((worldX >> 4) != chunkX_ || (worldZ >> 4) != chunkZ_)) {
        if (Chunk* owner = region_->chunkAt(worldX >> 4, worldZ >> 4); owner != nullptr) {
            owner->markShapeUpdate(worldX, y, worldZ);
        }
        return;
    }
    const ChunkShapeUpdate mark{.x = worldX, .y = y, .z = worldZ};
    if (std::ranges::none_of(shapeUpdates_, [&mark](const ChunkShapeUpdate& held) { return held == mark; })) {
        shapeUpdates_.push_back(mark);
    }
}

void Chunk::markAboveForPostProcessing(std::int32_t worldX, std::int32_t y, std::int32_t worldZ) {
    for (std::int32_t step = 1; step <= 2; ++step) {
        if (registry::blocks::isAir(decorationBlockStateId(worldX, y + step, worldZ))) {
            return;
        }
        markShapeUpdate(worldX, y + step, worldZ);
    }
}

std::int32_t Chunk::decorationBlockStateId(std::int32_t worldX, std::int32_t y, std::int32_t worldZ) const {
    if (y < bounds_.minY() || y > bounds_.maxY()) {
        return registry::blocks::air().stateId;
    }
    if ((worldX >> 4) == chunkX_ && (worldZ >> 4) == chunkZ_) {
        return blockStateId(worldX & 15, y, worldZ & 15);
    }
    if (region_ != nullptr) {
        return region_->blockStateIdAt(worldX, y, worldZ).value_or(registry::blocks::air().stateId);
    }
    for (const ChunkGeneratedBlockWrite& write : generatedBlockWrites_) {
        if (write.x == worldX && write.y == y && write.z == worldZ) {
            return write.stateId;
        }
    }
    if (externalDecorationState_) {
        if (const std::optional<std::int32_t> observed = externalDecorationState_(worldX, y, worldZ);
            observed.has_value()) {
            return *observed;
        }
    }
    return registry::blocks::air().stateId;
}

std::optional<std::int32_t> Chunk::queuedDecorationStateId(std::int32_t worldX, std::int32_t y,
                                                           std::int32_t worldZ) const {
    for (const ChunkGeneratedBlockWrite& write : generatedBlockWrites_) {
        if (write.x == worldX && write.y == y && write.z == worldZ) {
            return write.stateId;
        }
    }
    return std::nullopt;
}

void Chunk::setDecorationBlockStateId(std::int32_t worldX, std::int32_t y, std::int32_t worldZ, std::int32_t stateId,
                                      std::optional<std::int32_t> expectedExternalStateId,
                                      bool replaceAnyExternalState) {
    if (y < bounds_.minY() || y > bounds_.maxY()) {
        return;
    }
    if ((worldX >> 4) == chunkX_ && (worldZ >> 4) == chunkZ_) {
        setBlockStateId(worldX & 15, y, worldZ & 15, stateId);
        return;
    }

    if (region_ != nullptr) {
        const std::int32_t oldStateId =
            region_->blockStateIdAt(worldX, y, worldZ).value_or(registry::blocks::air().stateId);
        if (oldStateId != stateId) {
            region_->setBlockStateId(worldX, y, worldZ, stateId);
        }
        if (blockWriteObserver_) {
            blockWriteObserver_(worldX - chunkX_ * 16, y, worldZ - chunkZ_ * 16, oldStateId, stateId);
        }
        return;
    }
    const std::int32_t expected = expectedExternalStateId.value_or(registry::blocks::air().stateId);
    ChunkGeneratedBlockWrite* previous = findWrite(generatedBlockWrites_, worldX, y, worldZ);
    std::optional<std::int32_t> observed;
    if (externalDecorationState_) {
        observed = externalDecorationState_(worldX, y, worldZ);
    }
    const std::int32_t oldStateId = previous != nullptr ? previous->stateId : observed.value_or(expected);
    if (oldStateId == stateId) {
        if (blockWriteObserver_) {
            blockWriteObserver_(worldX - chunkX_ * 16, y, worldZ - chunkZ_ * 16, oldStateId, stateId);
        }
        return;
    }

    const ChunkGeneratedBlockWrite write{
        .x = worldX,
        .y = y,
        .z = worldZ,
        .expectedStateId = previous != nullptr ? previous->expectedStateId : observed.value_or(expected),
        .stateId = stateId,
        .replaceAnyState = (previous != nullptr && previous->replaceAnyState) || replaceAnyExternalState,
        .policy = generatedBlockWritePolicy_,
    };
    if (previous != nullptr) {
        *previous = write;
    } else {
        generatedBlockWrites_.push_back(write);
    }
    if (blockWriteObserver_) {
        blockWriteObserver_(worldX - chunkX_ * 16, y, worldZ - chunkZ_ * 16, oldStateId, stateId);
    }
}

std::vector<ChunkGeneratedBlockWrite> Chunk::takeGeneratedBlockWrites() {
    return std::exchange(generatedBlockWrites_, {});
}

void Chunk::setDecorationBlockEntity(std::int32_t worldX, std::int32_t y, std::int32_t worldZ,
                                     std::int32_t expectedStateId, wire::common::Identifier type,
                                     wire::nbt::NbtCompound data) {
    if (y < bounds_.minY() || y > bounds_.maxY()) {
        return;
    }
    if ((worldX >> 4) == chunkX_ && (worldZ >> 4) == chunkZ_) {
        setBlockEntity(ChunkBlockEntity{worldX & 15, y, worldZ & 15, std::move(type), std::move(data)});
        return;
    }
    if (region_ != nullptr) {
        region_->setBlockEntity(worldX, y, worldZ, type, std::move(data));
        return;
    }
    ChunkGeneratedBlockEntityWrite write{.x = worldX,
                                         .y = y,
                                         .z = worldZ,
                                         .expectedStateId = expectedStateId,
                                         .type = std::move(type),
                                         .data = std::move(data)};
    if (ChunkGeneratedBlockEntityWrite* previous = findWrite(generatedBlockEntityWrites_, worldX, y, worldZ);
        previous != nullptr) {
        *previous = std::move(write);
    } else {
        generatedBlockEntityWrites_.push_back(std::move(write));
    }
}

std::vector<ChunkGeneratedBlockEntityWrite> Chunk::takeGeneratedBlockEntityWrites() {
    return std::exchange(generatedBlockEntityWrites_, {});
}

void Chunk::scheduleDecorationBlockTick(std::int32_t worldX, std::int32_t y, std::int32_t worldZ,
                                        std::int32_t expectedStateId, wire::common::Identifier type, std::int32_t delay,
                                        std::int32_t priority) {
    if (y < bounds_.minY() || y > bounds_.maxY()) {
        return;
    }
    if ((worldX >> 4) == chunkX_ && (worldZ >> 4) == chunkZ_) {
        if (blockStateId(worldX & 15, y, worldZ & 15) == expectedStateId) {
            scheduleBlockTick(ChunkScheduledTick{std::move(type), worldX & 15, y, worldZ & 15, delay, priority});
        }
        return;
    }
    if (region_ != nullptr) {
        region_->scheduleBlockTick(worldX, y, worldZ, expectedStateId, std::move(type), delay, priority);
        return;
    }
    ChunkGeneratedBlockTick tick{.x = worldX,
                                 .y = y,
                                 .z = worldZ,
                                 .expectedStateId = expectedStateId,
                                 .type = std::move(type),
                                 .delay = delay,
                                 .priority = priority};
    if (ChunkGeneratedBlockTick* previous = findWrite(generatedBlockTicks_, worldX, y, worldZ); previous != nullptr) {
        *previous = std::move(tick);
    } else {
        generatedBlockTicks_.push_back(std::move(tick));
    }
}

std::vector<ChunkGeneratedBlockTick> Chunk::takeGeneratedBlockTicks() {
    return std::exchange(generatedBlockTicks_, {});
}

Chunk::BlockWriteObserverScope::BlockWriteObserverScope(Chunk& chunk, Observer observer)
    : chunk_(&chunk), previous_(std::move(chunk.blockWriteObserver_)) {
    if (!previous_) {
        chunk_->blockWriteObserver_ = std::move(observer);
        return;
    }
    chunk_->blockWriteObserver_ = [outer = previous_, inner = std::move(observer)](std::int32_t x, std::int32_t y,
                                                                                   std::int32_t z, std::int32_t before,
                                                                                   std::int32_t after) {
        outer(x, y, z, before, after);
        inner(x, y, z, before, after);
    };
}

Chunk::BlockWriteObserverScope::~BlockWriteObserverScope() { chunk_->blockWriteObserver_ = std::move(previous_); }

Chunk::ExternalStateScope::ExternalStateScope(Chunk& chunk, Reader reader)
    : chunk_(&chunk), previous_(std::move(chunk.externalDecorationState_)) {
    chunk_->externalDecorationState_ = std::move(reader);
}

Chunk::ExternalStateScope::~ExternalStateScope() { chunk_->externalDecorationState_ = std::move(previous_); }

Chunk::RegionScope::RegionScope(Chunk& chunk, terrain::ProtoRegion& region) : chunk_(&chunk), previous_(chunk.region_) {
    chunk_->region_ = &region;
}

Chunk::RegionScope::~RegionScope() { chunk_->region_ = previous_; }

Chunk::WritePolicyScope::WritePolicyScope(Chunk& chunk, GeneratedBlockWritePolicy policy)
    : chunk_(&chunk), previous_(chunk.generatedBlockWritePolicy_) {
    chunk_->generatedBlockWritePolicy_ = policy;
}

Chunk::WritePolicyScope::~WritePolicyScope() { chunk_->generatedBlockWritePolicy_ = previous_; }

} // namespace basalt::server::world
