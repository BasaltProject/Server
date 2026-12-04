#include "GoalRegistration.hpp"

#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/BlockRaidGoals.hpp>
#include <basalt/server/runtime/entity/ai/CompanionGoals.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobGoals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>

#include <memory>

namespace basalt::server::runtime::entity::ai {

std::unique_ptr<GoalSelector> mobGoals::forMob(ServerEntity& mob) {
    constexpr std::int32_t kEvil = 99;
    if (mob.type().path() != "rabbit" || !mob.sourceNbt.has_value() || mob.sourceNbt->getInt("RabbitType") != kEvil) {
        return forType(mob.type());
    }
    // parity: `Rabbit.setVariant` for the evil one: armour eight, five more damage and the hunter's goals.
    constexpr double kArmour = 8.0;
    constexpr double kDamage = 8.0;
    mob.attributeValues["minecraft:armor"] = kArmour;
    mob.attributeValues["minecraft:attack_damage"] = kDamage;
    auto selector = std::make_unique<GoalSelector>();
    add<ClimbPowderSnowGoal>(*selector, 1);
    add<FloatGoal>(*selector, 1);
    add<PanicGoal>(*selector, 1, 2.2);
    add<BreedGoal>(*selector, 2, 0.8);
    add<TemptGoal>(*selector, 3, 1.0, entity::breeding::foodFor(mob.type()));
    add<MeleeAttackGoal>(*selector, 4, 1.4, true);
    add<RaidGardenGoal>(*selector, 5);
    add<RandomStrollGoal>(*selector, 6, 0.6, RandomStrollGoal::AvoidWater{});
    add<LookAtPlayerGoal>(*selector, 11, 10.0);
    add<HurtByTargetGoal>(*selector, 1, HurtByTargetGoal::Types{}, true);
    add<NearestAttackablePlayerGoal>(*selector, 2);
    add<NearestAttackableEntityGoal>(*selector, 2, Names{"wolf"});
    return selector;
}

} // namespace basalt::server::runtime::entity::ai
