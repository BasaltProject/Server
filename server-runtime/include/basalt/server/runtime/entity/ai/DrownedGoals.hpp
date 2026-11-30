#pragma once

#include <basalt/server/runtime/entity/ai/CatGoals.hpp>

#include <array>
#include <cstdint>

namespace basalt::server::runtime::entity::ai {

namespace drowned {

/// parity: `Drowned.okTarget`: anyone by night, by day only whoever is in the water.
[[nodiscard]] bool fairGame(const MobContext& mob);

/// parity: `Drowned.wantsToSwim`.
[[nodiscard]] bool wantsToSwim(const ServerEntity& mob);

} // namespace drowned

/// parity: `Drowned.DrownedGoToWaterGoal`.
class DrownedGoToWaterGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::array<double, 3> wanted_{};
};

/// parity: `Drowned.DrownedGoToBeachGoal`.
class DrownedGoToBeachGoal final : public MoveToBlockGoal {
public:
    DrownedGoToBeachGoal() : MoveToBlockGoal(1.0, 8, 2) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

protected:
    [[nodiscard]] bool isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) override;
};

/// parity: `Drowned.DrownedSwimUpGoal`, up to just under the sea by night.
class DrownedSwimUpGoal final : public Goal {
public:
    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    bool stuck_ = false;
};

} // namespace basalt::server::runtime::entity::ai
