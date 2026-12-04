#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/player/PlayerSpear.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>

#include <algorithm>
#include <array>
#include <cmath>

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

void MobActionSystem::spearStrike(entity::ServerEntity& mob, std::int32_t ticksUsed, std::int32_t targetId) {
    world::LoadedWorld* world = worldOf(mob);
    const auto held = entity::mobEquipment::get(mob, entity::mobEquipment::Slot::MainHand);
    const player::spear::Spear* spear = held.has_value() ? player::spear::of(held->item.toString()) : nullptr;
    if (world == nullptr || spear == nullptr || ticksUsed < spear->delayTicks) {
        return;
    }
    const std::int64_t now = world->gameTime();
    if (now - mob.lastStabTime < spear->contactCooldownTicks) {
        return;
    }
    std::optional<player::spear::Box> box;
    Motion targetMotion{};
    bool isPlayer = false;
    for (const player::PlayerSession* other : watchersOf(*world)) {
        if (other->entityId() == targetId) {
            const wire::common::Identifier type = wire::common::Identifier::vanilla("player");
            box = boxOf(other->x, other->y, other->z, server::registry::entityTypeShapes::widthOf(type),
                        server::registry::entityTypeShapes::heightOf(type));
            targetMotion = other->knownMovement;
            isPlayer = true;
        }
    }
    entity::ServerEntity* victim = isPlayer ? nullptr : world->state().entity(targetId);
    if (victim != nullptr) {
        box = boxOf(victim->x, victim->y, victim->z, victim->width(), victim->height());
        targetMotion = victim->knownSpeed;
    }
    if (!box.has_value()) {
        return;
    }
    // parity: `getMotion`, a rider goes as fast as what carries it.
    const entity::ServerEntity* mount = mob.vehicleId.has_value() ? world->state().entity(*mob.vehicleId) : nullptr;
    const Motion motion = mount != nullptr ? mount->knownSpeed : mob.knownSpeed;
    const Motion look = player::spear::lookOf(mob.headYaw, mob.pitch);
    const Motion eye{mob.x, mob.y + entity::mobBreathing::eyeHeightOf(mob), mob.z};
    const std::array<player::spear::Candidate, 1> candidates{{{.id = targetId, .box = *box}}};
    if (player::spear::hitsAlong(world->state(), eye, look, dot(motion, look), false, candidates).empty()) {
        return;
    }
    mob.lastStabTime = now;
    constexpr double kTicksPerSecond = 20.0;
    constexpr double kMobFactor = static_cast<double>(0.2F);
    const double speed = dot(look, motion) * kTicksPerSecond;
    const double relative = std::max(0.0, speed - (dot(look, targetMotion) * kTicksPerSecond));
    const std::int32_t used = ticksUsed - spear->delayTicks;
    if (!spear->damage.test(used, speed, relative, kMobFactor)) {
        return;
    }
    const float dealt = static_cast<float>(mob.attribute("minecraft:attack_damage")) +
                        static_cast<float>(std::floor(relative * static_cast<double>(spear->damageMultiplier)));
    if (isPlayer) {
        hurtPlayer(mob, targetId, dealt);
    } else {
        hurtMob(mob, *victim, dealt);
    }
}

} // namespace basalt::server::runtime
