#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/entity/ai/WanderingTraderGoals.hpp>
#include <basalt/server/runtime/entity/villager/VillagerBrain.hpp>

#include <cmath>
#include <cstdint>
#include <numbers>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kDirectPathDistance = 10.0;

bool isTooFarAway(const MobContext& mob, const std::array<std::int32_t, 3>& target, double distance) {
    const double dx = mob.mob.x - (target[0] + 0.5);
    const double dy = mob.mob.y - (target[1] + 0.5);
    const double dz = mob.mob.z - (target[2] + 0.5);
    return (dx * dx) + (dy * dy) + (dz * dz) >= distance * distance;
}

} // namespace

WanderingTraderWanderGoal::WanderingTraderWanderGoal(double stopDistance, double speedModifier)
    : stopDistance_(stopDistance), speedModifier_(speedModifier) {}

bool WanderingTraderWanderGoal::canUse(MobContext& mob) {
    return mob.mob.wanderTarget.has_value() && isTooFarAway(mob, *mob.mob.wanderTarget, stopDistance_);
}

bool WanderingTraderWanderGoal::canContinueToUse(MobContext& mob) { return canUse(mob); }

void WanderingTraderWanderGoal::stop(MobContext& mob) {
    mob.mob.wanderTarget.reset();
    navigation::stop(mob.mob);
}

void WanderingTraderWanderGoal::tick(MobContext& mob) {
    if (!mob.mob.wanderTarget.has_value() || !navigation::isDone(mob.mob)) {
        return;
    }
    const std::array<std::int32_t, 3>& target = *mob.mob.wanderTarget;
    const double dx = target[0] - mob.mob.x;
    const double dy = target[1] - mob.mob.y;
    const double dz = target[2] - mob.mob.z;
    const double distance = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    if (distance > kDirectPathDistance) {
        // parity: it aims ten blocks along the line rather than at a point it cannot path to yet.
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, mob.mob.x + (dx / distance * kDirectPathDistance),
                                             mob.mob.y + (dy / distance * kDirectPathDistance),
                                             mob.mob.z + (dz / distance * kDirectPathDistance), speedModifier_));
        return;
    }
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, static_cast<double>(target[0]),
                                         static_cast<double>(target[1]), static_cast<double>(target[2]),
                                         speedModifier_));
}

MoveTowardsRestrictionGoal::MoveTowardsRestrictionGoal(double speedModifier) : speedModifier_(speedModifier) {}

bool MoveTowardsRestrictionGoal::canUse(MobContext& mob) {
    constexpr std::int32_t kHomeStep = 16;
    constexpr std::int32_t kHomeHeight = 7;
    constexpr double kHalfPi = static_cast<double>(std::numbers::pi_v<float> / 2.0F);

    if (!mob.mob.homePosition.has_value() || mob.mob.homeRadius <= 0) {
        return false;
    }
    const std::array<std::int32_t, 3>& home = *mob.mob.homePosition;
    const double dx = mob.mob.x - (home[0] + 0.5);
    const double dy = mob.mob.y - home[1];
    const double dz = mob.mob.z - (home[2] + 0.5);
    const auto radius = static_cast<double>(mob.mob.homeRadius);
    if ((dx * dx) + (dy * dy) + (dz * dz) <= radius * radius) {
        return false;
    }
    wanted_ = randomPos::defaultPosTowards(mob.world, mob.mob, mob.random, kHomeStep, kHomeHeight,
                                           {home[0] + 0.5, static_cast<double>(home[1]), home[2] + 0.5}, kHalfPi);
    return wanted_.has_value();
}

bool MoveTowardsRestrictionGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void MoveTowardsRestrictionGoal::start(MobContext& mob) {
    if (!wanted_.has_value()) {
        return;
    }
    static_cast<void>(
        navigation::moveTo(mob.world, mob.mob, (*wanted_)[0], (*wanted_)[1], (*wanted_)[2], speedModifier_));
}

void MoveTowardsRestrictionGoal::stop(MobContext& mob) {
    wanted_.reset();
    navigation::stop(mob.mob);
}

namespace {

/// parity: `ItemUtils` use duration of a potion and of a bucket of milk.
constexpr std::int32_t kDrinkTicks = 32;
/// parity: `Level.isBrightOutside`, the sky darkness under which it counts as day.
constexpr std::int32_t kBrightSkyDarken = 4;

[[nodiscard]] bool invisible(const MobContext& mob) {
    return mob.mob.effects.contains(wire::common::Identifier::vanilla("invisibility")) ||
           (mob.mob.sourceNbt.has_value() && mob.mob.sourceNbt->getBoolean("Invisible"));
}

} // namespace

bool TraderUseItemGoal::canUse(MobContext& mob) {
    const mobMisc::State* held = mobMisc::peek(mob.mob);
    if (held != nullptr && (potion_ ? held->traderNoPotion : held->traderNoMilk)) {
        return false;
    }
    if (!mob.hasSkylight) {
        return false;
    }
    const bool bright = mob.skyDarken < kBrightSkyDarken;
    return potion_ ? !bright && !invisible(mob) : bright && invisible(mob);
}

bool TraderUseItemGoal::canContinueToUse(MobContext& /*mob*/) { return remaining_ > 0; }

void TraderUseItemGoal::start(MobContext& mob) {
    remaining_ = kDrinkTicks;
    mob.actions.traderUsesItem(mob.mob, potion_, UsePhase::Start);
}

void TraderUseItemGoal::tick(MobContext& mob) {
    bool gate1 = false;
    if (remaining_ > 0) {
        gate1 = --remaining_ == 0;
    }
    if (gate1) {
        mob.actions.traderUsesItem(mob.mob, potion_, UsePhase::Finish);
    }
}

namespace {

[[nodiscard]] const PlayerView* customer(const MobContext& mob) {
    if (mob.mob.villager == nullptr || !mob.mob.villager->tradingPlayer.has_value()) {
        return nullptr;
    }
    return mob.playerById(*mob.mob.villager->tradingPlayer);
}

} // namespace

bool TradeWithPlayerGoal::canUse(MobContext& mob) {
    // parity: `LivingEntity.wasHurtRecently`, the ten ticks the hurt tint lasts.
    constexpr std::int32_t kHurtTicks = 10;
    constexpr std::int32_t kDamageMemory = 40;
    constexpr double kReachSquared = 16.0;
    if (mob.mob.damageMemoryTicks > kDamageMemory - kHurtTicks || !mob.mob.onGround || inWater(mob.world, mob.mob)) {
        return false;
    }
    const PlayerView* player = customer(mob);
    return player != nullptr && mob.distanceSquaredTo(player->x, player->y, player->z) <= kReachSquared;
}

void TradeWithPlayerGoal::start(MobContext& mob) { navigation::stop(mob.mob); }

void TradeWithPlayerGoal::stop(MobContext& mob) {
    if (mob.mob.villager != nullptr) {
        villager::villagerBrain::stopTrading(mob.mob);
    }
}

bool LookAtTradingPlayerGoal::canUse(MobContext& mob) { return customer(mob) != nullptr; }

void LookAtTradingPlayerGoal::tick(MobContext& mob) {
    if (const PlayerView* player = customer(mob); player != nullptr) {
        lookControl::lookAt(mob.mob, player->x, player->y + (player->sneaking ? 1.27 : 1.62), player->z);
    }
}

void TraderUseItemGoal::stop(MobContext& mob) {
    remaining_ = 0;
    mob.actions.traderUsesItem(mob.mob, potion_, UsePhase::Stop);
}

} // namespace basalt::server::runtime::entity::ai
