#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace basalt::server::runtime::entity::ai::moveControl {

void tickTurtle(world::WorldState& world, ServerEntity& mob, double speed) {
    mobMisc::State& held = mobMisc::of(mob);
    const bool wet = inWater(world, mob);
    // parity: `TurtleMoveControl.updateSpeed`, which halves the speed it eased up to on the tick before.
    if (wet) {
        mob.velocityY += 0.005;
        // parity: `Turtle.homePos` defaults to where it first is.
        if (!held.turtleHome.has_value()) {
            held.turtleHome = {static_cast<std::int32_t>(std::floor(mob.x)),
                               static_cast<std::int32_t>(std::floor(mob.y)),
                               static_cast<std::int32_t>(std::floor(mob.z))};
        }
        if (std::hypot((*held.turtleHome)[0] + 0.5 - mob.x, (*held.turtleHome)[2] + 0.5 - mob.z) >= 16.0) {
            held.turtleSpeed = std::max(held.turtleSpeed / 2.0F, 0.08F);
        }
        if (mob.age < 0) {
            held.turtleSpeed = std::max(held.turtleSpeed / 3.0F, 0.06F);
        }
    } else if (mob.onGround) {
        held.turtleSpeed = std::max(held.turtleSpeed / 2.0F, 0.06F);
    }
    const double dx = mob.wantedX - mob.x;
    const double dy = mob.wantedY - mob.y;
    const double dz = mob.wantedZ - mob.z;
    const double distance = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    if (mob.moving && !navigation::isDone(mob) && distance >= 1.0E-5) {
        const auto yaw = static_cast<float>(std::atan2(dz, dx) * 180.0 / std::numbers::pi) - 90.0F;
        mob.yaw = rotlerp(mob.yaw, yaw, 90.0F);
        mob.headYaw = mob.yaw;
        const auto target = static_cast<float>(mob.moveSpeed * speed);
        held.turtleSpeed += 0.125F * (target - held.turtleSpeed);
        mob.velocityY += static_cast<double>(held.turtleSpeed) * (dy / distance) * 0.1;
    } else {
        held.turtleSpeed = 0.0F;
    }
    mob.moving = false;
    const auto walk = static_cast<double>(held.turtleSpeed);
    if (wet) {
        // parity: `Turtle.travelInWater`, a fixed tenth, sinking unless it is heading home.
        livingMovement::travelSwimming(world, mob, walk * 0.98, 0.0, 0.1, !held.turtleGoingHome);
    } else {
        livingMovement::travel(world, mob, walk * 0.98, 0.0, walk);
    }
}

} // namespace basalt::server::runtime::entity::ai::moveControl
