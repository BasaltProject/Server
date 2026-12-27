#include <basalt/server/registry/BlockConnections.hpp>
#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/terrain/ProtoRegion.hpp>

#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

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

std::unique_lock<std::mutex> Chunk::lockHeights() const {
    return light_->shared.load(std::memory_order_relaxed) ? std::unique_lock{light_->heightsLock}
                                                          : std::unique_lock<std::mutex>{};
}

bool Chunk::heightsReady() const { return light_->heightsValid.load(std::memory_order_acquire); }

void Chunk::ensureHeights() const {
    if (heightsReady()) {
        return;
    }
    const std::unique_lock<std::mutex> lock = lockHeights();
    if (!heightsReady()) {
        rebuildHeights();
        light_->heightsValid.store(true, std::memory_order_release);
    }
}

void Chunk::markHeightsStale() {
    const std::unique_lock<std::mutex> lock = lockHeights();
    light_->heightsValid.store(false, std::memory_order_release);
}

std::vector<std::int32_t> Chunk::heightmap(HeightmapType type) const {
    ensureHeights();
    const std::vector<RelaxedCell<std::int32_t>>& held = heights_[static_cast<std::size_t>(type)];
    return {held.begin(), held.end()};
}

std::int32_t Chunk::heightAt(std::int32_t x, std::int32_t z, HeightmapType type) const {
    ensureHeights();
    return heights_[static_cast<std::size_t>(type)][static_cast<std::size_t>(x + z * 16)];
}

std::optional<std::int32_t> Chunk::regionHeightAt(std::int32_t worldX, std::int32_t worldZ, HeightmapType type) const {
    const Chunk* owner = region_ == nullptr ? nullptr : region_->chunkAt(worldX >> 4, worldZ >> 4);
    return owner == nullptr ? std::nullopt : std::optional{owner->heightAt(worldX & 15, worldZ & 15, type)};
}

void Chunk::freezeWorldgenHeights() {
    ensureHeights();
    worldgenHeights_ = heights_;
}

std::int32_t Chunk::worldgenHeightAt(std::int32_t x, std::int32_t z, HeightmapType type) const {
    if (!worldgenHeights_.has_value()) {
        return heightAt(x, z, type);
    }
    return (*worldgenHeights_)[static_cast<std::size_t>(type)][static_cast<std::size_t>(x + z * 16)];
}

void Chunk::invalidateHeightmaps() {
    markHeightsStale();
    invalidateLight();
}

void Chunk::updateHeights(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId) {
    if (!heightsReady()) {
        // A rebuild under way may have scanned past this block already: wait for it, then update on top.
        const std::unique_lock<std::mutex> lock = lockHeights();
        if (!heightsReady()) {
            return;
        }
    }
    // parity: Heightmap.update.
    const auto column = static_cast<std::size_t>((x & 15) + (z & 15) * 16);
    for (std::size_t i = 0; i < kHeightmapCount; ++i) {
        const auto type = static_cast<HeightmapType>(i);
        std::vector<RelaxedCell<std::int32_t>>& map = heights_[i];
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
    for (std::int32_t z = 0; z < 16; ++z) {
        for (std::int32_t x = 0; x < 16; ++x) {
            const auto column = static_cast<std::size_t>(x + z * 16);
            std::array<std::int32_t, kHeightmapCount> found{};
            found.fill(bounds_.minY());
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
                    found[i] = y + 1;
                    pending &= ~(1U << i);
                }
                y--;
            }
            for (std::size_t i = 0; i < kHeightmapCount; ++i) {
                heights_[i][column] = found[i];
            }
        }
    }
}

} // namespace basalt::server::world
