#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kEyeShare = 0.85;

} // namespace

RangedAttackGoal::RangedAttackGoal(double speedModifier, std::int32_t attackIntervalMin, std::int32_t attackIntervalMax,
                                   double attackRadius, std::string_view onlyHolding)
    : speedModifier_(speedModifier), attackIntervalMin_(attackIntervalMin), attackIntervalMax_(attackIntervalMax),
      attackRadius_(attackRadius), onlyHolding_(onlyHolding) {}

bool RangedAttackGoal::canUse(MobContext& mob) {
    return targetOf(mob).has_value() && (onlyHolding_.empty() || mobEquipment::holds(mob.mob, onlyHolding_));
}

bool RangedAttackGoal::canContinueToUse(MobContext& mob) {
    return targetOf(mob).has_value() || !navigation::isDone(mob.mob);
}

// parity: `DrownedTridentAttackGoal`, which raises the arm that holds the trident while it hunts.
void RangedAttackGoal::start(MobContext& mob) {
    if (!onlyHolding_.empty()) {
        mob.mob.aggressive = true;
    }
}

void RangedAttackGoal::stop(MobContext& mob) {
    if (!onlyHolding_.empty()) {
        mob.mob.aggressive = false;
    }
    seeTime_ = 0;
    attackTime_ = -1;
    navigation::stop(mob.mob);
}

void RangedAttackGoal::tick(MobContext& mob) {
    constexpr std::int32_t kSeeTime = 5;
    constexpr double kMinPower = 0.1;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const double distanceSquared = mob.distanceSquaredTo(target->x, target->y, target->z);
    const bool sighted =
        target->playerId.has_value() ? mob.canSee(*mob.playerById(*target->playerId)) : mob.canSee(*target->entity);
    seeTime_ = sighted ? seeTime_ + 1 : 0;
    if (distanceSquared <= attackRadius_ * attackRadius_ && seeTime_ >= kSeeTime) {
        navigation::stop(mob.mob);
    } else {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, speedModifier_));
    }
    lookControl::lookAt(mob.mob, target->x, target->y + target->height * kEyeShare, target->z, 30.0F);
    attackTime_--;
    if (attackTime_ == 0) {
        if (!sighted) {
            return;
        }
        const double reach = std::clamp(std::sqrt(distanceSquared) / attackRadius_, kMinPower, 1.0);
        // parity: `SnowGolem.performRangedAttack` aims from the target's eyes, an archer a third of the way up.
        const double share = mob.mob.type().path() == "snow_golem" ? kEyeShare : 1.0 / 3.0;
        const double aimY = target->y + (target->height * share);
        mob.actions.shootArrow(mob.mob, target->x, aimY, target->z, static_cast<float>(reach));
        attackTime_ = static_cast<std::int32_t>(reach * (attackIntervalMax_ - attackIntervalMin_) + attackIntervalMin_);
    } else if (attackTime_ < 0) {
        const double reach = std::clamp(std::sqrt(distanceSquared) / attackRadius_, 0.0, 1.0);
        attackTime_ = static_cast<std::int32_t>(attackIntervalMin_ + reach * (attackIntervalMax_ - attackIntervalMin_));
    }
}

} // namespace basalt::server::runtime::entity::ai
