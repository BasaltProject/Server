#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/StriderGoals.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>
#include <basalt/wire/common/Mth.hpp>

namespace basalt::server::runtime::entity::ai {
namespace {

namespace mth = wire::common::mth;

[[nodiscard]] bool lavaAt(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = world.blockState(x, y, z);
    return state.has_value() && world::fluids::of(*state) == world::Submersion::Lava;
}

[[nodiscard]] bool inLava(const MobContext& mob) {
    return lavaAt(mob.world, mth::floor(mob.mob.x), mth::floor(mob.mob.y), mth::floor(mob.mob.z));
}

} // namespace

bool StriderGoToLavaGoal::canUse(MobContext& mob) { return !inLava(mob) && MoveToBlockGoal::canUse(mob); }

bool StriderGoToLavaGoal::canContinueToUse(MobContext& mob) {
    const std::array<std::int32_t, 3>& at = targetBlock();
    return !inLava(mob) && isValidTarget(mob, at[0], at[1], at[2]);
}

bool StriderGoToLavaGoal::isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    return lavaAt(mob.world, x, y, z) && isPassable(mob.world, x, y + 1, z);
}

} // namespace basalt::server::runtime::entity::ai
