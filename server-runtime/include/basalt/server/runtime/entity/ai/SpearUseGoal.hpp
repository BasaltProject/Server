#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <set>

namespace basalt::server::runtime::entity::ai {

/// parity: `SpearUseGoal`: walk up, charge past with the spear down, draw off and come again.
class SpearUseGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t engageLeft_ = -1;
    std::int32_t used_ = 0;
    std::int32_t fleeing_ = -1;
    std::optional<std::array<double, 3>> away_;
    bool done_ = false;
};

} // namespace basalt::server::runtime::entity::ai
