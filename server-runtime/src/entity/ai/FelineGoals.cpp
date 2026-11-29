#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/FelineGoals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>

#include <algorithm>
#include <optional>

namespace basalt::server::runtime::entity::ai {

bool OcelotAttackGoal::canUse(MobContext& mob) { return targetOf(mob).has_value(); }

bool OcelotAttackGoal::canContinueToUse(MobContext& mob) {
    constexpr double kGiveUpSquared = 225.0;
    const std::optional<TargetView> target = targetOf(mob);
    return target.has_value() && mob.distanceSquaredTo(target->x, target->y, target->z) <= kGiveUpSquared;
}

void OcelotAttackGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

void OcelotAttackGoal::tick(MobContext& mob) {
    constexpr float kLookSpeed = 30.0F;
    constexpr double kDashSquared = 16.0;
    constexpr double kFarSquared = 225.0;
    constexpr std::int32_t kInterval = 20;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, target->x, target->y + (target->height * 0.85), target->z, kLookSpeed);
    const double reach = mob.mob.width() * 2.0;
    const double distance = mob.distanceSquaredTo(target->x, target->y, target->z);
    double speed = 0.8;
    if (distance > reach * reach && distance < kDashSquared) {
        speed = 1.33;
    } else if (distance < kFarSquared) {
        speed = 0.6;
    }
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, speed));
    attackTime_ = std::max(attackTime_ - 1, 0);
    if (distance > reach * reach || attackTime_ > 0) {
        return;
    }
    attackTime_ = kInterval;
    const float damage = entityCombat::attackDamageOf(mob.mob);
    if (target->playerId.has_value()) {
        mob.actions.hurtPlayer(mob.mob, *target->playerId, damage);
    } else if (target->entity != nullptr) {
        mob.actions.hurtMob(mob.mob, *target->entity, damage);
    }
}

} // namespace basalt::server::runtime::entity::ai
