#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/world/GrowthSupport.hpp>
#include <basalt/server/runtime/world/MushroomGrowth.hpp>
#include <basalt/server/runtime/world/WorldLight.hpp>

#include <algorithm>
#include <array>
#include <cstdint>

namespace basalt::server::runtime::world::mushroomGrowth {
namespace {

constexpr std::int32_t kSpreadLight = 13;
constexpr std::array<std::string_view, 4> kAnyLightSoils{"mycelium", "podzol", "crimson_nylium", "warped_nylium"};

[[nodiscard]] bool fits(WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId,
                        const blockSurvival::ScaffoldingHasFallen& scaffoldingHasFallen, bool hasSkylight) {
    if (world.blockState(x, y, z) != registry::blocks::air().stateId) {
        return false;
    }
    // parity: `MushroomBlock.canSpreadTo`.
    const std::optional<std::int32_t> below = world.blockState(x, y - 1, z);
    const wire::common::Identifier* soil =
        below.has_value() ? registry::blockStateDefinitions::blockOf(*below) : nullptr;
    const bool anyLight = soil != nullptr && std::ranges::find(kAnyLightSoils, soil->path()) != kAnyLightSoils.end();
    return (anyLight || worldLight::rawBrightness(world, x, y, z, hasSkylight) < kSpreadLight) &&
           blockSurvival::isSupported(world, x, y, z, stateId, scaffoldingHasFallen, hasSkylight);
}

} // namespace

void mushroom(WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId,
              random::RandomSource& random, std::vector<BlockChange>& changes,
              const blockSurvival::ScaffoldingHasFallen& scaffoldingHasFallen, bool hasSkylight) {
    if (random.nextInt(kOdds) != 0) {
        return;
    }
    // parity: five of its own kind in reach and it stops, which is what keeps a cave from filling.
    std::int32_t room = kCrowd;
    for (std::int32_t dx = -4; dx <= 4; ++dx) {
        for (std::int32_t dy = -1; dy <= 1; ++dy) {
            for (std::int32_t dz = -4; dz <= 4; ++dz) {
                if (world.blockState(x + dx, y + dy, z + dz) != stateId) {
                    continue;
                }
                if (--room <= 0) {
                    return;
                }
            }
        }
    }

    // parity: four hops, each from the last place that would hold a mushroom.
    std::int32_t hopX = x + random.nextInt(3) - 1;
    std::int32_t hopY = y + random.nextInt(2) - random.nextInt(2);
    std::int32_t hopZ = z + random.nextInt(3) - 1;
    std::int32_t fromX = x;
    std::int32_t fromY = y;
    std::int32_t fromZ = z;
    for (std::int32_t hop = 0; hop < 4; ++hop) {
        if (fits(world, hopX, hopY, hopZ, stateId, scaffoldingHasFallen, hasSkylight)) {
            fromX = hopX;
            fromY = hopY;
            fromZ = hopZ;
        }
        hopX = fromX + random.nextInt(3) - 1;
        hopY = fromY + random.nextInt(2) - random.nextInt(2);
        hopZ = fromZ + random.nextInt(3) - 1;
    }
    if (fits(world, hopX, hopY, hopZ, stateId, scaffoldingHasFallen, hasSkylight)) {
        growthSupport::set(world, hopX, hopY, hopZ, stateId, changes);
    }
}

} // namespace basalt::server::runtime::world::mushroomGrowth
