#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/world/BrittleIce.hpp>

#include <array>
#include <string>

namespace basalt::server::runtime::world::brittleIce {
namespace {

constexpr std::int32_t kDelay = 24;
constexpr std::int32_t kMaxAge = 3;
constexpr std::int32_t kCrackParticles = 2014;
constexpr std::int32_t kDestroyParticles = 2001;

[[nodiscard]] const wire::common::Identifier& block() {
    static const wire::common::Identifier instance = wire::common::Identifier::vanilla("brittle_ice");
    return instance;
}

/// parity: `CrackingIceBlock.slightlyMelt`, true only when the block is gone.
bool slightlyMelt(WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId,
                  std::vector<BlockChange>& changes) {
    const std::int32_t age = std::stoi(registry::blockStateDefinitions::propertiesOf(stateId).at("age"));
    if (age >= kMaxAge) {
        const std::int32_t air = registry::blocks::air().stateId;
        if (world.setBlockState(x, y, z, air)) {
            BlockChange gone{.x = x, .y = y, .z = z, .stateId = air};
            gone.effects.emplace_back(blockEffect::Effect{.type = kDestroyParticles, .data = stateId});
            changes.push_back(std::move(gone));
        }
        return true;
    }
    const std::optional<std::int32_t> cracked =
        registry::blockStateDefinitions::stateIdOf(block(), {{"age", std::to_string(age + 1)}}, stateId);
    if (cracked.has_value() && world.setBlockState(x, y, z, *cracked)) {
        BlockChange change{.x = x, .y = y, .z = z, .stateId = *cracked};
        change.effects.emplace_back(blockEffect::Sound{.name = "block.brittle_ice.crack"});
        if (age == 0) {
            change.effects.emplace_back(blockEffect::Effect{.type = kCrackParticles, .data = stateId});
        }
        changes.push_back(std::move(change));
    }
    return false;
}

} // namespace

bool isBrittleIce(std::int32_t stateId) {
    const wire::common::Identifier* found = registry::blockStateDefinitions::blockOf(stateId);
    return found != nullptr && found->path() == "brittle_ice";
}

void stepOn(WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, std::vector<BlockChange>& changes) {
    const std::optional<std::int32_t> stateId = world.blockState(x, y, z);
    if (!stateId.has_value() || !isBrittleIce(*stateId) || world.hasScheduledBlockTick(x, y, z, block())) {
        return;
    }
    if (slightlyMelt(world, x, y, z, *stateId, changes)) {
        constexpr std::array<std::array<std::int32_t, 3>, 6> kSides{
            {{0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}}};
        for (const auto& [dx, dy, dz] : kSides) {
            const std::optional<std::int32_t> beside = world.blockState(x + dx, y + dy, z + dz);
            if (beside.has_value() && isBrittleIce(*beside) &&
                !slightlyMelt(world, x + dx, y + dy, z + dz, *beside, changes)) {
                world.scheduleBlockTick(x + dx, y + dy, z + dz, block(), kDelay);
            }
        }
    }
    world.scheduleBlockTick(x, y, z, block(), kDelay);
}

} // namespace basalt::server::runtime::world::brittleIce
