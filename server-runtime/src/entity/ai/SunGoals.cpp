#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/SunGoals.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <cmath>

namespace basalt::server::runtime::entity::ai {
namespace {

/// parity: `Level.isBrightOutside`.
constexpr std::int32_t kDarkSky = 4;

[[nodiscard]] bool bareInDaylight(const MobContext& mob) {
    return mob.skyDarken < kDarkSky && !mobEquipment::get(mob.mob, mobEquipment::Slot::Head).has_value();
}

} // namespace

bool RestrictSunGoal::canUse(MobContext& mob) { return bareInDaylight(mob); }

void RestrictSunGoal::start(MobContext& mob) { mob.mob.navigationWatch.avoidsSun = true; }

void RestrictSunGoal::stop(MobContext& mob) { mob.mob.navigationWatch.avoidsSun = false; }

bool FleeSunGoal::canUse(MobContext& mob) {
    const auto x = static_cast<std::int32_t>(std::floor(mob.mob.x));
    const auto y = static_cast<std::int32_t>(std::floor(mob.mob.y));
    const auto z = static_cast<std::int32_t>(std::floor(mob.mob.z));
    if (mob.mob.targetId.has_value() || mob.mob.fireTicks <= 0 || !bareInDaylight(mob) ||
        !navigation::seesSky(mob.world, x, y, z)) {
        return false;
    }
    for (std::int32_t attempt = 0; attempt < 10; ++attempt) {
        const std::int32_t toX = x + mob.random.nextInt(20) - 10;
        const std::int32_t toY = y + mob.random.nextInt(6) - 3;
        const std::int32_t toZ = z + mob.random.nextInt(20) - 10;
        if (!navigation::seesSky(mob.world, toX, toY, toZ) &&
            mob.actions.walkTargetValue(mob.mob, toX, toY, toZ) < 0.0F) {
            wanted_ = {toX + 0.5, static_cast<double>(toY), toZ + 0.5};
            return true;
        }
    }
    return false;
}

bool FleeSunGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void FleeSunGoal::start(MobContext& mob) {
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], speedModifier_));
}

} // namespace basalt::server::runtime::entity::ai
