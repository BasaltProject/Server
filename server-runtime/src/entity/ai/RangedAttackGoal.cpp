#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kEyeShare = 0.85;

/// parity: `RangedZombie.shouldDoRangedAttack`.
[[nodiscard]] bool throwsFrom(MobContext& mob, bool ranged) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value() || !mobEquipment::holds(mob.mob, "ice_ball")) {
        return false;
    }
    const double distanceSquared = mob.distanceSquaredTo(target->x, target->y, target->z);
    if (distanceSquared > 256.0) {
        return false;
    }
    if (distanceSquared >= (ranged ? 9.0 : 25.0)) {
        return true;
    }
    if (MeleeAttackGoal::withinReach(mob, *target)) {
        return false;
    }
    const auto path = navigation::findPath(mob.world, mob.mob, target->x, target->y, target->z, 0);
    return !path.empty() &&
           path.back() != std::array<std::int32_t, 3>{static_cast<std::int32_t>(std::floor(target->x)),
                                                      static_cast<std::int32_t>(std::floor(target->y)),
                                                      static_cast<std::int32_t>(std::floor(target->z))};
}

} // namespace

RangedAttackGoal::RangedAttackGoal(double speedModifier, std::int32_t attackIntervalMin, std::int32_t attackIntervalMax,
                                   double attackRadius, std::string_view onlyHolding)
    : speedModifier_(speedModifier), attackIntervalMin_(attackIntervalMin), attackIntervalMax_(attackIntervalMax),
      attackRadius_(attackRadius), onlyHolding_(onlyHolding) {}

bool RangedAttackGoal::canUse(MobContext& mob) {
    if (mob.mob.type().path() == "frostbite") {
        return throwsFrom(mob, false);
    }
    return targetOf(mob).has_value() && (onlyHolding_.empty() || mobEquipment::holds(mob.mob, onlyHolding_));
}

bool RangedAttackGoal::canContinueToUse(MobContext& mob) {
    if (mob.mob.type().path() == "frostbite") {
        return throwsFrom(mob, true);
    }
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
    const bool frostbite = mob.mob.type().path() == "frostbite";
    // parity: `Frostbite.getRangedAttackIntervalMin` and `Max`, and its goal never stops in range.
    if (frostbite) {
        const bool easy = mob.actions.easyDifficulty(mob.mob);
        const bool hard = mob.actions.hardDifficulty(mob.mob);
        attackIntervalMin_ = easy ? 60 : hard ? 15 : 20;
        attackIntervalMax_ = easy ? 60 : hard ? 30 : 40;
    }
    if (!frostbite && distanceSquared <= attackRadius_ * attackRadius_ && seeTime_ >= kSeeTime) {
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
