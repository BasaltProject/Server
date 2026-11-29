#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <cstdint>
#include <optional>
#include <set>

namespace basalt::server::runtime::entity::ai {

/// parity: `RangedBowAttackGoal`, which only a mob with a bow in hand runs.
class BowAttackGoal final : public Goal {
public:
    /// Without an `interval` the wait follows the difficulty, as a skeleton's does.
    BowAttackGoal(double speedModifier, double attackRadius, std::optional<std::int32_t> interval = std::nullopt);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    double speedModifier_;
    double attackRadius_;
    std::optional<std::int32_t> interval_;
    std::int32_t attackTime_ = -1;
    std::int32_t seeTime_ = 0;
    std::int32_t strafingTime_ = -1;
    /// Ticks the bow has been drawn, negative while it is not.
    std::int32_t drawn_ = -1;
    bool clockwise_ = false;
    bool backwards_ = false;
};

} // namespace basalt::server::runtime::entity::ai
