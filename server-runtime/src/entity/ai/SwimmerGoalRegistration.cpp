#include "GoalRegistration.hpp"

#include <basalt/server/runtime/entity/ai/DolphinGoals.hpp>
#include <basalt/server/runtime/entity/ai/DolphinItemGoals.hpp>
#include <basalt/server/runtime/entity/ai/FishGoals.hpp>
#include <basalt/server/runtime/entity/ai/FlyingGoals.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/SpecialGoals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>
#include <basalt/server/runtime/entity/ai/WanderingTraderGoals.hpp>

namespace basalt::server::runtime::entity::ai {
namespace {

/// parity: `AbstractFish`, which pushes itself along more gently than a squid.
constexpr double kFishPush = 0.1;

} // namespace

bool buildSwimmer(GoalSelector& selector, std::string_view path) {
    // parity: `Squid.SquidRandomMovementGoal` and `AbstractFish.FishSwimGoal` push about in water without a path.
    if (path == "squid" || path == "glow_squid") {
        add<SwimAboutGoal>(selector, 0);
        add<SquidFleeGoal>(selector, 1);
        return true;
    }
    static const Names kFish{"cod", "salmon", "tropical_fish", "pufferfish", "tadpole"};
    if (kFish.contains(path)) {
        // parity: `AbstractFish.FishSwimGoal`; a tadpole keeps the random push.
        if (path == "tadpole") {
            add<SwimAboutGoal>(selector, 4, kFishPush, true);
        } else {
            // parity: `AbstractFish.registerGoals`, panic, then avoid players, then swim.
            add<PanicGoal>(selector, 0, 1.25);
            add<AvoidEntityGoal>(selector, 2, AvoidEntityGoal::PlayersTag{}, 8.0, 1.6, 1.4);
            add<RandomSwimmingGoal>(selector, 4, 1.0, 40, true);
        }
        if (path == "cod" || path == "salmon" || path == "tropical_fish") {
            add<FollowFlockLeaderGoal>(selector, 5);
        }
        return true;
    }
    // parity: `Dolphin.registerGoals`.
    if (path == "dolphin") {
        add<BreathAirGoal>(selector, 0);
        add<TryFindWaterGoal>(selector, 0);
        add<DolphinSwimToTreasureGoal>(selector, 1);
        add<DolphinSwimWithPlayerGoal>(selector, 2, 4.0);
        add<RandomSwimmingGoal>(selector, 4, 1.0, 10);
        add<RandomLookAroundGoal>(selector, 4);
        add<LookAtPlayerGoal>(selector, 5, 6.0);
        add<DolphinJumpGoal>(selector, 5, 10);
        add<MeleeAttackGoal>(selector, 6, static_cast<double>(1.2F), true);
        add<DolphinMoveToItemGoal>(selector, 7);
        add<DolphinPlayWithItemsGoal>(selector, 8);
        add<FollowRiddenBoatGoal>(selector, 8);
        add<AvoidEntityGoal>(selector, 9, Names{"guardian", "elder_guardian"}, 8.0, 1.0, 1.0);
        add<HurtByTargetGoal>(selector, 1, Names{"guardian", "elder_guardian"}, true);
        return true;
    }
    if (path == "guardian" || path == "elder_guardian") {
        add<BeamAttackGoal>(selector, 4);
        add<MoveTowardsRestrictionGoal>(selector, 5, 1.0);
        // parity: Guardian.registerGoals `RandomStrollGoal(this, 1.0, 80)`, no water check.
        add<RandomStrollGoal>(selector, 7, 1.0, 80, true);
        add<LookAtPlayerGoal>(selector, 8, kLookFar);
        // parity: `Guardian.registerGoals` also watches other guardians from twelve blocks.
        add<LookAtPlayerGoal>(selector, 8, 12.0, 0.01F, LookAtPlayerGoal::Mobs{"guardian"});
        add<RandomLookAroundGoal>(selector, 9);
        // parity: Guardian.registerGoals, NearestAttackableTargetGoal with GuardianAttackSelector.
        add<GuardianTargetGoal>(selector, 1);
        return true;
    }
    // parity: a boss runs on its own phases rather than goals, and neither exists yet.
    return false;
}

} // namespace basalt::server::runtime::entity::ai
