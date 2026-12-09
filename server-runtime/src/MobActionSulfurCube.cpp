#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/BlockChangeBroadcaster.hpp>
#include <basalt/server/runtime/ExplosionSystem.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/MobOverrides.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/SulfurCubes.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/plugins/HookEvents.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/Explosions.hpp>
#include <basalt/server/runtime/world/GameRules.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/Redstone.hpp>
#include <basalt/server/runtime/world/ScheduledBlocks.hpp>
#include <basalt/server/runtime/world/Vibrations.hpp>
#include <basalt/wire/protocol/play/EntityPackets.hpp>

#include <cmath>

namespace basalt::server::runtime {

using entity::ServerEntity;
using server::world::loot::ItemStack;
namespace equipment = entity::mobEquipment;
namespace cubes = entity::sulfurCubes;

namespace {

constexpr std::string_view kExplosiveTag = "minecraft:sulfur_cube_archetype/explosive";
constexpr std::string_view kSoundPrimed = "entity.tnt.primed";
constexpr double kExplosionLift = 0.0625;
constexpr std::string_view kColdTag = "minecraft:sulfur_cube_archetype/cold";
constexpr std::int32_t kFrostRadius = 3;

} // namespace

void MobActionSystem::refreshSulfurBody(ServerEntity& cube) {
    entity::mobMisc::State& misc = entity::mobMisc::of(cube);
    const std::optional<server::world::loot::ItemStack> body = equipment::get(cube, equipment::Slot::Body);
    misc.sulfurBody = body.has_value();
    misc.sulfurExplosive = body.has_value() && itemTagged(kExplosiveTag, body->item);
}

bool MobActionSystem::pluginSulfurCanExplode(ServerEntity& cube) {
    if (!cubes::isSulfurCube(cube)) {
        return false;
    }
    refreshSulfurBody(cube);
    return cubes::canExplode(cube);
}

bool MobActionSystem::pluginSulfurPrime(ServerEntity& cube, bool imminent) {
    world::LoadedWorld* world = worldOf(cube);
    if (world == nullptr || !pluginSulfurCanExplode(cube) || !world->gameRules().get(world::gameRules::kTntExplodes)) {
        return false;
    }
    random::RandomSource random = freshRandom();
    return cubes::prime(cube, imminent, random);
}

void MobActionSystem::frostAround(world::LoadedWorld& world, const ServerEntity& cube) {
    static const std::int32_t water = server::registry::blocks::named("water")->stateId;
    static const std::int32_t ice = server::registry::blocks::named("frosted_ice")->stateId;
    random::RandomSource random = freshRandom();
    const auto y = static_cast<std::int32_t>(std::floor(cube.y)) - 1;
    const auto centreX = static_cast<std::int32_t>(std::floor(cube.x));
    const auto centreZ = static_cast<std::int32_t>(std::floor(cube.z));
    for (std::int32_t x = centreX - kFrostRadius; x <= centreX + kFrostRadius; ++x) {
        for (std::int32_t z = centreZ - kFrostRadius; z <= centreZ + kFrostRadius; ++z) {
            const double dx = x + 0.5 - cube.x;
            const double dz = z + 0.5 - cube.z;
            const std::optional<std::int32_t> below = world.state().blockState(x, y, z);
            const std::optional<std::int32_t> above = world.state().blockState(x, y + 1, z);
            if ((dx * dx) + (dz * dz) >= kFrostRadius * kFrostRadius || below != water || !above.has_value() ||
                !server::registry::blocks::isAir(*above) || !world.state().setBlockState(x, y, z, ice)) {
                continue;
            }
            world::scheduledBlocks::scheduleFrostedIce(world.state(), x, y, z, random);
            broadcaster_->announceBlock(watchersOf(world), world::BlockChange{.x = x, .y = y, .z = z, .stateId = ice});
            world::vibrations::emit(world.state(), "block_place", x + 0.5, y + 0.5, z + 0.5, world.gameTime(),
                                    {.entity = cube.uuid()});
        }
    }
}

void MobActionSystem::tickSulfurCube(world::LoadedWorld& world, ServerEntity& cube) {
    if (cube.removed || cube.dying) {
        return;
    }
    refreshSulfurBody(cube);
    entity::mobMisc::State& misc = entity::mobMisc::of(cube);
    const bool hasBody = equipment::get(cube, equipment::Slot::Body).has_value();
    if (misc.sulfurHadBody && !hasBody) {
        misc.sulfurPickupTimer = 100;
    }
    misc.sulfurHadBody = hasBody;
    if (misc.sulfurPickupTimer > 0) {
        --misc.sulfurPickupTimer;
    }
    // parity: the cold archetype's `ReplaceDisk`, each block it moves onto while on the ground.
    const std::optional<server::world::loot::ItemStack> held = equipment::get(cube, equipment::Slot::Body);
    if (!held.has_value() || !itemTagged(kColdTag, held->item)) {
        misc.sulfurFrostedAt.reset();
    } else if (cube.onGround && !cube.vehicleId.has_value()) {
        const std::array<std::int32_t, 3> at{static_cast<std::int32_t>(std::floor(cube.x)),
                                             static_cast<std::int32_t>(std::floor(cube.y)),
                                             static_cast<std::int32_t>(std::floor(cube.z))};
        if (misc.sulfurFrostedAt != at && world.gameRules().get(world::gameRules::kMobGriefing)) {
            misc.sulfurFrostedAt = at;
            frostAround(world, cube);
        }
    }
    // parity: `SulfurCube.primeTime`, which never lights a fuse while `tnt_explodes` is off.
    if (cube.fuse >= 0 && !world.gameRules().get(world::gameRules::kTntExplodes)) {
        cube.fuse = -1;
        if (cube.sourceNbt.has_value()) {
            cube.sourceNbt->putBoolean("Invulnerable", false);
            ++cube.sourceNbtVersion;
        }
    }
    // parity: `SulfurCube.tickFuse`.
    if (cube.fuse > 0) {
        --cube.fuse;
    }
    if (cube.fuse >= 0 && !misc.sulfurFuseSounded) {
        misc.sulfurFuseSounded = true;
        makeSound(world, cube, kSoundPrimed, 1.0F);
    } else if (cube.fuse < 0) {
        misc.sulfurFuseSounded = false;
    }
    if (misc.sulfurExplosive && cube.fuse == 0) {
        cube.removed = true;
        if (world.gameRules().get(world::gameRules::kTntExplodes)) {
            const bool griefing =
                entity::mobOverrides::griefing(cube, world.gameRules().get(world::gameRules::kMobGriefing));
            const world::explosions::Spares sparing = [griefing](world::WorldState&, std::int32_t, std::int32_t,
                                                                 std::int32_t, std::int32_t) { return !griefing; };
            explosions_->blowUp(world, watchersOf(world), cube.x, cube.y + kExplosionLift, cube.z,
                                static_cast<float>(cubes::kExplosionPower), "tnt", cube.entityId(), sparing, {}, false);
        }
        return;
    }
    // parity: `SulfurCube.primeWhenOnPoweredPosition`.
    if (cubes::canExplode(cube)) {
        const auto x = static_cast<std::int32_t>(std::floor(cube.x));
        const auto y = static_cast<std::int32_t>(std::floor(cube.y));
        const auto z = static_cast<std::int32_t>(std::floor(cube.z));
        if (world::redstone::bestNeighbourSignal(world.state(), world.name(), x, y, z) > 0) {
            static_cast<void>(pluginSulfurPrime(cube, false));
        }
    }
}

bool MobActionSystem::boostSteerable(ServerEntity& vehicle, std::string_view item) {
    const std::string_view path = vehicle.type().path();
    if (!((path == "pig" && item == "carrot_on_a_stick") ||
          (path == "strider" && item == "warped_fungus_on_a_stick"))) {
        return false;
    }
    entity::mobMisc::State& misc = entity::mobMisc::of(vehicle);
    if (misc.boosting) {
        return false;
    }
    // parity: `ItemBasedSteering.boost`.
    random::RandomSource random = freshRandom();
    misc.boosting = true;
    misc.boostTime = 0;
    misc.boostTotal = random.nextInt(561) + 140;
    return true;
}

void MobActionSystem::layTurtleEgg(ServerEntity& turtle, std::int32_t x, std::int32_t y, std::int32_t z,
                                   std::int32_t eggs) {
    world::LoadedWorld* world = worldOf(turtle);
    const server::registry::BlockState* egg = server::registry::blocks::named("turtle_egg");
    if (world == nullptr || egg == nullptr) {
        return;
    }
    const std::optional<std::int32_t> placed =
        server::registry::blockStateDefinitions::stateIdOf(egg->block, {{"eggs", std::to_string(eggs)}}, egg->stateId);
    const std::optional<std::int32_t> before = world->state().blockState(x, y, z);
    if (!placed.has_value() || !before.has_value()) {
        return;
    }
    random::RandomSource random = freshRandom();
    // parity: `TurtleLayEggGoal.tick`.
    const float pitch = 0.9F + (random.nextFloat() * 0.2F);
    if (!turtle.sourceNbt.has_value() || !turtle.sourceNbt->getBoolean("Silent")) {
        playSound(*world, turtle, "entity.turtle.lay_egg", 0.3F, pitch, wire::protocol::play::SoundSource::Blocks);
    }
    if (plugins::hookEvents::changeBlockAllowed(world->events(), world->name(), turtle, x, y, z, *before, *placed,
                                                "lay_egg") &&
        world->state().setBlockState(x, y, z, *placed)) {
        broadcaster_->announceBlock(watchersOf(*world), world::BlockChange{.x = x, .y = y, .z = z, .stateId = *placed});
    }
}

MobActionSystem::SulfurUse MobActionSystem::useOnSulfurCube(ServerEntity& cube, const ItemStack& held) {
    world::LoadedWorld* world = worldOf(cube);
    if (world == nullptr || !cubes::isSulfurCube(cube) || cube.age < 0 || cubes::primed(cube)) {
        return SulfurUse::Pass;
    }
    const std::string_view item = held.item.path();
    // parity: `SulfurCube.mobInteract`, flint and steel or a fire charge lights a cube that can blow.
    if ((item == "flint_and_steel" || item == "fire_charge") && pluginSulfurCanExplode(cube)) {
        if (!pluginSulfurPrime(cube, false)) {
            return SulfurUse::Pass;
        }
        return item == "flint_and_steel" ? SulfurUse::Wear : SulfurUse::Consume;
    }
    if (item == "shears" || !itemTagged("minecraft:sulfur_cube_swallowable", held.item)) {
        return SulfurUse::Pass;
    }
    // parity: `SulfurCube.equipItem`, the old swallowed item spat out unless it is the same one.
    const std::optional<ItemStack> old = equipment::get(cube, equipment::Slot::Body);
    if (old.has_value()) {
        if (old->item == held.item) {
            return SulfurUse::Pass;
        }
        world->state().spawnItem(world::DroppedItem{.entityId = players_->allocateEntityId(),
                                                    .uuid = wire::common::Uuid::random(),
                                                    .item = old->item,
                                                    .count = old->count,
                                                    .x = cube.x,
                                                    .y = cube.y + (cube.height() * 0.5),
                                                    .z = cube.z,
                                                    .pickupDelay = world::kSpawnedPickupDelay,
                                                    .components = old->components});
    }
    ItemStack one = held;
    one.count = 1;
    equipment::set(cube, equipment::Slot::Body, one, true);
    equipmentChanged(cube, static_cast<std::uint8_t>(equipment::Slot::Body));
    refreshSulfurBody(cube);
    return SulfurUse::Consume;
}

void MobActionSystem::sulfurSwallows(world::LoadedWorld& world, ServerEntity& cube) {
    entity::mobMisc::State& misc = entity::mobMisc::of(cube);
    if (cube.dying || cube.removed || cube.age < 0 || misc.sulfurPickupTimer > 0 ||
        equipment::get(cube, equipment::Slot::Body).has_value() ||
        !entity::mobOverrides::griefing(cube, world.gameRules().get(world::gameRules::kMobGriefing))) {
        return;
    }
    // parity: `Mob.ITEM_PICKUP_REACH`, a block across and none up or down.
    const double half = cube.width() / 2.0;
    constexpr double kItemHalf = 0.125;
    for (const world::DroppedItem& item :
         world.state().nearbyItems(cube.x, cube.y, cube.z, 2.0 + cube.width() + cube.height())) {
        if (!item.canBePickedUpByMob() || item.count <= 0 || item.x + kItemHalf < cube.x - half - 1.0 ||
            item.x - kItemHalf > cube.x + half + 1.0 || item.z + kItemHalf < cube.z - half - 1.0 ||
            item.z - kItemHalf > cube.z + half + 1.0 || item.y + 0.25 < cube.y || item.y > cube.y + cube.height() ||
            !itemTagged("minecraft:sulfur_cube_swallowable", item.item)) {
            continue;
        }
        ItemStack one{.item = item.item, .count = 1, .components = item.components};
        equipment::set(cube, equipment::Slot::Body, one, true);
        equipmentChanged(cube, static_cast<std::uint8_t>(equipment::Slot::Body));
        refreshSulfurBody(cube);
        playSound(world, cube, "entity.sulfur_cube.absorb");
        const wire::protocol::play::TakeItemEntityPacket packet{
            .collectedEntityId = item.entityId, .collectorEntityId = cube.entityId(), .pickupItemCount = 1};
        for (player::PlayerSession* player : watchersOf(world)) {
            if (player->connection().sendPlayPacket) {
                player->connection().sendPlayPacket(wire::protocol::play::TakeItemEntityPacket::kId,
                                                    [&packet](wire::io::ByteBuffer& buffer) { packet.write(buffer); });
            }
        }
        if (item.count > 1) {
            static_cast<void>(world.state().setItemCount(item.entityId, item.count - 1));
        } else {
            static_cast<void>(world.state().removeItem(item.entityId));
        }
        return;
    }
}

} // namespace basalt::server::runtime
