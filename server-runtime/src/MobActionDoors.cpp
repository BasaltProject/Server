#include <basalt/server/plugins/PluginEventTypes.hpp>
#include <basalt/server/plugins/PluginHookEventTypes.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/BlockChangeBroadcaster.hpp>
#include <basalt/server/runtime/CombatSystem.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/MobOverrides.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/villager/VillagerBrain.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/plugins/HookEvents.hpp>
#include <basalt/server/runtime/scoreboard/Teams.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/MobEffects.hpp>
#include <basalt/server/runtime/world/MobLocalDifficulty.hpp>
#include <basalt/server/runtime/world/MobSpawnChecks.hpp>
#include <basalt/server/runtime/world/SpawnPlaces.hpp>
#include <basalt/wire/common/Mth.hpp>
#include <basalt/wire/protocol/play/EntityPackets.hpp>

#include <cmath>
#include <limits>

namespace basalt::server::runtime {

using entity::ServerEntity;
using player::PlayerSession;

void MobActionSystem::blockProgress(ServerEntity& mob, std::int32_t x, std::int32_t y, std::int32_t z,
                                    std::int32_t stage) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return;
    }
    for (PlayerSession* player : watchersOf(*world)) {
        if (player->connection().sendBlockDestruction) {
            player->connection().sendBlockDestruction(mob.entityId(), x, y, z, stage, 0.0F);
        }
    }
}

void MobActionSystem::levelEvent(ServerEntity& mob, std::int32_t event, std::int32_t x, std::int32_t y, std::int32_t z,
                                 std::int32_t data) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return;
    }
    const wire::protocol::play::LevelEventPacket packet{
        .event = event, .pos = wire::protocol::play::BlockPos{x, y, z}, .data = data};
    for (PlayerSession* player : watchersOf(*world)) {
        if (player->connection().sendPlayPacket) {
            player->connection().sendPlayPacket(wire::protocol::play::LevelEventPacket::kId,
                                                [&packet](wire::io::ByteBuffer& buffer) { packet.write(buffer); });
        }
    }
}

bool MobActionSystem::breakDoor(ServerEntity& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return false;
    }
    const std::optional<std::int32_t> door = world->state().blockState(x, y, z);
    const std::int32_t air = server::registry::blocks::air().stateId;
    if (!door.has_value() || !world->events().allowed(&server::plugins::pluginEventTypes::entityBreakDoor,
                                                      [&](server::plugins::PluginEvent& event) {
                                                          plugins::hookEvents::entity(event, world->name(), mob);
                                                          plugins::hookEvents::position(event, world->name(), x, y, z);
                                                          event.set("block", plugins::hookEvents::blockName(*door));
                                                      })) {
        return false;
    }
    // parity: `Level.removeBlock`, with the neighbours told so the other half of the door goes too.
    if (world->state().setBlockState(x, y, z, air)) {
        const std::vector<PlayerSession*> watchers = watchersOf(*world);
        broadcaster_->announceBlock(watchers, world::BlockChange{.x = x, .y = y, .z = z, .stateId = air});
        broadcaster_->notifyAround(*world, watchers, x, y, z, door);
    }
    return true;
}

bool MobActionSystem::allied(const ServerEntity& mob, std::string_view member) const {
    const scoreboard::Team* own = options_.teams != nullptr ? options_.teams->teamOf(mob.uuid().toString()) : nullptr;
    return own != nullptr && own == options_.teams->teamOf(member);
}

bool MobActionSystem::griefs(const ServerEntity& mob) {
    const world::LoadedWorld* world = worldOf(mob);
    return world != nullptr &&
           entity::mobOverrides::griefing(mob, world->gameRules().get(world::gameRules::kMobGriefing));
}

void MobActionSystem::hurtWithMagic(ServerEntity& mob, std::int32_t targetId, float damage) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return;
    }
    const wire::common::Identifier type = wire::common::Identifier::vanilla("indirect_magic");
    for (PlayerSession* player : watchersOf(*world)) {
        if (player->entityId() == targetId && player->connection().hurt) {
            player->connection().hurt(player::combat::afterDifficulty(damage, world->difficulty()), "indirectMagic",
                                      type,
                                      entity::DamageSource{.entityId = mob.entityId(),
                                                           .x = mob.x,
                                                           .z = mob.z,
                                                           .name = entity::entityCombat::displayName(mob)});
            return;
        }
    }
    ServerEntity* target = world->state().entity(targetId);
    if (target == nullptr) {
        return;
    }
    entity::entityCombat::blame(*target, mob.entityId(), mob.entityId(), mob.type());
    const entity::entityCombat::Result result = entity::entityCombat::hurt(*target, damage, mob.x, mob.z, hooks_.combat,
                                                                           "indirect_magic", mob.type().toString());
    if (result.landed) {
        combat_->announceEntityHit(watchersOf(*world), *target, type, mob.entityId(), result.died);
    }
}

void MobActionSystem::selfEffect(ServerEntity& mob, std::string_view effect, std::int32_t durationTicks) {
    if (world::LoadedWorld* world = worldOf(mob); world != nullptr) {
        static_cast<void>(
            addMobEffect(*world, watchersOf(*world), mob,
                         world::ActiveEffect{.effect = wire::common::Identifier::vanilla(std::string{effect}),
                                             .remainingTicks = durationTicks},
                         -1));
    }
}

bool MobActionSystem::easyDifficulty(const ServerEntity& mob) {
    const world::LoadedWorld* world = worldOf(mob);
    return world != nullptr && (world->difficulty() == "easy" || world->difficulty() == "peaceful");
}

void MobActionSystem::openDoor(ServerEntity& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    if (world::LoadedWorld* world = worldOf(mob); world != nullptr) {
        villagersIn(*world).setDoorOpen(mob, {x, y, z}, true);
    }
}

float MobActionSystem::localDifficulty(const ServerEntity& mob) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return 0.0F;
    }
    const server::world::Chunk* chunk = world->state().chunkIfLoaded(static_cast<std::int32_t>(std::floor(mob.x)) >> 4,
                                                                     static_cast<std::int32_t>(std::floor(mob.z)) >> 4);
    return world::mobLocalDifficulty::effectiveDifficulty(world->difficulty(), world->gameTime(),
                                                          chunk == nullptr ? 0 : chunk->inhabitedTime(),
                                                          world::spawnPlaces::moonBrightness(*world));
}

void MobActionSystem::changeBlock(ServerEntity& mob, const std::array<std::int32_t, 3>& at, std::int32_t stateId) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return;
    }
    const std::optional<std::int32_t> before = world->state().blockState(at[0], at[1], at[2]);
    if (!before.has_value() ||
        !plugins::hookEvents::changeBlockAllowed(world->events(), world->name(), mob, at[0], at[1], at[2], *before,
                                                 stateId, "mob_griefing") ||
        !world->state().setBlockState(at[0], at[1], at[2], stateId)) {
        return;
    }
    broadcaster_->announceBlock(watchersOf(*world),
                                world::BlockChange{.x = at[0], .y = at[1], .z = at[2], .stateId = stateId});
}

std::int32_t MobActionSystem::settledBlock(ServerEntity& mob, const std::array<std::int32_t, 3>& at,
                                           std::int32_t stateId) {
    world::LoadedWorld* world = worldOf(mob);
    return world == nullptr ? stateId : broadcaster_->validState(*world, at[0], at[1], at[2], stateId);
}

float MobActionSystem::walkTargetValue(const ServerEntity& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    world::LoadedWorld* world = worldOf(mob);
    if (world == nullptr) {
        return 0.0F;
    }
    const world::SpawnRuleFacts facts{
        .blockTagged = [this](std::string_view tag, const wire::common::Identifier& block) {
            return blockTagged(tag, block).value_or(false);
        }};
    const float value = world::mobSpawnChecks::walkTargetValue(*world, mob.type(), x, y, z, facts);
    // parity: `Strider.getWalkTargetValue`, nothing outside the lava suits one that is in it.
    if (mob.type().path() == "strider" && value <= 0.0F) {
        const std::optional<std::int32_t> feet = world->state().blockState(
            wire::common::mth::floor(mob.x), wire::common::mth::floor(mob.y), wire::common::mth::floor(mob.z));
        if (feet.has_value() && world::fluids::of(*feet) == world::Submersion::Lava) {
            return -std::numeric_limits<float>::infinity();
        }
    }
    return value;
}

bool MobActionSystem::hardDifficulty(const ServerEntity& mob) {
    const world::LoadedWorld* world = worldOf(mob);
    return world != nullptr && world->difficulty() == "hard";
}

} // namespace basalt::server::runtime
