#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>

#include <cmath>
#include <numbers>

namespace basalt::server::runtime::entity::ai::moveControl {

namespace {

/// parity: `Rabbit.getJumpPower` before it is scaled by the jump strength.
[[nodiscard]] double hopPower(const ServerEntity& rabbit) {
    constexpr double kSlow = 0.6;
    const bool climbing = rabbit.path.has_value() && !navigation::isDone(rabbit) &&
                          (*rabbit.path)[static_cast<std::size_t>(rabbit.pathIndex)][1] > rabbit.y + 0.5;
    if (climbing || rabbit.horizontallyBlocked || rabbit.wantedY > rabbit.y + 0.5) {
        return 0.5;
    }
    return rabbit.moveSpeed <= kSlow ? 0.2 : 0.3;
}

/// parity: `Rabbit.jumpFromGround`, with a push forward when it takes off from a standstill.
bool takeOff(world::WorldState& world, ServerEntity& rabbit) {
    constexpr double kStrength = 0.42;
    constexpr double kStill = 0.01;
    constexpr double kPush = 0.1;
    const double power = hopPower(rabbit);
    const double before = rabbit.velocityY;
    livingMovement::jump(world, rabbit);
    if (rabbit.velocityY == before) {
        return false;
    }
    rabbit.velocityY *= power / kStrength;
    const double flat = (rabbit.velocityX * rabbit.velocityX) + (rabbit.velocityZ * rabbit.velocityZ);
    if (rabbit.moveSpeed <= 0.0 || flat >= kStill) {
        return true;
    }
    const double rise = rabbit.age < 0 ? 0.5 : 1.5;
    const double share = kPush / std::sqrt((rise * rise) + 1.0);
    const double radians = static_cast<double>(rabbit.yaw) * std::numbers::pi / 180.0;
    rabbit.velocityX -= std::sin(radians) * share;
    rabbit.velocityY += rise * share;
    rabbit.velocityZ += std::cos(radians) * share;
    return true;
}

} // namespace

void tickRabbit(world::WorldState& world, ServerEntity& mob, double speed) {
    constexpr std::int32_t kHopTicks = 15;
    constexpr double kHurried = 2.2;
    constexpr double kArrivedSquared = 2.5000003E-7;
    constexpr float kTurn = 90.0F;
    mobMisc::State& hop = mobMisc::of(mob);
    hop.rabbitDelay = std::max(hop.rabbitDelay - 1, 0);
    const double dx = mob.wantedX - mob.x;
    const double dy = mob.wantedY - mob.y;
    const double dz = mob.wantedZ - mob.z;
    const auto heading = static_cast<float>(std::atan2(dz, dx) * 180.0 / std::numbers::pi) - 90.0F;
    if (mob.onGround) {
        // parity: `Rabbit.checkLandingDelay`.
        if (!hop.rabbitWasOnGround) {
            hop.rabbitHop = 0;
            hop.rabbitDelay = mob.moveSpeed < kHurried ? 10 : 3;
        }
        if (hop.rabbitHop == 0 && mob.moving && hop.rabbitDelay == 0) {
            mob.yaw = heading;
            hop.rabbitHop = kHopTicks;
        }
    }
    hop.rabbitWasOnGround = mob.onGround;
    if (mob.onGround && hop.rabbitHop > 0) {
        hop.rabbitHopped = takeOff(world, mob);
    }
    // parity: `RabbitMoveControl.tick`: it goes nowhere sitting between hops.
    const bool going =
        mob.moving && !(mob.onGround && hop.rabbitHop == 0) && (dx * dx) + (dy * dy) + (dz * dz) >= kArrivedSquared;
    mob.moving = false;
    if (going) {
        mob.yaw = rotlerp(mob.yaw, heading, kTurn);
    }
    const double walk = going ? speed * mob.moveSpeed : 0.0;
    mob.aiSpeed = static_cast<float>(walk);
    livingMovement::travel(world, mob, walk, 0.0, walk);
    hop.rabbitHop = std::max(hop.rabbitHop - 1, 0);
}

} // namespace basalt::server::runtime::entity::ai::moveControl
