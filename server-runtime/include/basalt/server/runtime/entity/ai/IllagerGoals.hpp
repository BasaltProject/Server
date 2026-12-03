#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <cstdint>
#include <set>

namespace basalt::server::runtime::entity::ai {

/// parity: `RangedCrossbowAttackGoal`.
class CrossbowAttackGoal final : public Goal {
public:
    CrossbowAttackGoal(double speedModifier, double attackRadius);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    enum class State : std::uint8_t { Uncharged, Charging, Charged, Ready };

    double speedModifier_;
    double attackRadius_;
    State state_ = State::Uncharged;
    std::int32_t repathDelay_ = 0;
    std::int32_t charge_ = 0;
    std::int32_t attackDelay_ = 0;
    std::int32_t seeTime_ = 0;
};

/// parity: `Witch.performRangedAttack`.
class ThrowPotionGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t attackTime_ = -1;
    std::int32_t seeTime_ = 0;
};

/// parity: `SpellcasterCastingSpellGoal`, standing and watching the target while a spell is being cast.
class CastingSpellGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `SpellcasterIllager`.
class CastSpellGoal final : public Goal {
public:
    enum class Spell : std::uint8_t { Fangs, SummonVexes, Blindness, Mirror };

    CastSpellGoal(Spell spell, std::int32_t castingTime, std::int32_t interval);

    // parity: a spell goal claims nothing; `CastingSpellGoal` is what holds the caster still.
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    Spell spell_;
    std::int32_t castingTime_;
    std::int32_t interval_;
    std::int32_t casting_ = 0;
    std::int32_t nextCast_ = 0;
    std::optional<std::int32_t> blinded_;
};

/// parity: `Evoker.EvokerWololoSpellGoal`.
class WololoSpellGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t warmup_ = 0;
    std::int32_t nextCast_ = 0;
};

} // namespace basalt::server::runtime::entity::ai
