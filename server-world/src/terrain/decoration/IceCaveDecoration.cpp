#include "IceCaveDecoration.hpp"

#include "DecorationSupport.hpp"

#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/wire/common/Mth.hpp>

#include <algorithm>
#include <cmath>
#include <map>
#include <numbers>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain::decoration::iceCaveDecoration {
namespace {

namespace mth = wire::common::mth;

struct Pos {
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;
};

[[nodiscard]] std::int32_t stateAt(const PlacementRegion& region, const Pos& pos) {
    const ChunkHeight bounds = region.chunk().verticalBounds();
    if (pos.y < bounds.minY() || pos.y > bounds.maxY()) {
        return registry::blocks::air().stateId;
    }
    return region.blockStateId(pos.x, pos.y, pos.z).value_or(registry::blocks::air().stateId);
}

void setAt(PlacementRegion& region, const Pos& pos, std::int32_t state) {
    const ChunkHeight bounds = region.chunk().verticalBounds();
    if (pos.y >= bounds.minY() && pos.y <= bounds.maxY()) {
        region.setBlockStateId(pos.x, pos.y, pos.z, state);
    }
}

[[nodiscard]] bool isAirAt(const PlacementRegion& region, const Pos& pos) {
    return registry::blocks::isAir(stateAt(region, pos));
}

[[nodiscard]] bool inIceCaves(const surface::SurfaceRuleEnvironment& environment, const Pos& pos) {
    return biomePath(environment.biomeAt(pos.x, pos.y, pos.z)) == "ice_caves";
}

/// parity: `#ice_crevasse_replaceables`.
[[nodiscard]] bool isCarvable(const PlacementRegion& region, const Pos& pos) {
    static const std::set<std::string, std::less<>> paths = {"stone",     "granite", "diorite", "andesite",
                                                             "deepslate", "tuff",    "calcite", "packed_ice"};
    return paths.contains(pathOf(stateAt(region, pos)));
}

/// parity: `EnvironmentScanPlacement` going down through air.
template <typename Target>
[[nodiscard]] std::optional<Pos> scanDown(const PlacementRegion& region, Pos pos, std::int32_t maxSteps,
                                          const Target& target) {
    if (!isAirAt(region, pos)) {
        return std::nullopt;
    }
    for (std::int32_t step = 0; step < maxSteps;) {
        if (target(pos)) {
            return pos;
        }
        --pos.y;
        if (pos.y < region.chunk().verticalBounds().minY()) {
            return std::nullopt;
        }
        if (!isAirAt(region, pos)) {
            break;
        }
        ++step;
    }
    return target(pos) ? std::optional<Pos>{pos} : std::nullopt;
}

/// parity: `TrapezoidInt.sample` with no plateau, which draws twice even for a zero range.
[[nodiscard]] std::int32_t triangle(random::RandomSource& random, std::int32_t range) {
    const std::int32_t first = random.nextInt(range + 1);
    return first - random.nextInt(range + 1);
}

[[nodiscard]] bool canSnowSurvive(const PlacementRegion& region, const Pos& pos) {
    const std::int32_t below = stateAt(region, Pos{pos.x, pos.y - 1, pos.z});
    const std::string path = pathOf(below);
    if (path == "ice" || path == "barrier") {
        return false;
    }
    if (path == "honey_block" || path == "soul_sand" || path == "mud") {
        return true;
    }
    if (registry::blockShapes::isCollisionFaceFull(below, registry::BlockFace::Up)) {
        return true;
    }
    if (path != "snow") {
        return false;
    }
    const auto properties = registry::blockStateDefinitions::propertiesOf(below);
    const auto layers = properties.find("layers");
    return layers != properties.end() && layers->second == "8";
}

struct Scatter {
    std::int32_t minCount;
    std::int32_t maxCount;
    std::int32_t tries;
    std::int32_t spread;
};

void scatter(PlacementRegion& region, random::RandomSource& random, const surface::SurfaceRuleEnvironment& environment,
             const Scatter& config, bool crystals) {
    const std::int32_t minY = region.chunk().verticalBounds().minY();
    const std::int32_t state = crystals ? stateIdOf("ice_crystal") : stateIdOf("snow");
    const std::int32_t count = config.minCount + random.nextInt(config.maxCount - config.minCount + 1);
    for (std::int32_t attempt = 0; attempt < count; ++attempt) {
        const std::int32_t x = region.chunk().chunkX() * 16 + random.nextInt(16);
        const std::int32_t z = region.chunk().chunkZ() * 16 + random.nextInt(16);
        const std::int32_t y = minY + random.nextInt(256 - minY + 1);
        for (std::int32_t nested = 0; nested < config.tries; ++nested) {
            const std::int32_t dx = triangle(random, config.spread);
            const std::int32_t dy = triangle(random, 0);
            const std::int32_t dz = triangle(random, config.spread);
            const std::optional<Pos> found =
                scanDown(region, Pos{x + dx, y + dy, z + dz}, 32, [&region, crystals](const Pos& pos) {
                    const std::int32_t here = stateAt(region, pos);
                    return crystals ? pathOf(here) == "packed_ice" : registry::blockShapes::isSolidState(here);
                });
            if (!found.has_value()) {
                continue;
            }
            const Pos origin{found->x, found->y + 1, found->z};
            if (!inIceCaves(environment, origin)) {
                continue;
            }
            const bool survives =
                crystals ? registry::blockShapes::isCollisionFaceFull(stateAt(region, *found), registry::BlockFace::Up)
                         : canSnowSurvive(region, origin);
            if (survives) {
                setAt(region, origin, state);
            }
        }
    }
}

// parity: the `ice_crevasse` configured feature.
constexpr std::int32_t kMaxWidth = 4;
constexpr std::int32_t kBranchLength = 8;
constexpr std::size_t kMinFootprint = 10;
constexpr std::int32_t kSearchRange = 8;
constexpr float kTwistiness = 4.0F;
constexpr float kTapering = 0.6F;
constexpr float kTurnFactor = 0.05F;

struct CarveColumn {
    Pos surface;
    std::int32_t surfaceState;
    std::int32_t depth;

    [[nodiscard]] std::int32_t bottom() const { return surface.y - depth; }

    [[nodiscard]] bool contains(std::int32_t y) const { return y >= bottom() && y <= surface.y; }
};

using Columns = std::map<std::pair<std::int32_t, std::int32_t>, CarveColumn>;

constexpr std::pair<std::int32_t, std::int32_t> kHorizontal[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

[[nodiscard]] std::optional<Pos> findSurface(const PlacementRegion& region, const Pos& center) {
    Pos pos{center.x, center.y + kSearchRange / 2, center.z};
    bool airAbove = isAirAt(region, Pos{pos.x, pos.y + 1, pos.z});
    const std::int32_t minY = std::max(region.chunk().verticalBounds().minY(), pos.y - kSearchRange);
    for (; pos.y >= minY; --pos.y) {
        if (airAbove && isCarvable(region, pos)) {
            return pos;
        }
        airAbove = isAirAt(region, pos);
    }
    return std::nullopt;
}

void appendBranch(Columns& columns, const PlacementRegion& region, const Pos& origin, std::int32_t carveDepth,
                  float yaw, random::RandomSource& random) {
    auto cursorX = static_cast<double>(origin.x);
    auto cursorZ = static_cast<double>(origin.z);
    std::int32_t previousY = origin.y;
    float acceleration = 0.0F;
    for (std::int32_t step = 0; step < kBranchLength; ++step) {
        cursorX += std::cos(static_cast<double>(yaw));
        cursorZ += std::sin(static_cast<double>(yaw));
        const auto direction = static_cast<float>(random.nextGaussian());
        const float magnitude = random.nextFloat();
        const float damped = acceleration * 0.5F;
        acceleration = damped + direction * magnitude * kTwistiness;
        yaw += acceleration * kTurnFactor;
        const std::int32_t blockX = mth::floor(cursorX);
        const std::int32_t blockZ = mth::floor(cursorZ);
        const std::optional<Pos> surface = findSurface(region, Pos{blockX, previousY, blockZ});
        if (!surface.has_value()) {
            continue;
        }
        const float progress = static_cast<float>(step) / static_cast<float>(kBranchLength);
        const float taper = 1.0F - progress * kTapering;
        const float radius = std::max(static_cast<float>(kMaxWidth) * 0.5F * taper, 0.5F);
        const std::int32_t maxDepth = std::max(static_cast<std::int32_t>(static_cast<float>(carveDepth) * taper), 1);
        const auto reach = static_cast<std::int32_t>(std::ceil(radius));
        for (std::int32_t x = blockX - reach; x <= blockX + reach; ++x) {
            for (std::int32_t z = blockZ - reach; z <= blockZ + reach; ++z) {
                const auto dx = static_cast<float>(x - blockX);
                const auto dz = static_cast<float>(z - blockZ);
                if (dx * dx + dz * dz > radius * radius || columns.contains({x, z})) {
                    continue;
                }
                const std::optional<Pos> column = findSurface(region, Pos{x, surface->y, z});
                if (!column.has_value()) {
                    continue;
                }
                std::int32_t depth = 1;
                while (depth < maxDepth && isCarvable(region, Pos{x, column->y - depth, z})) {
                    ++depth;
                }
                columns.emplace(std::pair{x, z}, CarveColumn{*column, stateAt(region, *column), depth - 1});
            }
        }
        previousY = surface->y;
    }
}

[[nodiscard]] bool hasSteepNeighbour(const Columns& columns, const CarveColumn& column) {
    return std::ranges::any_of(kHorizontal, [&](const auto& offset) {
        const auto found = columns.find({column.surface.x + offset.first, column.surface.z + offset.second});
        return found != columns.end() && std::abs(column.surface.y - found->second.surface.y) > 1;
    });
}

[[nodiscard]] Columns connectedTo(const Columns& columns, const Pos& origin) {
    const auto start = columns.find({origin.x, origin.z});
    if (start == columns.end() || hasSteepNeighbour(columns, start->second)) {
        return {};
    }
    Columns connected{*start};
    std::vector<CarveColumn> queue{start->second};
    for (std::size_t index = 0; index < queue.size(); ++index) {
        const CarveColumn column = queue[index];
        for (const auto& [dx, dz] : kHorizontal) {
            const auto next = columns.find({column.surface.x + dx, column.surface.z + dz});
            if (next != columns.end() && !connected.contains(next->first) &&
                !hasSteepNeighbour(columns, next->second)) {
                connected.insert(*next);
                queue.push_back(next->second);
            }
        }
    }
    return connected;
}

/// parity: `#blocks_fluid_flow`.
[[nodiscard]] bool isBarrier(const PlacementRegion& region, const Pos& pos) {
    const std::int32_t state = stateAt(region, pos);
    return registry::blockShapes::blocksMotion(state) || pathOf(state).ends_with("_sign");
}

void carveColumn(PlacementRegion& region, const Columns& columns, const CarveColumn& column, std::int32_t fillLevel) {
    const std::int32_t air = registry::blocks::air().stateId;
    const std::int32_t water = registry::blocks::water().stateId;
    bool carved = false;
    for (Pos pos = column.surface; pos.y >= column.bottom(); --pos.y) {
        const bool fill = pos.y <= fillLevel;
        if (!fill && std::ranges::any_of(kHorizontal, [&](const auto& offset) {
                return registry::blockFluids::hasFluid(
                    stateAt(region, Pos{pos.x + offset.first, pos.y, pos.z + offset.second}));
            })) {
            break;
        }
        const std::string_view placed = fill ? "water" : "air";
        for (const auto& [dx, dz] : kHorizontal) {
            const Pos neighbour{pos.x + dx, pos.y, pos.z + dz};
            if (isBarrier(region, neighbour)) {
                continue;
            }
            const auto found = columns.find({neighbour.x, neighbour.z});
            if ((found == columns.end() || !found->second.contains(pos.y)) &&
                pathOf(stateAt(region, neighbour)) != placed) {
                setAt(region, neighbour, column.surfaceState);
            }
        }
        setAt(region, pos, fill ? water : air);
        const Pos below{pos.x, pos.y - 1, pos.z};
        if (fill && pos.y == column.bottom() && !isBarrier(region, below) && pathOf(stateAt(region, below)) != placed) {
            setAt(region, below, column.surfaceState);
        }
        carved = true;
    }
    if (carved) {
        setAt(region, column.surface, stateIdOf("brittle_ice"));
    }
}

void placeCrevasse(PlacementRegion& region, random::RandomSource& random, const Pos& origin) {
    const std::int32_t carveDepth = 6 + random.nextInt(5);
    if (origin.y <= region.chunk().verticalBounds().minY() + carveDepth) {
        return;
    }
    const float yaw = random.nextFloat() * (std::numbers::pi_v<float> * 2.0F);
    const std::int32_t fillDepth = 4 + random.nextInt(3);
    Columns found;
    for (std::int32_t direction = 0; direction < 2; ++direction) {
        appendBranch(found, region, origin, carveDepth, yaw + static_cast<float>(direction) * std::numbers::pi_v<float>,
                     random);
    }
    const Columns columns = connectedTo(found, origin);
    if (columns.size() < kMinFootprint) {
        return;
    }
    std::int32_t lowest = columns.begin()->second.surface.y;
    for (const auto& [key, column] : columns) {
        lowest = std::min(lowest, column.surface.y);
    }
    const std::int32_t fillLevel = std::min(origin.y - fillDepth, lowest - 1);
    for (const auto& [key, column] : columns) {
        carveColumn(region, columns, column, fillLevel);
    }
}

void crevasses(PlacementRegion& region, random::RandomSource& random,
               const surface::SurfaceRuleEnvironment& environment) {
    const ChunkHeight bounds = region.chunk().verticalBounds();
    const std::int32_t low = bounds.minY() + 24;
    const std::int32_t high = bounds.maxY() - 64;
    for (std::int32_t attempt = 0; attempt < 16; ++attempt) {
        const std::int32_t x = region.chunk().chunkX() * 16 + random.nextInt(16);
        const std::int32_t z = region.chunk().chunkZ() * 16 + random.nextInt(16);
        const std::int32_t y = low + random.nextInt(high - low + 1);
        const std::optional<Pos> origin =
            scanDown(region, Pos{x, y, z}, 8, [&region](const Pos& pos) { return isCarvable(region, pos); });
        if (origin.has_value() && inIceCaves(environment, *origin)) {
            placeCrevasse(region, random, *origin);
        }
    }
}

} // namespace

void place(PlacementRegion& region, random::RandomSource& random, const surface::SurfaceRuleEnvironment& environment,
           Feature feature) {
    switch (feature) {
    case Feature::SnowLayers:
        scatter(region, random, environment, Scatter{16, 24, 32, 4}, false);
        break;
    case Feature::IceCrystals:
        scatter(region, random, environment, Scatter{48, 64, 2, 2}, true);
        break;
    case Feature::Crevasses:
        crevasses(region, random, environment);
        break;
    }
}

} // namespace basalt::server::world::terrain::decoration::iceCaveDecoration
