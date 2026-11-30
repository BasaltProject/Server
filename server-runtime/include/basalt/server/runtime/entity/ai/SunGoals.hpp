#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <array>

namespace basalt::server::runtime::entity::ai {

/// parity: `RestrictSunGoal`, bare headed by day it cuts its paths where they come out into the sun.
class RestrictSunGoal final : public Goal {
public:
    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;
};

/// parity: `FleeSunGoal`.
class FleeSunGoal final : public Goal {
public:
    explicit FleeSunGoal(double speedModifier) : speedModifier_(speedModifier) {}

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    double speedModifier_;
    std::array<double, 3> wanted_{};
};

} // namespace basalt::server::runtime::entity::ai
