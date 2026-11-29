#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <array>
#include <cstdint>
#include <optional>

namespace basalt::server::runtime::entity::ai {

/// parity: `Silverfish.SilverfishMergeWithStoneGoal`, a stroll that may end inside the stone beside it.
class SilverfishMergeGoal final : public RandomStrollGoal {
public:
    SilverfishMergeGoal() : RandomStrollGoal(1.0, 10) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::optional<std::array<std::int32_t, 3>> host_;
};

/// parity: `Silverfish.SilverfishWakeUpFriendsGoal`, twenty ticks after it is hurt.
class SilverfishWakeGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return countdown_ > 0; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    void tick(MobContext& mob) override;

private:
    std::int32_t countdown_ = 0;
};

} // namespace basalt::server::runtime::entity::ai
