#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/entity/ai/SpearUseGoal.hpp>
#include <basalt/server/runtime/player/PlayerSpear.hpp>

#include <algorithm>
#include <cmath>

namespace basalt::server::runtime::entity::ai {
namespace {

[[nodiscard]] const player::spear::Spear* heldSpear(const ServerEntity& mob) {
    const auto held = mobEquipment::get(mob, mobEquipment::Slot::MainHand);
    return held.has_value() ? player::spear::of(held->item.toString()) : nullptr;
}

} // namespace

bool SpearUseGoal::canUse(MobContext& mob) { return targetOf(mob).has_value() && heldSpear(mob.mob) != nullptr; }

bool SpearUseGoal::canContinueToUse(MobContext& mob) { return !done_ && canUse(mob); }

void SpearUseGoal::start(MobContext& mob) {
    mob.mob.aggressive = true;
    engageLeft_ = -1;
    used_ = 0;
    fleeing_ = -1;
    away_.reset();
    done_ = false;
}

void SpearUseGoal::stop(MobContext& mob) {
    navigation::stop(mob.mob);
    mob.mob.aggressive = false;
    mob.mob.activeSlot = -1;
    mob.mob.activeTicks = 0;
    mob.mob.activeUsed = 0;
}

void SpearUseGoal::tick(MobContext& mob) {
    constexpr double kApproachSquared = 100.0;
    constexpr double kInRangeSquared = 4.0;
    constexpr std::int32_t kMaxFleeing = 100;
    const std::optional<TargetView> target = targetOf(mob);
    const player::spear::Spear* spear = heldSpear(mob.mob);
    if (!target.has_value() || spear == nullptr) {
        return;
    }
    const double distanceSquared = mob.distanceSquaredTo(target->x, target->y, target->z);
    const double distance = std::sqrt(distanceSquared);
    const double mounted = mob.mob.vehicleId.has_value() ? 2.0 : 0.0;
    // parity: `LandRandomPos.getPosAway`, somewhere that leaves the mob between the two ranges from its target.
    const auto drawOff = [&](double least, double most) {
        return randomPos::landPosAway(mob.world, mob.mob, mob.random,
                                      static_cast<std::int32_t>(std::max(1.0, most + mounted - distance)), 7,
                                      {target->x, target->y, target->z}, std::max(0.0, least + mounted - distance));
    };
    const auto walk = [&mob](double x, double y, double z) {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, x, y, z, 1.0));
    };
    lookControl::lookAt(mob.mob, target->x, target->y + (target->height * 0.85), target->z, 30.0F, 30.0F);
    if (engageLeft_ < 0) {
        if (distanceSquared > kApproachSquared) {
            walk(target->x, target->y, target->z);
            return;
        }
        engageLeft_ = spear->delayTicks + spear->damage.maxDurationTicks;
        used_ = 0;
        // parity: `Mob.startUsingItem(MAIN_HAND)`, the flag the client shows the lunge from.
        mob.mob.activeSlot = 0;
        mob.mob.activeUsed = 0;
        mob.mob.activeTicks = engageLeft_ + 1;
    }
    if (engageLeft_ > 0) {
        mob.actions.spearStrike(mob.mob, used_++, *mob.mob.targetId);
        if (--engageLeft_ == 0) {
            away_ = drawOff(9.0, 11.0);
            fleeing_ = 1;
            mob.mob.activeSlot = -1;
            mob.mob.activeTicks = 0;
            mob.mob.activeUsed = 0;
        }
    }
    if (fleeing_ > 0 && ++fleeing_ > kMaxFleeing) {
        done_ = true;
        return;
    }
    if (away_.has_value()) {
        walk((*away_)[0], (*away_)[1], (*away_)[2]);
        if (navigation::isDone(mob.mob)) {
            if (fleeing_ > 0) {
                done_ = true;
                return;
            }
            away_.reset();
        }
        return;
    }
    walk(target->x, target->y, target->z);
    if (distanceSquared < kInRangeSquared || navigation::isDone(mob.mob)) {
        away_ = drawOff(6.0, 7.0);
    }
}

} // namespace basalt::server::runtime::entity::ai
