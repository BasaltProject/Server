#include "GoalRegistration.hpp"

#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/ai/BeeGoals.hpp>
#include <basalt/server/runtime/entity/ai/BlockRaidGoals.hpp>
#include <basalt/server/runtime/entity/ai/BowAttackGoal.hpp>
#include <basalt/server/runtime/entity/ai/BrainIdleGoal.hpp>
#include <basalt/server/runtime/entity/ai/BreakDoorGoal.hpp>
#include <basalt/server/runtime/entity/ai/CatGoals.hpp>
#include <basalt/server/runtime/entity/ai/CompanionGoals.hpp>
#include <basalt/server/runtime/entity/ai/CopperGolemGoals.hpp>
#include <basalt/server/runtime/entity/ai/DrownedGoals.hpp>
#include <basalt/server/runtime/entity/ai/EndermanGoals.hpp>
#include <basalt/server/runtime/entity/ai/FelineGoals.hpp>
#include <basalt/server/runtime/entity/ai/FlyingGoals.hpp>
#include <basalt/server/runtime/entity/ai/FoxGoals.hpp>
#include <basalt/server/runtime/entity/ai/GoalSelector.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/GolemGoals.hpp>
#include <basalt/server/runtime/entity/ai/IllagerGoals.hpp>
#include <basalt/server/runtime/entity/ai/LlamaGoals.hpp>
#include <basalt/server/runtime/entity/ai/LongDistancePatrolGoal.hpp>
#include <basalt/server/runtime/entity/ai/MobGoals.hpp>
#include <basalt/server/runtime/entity/ai/NeutralGoals.hpp>
#include <basalt/server/runtime/entity/ai/PandaGoals.hpp>
#include <basalt/server/runtime/entity/ai/ParrotGoals.hpp>
#include <basalt/server/runtime/entity/ai/PhantomGoals.hpp>
#include <basalt/server/runtime/entity/ai/PolarBearGoals.hpp>
#include <basalt/server/runtime/entity/ai/RaiderGoals.hpp>
#include <basalt/server/runtime/entity/ai/ShulkerGoals.hpp>
#include <basalt/server/runtime/entity/ai/SilverfishGoals.hpp>
#include <basalt/server/runtime/entity/ai/SpearUseGoal.hpp>
#include <basalt/server/runtime/entity/ai/SpecialGoals.hpp>
#include <basalt/server/runtime/entity/ai/StriderGoals.hpp>
#include <basalt/server/runtime/entity/ai/SunGoals.hpp>
#include <basalt/server/runtime/entity/ai/TameGoals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>
#include <basalt/server/runtime/entity/ai/TurtleGoals.hpp>
#include <basalt/server/runtime/entity/ai/WanderingTraderGoals.hpp>
#include <basalt/server/runtime/entity/ai/WardenGoals.hpp>
#include <basalt/server/runtime/entity/ai/WitherGoals.hpp>

#include <cstdint>
#include <set>
#include <string>
#include <string_view>

namespace basalt::server::runtime::entity::ai {
namespace {

/// parity: the three blocks an illager stands off at to look you in the eye.
constexpr double kLookMeet = 3.0;

/// parity: `Pillager.registerGoals` watches from fifteen blocks.
constexpr double kPillagerLook = 15.0;

/// parity: `AbstractSkeleton`'s own bow goal.
constexpr double kBowRange = 15.0;

/// parity: `Illusioner.registerGoals`, the same wait at every difficulty.
constexpr std::int32_t kIllusionerBowInterval = 20;

/// parity: `Pillager` and `Illusioner`.
constexpr double kCrossbowRange = 8.0;

/// parity: `EvokerSummonSpellGoal` and `EvokerAttackSpellGoal`, wind-up and wait apart.
constexpr std::int32_t kSummonCast = 100;
constexpr std::int32_t kSummonCooldown = 340;
constexpr std::int32_t kFangCast = 40;
constexpr std::int32_t kFangCooldown = 100;
constexpr std::int32_t kBlindCast = 20;
constexpr std::int32_t kBlindCooldown = 180;
constexpr std::int32_t kMirrorCooldown = 340;

/// parity: `SnowGolem.registerGoals`, a snowball every second within ten blocks.
constexpr std::int32_t kSnowballInterval = 20;
constexpr double kSnowballRange = 10.0;

/// parity: `Evoker` and `Illusioner` `setUnseenMemoryTicks(300)`.
constexpr std::int32_t kIllagerMemory = 300;

/// parity: `WitherBoss.registerGoals`, a shot every two seconds from twenty blocks.
constexpr std::int32_t kWitherShotInterval = 40;
constexpr double kWitherRange = 20.0;

const Names& patrollingTypes() {
    static const Names kTypes{"pillager", "vindicator", "evoker", "illusioner", "witch", "ravager"};
    return kTypes;
}

/// parity: `Raider.registerGoals`, which every raider runs before its own.
void addRaiderGoals(GoalSelector& selector) {
    add<ObtainRaidLeaderBannerGoal>(selector, 1);
    add<PathfindToRaidGoal>(selector, 3);
    add<RaiderMoveThroughVillageGoal>(selector, 4);
    add<RaiderCelebrationGoal>(selector, 5);
}

/// parity: the goal set nearly every animal shares, with its own three speeds.
void farmAnimal(GoalSelector& selector, const wire::common::Identifier& type, double panic, double tempt, double follow,
                double stroll = 1.0) {
    add<FloatGoal>(selector, 0);
    add<PanicGoal>(selector, 1, panic);
    add<BreedGoal>(selector, 2, 1.0);
    add<TemptGoal>(selector, 3, tempt, entity::breeding::foodFor(type));
    add<FollowParentGoal>(selector, 4, follow);
    add<RandomStrollGoal>(selector, 5, stroll, RandomStrollGoal::AvoidWater{});
    add<LookAtPlayerGoal>(selector, 6, kLookNear);
    add<RandomLookAroundGoal>(selector, 7);
}

/// A `waterChance` of nothing is the plain `RandomStrollGoal`.
void monsterTail(GoalSelector& selector, double strollSpeed = 1.0, std::optional<float> waterChance = 0.001F) {
    if (waterChance.has_value()) {
        add<RandomStrollGoal>(selector, 7, strollSpeed, RandomStrollGoal::AvoidWater{*waterChance});
    } else {
        add<RandomStrollGoal>(selector, 7, strollSpeed);
    }
    add<LookAtPlayerGoal>(selector, 8, kLookFar);
    add<RandomLookAroundGoal>(selector, 8);
}

bool buildAnimal(GoalSelector& selector, const wire::common::Identifier& type, std::string_view path);

bool buildTamed(GoalSelector& selector, const wire::common::Identifier& type, std::string_view path);

bool buildUndead(GoalSelector& selector, std::string_view path);

bool buildMonster(GoalSelector& selector, std::string_view path);

bool buildIllager(GoalSelector& selector, std::string_view path);

bool buildFlier(GoalSelector& selector, std::string_view path);

} // namespace

std::unique_ptr<GoalSelector> mobGoals::forType(const wire::common::Identifier& type) {
    auto selector = std::make_unique<GoalSelector>();
    const std::string_view path = type.path();
    // parity: `PatrollingMonster.registerGoals` runs super first.
    if (patrollingTypes().contains(path)) {
        add<LongDistancePatrolGoal>(*selector, 4);
    }
    const bool built = buildAnimal(*selector, type, path) || buildTamed(*selector, type, path) ||
                       buildUndead(*selector, path) || buildMonster(*selector, path) || buildIllager(*selector, path) ||
                       buildFlier(*selector, path) || buildVillage(*selector, path) || buildSwimmer(*selector, path);
    if (!built) {
        return {};
    }
    return selector;
}

namespace {

bool buildAnimal(GoalSelector& selector, const wire::common::Identifier& type, std::string_view path) {
    if (buildHorse(selector, path)) {
        return true;
    }
    // parity: `Strider.registerGoals`.
    if (path == "strider") {
        Names tempts = entity::breeding::foodFor(type);
        tempts.insert("warped_fungus_on_a_stick");
        add<PanicGoal>(selector, 1, 1.65);
        add<BreedGoal>(selector, 2, 1.0);
        add<TemptGoal>(selector, 3, 1.4, tempts);
        add<StriderGoToLavaGoal>(selector, 4, 1.0);
        add<FollowParentGoal>(selector, 5, 1.0);
        add<RandomStrollGoal>(selector, 7, 1.0, 60);
        add<LookAtPlayerGoal>(selector, 8, kLookFar);
        add<RandomLookAroundGoal>(selector, 8);
        add<LookAtPlayerGoal>(selector, 9, kLookFar, LookAtPlayerGoal::kDefaultProbability,
                              LookAtPlayerGoal::Mobs{"strider"});
        return true;
    }
    // parity: `Turtle.registerGoals`.
    if (path == "turtle") {
        add<PanicGoal>(selector, 0, 1.2);
        add<BreedGoal>(selector, 1, 1.0);
        add<TurtleLayEggGoal>(selector, 1, 1.0);
        add<TemptGoal>(selector, 2, 1.1, entity::breeding::foodFor(type));
        add<TurtleGoToWaterGoal>(selector, 3, 1.0);
        add<TurtleGoHomeGoal>(selector, 4, 1.0);
        add<TurtleTravelGoal>(selector, 7, 1.0);
        add<LookAtPlayerGoal>(selector, 8, kLookFar);
        add<TurtleRandomStrollGoal>(selector, 9, 1.0, 100);
        return true;
    }
    if (path == "cow" || path == "mooshroom") {
        farmAnimal(selector, type, 2.0, 1.25, 1.25);
        return true;
    }
    if (path == "pig") {
        // parity: `Pig.registerGoals`, which follows the carrot on a stick too.
        Names tempts = entity::breeding::foodFor(type);
        tempts.insert("carrot_on_a_stick");
        add<FloatGoal>(selector, 0);
        add<PanicGoal>(selector, 1, 1.25);
        add<BreedGoal>(selector, 3, 1.0);
        add<TemptGoal>(selector, 4, 1.2, std::move(tempts));
        add<FollowParentGoal>(selector, 5, 1.1);
        add<RandomStrollGoal>(selector, 6, 1.0, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 7, kLookNear);
        add<RandomLookAroundGoal>(selector, 8);
        return true;
    }
    if (path == "chicken") {
        farmAnimal(selector, type, 1.4, 1.0, 1.1);
        return true;
    }
    // parity: `Fox.registerGoals`.
    if (path == "fox") {
        add<FoxFaceplantGoal>(selector, 1);
        add<ClimbPowderSnowGoal>(selector, 0);
        add<FloatGoal>(selector, 0);
        add<PanicGoal>(selector, 2, 2.2);
        add<BreedGoal>(selector, 3, 1.0);
        add<AvoidEntityGoal>(selector, 4, AvoidEntityGoal::PlayersTag{.survivalOnly = true, .foxStrangersOnly = true},
                             16.0, 1.6, 1.4);
        add<AvoidEntityGoal>(selector, 4, Names{"wolf", "polar_bear"}, 8.0, 1.6, 1.4);
        add<FoxStalkGoal>(selector, 5);
        add<FoxShelterGoal>(selector, 6);
        add<FoxPounceGoal>(selector, 6);
        add<MeleeAttackGoal>(selector, 7, static_cast<double>(1.2F), true);
        add<FoxSleepGoal>(selector, 7);
        add<FollowParentGoal>(selector, 8, 1.25);
        add<FoxEatBerriesGoal>(selector, 10);
        add<FoxVillageStrollGoal>(selector, 9);
        add<FoxSearchItemsGoal>(selector, 11);
        add<FoxPerchGoal>(selector, 13);
        add<FoxDefendTrustedGoal>(selector, 3);
        add<LeapAtTargetGoal>(selector, 10, 0.4);
        add<RandomStrollGoal>(selector, 11, 1.0, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 12, 24.0);
        const Names land{"chicken", "rabbit"};
        const Names fish{"cod", "salmon", "tropical_fish"};
        add<NearestAttackableEntityGoal>(selector, 4, land, FoxOnly{});
        add<HatchlingTargetGoal>(selector, 4, FoxOnly{});
        add<NearestAttackableEntityGoal>(selector, 6, fish, FoxOnly{}, 20);
        add<NearestAttackableEntityGoal>(selector, 4, fish, FoxOnly{.snow = true}, 20);
        add<NearestAttackableEntityGoal>(selector, 6, land, FoxOnly{.snow = true});
        add<HatchlingTargetGoal>(selector, 6, FoxOnly{.snow = true});
        return true;
    }
    // parity: `Panda.registerGoals`.
    if (path == "panda") {
        add<FloatGoal>(selector, 0);
        add<PanicGoal>(selector, 2, 2.0, PanicGoal::Causes::Environmental);
        add<BreedGoal>(selector, 2, 1.0);
        add<MeleeAttackGoal>(selector, 3, static_cast<double>(1.2F), true);
        add<HurtByTargetGoal>(selector, 1);
        add<TemptGoal>(selector, 4, 1.0, entity::breeding::foodFor(type));
        add<AvoidEntityGoal>(selector, 6, AvoidEntityGoal::PlayersTag{.worriedPandaOnly = true}, 8.0, 2.0, 2.0);
        add<AvoidEntityGoal>(selector, 6, monsterNames(), 4.0, 2.0, 2.0, true);
        add<PandaSitGoal>(selector, 7);
        add<PandaLieOnBackGoal>(selector, 8);
        add<PandaSneezeGoal>(selector, 8);
        add<LookAtPlayerGoal>(selector, 9, kLookNear);
        add<RandomLookAroundGoal>(selector, 10);
        add<PandaRollGoal>(selector, 12);
        add<FollowParentGoal>(selector, 13, 1.25);
        add<RandomStrollGoal>(selector, 14, 1.0, RandomStrollGoal::AvoidWater{});
        return true;
    }
    if (path == "sheep") {
        add<FloatGoal>(selector, 0);
        add<PanicGoal>(selector, 1, 1.25);
        add<BreedGoal>(selector, 2, 1.0);
        add<TemptGoal>(selector, 3, 1.1, entity::breeding::foodFor(type));
        add<FollowParentGoal>(selector, 4, 1.1);
        add<EatBlockGoal>(selector, 5);
        add<RandomStrollGoal>(selector, 6, 1.0, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 7, kLookNear);
        add<RandomLookAroundGoal>(selector, 8);
        return true;
    }
    if (path == "rabbit") {
        add<ClimbPowderSnowGoal>(selector, 1);
        add<FloatGoal>(selector, 1);
        add<PanicGoal>(selector, 1, 2.2);
        add<BreedGoal>(selector, 2, 0.8);
        add<TemptGoal>(selector, 3, 1.0, entity::breeding::foodFor(type));
        add<AvoidEntityGoal>(selector, 4, AvoidEntityGoal::PlayersTag{.survivalOnly = true}, 8.0, 2.2, 2.2);
        add<AvoidEntityGoal>(selector, 4, Names{"wolf"}, 10.0, 2.2, 2.2);
        add<AvoidEntityGoal>(selector, 4, monsterNames(), 4.0, 2.2, 2.2);
        add<RaidGardenGoal>(selector, 5);
        add<RandomStrollGoal>(selector, 6, 0.6, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 11, 10.0);
        return true;
    }
    return false;
}

bool buildTamed(GoalSelector& selector, const wire::common::Identifier& type, std::string_view path) {
    if (path == "wolf") {
        add<FloatGoal>(selector, 1);
        add<PanicGoal>(selector, 1, 1.5, PanicGoal::Causes::Environmental);
        add<SitWhenOrderedToGoal>(selector, 2);
        add<WolfAvoidLlamaGoal>(selector, 3);
        add<LeapAtTargetGoal>(selector, 4, 0.4);
        add<MeleeAttackGoal>(selector, 5, 1.0, true);
        add<FollowOwnerGoal>(selector, 6, 1.0);
        add<BreedGoal>(selector, 7, 1.0);
        add<RandomStrollGoal>(selector, 8, 1.0, RandomStrollGoal::AvoidWater{});
        add<BegGoal>(selector, 9, 8.0, wolfBegItems());
        add<LookAtPlayerGoal>(selector, 10, kLookFar);
        add<RandomLookAroundGoal>(selector, 10);
        add<OwnerHurtByTargetGoal>(selector, 1);
        add<OwnerHurtTargetGoal>(selector, 2);
        add<HurtByTargetGoal>(selector, 3, HurtByTargetGoal::Types{}, true);
        add<AngryAtPlayerGoal>(selector, 4);
        // parity: `NonTameRandomTargetGoal` over `Wolf.PREY_SELECTOR`, and any skeleton, tame or not.
        add<NearestAttackableEntityGoal>(selector, 5, Names{"sheep", "rabbit", "fox"}, false,
                                         NearestAttackableEntityGoal::kDefaultInterval, TargetGoal::kUnseenMemory,
                                         true);
        add<NearestAttackableEntityGoal>(selector, 7,
                                         Names{"skeleton", "stray", "wither_skeleton", "bogged", "parched"}, false);
        add<HatchlingTargetGoal>(selector, 6, false, true);
        add<ResetUniversalAngerTargetGoal>(selector, 8, true);
        return true;
    }
    if (path == "cat") {
        // parity: `Cat.registerGoals`, with its 26.3 block goals at 5 and 7.
        add<FloatGoal>(selector, 1);
        add<PanicGoal>(selector, 1, 1.5);
        add<SitWhenOrderedToGoal>(selector, 2);
        add<CatRelaxOnOwnerGoal>(selector, 3);
        add<TemptGoal>(selector, 4, 0.6, entity::breeding::foodFor(type));
        add<AvoidEntityGoal>(selector, 4, AvoidEntityGoal::PlayersTag{.survivalOnly = true, .onlyWild = true}, 16.0,
                             0.8, 1.33);
        add<CatLieOnBlockGoal>(selector, 5, 1.1, 8);
        add<FollowOwnerGoal>(selector, 6, 1.0, 10.0, 5.0);
        add<CatSitOnBlockGoal>(selector, 7, 0.8);
        add<BreedGoal>(selector, 10, 0.8);
        add<RandomStrollGoal>(selector, 11, 0.8, RandomStrollGoal::AvoidWater{0.00001F});
        add<LookAtPlayerGoal>(selector, 12, 10.0);
        add<LeapAtTargetGoal>(selector, 8, 0.3);
        add<OcelotAttackGoal>(selector, 9);
        add<HatchlingTargetGoal>(selector, 1, false, true);
        add<NearestAttackableEntityGoal>(selector, 1, Names{"rabbit"}, false,
                                         NearestAttackableEntityGoal::kDefaultInterval, TargetGoal::kUnseenMemory,
                                         true);
        return true;
    }
    if (path == "ocelot") {
        add<FloatGoal>(selector, 1);
        add<TemptGoal>(selector, 3, 0.6, entity::breeding::foodFor(type));
        add<AvoidEntityGoal>(selector, 4, AvoidEntityGoal::PlayersTag{.survivalOnly = true, .onlyWild = true}, 16.0,
                             0.8, 1.33);
        add<BreedGoal>(selector, 9, 0.8);
        add<RandomStrollGoal>(selector, 10, 0.8, RandomStrollGoal::AvoidWater{0.00001F});
        add<LookAtPlayerGoal>(selector, 11, 10.0);
        // parity: `Ocelot.registerGoals`, which hunts chickens.
        add<LeapAtTargetGoal>(selector, 7, 0.3);
        add<OcelotAttackGoal>(selector, 8);
        add<NearestAttackableEntityGoal>(selector, 1, Names{"chicken"}, false);
        add<HatchlingTargetGoal>(selector, 1, false);
        return true;
    }
    // parity: `Parrot.registerGoals`.
    if (path == "parrot") {
        add<PanicGoal>(selector, 0, 1.25);
        add<FloatGoal>(selector, 0);
        add<FollowMobGoal>(selector, 3);
        add<LookAtPlayerGoal>(selector, 1, kLookFar);
        add<SitWhenOrderedToGoal>(selector, 2);
        add<FollowOwnerGoal>(selector, 2, 1.0, 5.0, 1.0);
        add<HoverWanderGoal>(selector, 2);
        add<LandOnOwnersShoulderGoal>(selector, 3);
        return true;
    }
    if (path == "polar_bear") {
        add<FloatGoal>(selector, 0);
        add<MeleeAttackGoal>(selector, 1, 1.25, true);
        add<PanicGoal>(selector, 1, 2.0, PanicGoal::Causes::EnvironmentalWhenGrown);
        add<FollowParentGoal>(selector, 4, 1.25);
        add<RandomStrollGoal>(selector, 5, 1.0);
        add<LookAtPlayerGoal>(selector, 6, kLookNear);
        add<RandomLookAroundGoal>(selector, 7);
        add<HurtByTargetGoal>(selector, 1, HurtByTargetGoal::CubCalls{});
        add<PolarBearAttackPlayersGoal>(selector, 2);
        add<AngryAtPlayerGoal>(selector, 3);
        add<NearestAttackableEntityGoal>(selector, 4, Names{"fox"}, NearestAttackableEntityGoal::GrownOnly{});
        add<ResetUniversalAngerTargetGoal>(selector, 5, false);
        return true;
    }
    // parity: `CopperGolemAi`.
    if (path == "copper_golem") {
        // parity: `CopperGolemAi`'s `AnimalPanic`.
        add<PanicGoal>(selector, 0, copperGolems::kPanicSpeed, PanicGoal::Causes::Any, true);
        add<CopperGolemTransportGoal>(selector, 1);
        add<CopperGolemIdleGoal>(selector, 2);
        add<LookAtPlayerSometimesGoal>(selector, 3);
        return true;
    }
    // parity: `SnowGolem.registerGoals`.
    if (path == "snow_golem") {
        add<RangedAttackGoal>(selector, 1, 1.25, kSnowballInterval, kSnowballInterval, kSnowballRange);
        add<RandomStrollGoal>(selector, 2, 1.0, RandomStrollGoal::AvoidWater{0.00001F});
        add<LookAtPlayerGoal>(selector, 3, kLookNear);
        add<RandomLookAroundGoal>(selector, 4);
        add<NearestAttackableEntityGoal>(selector, 1, enemyNames());
        return true;
    }
    if (path == "iron_golem") {
        add<MeleeAttackGoal>(selector, 1, 1.0, true);
        add<MoveTowardsTargetGoal>(selector, 2, 0.9, 32.0);
        add<LookAtPlayerGoal>(selector, 7, kLookNear);
        add<RandomLookAroundGoal>(selector, 8);
        add<HurtByTargetGoal>(selector, 2);
        // parity: `IronGolem` alone is a `NeutralMob`.
        add<AngryAtPlayerGoal>(selector, 3);
        add<ResetUniversalAngerTargetGoal>(selector, 4, false);
        add<DefendVillageTargetGoal>(selector, 1);
        // parity: the golem's list of what counts as a monster, creepers left alone.
        Names monsters = enemyNames();
        monsters.erase("creeper");
        add<NearestAttackableEntityGoal>(selector, 3, std::move(monsters), false, 5);
        add<MoveBackToVillageGoal>(selector, 2);
        add<GolemVillageStrollGoal>(selector, 4);
        add<OfferFlowerGoal>(selector, 5);
        return true;
    }
    return false;
}

bool buildUndead(GoalSelector& selector, std::string_view path) {
    // parity: `Giant` registers no goals at all.
    if (path == "drowned") {
        // parity: `Zombie.registerGoals` with `Drowned.addBehaviourGoals`.
        add<DrownedGoToWaterGoal>(selector, 1);
        add<RangedAttackGoal>(selector, 2, 1.0, 40, 40, 10.0, "trident");
        add<MeleeAttackGoal>(selector, 2, 1.0);
        add<TrampleTurtleEggGoal>(selector, 4);
        add<DrownedGoToBeachGoal>(selector, 5);
        add<DrownedSwimUpGoal>(selector, 6);
        monsterTail(selector, 1.0, std::nullopt);
        add<HurtByTargetGoal>(selector, 1, Names{"drowned"}, true, Names{"zombified_piglin"});
        add<NearestAttackablePlayerGoal>(selector, 2);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"villager", "wandering_trader"}, false);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        add<NearestAttackableEntityGoal>(selector, 3, Names{"axolotl"});
        add<HatchlingTargetGoal>(selector, 5, true);
        return true;
    }
    if (path == "frostbite") {
        // parity: `Zombie.registerGoals` with `Frostbite.addBehaviourGoals`.
        add<TrampleTurtleEggGoal>(selector, 4);
        add<RangedAttackGoal>(selector, 1, 1.0, 20, 40, 16.0, "ice_ball");
        add<MeleeAttackGoal>(selector, 2, 1.0);
        add<RandomStrollGoal>(selector, 3, 1.0);
        add<LookAtPlayerGoal>(selector, 8, kLookFar);
        add<RandomLookAroundGoal>(selector, 8);
        add<HurtByTargetGoal>(selector, 1, Names{}, true, Names{"zombified_piglin"});
        add<NearestAttackablePlayerGoal>(selector, 2);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"villager", "wandering_trader"}, false);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        add<HatchlingTargetGoal>(selector, 5, true);
        return true;
    }
    static const Names kZombies{"zombie", "husk", "zombie_villager"};
    if (kZombies.contains(path)) {
        // parity: `Zombie.registerGoals`, the attack goal included.
        add<TrampleTurtleEggGoal>(selector, 4);
        add<BreakDoorGoal>(selector, 1);
        add<MeleeAttackGoal>(selector, 3, 1.0);
        add<MoveThroughVillageGoal>(selector, 6);
        add<SpearUseGoal>(selector, 2);
        monsterTail(selector);
        add<HurtByTargetGoal>(selector, 1, Names{}, true, Names{"zombified_piglin"});
        add<NearestAttackablePlayerGoal>(selector, 2);
        // parity: `Zombie.addBehaviourGoals` needs to see a golem but not a villager.
        add<NearestAttackableEntityGoal>(selector, 3, Names{"villager", "wandering_trader"}, false);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        add<HatchlingTargetGoal>(selector, 5, true);
        return true;
    }
    if (path == "zombified_piglin") {
        // parity: `ZombifiedPiglin.addBehaviourGoals`.
        add<TrampleTurtleEggGoal>(selector, 4);
        add<BreakDoorGoal>(selector, 1);
        add<SpearUseGoal>(selector, 1);
        add<MeleeAttackGoal>(selector, 2, 1.0);
        monsterTail(selector);
        add<HurtByTargetGoal>(selector, 1, HurtByTargetGoal::Types{}, true);
        add<AngryAtPlayerGoal>(selector, 2);
        add<ResetUniversalAngerTargetGoal>(selector, 3, true);
        return true;
    }
    if (path == "warden") {
        // parity: `Warden.registerGoals` has no target goal: heard anger decides who it walks to.
        add<FloatGoal>(selector, 0);
        add<WardenBusyGoal>(selector, 0);
        add<MeleeAttackGoal>(selector, 4, static_cast<double>(1.2F));
        add<WardenInvestigateGoal>(selector, 5);
        add<WardenSniffGoal>(selector, 6);
        add<WardenIdleGoal>(selector, 7);
        add<AngerTargetGoal>(selector, 1);
        return true;
    }
    static const Names kBrutes{"wither_skeleton", "zoglin", "vindicator", "ravager"};
    if (kBrutes.contains(path)) {
        if (patrollingTypes().contains(path)) {
            addRaiderGoals(selector);
        }
        // parity: neither `ZoglinAi` nor a skeleton swims, so those two sink.
        if (path != "zoglin" && path != "wither_skeleton") {
            add<FloatGoal>(selector, 0);
        }
        // parity: `AbstractSkeleton.meleeGoal` runs at 1.2.
        add<MeleeAttackGoal>(selector, path == "vindicator" ? 5 : 4, path == "wither_skeleton" ? 1.2 : 1.0,
                             path == "ravager");
        if (path == "vindicator") {
            // parity: `Vindicator.registerGoals`.
            add<BreakDoorGoal>(selector, 2);
            add<RaidOpenDoorGoal>(selector, 3);
            add<HoldGroundAttackGoal>(selector, 4);
            add<AvoidEntityGoal>(selector, 1, Names{"creaking"}, 8.0, 1.0, 1.2);
            add<RandomStrollGoal>(selector, 8, 0.6);
            add<LookAtPlayerGoal>(selector, 9, kLookMeet, 1.0F);
            add<LookAtPlayerGoal>(selector, 10, kLookFar, LookAtPlayerGoal::kDefaultProbability,
                                  LookAtPlayerGoal::Mobs{});
        } else if (path == "ravager") {
            // parity: `Ravager.registerGoals`.
            add<RandomStrollGoal>(selector, 5, 0.4, RandomStrollGoal::AvoidWater{});
            add<LookAtPlayerGoal>(selector, 6, kLookNear);
            add<LookAtPlayerGoal>(selector, 10, kLookFar, LookAtPlayerGoal::kDefaultProbability,
                                  LookAtPlayerGoal::Mobs{});
        } else if (path == "zoglin") {
            // parity: `ZoglinAi.initIdleActivity`.
            add<BrainIdleGoal>(selector, 7, 0.4, 8.0);
        } else {
            monsterTail(selector);
        }
        if (path == "vindicator" || path == "ravager") {
            add<HurtByTargetGoal>(selector, 1, raiderNames(), true);
        } else {
            add<HurtByTargetGoal>(selector, 1);
        }
        if (path == "zoglin") {
            // parity: `ZoglinAi.findNearestValidAttackTarget`, the nearest living thing but its own kind and creepers.
            add<JohnnyAttackGoal>(selector, 2, true);
            return true;
        }
        add<NearestAttackablePlayerGoal>(selector, 2);
        if (path != "wither_skeleton") {
            add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem", "villager", "wandering_trader"});
        } else {
            add<RestrictSunGoal>(selector, 2);
            add<FleeSunGoal>(selector, 3, 1.0);
            add<AvoidEntityGoal>(selector, 3, Names{"wolf"}, 6.0, 1.0, 1.2);
            add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
            add<NearestAttackableEntityGoal>(selector, 3, Names{"piglin", "piglin_brute"});
            add<HatchlingTargetGoal>(selector, 3, true);
        }
        if (path == "vindicator") {
            add<JohnnyAttackGoal>(selector, 4);
        }
        return true;
    }
    return false;
}

bool buildMonster(GoalSelector& selector, std::string_view path) {
    // parity: `Shulker.registerGoals`, less the team defence.
    if (path == "shulker") {
        add<LookAtPlayerGoal>(selector, 1, kLookFar, 0.02F);
        add<ShulkerAttackGoal>(selector, 4);
        add<ShulkerPeekGoal>(selector, 7);
        add<RandomLookAroundGoal>(selector, 8);
        add<HurtByTargetGoal>(selector, 1);
        add<ShulkerTargetGoal>(selector, 2);
        add<ShulkerDefenseGoal>(selector, 3);
        return true;
    }
    if (path == "silverfish" || path == "endermite") {
        add<FloatGoal>(selector, 1);
        add<ClimbPowderSnowGoal>(selector, 1);
        if (path == "silverfish") {
            // parity: `Silverfish.registerGoals`, which watches nobody.
            add<SilverfishWakeGoal>(selector, 3);
            add<MeleeAttackGoal>(selector, 4, 1.0);
            add<SilverfishMergeGoal>(selector, 5);
        } else {
            add<MeleeAttackGoal>(selector, 2, 1.0);
            add<RandomStrollGoal>(selector, 3, 1.0, RandomStrollGoal::AvoidWater{});
            add<LookAtPlayerGoal>(selector, 7, kLookFar);
            add<RandomLookAroundGoal>(selector, 8);
        }
        add<HurtByTargetGoal>(selector, 1, Names{}, true);
        add<NearestAttackablePlayerGoal>(selector, 2);
        return true;
    }
    if (path == "spider" || path == "cave_spider") {
        add<FloatGoal>(selector, 1);
        // parity: `Spider.onClimbable`, which is what walks one up a wall.
        add<ClimbWallsGoal>(selector, 2);
        add<LeapAtTargetGoal>(selector, 3, 0.4);
        // parity: `Spider.SpiderAttackGoal`, full speed and after a target out of sight too.
        add<MeleeAttackGoal>(selector, 4, 1.0, true, std::string_view{}, true);
        // parity: `Spider.registerGoals`, which keeps clear of armadillos.
        add<AvoidEntityGoal>(selector, 2, Names{"armadillo"}, 6.0, 1.0, 1.2);
        add<RandomStrollGoal>(selector, 5, 0.8, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 6, kLookFar);
        add<RandomLookAroundGoal>(selector, 6);
        add<HurtByTargetGoal>(selector, 1);
        // parity: `Spider.SpiderTargetGoal`, which needs the light below a half.
        add<NearestAttackablePlayerGoal>(selector, 2, NearestAttackablePlayerGoal::kDefaultInterval, true);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        return true;
    }
    if (path == "enderman") {
        add<FloatGoal>(selector, 0);
        add<EndermanFreezeWhenLookedAtGoal>(selector, 1);
        add<TeleportAwayGoal>(selector, 1);
        add<MeleeAttackGoal>(selector, 2, 1.0);
        monsterTail(selector, 1.0, 0.0F);
        add<EndermanLeaveBlockGoal>(selector, 10);
        add<EndermanTakeBlockGoal>(selector, 11);
        add<EndermanLookForPlayerGoal>(selector, 1);
        add<HurtByTargetGoal>(selector, 2);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"endermite"});
        add<ResetUniversalAngerTargetGoal>(selector, 4, false);
        return true;
    }
    if (path == "creeper") {
        add<FloatGoal>(selector, 1);
        add<SwellGoal>(selector, 2);
        add<AvoidEntityGoal>(selector, 3, Names{"ocelot", "cat"}, 6.0, 1.0, 1.2);
        add<MeleeAttackGoal>(selector, 4, 1.0);
        add<RandomStrollGoal>(selector, 5, 0.8, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 6, kLookFar);
        add<RandomLookAroundGoal>(selector, 6);
        add<NearestAttackablePlayerGoal>(selector, 1);
        add<HurtByTargetGoal>(selector, 2);
        return true;
    }
    static const Names kSkeletons{"skeleton", "stray", "bogged", "parched"};
    if (kSkeletons.contains(path)) {
        // parity: `AbstractSkeleton.reassessWeaponGoal`: the bow goal whenever one is held.
        add<RestrictSunGoal>(selector, 2);
        add<FleeSunGoal>(selector, 3, 1.0);
        add<AvoidEntityGoal>(selector, 3, Names{"wolf"}, 6.0, 1.0, 1.2);
        add<BowAttackGoal>(selector, 4, 1.0, kBowRange);
        add<MeleeAttackGoal>(selector, 4, 1.2, false, "bow");
        add<RandomStrollGoal>(selector, 5, 1.0, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 6, kLookFar);
        add<RandomLookAroundGoal>(selector, 6);
        add<HurtByTargetGoal>(selector, 1);
        add<NearestAttackablePlayerGoal>(selector, 2);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        add<HatchlingTargetGoal>(selector, 3, true);
        return true;
    }
    // parity: `AbstractCubeMob`: turns and hops, three times as often at its target.
    static const Names kCubes{"slime", "magma_cube", "sulfur_cube"};
    if (kCubes.contains(path)) {
        add<HopAboutGoal>(selector, 2);
        // parity: `SulfurCube.addTargetingGoals` adds none.
        if (path == "sulfur_cube") {
            return true;
        }
        add<NearestAttackablePlayerGoal>(selector, 1);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        return true;
    }
    return false;
}

bool buildIllager(GoalSelector& selector, std::string_view path) {
    if (path == "witch") {
        addRaiderGoals(selector);
        add<FloatGoal>(selector, 0);
        add<ThrowPotionGoal>(selector, 2);
        add<RandomStrollGoal>(selector, 2, 1.0, RandomStrollGoal::AvoidWater{});
        add<LookAtPlayerGoal>(selector, 3, kLookFar);
        add<RandomLookAroundGoal>(selector, 3);
        add<HurtByTargetGoal>(selector, 1, raiderNames());
        add<HealRaiderGoal>(selector, 2);
        add<NearestAttackablePlayerGoal>(selector, 3);
        return true;
    }
    if (path == "pillager") {
        addRaiderGoals(selector);
        add<FloatGoal>(selector, 0);
        add<AvoidEntityGoal>(selector, 1, Names{"creaking"}, 8.0, 1.0, 1.2);
        add<HoldGroundAttackGoal>(selector, 2);
        add<CrossbowAttackGoal>(selector, 3, 1.0, kCrossbowRange);
        add<RandomStrollGoal>(selector, 8, 0.6);
        add<LookAtPlayerGoal>(selector, 9, kLookMeet, 1.0F);
        add<LookAtPlayerGoal>(selector, 10, kPillagerLook, LookAtPlayerGoal::kDefaultProbability,
                              LookAtPlayerGoal::Mobs{});
        add<HurtByTargetGoal>(selector, 1, raiderNames(), true);
        add<NearestAttackablePlayerGoal>(selector, 2);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"villager", "wandering_trader"}, false);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"iron_golem"});
        return true;
    }
    if (path == "evoker") {
        addRaiderGoals(selector);
        add<FloatGoal>(selector, 0);
        add<AvoidEntityGoal>(selector, 3, Names{"creaking"}, 8.0, 0.6, 1.0);
        add<CastingSpellGoal>(selector, 1);
        add<AvoidEntityGoal>(selector, 2, AvoidEntityGoal::PlayersTag{.survivalOnly = true}, 8.0, 0.6, 1.0);
        // parity: `Evoker.registerGoals`, the fangs before the vexes.
        add<CastSpellGoal>(selector, 4, CastSpellGoal::Spell::SummonVexes, kSummonCast, kSummonCooldown);
        add<CastSpellGoal>(selector, 5, CastSpellGoal::Spell::Fangs, kFangCast, kFangCooldown);
        add<WololoSpellGoal>(selector, 6);
        add<RandomStrollGoal>(selector, 8, 0.6);
        add<LookAtPlayerGoal>(selector, 9, kLookMeet, 1.0F);
        add<LookAtPlayerGoal>(selector, 10, kLookFar, LookAtPlayerGoal::kDefaultProbability, LookAtPlayerGoal::Mobs{});
        add<HurtByTargetGoal>(selector, 1, raiderNames(), true);
        add<NearestAttackablePlayerGoal>(selector, 2, NearestAttackablePlayerGoal::kDefaultInterval, false,
                                         kIllagerMemory);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"villager", "wandering_trader", "iron_golem"}, false,
                                         NearestAttackableEntityGoal::kDefaultInterval, kIllagerMemory);
        return true;
    }
    if (path == "illusioner") {
        addRaiderGoals(selector);
        add<FloatGoal>(selector, 0);
        add<AvoidEntityGoal>(selector, 3, Names{"creaking"}, 8.0, 1.0, 1.2);
        add<CastingSpellGoal>(selector, 1);
        add<CastSpellGoal>(selector, 4, CastSpellGoal::Spell::Mirror, kBlindCast, kMirrorCooldown);
        add<CastSpellGoal>(selector, 5, CastSpellGoal::Spell::Blindness, kBlindCast, kBlindCooldown);
        // parity: `RangedBowAttackGoal(this, 0.5, 20, 15.0F)`.
        add<BowAttackGoal>(selector, 6, 0.5, kBowRange, kIllusionerBowInterval);
        add<RandomStrollGoal>(selector, 8, 0.6);
        add<LookAtPlayerGoal>(selector, 9, kLookMeet, 1.0F);
        add<LookAtPlayerGoal>(selector, 10, kLookFar, LookAtPlayerGoal::kDefaultProbability, LookAtPlayerGoal::Mobs{});
        add<HurtByTargetGoal>(selector, 1, raiderNames(), true);
        add<NearestAttackablePlayerGoal>(selector, 2, NearestAttackablePlayerGoal::kDefaultInterval, false,
                                         kIllagerMemory);
        add<NearestAttackableEntityGoal>(selector, 3, Names{"villager", "wandering_trader", "iron_golem"}, false,
                                         NearestAttackableEntityGoal::kDefaultInterval, kIllagerMemory);
        return true;
    }
    return false;
}

bool buildFlier(GoalSelector& selector, std::string_view path) {
    // parity: `HappyGhast.registerGoals` for a grown one, and its brain's idling for a young one.
    if (path == "happy_ghast") {
        add<FloatGoal>(selector, 3);
        add<GhastlingGoal>(selector, 3);
        add<HappyGhastTemptGoal>(selector, 4);
        add<GhastFloatGoal>(selector, 5, 16);
        add<GhastLookGoal>(selector, 7);
        return true;
    }
    // parity: `Ghast.registerGoals`.
    if (path == "ghast") {
        add<GhastFloatGoal>(selector, 5);
        add<GhastLookGoal>(selector, 7);
        add<FireballAttackGoal>(selector, 7);
        add<NearestAttackablePlayerGoal>(selector, 1);
        return true;
    }
    // parity: `Blaze.registerGoals`, walking with its own slow fall.
    if (path == "blaze") {
        add<BlazeAttackGoal>(selector, 4);
        add<MoveTowardsRestrictionGoal>(selector, 5, 1.0);
        add<RandomStrollGoal>(selector, 7, 1.0, RandomStrollGoal::AvoidWater{0.0F});
        add<LookAtPlayerGoal>(selector, 8, kLookFar);
        add<RandomLookAroundGoal>(selector, 8);
        add<HurtByTargetGoal>(selector, 1, Names{}, true);
        add<NearestAttackablePlayerGoal>(selector, 2);
        return true;
    }
    if (path == "phantom") {
        add<PhantomStrategyGoal>(selector, 1);
        add<PhantomSweepGoal>(selector, 2);
        add<PhantomCircleGoal>(selector, 3);
        add<PhantomTargetGoal>(selector, 1);
        return true;
    }
    // parity: `Vex.registerGoals`, less copying its owner's target.
    if (path == "vex") {
        add<FloatGoal>(selector, 0);
        add<VexChargeGoal>(selector, 4);
        add<VexRandomMoveGoal>(selector, 8);
        add<LookAtPlayerGoal>(selector, 9, kLookMeet, 1.0F);
        add<LookAtPlayerGoal>(selector, 10, kLookFar, LookAtPlayerGoal::kDefaultProbability, LookAtPlayerGoal::Mobs{});
        add<HurtByTargetGoal>(selector, 1, raiderNames(), true);
        add<CopyOwnerTargetGoal>(selector, 2);
        add<NearestAttackablePlayerGoal>(selector, 3);
        return true;
    }
    // parity: `WitherBoss.registerGoals`.
    if (path == "wither") {
        add<WitherDoNothingGoal>(selector, 0);
        add<RangedAttackGoal>(selector, 2, 1.0, kWitherShotInterval, kWitherShotInterval, kWitherRange);
        add<HoverWanderGoal>(selector, 5);
        add<LookAtPlayerGoal>(selector, 6, kLookFar);
        add<RandomLookAroundGoal>(selector, 7);
        add<HurtByTargetGoal>(selector, 1);
        add<WitherTargetGoal>(selector, 2);
        return true;
    }
    // parity: `Bat.customServerAiStep`, which is all a bat does.
    if (path == "bat") {
        add<BatFlightGoal>(selector, 0);
        return true;
    }
    if (path == "bee") {
        beeGoals::registerGoals(selector);
        return true;
    }
    return false;
}

} // namespace

} // namespace basalt::server::runtime::entity::ai
