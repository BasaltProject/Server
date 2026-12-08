#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <array>
#include <cstdint>
#include <set>
#include <vector>

namespace basalt::server::runtime::entity::ai {

/// parity: `Ghast.RandomFloatAroundGoal`.
class GhastFloatGoal final : public Goal {
public:
    /// parity: the happy ghast's `RandomFloatAroundGoal(this, 16)`, which stays near blocks.
    explicit GhastFloatGoal(std::int32_t distanceToBlocks = 0) : distanceToBlocks_(distanceToBlocks) {}

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return false; }

    void start(MobContext& mob) override;

private:
    std::int32_t distanceToBlocks_;
};

/// parity: `TemptGoal.ForNonPathfinders` as the happy ghast adds it.
class HappyGhastTemptGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::optional<std::int32_t> player_;
    std::int32_t calmDown_ = 0;
};

/// parity: `HappyGhastAi`'s idle activity for a young one: after a grown one or a player, or a slow drift.
class GhastlingGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return false; }

    void start(MobContext& mob) override;

private:
    std::array<double, 3> wanted_{};
    double speed_ = 1.0;
    std::int32_t panicLeft_ = 0;
    /// Whether it is still on its way to somebody, whom it stops short of.
    bool approaching_ = false;
};

/// parity: `Ghast.GhastLookGoal`.
class GhastLookGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& /*mob*/) override { return true; }

    void tick(MobContext& mob) override;
};

/// parity: `WaterAvoidingRandomFlyingGoal`.
class HoverWanderGoal final : public Goal {
public:
    explicit HoverWanderGoal(std::int32_t interval = 120, bool whenIdle = false);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    std::int32_t interval_;
    bool whenIdle_;
};

/// parity: `Ghast.GhastShootFireballGoal`.
class FireballAttackGoal final : public Goal {
public:
    // parity: `GhastShootFireballGoal` claims no flag, so looking around never keeps it from firing.
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t chargeTime_ = 0;
};

/// parity: `Blaze.BlazeAttackGoal`.
class BlazeAttackGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t attackTime_ = 0;
    std::int32_t attackStep_ = 0;
    std::int32_t lastSeen_ = 0;
};

/// parity: `Vex.VexChargeAttackGoal`.
class VexChargeGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `Vex.VexRandomMoveGoal`.
class VexRandomMoveGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return false; }

    void tick(MobContext& mob) override;
};

/// parity: `Bat.customServerAiStep`.
class BatFlightGoal final : public Goal {
public:
    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& /*mob*/) override { return true; }

    void tick(MobContext& mob) override;
};

/// parity: `Guardian.GuardianAttackGoal`.
class BeamAttackGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

} // namespace basalt::server::runtime::entity::ai
