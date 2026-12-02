#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/BowAttackGoal.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>

#include <cmath>
#include <cstdint>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr float kLookSpeed = 30.0F;
constexpr double kEyeShare = 0.85;
/// parity: the twenty ticks of a full draw, `BowItem.getPowerForTime` at one.
constexpr std::int32_t kDrawTicks = 20;
constexpr std::int32_t kSeeBeforeStrafing = 20;
constexpr std::int32_t kForgetAim = -60;

[[nodiscard]] bool holdsBow(const MobContext& mob) { return mobEquipment::holds(mob.mob, "bow"); }

} // namespace

BowAttackGoal::BowAttackGoal(double speedModifier, double attackRadius, std::optional<std::int32_t> interval)
    : speedModifier_(speedModifier), attackRadius_(attackRadius), interval_(interval) {}

bool BowAttackGoal::canUse(MobContext& mob) { return targetOf(mob).has_value() && holdsBow(mob); }

bool BowAttackGoal::canContinueToUse(MobContext& mob) {
    return (targetOf(mob).has_value() || !navigation::isDone(mob.mob)) && holdsBow(mob);
}

void BowAttackGoal::start(MobContext& mob) { mob.mob.aggressive = true; }

void BowAttackGoal::stop(MobContext& mob) {
    mob.mob.aggressive = false;
    seeTime_ = 0;
    attackTime_ = -1;
    drawn_ = -1;
}

void BowAttackGoal::tick(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const double distanceSquared = mob.distanceSquaredTo(target->x, target->y, target->z);
    const bool sighted =
        target->playerId.has_value() ? mob.canSee(*mob.playerById(*target->playerId)) : mob.canSee(*target->entity);
    if (sighted != (seeTime_ > 0)) {
        seeTime_ = 0;
    }
    seeTime_ += sighted ? 1 : -1;
    const double radiusSquared = attackRadius_ * attackRadius_;
    if (distanceSquared <= radiusSquared && seeTime_ >= kSeeBeforeStrafing) {
        navigation::stop(mob.mob);
        ++strafingTime_;
    } else {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, speedModifier_));
        strafingTime_ = -1;
    }
    if (strafingTime_ >= kSeeBeforeStrafing) {
        constexpr float kTurnChance = 0.3F;
        if (mob.random.nextFloat() < kTurnChance) {
            clockwise_ = !clockwise_;
        }
        if (mob.random.nextFloat() < kTurnChance) {
            backwards_ = !backwards_;
        }
        strafingTime_ = 0;
    }
    if (strafingTime_ > -1) {
        constexpr double kFar = 0.75;
        constexpr double kNear = 0.25;
        if (distanceSquared > radiusSquared * kFar) {
            backwards_ = false;
        } else if (distanceSquared < radiusSquared * kNear) {
            backwards_ = true;
        }
        // parity: `MoveControl.strafe`, half inputs at a quarter of the speed.
        moveControl::strafe(mob.mob, clockwise_ ? 0.5 : -0.5, backwards_ ? -0.5 : 0.5, 0.25);
        const double dx = target->x - mob.mob.x;
        const double dz = target->z - mob.mob.z;
        mob.mob.yaw = moveControl::rotlerp(
            mob.mob.yaw, static_cast<float>(std::atan2(dz, dx) * 57.29577951308232) - 90.0F, kLookSpeed);
    }
    lookControl::lookAt(mob.mob, target->x, target->y + (target->height * kEyeShare), target->z, kLookSpeed);
    if (drawn_ >= 0) {
        if (!sighted && seeTime_ < kForgetAim) {
            drawn_ = -1;
        } else if (sighted && ++drawn_ >= kDrawTicks) {
            drawn_ = -1;
            // parity: `AbstractSkeleton.performRangedAttack` aims a third of the way up the target.
            mob.actions.shootArrow(mob.mob, target->x, target->y + (target->height / 3.0), target->z, 1.0F);
            // parity: `AbstractSkeleton.reassessWeaponGoal`, twice as fast on hard; `Bogged` and `Parched` are slower.
            const std::string_view path = mob.mob.type().path();
            const bool slow = path == "bogged" || path == "parched";
            const bool hard = mob.actions.hardDifficulty(mob.mob);
            attackTime_ = interval_.value_or(slow ? (hard ? 50 : 70) : (hard ? 20 : 40));
        }
    } else if (--attackTime_ <= 0 && seeTime_ >= kForgetAim) {
        drawn_ = 0;
    }
}

} // namespace basalt::server::runtime::entity::ai
