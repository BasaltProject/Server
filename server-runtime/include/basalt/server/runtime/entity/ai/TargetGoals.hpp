#pragma once

#include <basalt/server/runtime/entity/ai/Goals.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace basalt::server::runtime::entity::ai {

/// parity: `TargetGoal`: the target is kept while alive, in follow range and not unseen for too long.
class TargetGoal : public Goal {
public:
    static constexpr std::int32_t kUnseenMemory = 60;

    explicit TargetGoal(bool mustSee, std::int32_t unseenMemory = kUnseenMemory)
        : mustSee_(mustSee), unseenMemory_(unseenMemory) {}

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Target}; }

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

protected:
    [[nodiscard]] bool mustSee() const noexcept { return mustSee_; }

private:
    bool mustSee_;
    std::int32_t unseenMemory_;
    std::int32_t unseenTicks_ = 0;
};

/// parity: `Fox.setTargetGoals`, which orders its prey by whether the fox is a snow one.
struct FoxOnly {
    bool snow = false;
};

/// parity: `NearestAttackableTargetGoal`.
class NearestAttackablePlayerGoal final : public TargetGoal {
public:
    static constexpr std::int32_t kDefaultInterval = 10;

    explicit NearestAttackablePlayerGoal(std::int32_t randomInterval = kDefaultInterval, bool needsDarkness = false,
                                         std::int32_t unseenMemory = kUnseenMemory);

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::int32_t randomInterval_;
    bool needsDarkness_;
    std::optional<std::int32_t> found_;
};

/// parity: `NearestAttackableTargetGoal`.
class NearestAttackableEntityGoal final : public TargetGoal {
public:
    static constexpr std::int32_t kDefaultInterval = 10;

    explicit NearestAttackableEntityGoal(std::set<std::string, std::less<>> targets, bool mustSee = true,
                                         std::int32_t randomInterval = kDefaultInterval,
                                         std::int32_t unseenMemory = kUnseenMemory, bool wildOnly = false);

    /// parity: `PolarBear`'s fox hunting, which only a grown one does.
    struct GrownOnly {};

    NearestAttackableEntityGoal(std::set<std::string, std::less<>> targets, GrownOnly)
        : NearestAttackableEntityGoal(std::move(targets)) {
        grownOnly_ = true;
    }

    NearestAttackableEntityGoal(std::set<std::string, std::less<>> targets, FoxOnly fox,
                                std::int32_t randomInterval = kDefaultInterval)
        : NearestAttackableEntityGoal(std::move(targets), false, randomInterval) {
        fox_ = fox;
    }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::optional<FoxOnly> fox_;
    std::set<std::string, std::less<>> targets_;
    std::string key_;
    std::int32_t randomInterval_;
    /// parity: `NonTameRandomTargetGoal`.
    bool wildOnly_;
    bool grownOnly_ = false;
    std::optional<std::int32_t> found_;
};

/// parity: `NearestAttackableTargetGoal` over `Turtle.BABY_ON_LAND_SELECTOR`.
class HatchlingTargetGoal final : public TargetGoal {
public:
    explicit HatchlingTargetGoal(bool mustSee, bool wildOnly = false) : TargetGoal(mustSee), wildOnly_(wildOnly) {}

    explicit HatchlingTargetGoal(FoxOnly fox) : TargetGoal(false), wildOnly_(false), fox_(fox) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    bool wildOnly_;
    std::optional<FoxOnly> fox_;
    std::optional<std::int32_t> found_;
};

/// parity: `Guardian.registerGoals`, `NearestAttackableTargetGoal` with `GuardianAttackSelector`: a player, squid or
/// axolotl more than three blocks away, the nearest of them all.
class GuardianTargetGoal final : public TargetGoal {
public:
    explicit GuardianTargetGoal(std::int32_t randomInterval = 10);

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    std::int32_t randomInterval_;
};

/// parity: `Vindicator.VindicatorJohnnyAttackGoal`, anything alive once Johnny, and `ZoglinAi`'s target.
class JohnnyAttackGoal final : public TargetGoal {
public:
    explicit JohnnyAttackGoal(bool zoglin = false) : TargetGoal(true), zoglin_(zoglin) {}

    [[nodiscard]] bool canUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    bool zoglin_;
};

/// parity: `HurtByTargetGoal`.
class HurtByTargetGoal final : public TargetGoal {
public:
    using Types = std::set<std::string, std::less<>>;

    /// parity: the types whose hits it ignores, and `setAlertOthers` with the types it leaves out.
    explicit HurtByTargetGoal(Types ignoreDamageFrom = {}, bool alertOthers = false, Types ignoreAlert = {});

    /// parity: `BeeHurtByOtherGoal.alertOther`.
    void alertOnlyInSight() { alertInSight_ = true; }

    /// parity: `PolarBearHurtByTargetGoal`: a hurt cub calls the grown bears over and takes on nobody.
    struct CubCalls {};

    explicit HurtByTargetGoal(CubCalls) : HurtByTargetGoal() { cubCalls_ = true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

private:
    Types ignoreDamageFrom_;
    bool alertOthers_;
    Types ignoreAlert_;
    bool alertInSight_ = false;
    bool cubCalls_ = false;
};

/// parity: `MeleeAttackGoal`.
class MeleeAttackGoal final : public Goal {
public:
    /// `unlessHolding` names the item that hands the attack over to another goal.
    explicit MeleeAttackGoal(double speedModifier, bool followUnseen = false, std::string_view unlessHolding = {},
                             bool letsGoInLight = false);

    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look}; }

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;

private:
    [[nodiscard]] static bool withinReach(const MobContext& mob, const TargetView& target);

    double speedModifier_;
    bool followUnseen_;
    std::string unlessHolding_;
    bool letsGoInLight_;
    std::int32_t repathCooldown_ = 0;
    std::int64_t lastCanUseCheck_ = 0;
    std::array<double, 3> pathedTarget_{};
    std::vector<std::array<std::int32_t, 3>> path_;
};

/// parity: `Vex.VexCopyOwnerTargetGoal`.
class CopyOwnerTargetGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Target}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& /*mob*/) override { return false; }

    void start(MobContext& mob) override;
};

/// parity: `WardenAi`'s anger, not a target goal at all in vanilla.
class WardenBusyGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Move, GoalFlag::Look, GoalFlag::Jump}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool requiresUpdateEveryTick() const override { return true; }

    void start(MobContext& mob) override;
};

class AngerTargetGoal final : public Goal {
public:
    [[nodiscard]] std::set<GoalFlag> flags() const override { return {GoalFlag::Target}; }

    [[nodiscard]] bool canUse(MobContext& mob) override;

    [[nodiscard]] bool canContinueToUse(MobContext& mob) override;

    void start(MobContext& mob) override;

    void stop(MobContext& mob) override;

    void tick(MobContext& mob) override;
};

} // namespace basalt::server::runtime::entity::ai
