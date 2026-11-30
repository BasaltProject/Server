#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>

namespace basalt::server::runtime::entity::ai {

RandomStrollGoal::RandomStrollGoal(double speedModifier, std::int32_t interval, bool looks)
    : speedModifier_(speedModifier), interval_(interval), looks_(looks) {}

RandomStrollGoal::RandomStrollGoal(double speedModifier, AvoidWater avoidWater)
    : speedModifier_(speedModifier), interval_(kDefaultInterval), avoidWater_(avoidWater) {}

std::optional<std::array<double, 3>> RandomStrollGoal::position(MobContext& mob) const {
    const auto plain = [&mob] { return randomPos::defaultPos(mob.world, mob.mob, mob.random, 10, 7); };
    if (!avoidWater_.has_value()) {
        return plain();
    }
    const randomPos::Weight weight = [&mob](std::int32_t x, std::int32_t y, std::int32_t z) -> double {
        return static_cast<double>(mob.actions.walkTargetValue(mob.mob, x, y, z));
    };
    if (inWater(mob.world, mob.mob)) {
        const std::optional<randomPos::Spot> land = randomPos::landPos(mob.world, mob.mob, mob.random, 15, 7, weight);
        return land.has_value() ? land : plain();
    }
    return mob.random.nextFloat() >= avoidWater_->probability
               ? randomPos::landPos(mob.world, mob.mob, mob.random, 10, 7, weight)
               : plain();
}

bool RandomStrollGoal::canUse(MobContext& mob) {
    const mobMisc::State* held = mobMisc::peek(mob.mob);
    const bool triggered = held != nullptr && held->strollTriggered;
    // parity: a mob nobody has been near for five seconds stops wandering.
    if (!triggered && (mob.mob.idleTicks >= 100 || mob.random.nextInt(reducedTickDelay(interval_)) != 0)) {
        return false;
    }
    if (triggered) {
        mobMisc::of(mob.mob).strollTriggered = false;
    }
    wanted_ = position(mob);
    return wanted_.has_value();
}

bool RandomStrollGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void RandomStrollGoal::start(MobContext& mob) {
    if (wanted_.has_value()) {
        static_cast<void>(
            navigation::moveTo(mob.world, mob.mob, (*wanted_)[0], (*wanted_)[1], (*wanted_)[2], speedModifier_));
    }
}

void RandomStrollGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

} // namespace basalt::server::runtime::entity::ai
