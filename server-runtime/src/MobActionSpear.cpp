#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/player/PlayerSpear.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/wire/protocol/play/EntityPackets.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <set>
#include <vector>

namespace basalt::server::runtime {
namespace {

using Motion = std::array<double, 3>;

[[nodiscard]] double dot(const Motion& one, const Motion& other) {
    return (one[0] * other[0]) + (one[1] * other[1]) + (one[2] * other[2]);
}

[[nodiscard]] player::spear::Box boxOf(double x, double y, double z, double width, double height) {
    const double half = width / 2.0;
    return {.minX = x - half, .minY = y, .minZ = z - half, .maxX = x + half, .maxY = y + height, .maxZ = z + half};
}

} // namespace

bool MobActionSystem::stabAt(world::LoadedWorld& world, entity::ServerEntity& mob, const player::spear::Spear& spear,
                             std::int32_t ticksUsed, std::int32_t targetId, bool isPlayer,
                             const std::array<double, 3>& motion, const std::array<double, 3>& look,
                             const std::array<double, 3>& targetMotion) {
    constexpr double kTicksPerSecond = 20.0;
    constexpr double kMobFactor = static_cast<double>(0.2F);
    const double speed = dot(look, motion) * kTicksPerSecond;
    const double relative = std::max(0.0, speed - (dot(look, targetMotion) * kTicksPerSecond));
    const std::int32_t used = ticksUsed - spear.delayTicks;
    const bool damages = spear.damage.test(used, speed, relative, kMobFactor);
    const bool knocks = spear.knockback.test(used, speed, relative, kMobFactor);
    const bool dismounts = spear.dismount.test(used, speed, relative, kMobFactor);
    if (!damages && !knocks && !dismounts) {
        return false;
    }
    entity::ServerEntity* victim = isPlayer ? nullptr : world.state().entity(targetId);
    if (!isPlayer && victim == nullptr) {
        return false;
    }
    const float dealt = static_cast<float>(mob.attribute("minecraft:attack_damage")) +
                        static_cast<float>(std::floor(relative * static_cast<double>(spear.damageMultiplier)));
    if (damages) {
        if (isPlayer) {
            hurtPlayer(mob, targetId, dealt);
        } else {
            // parity: `spear` is in `no_knockback`, so the hit itself pushes nothing.
            const std::array<double, 3> kept{victim->velocityX, victim->velocityY, victim->velocityZ};
            hurtMob(mob, *victim, dealt);
            victim->velocityX = kept[0];
            victim->velocityY = kept[1];
            victim->velocityZ = kept[2];
        }
    }
    // parity: `LivingEntity.stab`, the jab's own push and the attack knockback, halved, along where the mob faces.
    if (knocks) {
        constexpr double kStabKnockback = 0.4;
        const double radians = static_cast<double>(mob.yaw) * 3.14159265358979323846 / 180.0;
        const double towardsX = std::sin(radians);
        const double towardsZ = -std::cos(radians);
        const double extra = mob.attributeWithModifiers("minecraft:attack_knockback") / 2.0;
        for (const double power : {kStabKnockback, extra}) {
            if (power <= 0.0) {
                continue;
            }
            if (victim != nullptr) {
                entity::entityCombat::knockback(*victim,
                                                {.cause = "entity_attack",
                                                 .sourceId = mob.entityId(),
                                                 .power = power,
                                                 .towardsX = towardsX,
                                                 .towardsZ = towardsZ},
                                                &hooks_.combat);
            } else {
                for (player::PlayerSession* session : watchersOf(world)) {
                    if (session->entityId() == targetId && session->connection().pushBack) {
                        session->connection().pushBack(towardsX * power, std::min(0.4, power), towardsZ * power,
                                                       mob.yaw);
                    }
                }
            }
        }
    }
    if (dismounts && victim != nullptr && victim->vehicleId.has_value()) {
        if (entity::ServerEntity* vehicle = world.state().entity(*victim->vehicleId); vehicle != nullptr) {
            std::erase(vehicle->passengerIds, victim->entityId());
            const wire::protocol::play::SetPassengersPacket packet{.vehicleId = vehicle->entityId(),
                                                                   .passengerIds = vehicle->passengerIds};
            for (player::PlayerSession* watcher : watchersOf(world)) {
                if (watcher->connection().sendPlayPacket) {
                    watcher->connection().sendPlayPacket(
                        wire::protocol::play::SetPassengersPacket::kId,
                        [&packet](wire::io::ByteBuffer& buffer) { packet.write(buffer); });
                }
            }
        }
        victim->vehicleId.reset();
    }
    return true;
}

void MobActionSystem::spearStrike(entity::ServerEntity& mob, std::int32_t ticksUsed, std::int32_t /*targetId*/) {
    world::LoadedWorld* world = worldOf(mob);
    const auto held = entity::mobEquipment::get(mob, entity::mobEquipment::Slot::MainHand);
    const player::spear::Spear* spear = held.has_value() ? player::spear::of(held->item.toString()) : nullptr;
    if (world == nullptr || spear == nullptr || ticksUsed < spear->delayTicks) {
        return;
    }
    const std::int64_t now = world->gameTime();
    // parity: `PiercingWeapon.canHitEntity` over everything the jab passes through, not only the target.
    constexpr double kReach = 8.0;
    std::vector<player::spear::Candidate> candidates;
    std::map<std::int32_t, Motion> motions;
    std::set<std::int32_t> players;
    for (const player::PlayerSession* other : watchersOf(*world)) {
        if (other->dead || other->gamemode == wire::protocol::play::Gamemode::Spectator ||
            std::abs(other->x - mob.x) > kReach || std::abs(other->z - mob.z) > kReach) {
            continue;
        }
        const wire::common::Identifier type = wire::common::Identifier::vanilla("player");
        candidates.push_back(
            {.id = other->entityId(),
             .box = boxOf(other->x, other->y, other->z, server::registry::entityTypeShapes::widthOf(type),
                          server::registry::entityTypeShapes::heightOf(type))});
        motions[other->entityId()] = other->knownMovement;
        players.insert(other->entityId());
    }
    for (entity::ServerEntity* other : world->state().entities()) {
        if (other == &mob || other->removed || other->dying || !other->livingType() ||
            std::abs(other->x - mob.x) > kReach || std::abs(other->z - mob.z) > kReach ||
            (mob.vehicleId.has_value() && other->entityId() == *mob.vehicleId) ||
            (mob.vehicleId.has_value() && other->vehicleId == mob.vehicleId)) {
            continue;
        }
        candidates.push_back(
            {.id = other->entityId(), .box = boxOf(other->x, other->y, other->z, other->width(), other->height())});
        motions[other->entityId()] = other->knownSpeed;
    }
    // parity: `getMotion`, a rider goes as fast as what carries it.
    const entity::ServerEntity* mount = mob.vehicleId.has_value() ? world->state().entity(*mob.vehicleId) : nullptr;
    const Motion motion = mount != nullptr ? mount->knownSpeed : mob.knownSpeed;
    const Motion look = player::spear::lookOf(mob.headYaw, mob.pitch);
    const Motion eye{mob.x, mob.y + entity::mobBreathing::eyeHeightOf(mob), mob.z};
    const std::vector<std::int32_t> hits =
        player::spear::hitsAlong(world->state(), eye, look, dot(motion, look), false, candidates, true);
    bool affected = false;
    for (const std::int32_t id : hits) {
        // parity: `LivingEntity.wasRecentlyStabbed`, a contact cooldown for each entity separately.
        if (const auto stabbed = mob.stabbedAt.find(id);
            stabbed != mob.stabbedAt.end() && now - stabbed->second < spear->contactCooldownTicks) {
            continue;
        }
        mob.stabbedAt[id] = now;
        affected =
            stabAt(*world, mob, *spear, ticksUsed, id, players.contains(id), motion, look, motions[id]) || affected;
    }
    std::erase_if(mob.stabbedAt, [now](const auto& entry) { return now - entry.second > 400; });
    // parity: `KineticWeapon.damageEntities` plays the weapon's hit sound once something was struck.
    if (affected && !spear->hitSound.empty()) {
        playSound(*world, mob, spear->hitSound);
    }
}

} // namespace basalt::server::runtime
