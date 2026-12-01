#pragma once

#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>

#include <cstdint>
#include <optional>

namespace basalt::server::runtime::entity::ai {

/// parity: `FollowMobGoal` as `Parrot.registerGoals` adds it, after any mob of another kind.
class FollowMobGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::optional<std::int32_t> followed_;
    std::int32_t repath_ = 0;
};

/// parity: `ClimbOnTopOfPowderSnowGoal`.
class ClimbPowderSnowGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Jump}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `Shulker.ShulkerDefenseAttackGoal`, which only a shulker on a team has.
class ShulkerDefenseGoal final : public TargetGoal {
public:
    ShulkerDefenseGoal() : TargetGoal(true) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::optional<std::int32_t> found_;
};

} // namespace basalt::server::runtime::entity::ai
