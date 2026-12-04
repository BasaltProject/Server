#pragma once

#include <basalt/server/runtime/entity/ai/CatGoals.hpp>

#include <cstdint>

namespace basalt::server::runtime::entity::ai {

/// parity: `Fox`'s `DATA_FLAGS_ID` bits the goals set.
namespace foxFlags {
inline constexpr std::uint8_t kCrouching = 4;
inline constexpr std::uint8_t kInterested = 8;
inline constexpr std::uint8_t kPouncing = 16;
inline constexpr std::uint8_t kFaceplanted = 64;
inline constexpr std::uint8_t kDefending = 128;
} // namespace foxFlags

/// parity: `Fox.StalkPreyGoal`.
class FoxStalkGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `Fox.FoxPounceGoal`, a leap once the crouch is full.
class FoxPounceGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Jump}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    [[nodiscard]] bool isInterruptable() const override { return false; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t crouched_ = 0;
    bool bit_ = false;
};

/// parity: `Fox.FaceplantGoal`, two seconds head first in the snow.
class FoxFaceplantGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look, GoalFlag::Jump}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    void tick(MobContext& mob) override;

private:
    std::int32_t countdown_ = 0;
};

/// parity: `Fox.SleepGoal`, by day, under cover and with nobody about.
class FoxSleepGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look, GoalFlag::Jump}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    [[nodiscard]] bool canSleep(MobContext& mob);

    std::int32_t countdown_ = -1;
};

/// parity: `Fox.FoxEatBerriesGoal`.
class FoxEatBerriesGoal final : public MoveToBlockGoal {
public:
    FoxEatBerriesGoal() : MoveToBlockGoal(1.2, 12, 1) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;

protected:
    [[nodiscard]] bool isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) override;

    [[nodiscard]] double acceptedDistance() const override { return 2.0; }

    [[nodiscard]] bool shouldRecalculatePath() const override { return tryTicks() % 100 == 0; }

private:
    std::int32_t waited_ = 0;
};

/// parity: `Fox.SeekShelterGoal`, out of a thunderstorm or the day into somewhere roofed.
class FoxShelterGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::array<double, 3> wanted_{};
    std::int32_t interval_ = 50;
};

/// parity: `Fox.FoxSearchForItemsGoal`.
class FoxSearchItemsGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `Fox.PerchAndSearchGoal`, sitting down to look about.
class FoxPerchGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return looksLeft_ > 0; }

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    void nextLook(MobContext& mob);

    double lookX_ = 1.0;
    double lookZ_ = 0.0;
    std::int32_t lookTicks_ = 0;
    std::int32_t looksLeft_ = 0;
};

/// parity: `Fox.FoxStrollThroughVillageGoal`: by night, ten blocks at a time towards a spot nearer the village.
class FoxVillageStrollGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    [[nodiscard]] static bool canMove(const MobContext& mob);

    std::optional<std::array<std::int32_t, 3>> wanted_;
};

/// parity: `Fox.DefendTrustedTargetGoal`: whatever hit someone it trusts.
class FoxDefendTrustedGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Target}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;
};

} // namespace basalt::server::runtime::entity::ai
