#include "GoalRegistration.hpp"

#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>
#include <basalt/server/runtime/entity/ai/WanderingTraderGoals.hpp>

namespace basalt::server::runtime::entity::ai {

bool buildVillage(GoalSelector& selector, std::string_view path) {
    if (path == "wandering_trader") {
        add<FloatGoal>(selector, 0);
        add<TraderUseItemGoal>(selector, 0, true);
        add<TraderUseItemGoal>(selector, 0, false);
        add<TradeWithPlayerGoal>(selector, 1);
        add<AvoidEntityGoal>(selector, 1, Names{"zombie"}, 8.0, 0.5, 0.5);
        add<AvoidEntityGoal>(selector, 1, Names{"evoker"}, 12.0, 0.5, 0.5);
        add<AvoidEntityGoal>(selector, 1, Names{"vindicator"}, 8.0, 0.5, 0.5);
        add<AvoidEntityGoal>(selector, 1, Names{"vex"}, 8.0, 0.5, 0.5);
        add<AvoidEntityGoal>(selector, 1, Names{"pillager"}, 15.0, 0.5, 0.5);
        add<AvoidEntityGoal>(selector, 1, Names{"illusioner"}, 12.0, 0.5, 0.5);
        add<AvoidEntityGoal>(selector, 1, Names{"zoglin"}, 10.0, 0.5, 0.5);
        add<PanicGoal>(selector, 1, 0.5);
        add<LookAtTradingPlayerGoal>(selector, 1);
        add<WanderingTraderWanderGoal>(selector, 2);
        add<MoveTowardsRestrictionGoal>(selector, 4);
        add<RandomStrollGoal>(selector, 8, 0.35, RandomStrollGoal::AvoidWater{});
        // parity: `InteractGoal`, and the look at any mob after it.
        add<LookAtPlayerGoal>(selector, 9, 3.0, 1.0F, LookAtPlayerGoal::Interacts{});
        add<LookAtPlayerGoal>(selector, 10, kLookFar, LookAtPlayerGoal::kDefaultProbability, LookAtPlayerGoal::Mobs{});
        return true;
    }
    return false;
}

} // namespace basalt::server::runtime::entity::ai
