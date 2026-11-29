#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <cstdint>

namespace basalt::server::runtime::entity::ai {

/// parity: `Panda.PandaSitGoal`, down with what it holds, or off to fetch it.
class PandaSitGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t cooldown_ = 0;
};

/// parity: `Panda.PandaLieOnBackGoal`, the lazy ones.
class PandaLieOnBackGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    std::int32_t cooldown_ = 0;
};

/// parity: `Panda.PandaSneezeGoal`, cubs only.
class PandaSneezeGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return false; }

    void start(MobContext& mob) override;
};

/// parity: `Panda.PandaRollGoal`, cubs and the playful.
class PandaRollGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look, GoalFlag::Jump}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return false; }

    [[nodiscard]] bool isInterruptable() const override { return false; }

    void start(MobContext& mob) override;
};

} // namespace basalt::server::runtime::entity::ai
