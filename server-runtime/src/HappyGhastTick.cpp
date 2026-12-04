#include "HappyGhastTick.hpp"

#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/world/Precipitation.hpp>

#include <algorithm>
#include <cmath>

namespace basalt::server::runtime::happyGhast {

void tick(world::LoadedWorld& world, entity::ServerEntity& ghast, const std::vector<entity::ai::PlayerView>& players) {
    constexpr std::int32_t kSlowHeal = 600;
    constexpr std::int32_t kFastHeal = 20;
    constexpr std::int32_t kStillTicks = 10;
    const double maxHealth = ghast.attributeWithModifiers("minecraft:max_health");
    if (!ghast.dying && ghast.health < maxHealth) {
        const bool raining = world::precipitation::rainingAt(world, static_cast<std::int32_t>(std::floor(ghast.x)),
                                                             static_cast<std::int32_t>(std::floor(ghast.y)),
                                                             static_cast<std::int32_t>(std::floor(ghast.z)));
        if (ghast.tickCount % (raining ? kFastHeal : kSlowHeal) == 0) {
            ghast.health = std::min(ghast.health + 1.0, maxHealth);
        }
    }
    if (ghast.age < 0) {
        return;
    }
    // parity: `scanPlayerAboveGhast`, a square out on each side and up to half its height over its back.
    const double half = (ghast.width() / 2.0) + 1.0;
    const double top = ghast.y + ghast.height();
    const bool ridden = std::ranges::any_of(players, [&](const entity::ai::PlayerView& player) {
        return !player.spectator && !player.vehicleId.has_value() && std::abs(player.x - ghast.x) <= half &&
               std::abs(player.z - ghast.z) <= half && player.y >= top - 1.0e-5 &&
               player.y <= top + (ghast.height() / 2.0);
    });
    if (ridden) {
        ghast.stillTicks = kStillTicks;
    } else if (ghast.stillTicks > 0) {
        --ghast.stillTicks;
    }
    if (ghast.stillTicks > 0) {
        entity::ai::navigation::stop(ghast);
        ghast.moving = false;
        ghast.velocityX = 0.0;
        ghast.velocityY = 0.0;
        ghast.velocityZ = 0.0;
    }
}

} // namespace basalt::server::runtime::happyGhast
