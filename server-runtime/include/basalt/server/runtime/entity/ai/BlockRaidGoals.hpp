#pragma once

#include <basalt/server/runtime/entity/ai/CatGoals.hpp>

#include <cstdint>

namespace basalt::server::runtime::entity::ai {

/// parity: `Zombie.ZombieAttackTurtleEggGoal`, a `RemoveBlockGoal` that stamps on the eggs for three seconds.
class TrampleTurtleEggGoal final : public MoveToBlockGoal {
public:
    TrampleTurtleEggGoal();

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;

protected:
    [[nodiscard]] bool isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) override;

    [[nodiscard]] double acceptedDistance() const override { return 1.14; }

private:
    std::int32_t reachedTicks_ = 0;
};

/// parity: `Rabbit.RaidGardenGoal`.
class RaidGardenGoal final : public MoveToBlockGoal {
public:
    RaidGardenGoal();

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void tick(MobContext& mob) override;

protected:
    [[nodiscard]] bool isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) override;

private:
    bool wantsToRaid_ = false;
    bool canRaid_ = false;
};

} // namespace basalt::server::runtime::entity::ai
