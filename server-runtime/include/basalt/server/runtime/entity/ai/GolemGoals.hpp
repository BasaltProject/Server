#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace basalt::server::runtime::entity::ai {

/// parity: `GolemRandomStrollInVillageGoal`, towards a villager wanting a golem or a village point.
class GolemVillageStrollGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    std::array<double, 3> wanted_{};
};

/// parity: `MoveBackToVillageGoal`: out of a village, it walks to a section nearer one.
class MoveBackToVillageGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    std::array<double, 3> wanted_{};
};

/// parity: `DefendVillageTargetGoal`, a player some villager near by thinks very ill of.
class DefendVillageTargetGoal final : public TargetGoal {
public:
    DefendVillageTargetGoal() : TargetGoal(false) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::optional<std::int32_t> found_;
};

/// parity: `MoveThroughVillageGoal`, a zombie going the rounds of the claimed beds and job sites by night.
class MoveThroughVillageGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    [[nodiscard]] std::optional<std::array<std::int32_t, 3>> unvisitedNear(MobContext& mob, std::int32_t x,
                                                                           std::int32_t y, std::int32_t z) const;

    std::array<std::int32_t, 3> poi_{};
    std::vector<std::array<std::int32_t, 3>> visited_;
};

/// parity: `MoveTowardsTargetGoal`, a step towards a target that is near enough.
class MoveTowardsTargetGoal final : public Goal {
public:
    MoveTowardsTargetGoal(double speedModifier, double within) : speedModifier_(speedModifier), within_(within) {}

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    double speedModifier_;
    double within_;
    std::array<double, 3> wanted_{};
};

/// parity: `OfferFlowerGoal`, the golem holding a poppy out to a villager.
class OfferFlowerGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return ticksLeft_ > 0; }

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t villager_ = 0;
    std::int32_t ticksLeft_ = 0;
};

} // namespace basalt::server::runtime::entity::ai
