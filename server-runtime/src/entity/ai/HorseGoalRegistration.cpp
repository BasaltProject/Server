#include "GoalRegistration.hpp"

#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/HorseGoals.hpp>
#include <basalt/server/runtime/entity/ai/LlamaGoals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>

namespace basalt::server::runtime::entity::ai {
namespace {

/// parity: `Llama.registerGoals`.
constexpr double kCaravanSpeed = static_cast<double>(2.1F);
constexpr double kSpitSpeed = 1.25;
constexpr std::int32_t kSpitInterval = 40;
constexpr float kSpitRange = 20.0F;

} // namespace

bool buildHorse(GoalSelector& selector, std::string_view path) {
    if (path == "llama" || path == "trader_llama") {
        add<FloatGoal>(selector, 0);
        add<RunAroundLikeCrazyGoal>(selector, 1, 1.2);
        add<LlamaFollowCaravanGoal>(selector, 2, kCaravanSpeed);
        add<LlamaSpitGoal>(selector, 3, kSpitSpeed, kSpitInterval, kSpitInterval, kSpitRange);
        add<PanicGoal>(selector, 3, 1.2);
        add<BreedGoal>(selector, 4, 1.0);
        add<TemptGoal>(selector, 5, 1.25, Names{"hay_block"});
        add<FollowParentGoal>(selector, 6, 1.0);
        add<RandomStrollGoal>(selector, 7, 0.7, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 8, kLookNear);
        add<RandomLookAroundGoal>(selector, 9);
        add<LlamaHurtByTargetGoal>(selector, 1);
        add<LlamaAttackWolfGoal>(selector, 2);
        if (path == "trader_llama") {
            add<PanicGoal>(selector, 1, 2.0);
            add<TraderLlamaDefendTraderGoal>(selector, 1);
            // parity: every `Zombie` but the zombified piglin, and every `AbstractIllager`.
            add<NearestAttackableEntityGoal>(selector, 2,
                                             Names{"zombie", "husk", "drowned", "zombie_villager", "frostbite"});
            add<NearestAttackableEntityGoal>(selector, 2, Names{"pillager", "vindicator", "evoker", "illusioner"});
        }
        return true;
    }
    if (path != "horse" && path != "donkey" && path != "mule" && path != "skeleton_horse" && path != "zombie_horse") {
        return false;
    }
    add<RunAroundLikeCrazyGoal>(selector, 1, 1.2);
    add<BreedGoal>(selector, 2, 1.0);
    add<FollowParentGoal>(selector, 4, 1.0);
    add<RandomStrollGoal>(selector, 6, 0.7, RandomStrollGoal::AvoidWater{});
    add<LookAtPlayerGoal>(selector, 7, kLookNear);
    add<RandomLookAroundGoal>(selector, 8);
    add<RandomStandGoal>(selector, 9);
    if (path == "skeleton_horse") {
        return true;
    }
    add<FloatGoal>(selector, 0);
    if (path == "zombie_horse") {
        add<TemptGoal>(selector, 3, 1.25, Names{"red_mushroom"});
        return true;
    }
    add<PanicGoal>(selector, 1, 1.2);
    add<TemptGoal>(selector, 3, 1.25, Names{"golden_carrot", "golden_apple", "enchanted_golden_apple"});
    return true;
}

} // namespace basalt::server::runtime::entity::ai
