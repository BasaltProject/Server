#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/SilverfishGoals.hpp>

#include <cmath>

namespace basalt::server::runtime::entity::ai {

bool SilverfishMergeGoal::canUse(MobContext& mob) {
    host_.reset();
    if (mob.mob.targetId.has_value() || !navigation::isDone(mob.mob)) {
        return false;
    }
    if (mob.random.nextInt(reducedTickDelay(10)) == 0) {
        constexpr std::array<std::array<std::int32_t, 3>, 6> kSides{
            {{0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}}};
        const auto& side = kSides[static_cast<std::size_t>(mob.random.nextInt(6))];
        const std::array<std::int32_t, 3> at{static_cast<std::int32_t>(std::floor(mob.mob.x)) + side[0],
                                             static_cast<std::int32_t>(std::floor(mob.mob.y + 0.5)) + side[1],
                                             static_cast<std::int32_t>(std::floor(mob.mob.z)) + side[2]};
        if (mob.actions.canInfest(mob.mob, at)) {
            host_ = at;
            return true;
        }
    }
    return RandomStrollGoal::canUse(mob);
}

bool SilverfishMergeGoal::canContinueToUse(MobContext& mob) {
    return !host_.has_value() && RandomStrollGoal::canContinueToUse(mob);
}

void SilverfishMergeGoal::start(MobContext& mob) {
    if (host_.has_value()) {
        mob.actions.infest(mob.mob, *host_);
        return;
    }
    RandomStrollGoal::start(mob);
}

bool SilverfishWakeGoal::canUse(MobContext& mob) {
    if (countdown_ <= 0 && mob.mob.panicTicks > 0) {
        countdown_ = 20;
    }
    return countdown_ > 0;
}

void SilverfishWakeGoal::tick(MobContext& mob) {
    if (--countdown_ <= 0) {
        mob.actions.wakeSilverfish(mob.mob, mob.random);
    }
}

} // namespace basalt::server::runtime::entity::ai
