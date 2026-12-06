#pragma once

#include <basalt/server/runtime/entity/ai/Goal.hpp>

#include <cstdint>
#include <optional>

namespace basalt::server::runtime::entity::ai {

/// parity: a brain's idle `SetEntityLookTargetSometimes` and the `RunOne` of stroll, walk to the look target and wait.
class BrainIdleGoal final : public Goal {
public:
    BrainIdleGoal(double speedModifier, double lookRange);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& /*mob*/) override { return true; }

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return true; }

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    void chooseLookTarget(MobContext& mob);
    void runOne(MobContext& mob);

    double speedModifier_;
    double lookRange_;
    std::optional<std::int32_t> lookEntity_;
    std::int32_t lookTicks_ = 0;
    std::int32_t lookLimit_ = 0;
    std::int32_t lookCooldown_ = 0;
    std::int32_t waiting_ = 0;
};

} // namespace basalt::server::runtime::entity::ai
