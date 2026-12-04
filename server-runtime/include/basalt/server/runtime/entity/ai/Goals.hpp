#pragma once

#include <basalt/server/runtime/entity/ai/Goal.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <set>
#include <string>

namespace basalt::server::runtime::entity::ai {

struct TargetView {
    std::optional<std::int32_t> playerId;
    ServerEntity* entity = nullptr;
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double width = 0.0;
    double height = 0.0;
};

[[nodiscard]] std::optional<TargetView> targetOf(const MobContext& mob);

/// parity: `Sensing.hasLineOfSight` of whatever the mob is after.
[[nodiscard]] bool sees(const MobContext& mob, const TargetView& target);

/// parity: `FloatGoal`, which is why a mob in water bobs instead of drowning.
class FloatGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Jump}; }

    [[nodiscard]] bool floats() const override { return true; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `RandomStrollGoal`.
class RandomStrollGoal : public Goal {
public:
    static constexpr std::int32_t kDefaultInterval = 120;

    /// parity: `WaterAvoidingRandomStrollGoal`, `probability` being how often it picks as the plain goal does.
    struct AvoidWater {
        float probability = 0.001F;
    };

    /// `looks` adds the Look flag, as `Guardian.registerGoals` does.
    explicit RandomStrollGoal(double speedModifier, std::int32_t interval = kDefaultInterval, bool looks = false);

    RandomStrollGoal(double speedModifier, AvoidWater avoidWater);

    [[nodiscard]] std::set<GoalFlag> flags() const override {
        if (looks_) {
            return {GoalFlag::Move, GoalFlag::Look};
        }
        return {GoalFlag::Move};
    }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

private:
    [[nodiscard]] std::optional<std::array<double, 3>> position(MobContext& mob) const;

    double speedModifier_;
    std::int32_t interval_;
    bool looks_ = false;
    std::optional<AvoidWater> avoidWater_;
    std::optional<std::array<double, 3>> wanted_;
};

/// parity: `LookAtPlayerGoal`, the one that makes a mob turn its head as you walk past.
class LookAtPlayerGoal final : public Goal {
public:
    static constexpr float kDefaultProbability = 0.02F;

    explicit LookAtPlayerGoal(double lookDistance, float probability = kDefaultProbability);

    /// parity: `LookAtPlayerGoal` over another mob class: a type, or any mob when the name is empty.
    struct Mobs {
        std::string_view type{};
    };

    LookAtPlayerGoal(double lookDistance, float probability, Mobs mobs);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    /// Where the one it watches stands and how high its eyes are, while it can still be looked at.
    [[nodiscard]] std::optional<std::array<double, 3>> watched(MobContext& mob) const;

    double lookDistance_;
    float probability_;
    std::optional<Mobs> mobs_;
    std::optional<std::int32_t> lookAt_;
    std::int32_t lookTime_ = 0;
};

/// parity: `RandomLookAroundGoal`.
class RandomLookAroundGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    double relX_ = 0.0;
    double relZ_ = 0.0;
    std::int32_t lookTime_ = 0;
};

/// parity: `PanicGoal`.
class PanicGoal final : public Goal {
public:
    /// parity: `DamageTypeTags.PANIC_CAUSES`, or only the environmental ones, which a baby may still widen.
    enum class Causes : std::uint8_t { Any, Environmental, EnvironmentalWhenGrown };

    /// parity: `timed` is `AnimalPanic`, which runs on for a hundred to a hundred and twenty ticks.
    explicit PanicGoal(double speedModifier, Causes causes = Causes::Any, bool timed = false);

    /// parity: `DamageTypeTags.PANIC_ENVIRONMENTAL_CAUSES`, under the cause names callers use.
    [[nodiscard]] static bool environmental(std::string_view cause);

    /// parity: `PanicGoal.lookForWater`, the nearest water by Manhattan distance, five across and one up or down.
    [[nodiscard]] static std::optional<std::array<double, 3>>
    waterNear(world::WorldState& world, const ServerEntity& mob, std::int32_t across = 5);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool panics() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return timed_; }

    void tick(MobContext& mob) override;

private:
    double speedModifier_;
    Causes causes_;
    bool timed_;
    std::int32_t ticksLeft_ = 0;
    std::optional<std::array<double, 3>> wanted_;
};

/// parity: `TemptGoal`.
class TemptGoal final : public Goal {
public:
    static constexpr double kDefaultStopDistance = 2.5;

    TemptGoal(double speedModifier, std::set<std::string, std::less<>> items,
              double stopDistance = kDefaultStopDistance);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    /// parity: `canScare`, the cats' own: a player close by who moves or looks about puts them off.
    [[nodiscard]] bool scared(MobContext& mob, const PlayerView& player);

    double speedModifier_;
    std::set<std::string, std::less<>> items_;
    double stopDistance_;
    std::optional<std::int32_t> player_;
    std::int32_t calmDown_ = 0;
    std::array<double, 3> seenAt_{};
    std::array<float, 2> seenFacing_{};
    std::optional<std::int32_t> trusted_;
};

/// parity: `BreedGoal`.
class BreedGoal final : public Goal {
public:
    explicit BreedGoal(double speedModifier);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    [[nodiscard]] bool pandaHasBamboo(MobContext& mob);

    double speedModifier_;
    ServerEntity* partner_ = nullptr;
    std::int32_t loveTime_ = 0;
    std::int32_t sulkOver_ = 0;
};

/// parity: `FollowParentGoal`: a calf walks after the nearest grown one of its own kind.
class FollowParentGoal final : public Goal {
public:
    explicit FollowParentGoal(double speedModifier);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    double speedModifier_;
    ServerEntity* parent_ = nullptr;
    std::int32_t repathCooldown_ = 0;
};

/// parity: `EatBlockGoal`.
class EatBlockGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look, GoalFlag::Jump}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::int32_t eatTicks_ = 0;
};

/// parity: `AvoidEntityGoal`: a creeper walks away from a cat, a skeleton from a wolf.
class AvoidEntityGoal final : public Goal {
public:
    AvoidEntityGoal(std::set<std::string, std::less<>> avoided, double distance, double walkSpeed, double sprintSpeed,
                    bool worriedPandaOnly = false);

    /// parity: `AvoidEntityGoal(Player.class, ...)`, by default anyone but a spectator.
    struct PlayersTag {
        /// parity: `NO_CREATIVE_OR_SPECTATOR` and sight of the player.
        bool survivalOnly = false;
        /// parity: `Cat.reassessTameGoals`, the goal a tame animal drops.
        bool onlyWild = false;
        /// parity: `Panda.PandaAvoidGoal`.
        bool worriedPandaOnly = false;
        /// parity: `Fox`, which runs from nobody it trusts.
        bool foxStrangersOnly = false;
    };

    AvoidEntityGoal(PlayersTag, double distance, double walkSpeed, double sprintSpeed);

    /// parity: `AvoidEntityGoal.toAvoid`, what the last `canUse` found.
    [[nodiscard]] const ServerEntity* threat() const noexcept { return threat_; }

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    std::set<std::string, std::less<>> avoided_;
    std::string key_;
    double distance_;
    double walkSpeed_;
    double sprintSpeed_;
    ServerEntity* threat_ = nullptr;
    bool players_ = false;
    PlayersTag playerRules_{};
    /// parity: `AvoidEntityGoal.toAvoid` when it is a player, who is no `ServerEntity`.
    std::optional<std::array<double, 3>> playerThreat_;
    std::optional<std::array<double, 3>> wanted_;
};

/// parity: `LeapAtTargetGoal`, the pounce a spider or a wolf makes at what it is chasing.
class LeapAtTargetGoal final : public Goal {
public:
    explicit LeapAtTargetGoal(double height);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Jump, GoalFlag::Move}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    double height_;
};

/// parity: `SwellGoal`.
class SwellGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `RangedAttackGoal`.
class RangedAttackGoal final : public Goal {
public:
    RangedAttackGoal(double speedModifier, std::int32_t attackIntervalMin, std::int32_t attackIntervalMax,
                     double attackRadius, std::string_view onlyHolding = {});

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    double speedModifier_;
    std::int32_t attackIntervalMin_;
    std::int32_t attackIntervalMax_;
    double attackRadius_;
    std::int32_t seeTime_ = 0;
    std::int32_t attackTime_ = -1;
    /// parity: `DrownedTridentAttackGoal`, which needs the trident in hand.
    std::string_view onlyHolding_;
};

/// parity: `Squid.SquidRandomMovementGoal`.
class SwimAboutGoal final : public Goal {
public:
    /// parity: the 0.2 a squid pushes with.
    static constexpr double kSquidPush = 0.2;

    /// `claimsFlags` is false for a squid, whose goal has no flags in vanilla, and true for a tadpole.
    explicit SwimAboutGoal(double push = kSquidPush, bool claimsFlags = false);

    [[nodiscard]] std::set<GoalFlag> flags() const override {
        return claimsFlags_ ? std::set<GoalFlag>{GoalFlag::Move, GoalFlag::Look} : std::set<GoalFlag>{};
    }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    double push_;
    bool claimsFlags_;
};

/// parity: `Squid.SquidFleeGoal`, no flags: it overwrites the squid's movement vector while its attacker is near.
class SquidFleeGoal final : public Goal {
public:
    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

/// parity: `AbstractCubeMob.CubeMobMoveControl`.
class HopAboutGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Jump, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    float heading_ = 0.0F;
    std::int32_t nextTurn_ = 0;
    std::int32_t jumpDelay_ = 0;
};

} // namespace basalt::server::runtime::entity::ai
