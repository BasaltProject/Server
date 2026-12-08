#include "HappyGhastTick.hpp"

#include <basalt/server/runtime/EntityPushSystem.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/MobTickSystem.hpp>
#include <basalt/server/runtime/config/MobsConfig.hpp>
#include <basalt/server/runtime/entity/Bees.hpp>
#include <basalt/server/runtime/entity/Boats.hpp>
#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/Camels.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/FlyingMovement.hpp>
#include <basalt/server/runtime/entity/Horses.hpp>
#include <basalt/server/runtime/entity/MobCategory.hpp>
#include <basalt/server/runtime/entity/MobRules.hpp>
#include <basalt/server/runtime/entity/PathFinder.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/Shulkers.hpp>
#include <basalt/server/runtime/entity/SulfurCubes.hpp>
#include <basalt/server/runtime/entity/WanderingTraderLifetime.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/brain/BrainState.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/SkeletonHorseTrap.hpp>
#include <basalt/server/runtime/world/SpawnPlacementRules.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace basalt::server::runtime {
namespace {

using entity::ServerEntity;
using player::PlayerSession;
using wire::protocol::play::Gamemode;

constexpr double kSpiderPassengerY = 0.765;
constexpr double kAbstractSkeletonVehicleY = 0.7;
constexpr double kWitherSkeletonVehicleY = 0.875;

double passengerAttachment(const ServerEntity& vehicle) {
    if (entity::boats::isBoat(vehicle.type())) {
        return entity::boats::rideHeight(vehicle);
    }
    return vehicle.type().path() == "spider" ? kSpiderPassengerY : vehicle.height();
}

double vehicleAttachment(const ServerEntity& passenger) {
    const std::string_view path = passenger.type().path();
    if (path == "bogged" || path == "parched" || path == "skeleton" || path == "stray") {
        return kAbstractSkeletonVehicleY;
    }
    return path == "wither_skeleton" ? kWitherSkeletonVehicleY : 0.0;
}

} // namespace

namespace entityRiding {

void position(const ServerEntity& vehicle, ServerEntity& passenger) {
    passenger.x = vehicle.x;
    passenger.y = vehicle.y + passengerAttachment(vehicle) - vehicleAttachment(passenger);
    passenger.z = vehicle.z;
}

} // namespace entityRiding

bool MobTickSystem::hasActiveVehicle(world::LoadedWorld& world, ServerEntity& entity) {
    if (!entity.vehicleId.has_value()) {
        return false;
    }
    ServerEntity* vehicle = world.state().entity(*entity.vehicleId);
    if (vehicle != nullptr && !vehicle->removed &&
        std::ranges::find(vehicle->passengerIds, entity.entityId()) != vehicle->passengerIds.end()) {
        return true;
    }
    if (vehicle != nullptr) {
        std::erase(vehicle->passengerIds, entity.entityId());
    }
    entity.vehicleId.reset();
    return false;
}

void MobTickSystem::tickTree(world::LoadedWorld& world, ServerEntity& root, const std::vector<PlayerSession*>& watchers,
                             const std::vector<entity::ai::PlayerView>& views, const std::vector<ServerEntity*>& living,
                             random::RandomSource& random) {
    const std::array<double, 5> from{root.x, root.y, root.z, static_cast<double>(root.yaw),
                                     static_cast<double>(root.pitch)};
    tickMob(world, root, watchers, views, living, random);
    if (moveCheck_ && (root.x != from[0] || root.y != from[1] || root.z != from[2]) && !moveCheck_(world, root, from)) {
        root.x = from[0];
        root.y = from[1];
        root.z = from[2];
    }
    if (root.passengerIds.empty()) {
        return;
    }
    std::set<std::int32_t> visited{root.entityId()};
    tickPassengers(world, root, watchers, views, living, random, visited);
}

void MobTickSystem::tickPassengers(world::LoadedWorld& world, ServerEntity& vehicle,
                                   const std::vector<PlayerSession*>& watchers,
                                   const std::vector<entity::ai::PlayerView>& views,
                                   const std::vector<ServerEntity*>& living, random::RandomSource& random,
                                   std::set<std::int32_t>& visited) {
    const std::vector<std::int32_t> passengerIds = vehicle.passengerIds;
    for (const std::int32_t passengerId : passengerIds) {
        const PlayerSession* player = nullptr;
        for (const PlayerSession* candidate : watchers) {
            if (candidate->entityId() == passengerId) {
                player = candidate;
                break;
            }
        }
        if (player != nullptr) {
            if (!player->vehicleId.has_value() || *player->vehicleId != vehicle.entityId()) {
                std::erase(vehicle.passengerIds, passengerId);
            }
            continue;
        }
        ServerEntity* passenger = world.state().entity(passengerId);
        if (passenger == nullptr || passenger->removed || !passenger->vehicleId.has_value() ||
            *passenger->vehicleId != vehicle.entityId() || !visited.insert(passengerId).second) {
            std::erase(vehicle.passengerIds, passengerId);
            if (passenger != nullptr && passenger->vehicleId.has_value() &&
                *passenger->vehicleId == vehicle.entityId()) {
                passenger->vehicleId.reset();
            }
            continue;
        }
        passenger->velocityX = 0.0;
        passenger->velocityY = 0.0;
        passenger->velocityZ = 0.0;
        if (entity::mobs::isMob(passenger->type())) {
            tickMob(world, *passenger, watchers, views, living, random);
        }
        entityRiding::position(vehicle, *passenger);
        tickPassengers(world, *passenger, watchers, views, living, random, visited);
    }
}

bool MobTickSystem::dormant(const world::LoadedWorld& world, const ServerEntity& entity,
                            const std::vector<PlayerSession*>& watchers) {
    const config::MobSettings& mobs = world.mobSettings();
    if (!mobs.activationEnabled || entity.dying || entity.removed || !entity.onGround || entity.fireTicks > 0 ||
        entity.targetId.has_value() || entity.vehicleId.has_value() || !entity.passengerIds.empty() ||
        entity.leashHolderId.has_value() || entity.leashHolderUuid.has_value() || entity.leashKnotAt.has_value() ||
        entity.noAi) {
        return false;
    }
    constexpr std::uint32_t kAlwaysActive =
        entity::traits::kWarden | entity::traits::kPufferfish | entity::traits::kSulfurCube | entity::traits::kCreaking;
    if (entity.tickKinds() != 0 || (entity.typeTraits() & kAlwaysActive) != 0) {
        return false;
    }
    const auto category = static_cast<entity::MobCategory>(entity.mobCategoryIndex());
    const std::int32_t range = category == entity::MobCategory::Monster ? mobs.activationMonsterRange
                               : category == entity::MobCategory::Misc  ? mobs.activationMiscRange
                                                                        : mobs.activationAnimalRange;
    const double rangeSquared = static_cast<double>(range) * static_cast<double>(range);
    for (const PlayerSession* player : watchers) {
        const double dx = player->x - entity.x;
        const double dy = player->y - entity.y;
        const double dz = player->z - entity.z;
        if ((dx * dx) + (dy * dy) + (dz * dz) <= rangeSquared) {
            return false;
        }
    }
    const auto interval = static_cast<std::int64_t>(mobs.activationInactiveInterval);
    return (static_cast<std::int64_t>(entity.tickCount) + entity.entityId()) % interval != 0;
}

void MobTickSystem::tickMob(world::LoadedWorld& world, ServerEntity& entity,
                            const std::vector<PlayerSession*>& watchers,
                            const std::vector<entity::ai::PlayerView>& views, const std::vector<ServerEntity*>& living,
                            random::RandomSource& random) {
    if (dormant(world, entity, watchers)) {
        entity.idleTicks++;
        entity.tickCount++;
        despawnCheck(world, entity, watchers, random);
        return;
    }
    entity.idleTicks++;
    entity.tickCount++;
    if (entity.tuning != nullptr && entity.tuning->ridable == true && !entity.passengerIds.empty()) {
        const bool wet = entity.tuning->ridableInWater != true && entity::ai::inWater(world.state(), entity);
        const bool tooHigh = entity.tuning->ridableMaxY.has_value() && entity.y > *entity.tuning->ridableMaxY;
        if (wet || tooHigh) {
            for (const PlayerSession* player : watchers) {
                if (player->vehicleId == entity.entityId() && player->connection().dismount) {
                    player->connection().dismount();
                }
            }
        }
    }
    // parity: `Entity.baseTick`, the boarding cooldown a dismount leaves.
    if (entity.boardingCooldown > 0) {
        --entity.boardingCooldown;
    }
    pushes_->pushByFluid(world, entity);
    // parity: `Entity.baseTick` ends in `Leashable.tickLeash`, before the mob's own `aiStep`.
    actions_->tickLeash(world, entity);
    if (entity.removed) {
        return;
    }
    entity::entityCombat::tick(entity);
    actions_->tickAmbientSound(world, entity, random);
    // parity: `LivingEntity.tick`.
    if (entity.arrowCount > 0) {
        if (entity.removeArrowTime <= 0) {
            entity.removeArrowTime = 20 * (30 - entity.arrowCount);
        }
        if (--entity.removeArrowTime <= 0) {
            --entity.arrowCount;
        }
    }
    if (entity.activeSlot >= 0) {
        ++entity.activeUsed;
        if (--entity.activeTicks <= 0) {
            entity.activeSlot = -1;
            entity.activeTicks = 0;
            entity.activeUsed = 0;
        }
    }
    if (entity.stingerCount > 0) {
        if (entity.removeStingerTime <= 0) {
            entity.removeStingerTime = 20 * (30 - entity.stingerCount);
        }
        if (--entity.removeStingerTime <= 0) {
            --entity.stingerCount;
        }
    }
    if ((entity.typeTraits() & entity::traits::kWarden) != 0) {
        actions_->tickWarden(world, watchers, entity);
        if (entity.removed) {
            return;
        }
    }
    if ((entity.tickKinds() & entity::kinds::kCopperGolem) != 0) {
        actions_->tickCopperGolem(world, entity, random);
        if (entity.removed) {
            return;
        }
    }
    if ((entity.tickKinds() & entity::kinds::kChicken) != 0) {
        actions_->tickChicken(world, entity, random);
    }
    const world::WorldBorder& border = world.border();
    const double half = border.size() / 2.0;
    entity.pathBorder = std::array<double, 4>{border.centerX() - half, border.centerZ() - half, border.centerX() + half,
                                              border.centerZ() + half};
    // parity: `Frog.FrogNavigation` makes its node evaluator prefer shallow water.
    if (entity.type().path() == "frog") {
        const std::int32_t seaLevel = world.declaration().type == config::WorldType::Flat
                                          ? -63
                                          : config::dimensionFacts(world.declaration().dimension).seaLevel;
        entity.pathShallowBelow = seaLevel - 10;
    }
    const std::string& level = world.difficulty();
    entity.pathFallLimit = entity::pathFinder::maxFallDistance(entity, level == "peaceful" ? 0
                                                                       : level == "easy"   ? 1
                                                                       : level == "hard"   ? 3
                                                                                           : 2);
    // parity: `Creeper.tick`, the fuse running back down.
    if (entity.swellDirection < 0 && entity.swell > 0) {
        entity.swell--;
    }
    if (entity.lastTickPosition.has_value()) {
        entity.knownSpeed = {entity.x - (*entity.lastTickPosition)[0], entity.y - (*entity.lastTickPosition)[1],
                             entity.z - (*entity.lastTickPosition)[2]};
    }
    entity.lastTickPosition = std::array<double, 3>{entity.x, entity.y, entity.z};
    if (entity.type().path() == "happy_ghast") {
        happyGhast::tick(world, entity, views);
    }
    if (entity.healCooldown > 0) {
        entity.healCooldown--;
    }
    if (entity.damageMemoryTicks > 0) {
        entity.damageMemoryTicks--;
    }
    if (entity.panicTicks > 0) {
        entity.panicTicks--;
    }
    if ((entity.tickKinds() & entity::kinds::kVex) != 0) {
        actions_->tickVexLife(watchers, entity);
    }
    actions_->tickFire(world, watchers, entity, random);
    actions_->tickMobEffects(world, watchers, entity);
    actions_->tickBreath(world, watchers, entity, random);
    if ((entity.tickKinds() & entity::kinds::kRavager) != 0) {
        actions_->tickRavager(world, watchers, entity);
    }
    if (actions_->tickConversion(world, watchers, entity)) {
        return;
    }
    // parity: `SnowGolem.aiStep` is the living entity's own turn.
    if ((entity.tickKinds() & entity::kinds::kSnowGolem) != 0) {
        actions_->trailSnow(world, entity);
    }
    if ((entity.tickKinds() & entity::kinds::kSkeletonHorse) != 0 && entity.skeletonTrap) {
        const double rangeSquared = world::skeletonHorseTrap::kPlayerRange * world::skeletonHorseTrap::kPlayerRange;
        bool nearbyAlivePlayer = false;
        if (!entity.noAi) {
            for (const PlayerSession* player : watchers) {
                if (player->dead || player->gamemode == Gamemode::Spectator) {
                    continue;
                }
                const double dx = player->x - entity.x;
                const double dy = player->y - entity.y;
                const double dz = player->z - entity.z;
                if ((dx * dx) + (dy * dy) + (dz * dz) <= rangeSquared) {
                    nearbyAlivePlayer = true;
                    break;
                }
            }
        }
        if (nearbyAlivePlayer) {
            actions_->activateSkeletonTrap(world, entity, random);
        }
        world::skeletonHorseTrap::tickLifetime(entity);
        if (entity.removed) {
            return;
        }
    }
    // parity: a saddled mount a player steers moves by that player's client, not by its own goals.
    const bool steered = (entity.tickKinds() & entity::kinds::kHorse) != 0 && entity::horses::saddled(entity) &&
                         !entity.passengerIds.empty() &&
                         std::ranges::any_of(watchers, [&entity](const PlayerSession* player) {
                             return player->entityId() == entity.passengerIds.front();
                         });
    const PlayerSession* driver = nullptr;
    if (entity.tuning != nullptr && entity.tuning->controllable == true && !entity.passengerIds.empty() &&
        !entity::flyers::flies(entity.type())) {
        const auto found = std::ranges::find_if(watchers, [&entity](const PlayerSession* player) {
            return player->entityId() == entity.passengerIds.front();
        });
        driver = found == watchers.end() ? nullptr : *found;
    }
    if (driver != nullptr) {
        actions_->tickRidden(world, entity, *driver);
    } else if (entity.noAi && entity.brainState != nullptr && entity.brainState->takeDrive()) {
        actions_->tickBrainOnly(world, entity, views, living, random);
    } else if (!entity.noAi && !steered) {
        const std::optional<std::int32_t> targeted = entity.targetId;
        actions_->tickMobAi(world, entity, views, living, random);
        if (entity.targetId != targeted) {
            actions_->retarget(world, entity, targeted);
        }
        if ((entity.tickKinds() & entity::kinds::kDolphin) != 0) {
            actions_->dolphinPicksUp(world, entity);
        }
        // parity: `SulfurCube.canPickUpLoot` is whether its body is empty, whatever the loot flag says.
        if (entity.canPickUpLoot || entity::sulfurCubes::isSulfurCube(entity)) {
            actions_->mobPicksUpLoot(world, entity);
        }
        entity::breeding::tick(entity);
    }
    if ((entity.tickKinds() & entity::kinds::kHorse) != 0) {
        actions_->tickHorse(world, entity, random);
    }
    if (steered && (entity.tickKinds() & entity::kinds::kCamel) != 0) {
        for (const PlayerSession* rider : watchers) {
            if (rider->entityId() == entity.passengerIds.front()) {
                actions_->camelRidden(world, entity, *rider);
            }
        }
    }
    // parity: `Bee.customServerAiStep` and the rest of `Bee.aiStep`, after the goals.
    if ((entity.tickKinds() & entity::kinds::kBee) != 0) {
        actions_->tickBee(world, watchers, entity, random);
    }
    if ((entity.tickKinds() & entity::kinds::kZombifiedPiglin) != 0) {
        actions_->tickZombifiedPiglin(world, entity, random);
    }
    if ((entity.tickKinds() & entity::kinds::kNeutralMob) != 0) {
        actions_->tickNeutralMob(world, entity, random);
    }
    if ((entity.tickKinds() & entity::kinds::kParrot) != 0) {
        actions_->tickParrot(world, entity);
    }
    if ((entity.typeTraits() & entity::traits::kSulfurCube) != 0) {
        actions_->tickSulfurCube(world, entity);
        if (entity.removed) {
            return;
        }
    }
    // parity: `Pufferfish.tick` and `aiStep`.
    if ((entity.typeTraits() & entity::traits::kPufferfish) != 0) {
        actions_->tickPufferfish(world, watchers, entity, living);
    }
    // parity: `LivingEntity.aiStep`'s `pushEntities`, after the travel.
    pushes_->pushByMob(world, entity);
    actions_->emitMovement(world, entity);
    if (entity.removed) {
        return;
    }
    // parity: `Shulker.tick`, after the living entity's own turn.
    if ((entity.tickKinds() & entity::kinds::kShulker) != 0) {
        actions_->tickShulker(world, watchers, living, entity, random);
    }
    if ((entity.tickKinds() & entity::kinds::kTrader) != 0) {
        std::set<std::int32_t> playerIds;
        for (const PlayerSession* player : watchers) {
            playerIds.insert(player->entityId());
        }
        entity::wanderingTraderLifetime::tick(entity, living, playerIds);
        if (entity.removed) {
            return;
        }
    }
    despawnCheck(world, entity, watchers, random);
}

void MobTickSystem::despawnCheck(world::LoadedWorld& world, ServerEntity& entity,
                                 const std::vector<PlayerSession*>& watchers, random::RandomSource& random) {
    // parity: `Mob.checkDespawn` discards what peaceful difficulty forbids, persistent or not.
    if (world.difficulty() == "peaceful" && !world::spawnPlacements::isAllowedInPeaceful(entity.type())) {
        entity.removed = true;
        return;
    }
    const auto category = static_cast<entity::MobCategory>(entity.mobCategoryIndex());
    const config::MobSettings& mobs = world.mobSettings();
    const auto categoryAt = static_cast<std::size_t>(category);
    entity::mobDespawn::Ranges ranges;
    ranges.idleTicks = mobs.despawnIdleTicks;
    ranges.randomOdds = mobs.despawnRandomOdds;
    if (categoryAt < config::kMobCategoryCount) {
        ranges.soft = mobs.despawn[categoryAt].softRange;
        ranges.hard = mobs.despawn[categoryAt].hardRange;
    } else {
        ranges.hard = entity::mobCategoryFacts(category).despawnDistance;
    }
    if (const config::MobOverride* tweak = entity.tuning.get(); tweak != nullptr) {
        ranges.soft = tweak->despawnSoftRange.value_or(static_cast<std::int32_t>(ranges.soft));
        ranges.hard = tweak->despawnHardRange.value_or(static_cast<std::int32_t>(ranges.hard));
    }
    std::optional<double> nearest;
    for (const PlayerSession* player : watchers) {
        const double distance = mobs.despawnCylinder
                                    ? std::hypot(player->x - entity.x, player->z - entity.z)
                                    : std::hypot(entity.x - player->x, entity.y - player->y, entity.z - player->z);
        if (!nearest.has_value() || distance < *nearest) {
            nearest = distance;
        }
    }
    if (entity::mobDespawn::shouldDespawn(entity, category, ranges, nearest, random)) {
        entity.removed = true;
    }
}

} // namespace basalt::server::runtime
