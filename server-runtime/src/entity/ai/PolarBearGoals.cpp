#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/PolarBearGoals.hpp>
#include <basalt/server/runtime/entity/ai/Visibility.hpp>

#include <algorithm>
#include <cmath>
#include <limits>

namespace basalt::server::runtime::entity::ai {

bool PolarBearAttackPlayersGoal::canUse(MobContext& mob) {
    constexpr std::int32_t kInterval = 20;
    constexpr double kShare = 0.5;
    constexpr double kCubSideways = 8.0;
    constexpr double kCubUpwards = 4.0;
    if (mob.mob.age < 0 || mob.random.nextInt(reducedTickDelay(kInterval)) != 0) {
        return false;
    }
    const double range = mob.mob.attributeWithModifiers("minecraft:follow_range") * kShare;
    found_.reset();
    double best = std::numeric_limits<double>::max();
    for (const PlayerView& player : mob.players) {
        const double visible = std::max(range * visibility(mob.mob, player), 2.0);
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (player.targetable && distance <= visible * visible && distance < best &&
            !mob.actions.allied(mob.mob, player.name) && mob.canSee(player)) {
            best = distance;
            found_ = player.entityId;
        }
    }
    return found_.has_value() && std::ranges::any_of(mob.entities, [&mob](const ServerEntity* other) {
               const double reach = ((mob.mob.width() + other->width()) / 2.0) + kCubSideways;
               return other->age < 0 && !other->removed && other->type() == mob.mob.type() &&
                      std::abs(other->x - mob.mob.x) < reach && std::abs(other->z - mob.mob.z) < reach &&
                      std::abs(other->y - mob.mob.y) < mob.mob.height() + kCubUpwards;
           });
}

void PolarBearAttackPlayersGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = found_;
}

} // namespace basalt::server::runtime::entity::ai
