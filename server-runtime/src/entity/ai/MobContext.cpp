#include <basalt/server/runtime/entity/BlockRay.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/WorldLight.hpp>

#include <algorithm>
#include <cstdint>

namespace basalt::server::runtime::entity::ai {

std::int32_t MobContext::lightLevel() const {
    if (lightCache < 0) {
        const std::int32_t block =
            world::worldLight::blockLight(world, lightPosition[0], lightPosition[1], lightPosition[2]);
        const std::int32_t sky =
            world::worldLight::skyLight(world, lightPosition[0], lightPosition[1], lightPosition[2]);
        // parity: `Entity.getLightLevelDependentMagicValue`.
        lightCache = std::max(block, night ? 0 : sky);
    }
    return lightCache;
}

const PlayerView* MobContext::nearestPlayer(double range) const {
    const PlayerView* best = nullptr;
    double bestDistance = range * range;
    for (const PlayerView& player : players) {
        if (!player.targetable) {
            continue;
        }
        const double distance = distanceSquaredTo(player.x, player.y, player.z);
        if (distance > bestDistance) {
            continue;
        }
        bestDistance = distance;
        best = &player;
    }
    return best;
}

double MobContext::distanceSquaredTo(double x, double y, double z) const {
    const double dx = mob.x - x;
    const double dy = mob.y - y;
    const double dz = mob.z - z;
    return dx * dx + dy * dy + dz * dz;
}

bool MobContext::canSee(double x, double eyeY, double z) const {
    constexpr double kSightLimit = 128.0;
    const double fromY = mob.y + mobBreathing::eyeHeightOf(mob);
    const double dx = x - mob.x;
    const double dy = eyeY - fromY;
    const double dz = z - mob.z;
    return dx * dx + dy * dy + dz * dz <= kSightLimit * kSightLimit &&
           !blockRay::clips(world, mob.x, fromY, mob.z, x, eyeY, z, blockRay::ClipShape::Collider, {.feetY = mob.y});
}

bool MobContext::canSee(const PlayerView& player) const {
    const double eye = static_cast<double>(player.sneaking ? 1.27F : 1.62F);
    return canSee(player.x, player.y + eye, player.z);
}

bool MobContext::canSee(const ServerEntity& other) const {
    return canSee(other.x, other.y + mobBreathing::eyeHeightOf(other), other.z);
}

const PlayerView* MobContext::playerById(std::int32_t entityId) const {
    for (const PlayerView& player : players) {
        if (player.entityId == entityId) {
            return &player;
        }
    }
    return nullptr;
}

ServerEntity* MobContext::entityById(std::int32_t entityId) const {
    for (ServerEntity* entity : entities) {
        if (entity != nullptr && entity->entityId() == entityId) {
            return entity;
        }
    }
    return nullptr;
}

} // namespace basalt::server::runtime::entity::ai
