#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <cstdint>

namespace basalt::server::runtime::entity::ai {

/// parity: `OcelotAttackGoal`, which cats and ocelots creep, dash and bite with.
class OcelotAttackGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t attackTime_ = 0;
};

} // namespace basalt::server::runtime::entity::ai
