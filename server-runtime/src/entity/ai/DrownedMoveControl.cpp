#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/DrownedGoals.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace basalt::server::runtime::entity::ai::moveControl {

bool tickDrowned(world::WorldState& world, ServerEntity& mob, double speed) {
    if (!drowned::wantsToSwim(mob) || !inWater(world, mob)) {
        if (!mob.onGround) {
            mob.velocityY -= 0.008;
        }
        return false;
    }
    const mobMisc::State* held = mobMisc::peek(mob);
    if (mob.targetAbove || (held != nullptr && held->searchingForLand)) {
        mob.velocityY += 0.002;
    }
    if (mob.moving && !navigation::isDone(mob)) {
        const double dx = mob.wantedX - mob.x;
        const double dy = mob.wantedY - mob.y;
        const double dz = mob.wantedZ - mob.z;
        const double length = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
        const auto wanted = static_cast<float>(std::atan2(dz, dx) * 180.0 / std::numbers::pi) - 90.0F;
        float turn = std::fmod(wanted - mob.yaw, 360.0F);
        turn = turn < -180.0F ? turn + 360.0F : turn > 180.0F ? turn - 360.0F : turn;
        mob.yaw += std::clamp(turn, -90.0F, 90.0F);
        const auto aimed = static_cast<float>(mob.moveSpeed * speed);
        mob.aiSpeed += 0.125F * (aimed - mob.aiSpeed);
        const auto pushed = static_cast<double>(mob.aiSpeed);
        mob.velocityX += pushed * dx * 0.005;
        mob.velocityY += pushed * (dy / length) * 0.1;
        mob.velocityZ += pushed * dz * 0.005;
    } else {
        mob.aiSpeed = 0.0F;
    }
    mob.moving = false;
    const std::optional<std::int32_t> eyes =
        world.blockState(static_cast<std::int32_t>(std::floor(mob.x)),
                         static_cast<std::int32_t>(std::floor(mob.y + mobBreathing::eyeHeightOf(mob))),
                         static_cast<std::int32_t>(std::floor(mob.z)));
    if (eyes.has_value() && world::fluids::of(*eyes) == world::Submersion::Water) {
        // parity: `Drowned.travelInWater` under water, a hundredth of the input and nine tenths of drag.
        livingMovement::travelSwimming(world, mob, static_cast<double>(mob.aiSpeed), 0.0, 0.01, false);
    } else {
        livingMovement::travelInWater(world, mob, static_cast<double>(mob.aiSpeed), 0.0);
    }
    return true;
}

} // namespace basalt::server::runtime::entity::ai::moveControl
