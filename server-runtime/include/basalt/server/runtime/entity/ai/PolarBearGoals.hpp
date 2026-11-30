#pragma once

#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>

#include <cstdint>
#include <optional>

namespace basalt::server::runtime::entity::ai {

/// parity: `PolarBear.PolarBearAttackPlayersGoal`, a grown one with a cub by it, half as far as it follows.
class PolarBearAttackPlayersGoal final : public TargetGoal {
public:
    PolarBearAttackPlayersGoal() : TargetGoal(true) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::optional<std::int32_t> found_;
};

} // namespace basalt::server::runtime::entity::ai
