#pragma once

#include <basalt/server/runtime/entity/ai/CatGoals.hpp>

namespace basalt::server::runtime::entity::ai {

/// parity: `Strider.StriderGoToLavaGoal`.
class StriderGoToLavaGoal final : public MoveToBlockGoal {
public:
    explicit StriderGoToLavaGoal(double speedModifier) : MoveToBlockGoal(speedModifier, 8, 2) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

protected:
    [[nodiscard]] bool isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) override;

    [[nodiscard]] std::int32_t targetRise() const override { return 0; }

    [[nodiscard]] bool shouldRecalculatePath() const override { return tryTicks() % 20 == 0; }
};

} // namespace basalt::server::runtime::entity::ai
