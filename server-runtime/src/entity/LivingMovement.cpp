#include <basalt/server/plugins/PluginEventTypes.hpp>
#include <basalt/server/plugins/PluginHookEventTypes.hpp>
#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/World.hpp>
#include <basalt/server/runtime/entity/Aabb.hpp>
#include <basalt/server/runtime/entity/EntityCollision.hpp>
#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/plugins/EventSink.hpp>
#include <basalt/server/runtime/plugins/HookEvents.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <cmath>
#include <cstdint>
#include <numbers>
#include <optional>

namespace basalt::server::runtime::entity::livingMovement {
namespace {

/// parity: the 0.91 of air drag and the 0.98 the vertical keeps.
constexpr double kAirDrag = 0.91;
constexpr double kVerticalDrag = 0.98;

/// parity: `travelInWater`: a fiftieth of a block of input, and 0.8 of the speed kept.
constexpr double kWaterInput = 0.02;
constexpr double kWaterDrag = 0.8;
constexpr double kVerticalWaterDrag = 0.8;
constexpr double kSinkShare = 16.0;

/// parity: `getFrictionInfluencedSpeed`'s constant, 0.6 cubed to seven decimals.
constexpr double kFrictionSpeed = 0.21600002;

/// parity: `getFlyingSpeed`, what steering in mid-air is worth.
constexpr double kFlyingSpeed = 0.02;

/// parity: `getBlockPosBelowThatAffectsMyMovement`.
constexpr double kFrictionProbeDepth = 0.5;

/// parity: `Mth.equal`, the slack every collision comparison in vanilla is made with.
constexpr double kEqualEpsilon = 1.0e-5;

/// parity: the 1e-5 slack `Entity.move` compares with.
[[nodiscard]] bool nearlyEqual(double one, double other) { return std::abs(other - one) < kEqualEpsilon; }

[[nodiscard]] std::int32_t blockUnder(world::WorldState& world, const ServerEntity& entity) {
    return world
        .blockState(static_cast<std::int32_t>(std::floor(entity.x)),
                    static_cast<std::int32_t>(std::floor(entity.y - kFrictionProbeDepth)),
                    static_cast<std::int32_t>(std::floor(entity.z)))
        .value_or(0);
}

[[nodiscard]] entityCollision::BlockAt blocksOf(world::WorldState& world) {
    return [&world](std::int32_t x, std::int32_t y, std::int32_t z) { return world.blockState(x, y, z); };
}

/// parity: `getFrictionInfluencedSpeed`.
[[nodiscard]] double frictionInfluencedSpeed(const ServerEntity& entity, double speed, double blockFriction) {
    if (!entity.onGround) {
        return kFlyingSpeed;
    }
    if (blockFriction > static_cast<double>(registry::blockMovement::kDefaultFriction)) {
        return speed * (kFrictionSpeed / (blockFriction * blockFriction * blockFriction));
    }
    return speed;
}

/// parity: `Entity.getInputVector`.
void addInput(ServerEntity& entity, double forward, double strafe, double speed) {
    const double length = (forward * forward) + (strafe * strafe);
    if (length < 1.0e-7) {
        return;
    }
    const double scale = length > 1.0 ? speed / std::sqrt(length) : speed;
    const double x = strafe * scale;
    const double z = forward * scale;
    const double radians = static_cast<double>(entity.yaw) * std::numbers::pi / 180.0;
    const double sinYaw = std::sin(radians);
    const double cosYaw = std::cos(radians);
    entity.velocityX += (x * cosYaw) - (z * sinYaw);
    entity.velocityZ += (z * cosYaw) + (x * sinYaw);
}

/// parity: `Entity.getInputVector` with its upward part, as a flier's input has one.
void addInput3(ServerEntity& entity, double strafe, double up, double forward, double speed) {
    const double length = (strafe * strafe) + (up * up) + (forward * forward);
    if (length < 1.0e-7) {
        return;
    }
    const double scale = length > 1.0 ? speed / std::sqrt(length) : speed;
    const double x = strafe * scale;
    const double z = forward * scale;
    const auto radians = entity.yaw * (std::numbers::pi_v<float> / 180.0F);
    const auto sinYaw = static_cast<double>(std::sin(radians));
    const auto cosYaw = static_cast<double>(std::cos(radians));
    entity.velocityX += (x * cosYaw) - (z * sinYaw);
    entity.velocityY += up * scale;
    entity.velocityZ += (z * cosYaw) + (x * sinYaw);
}

/// parity: `Entity.move(SELF)`, or the straight add of a mob with `noPhysics`.
void moveBy(world::WorldState& world, ServerEntity& entity, bool noPhysics) {
    const world::WorldState::BlockReadScope readScope{world};
    if (noPhysics) {
        entity.x += entity.velocityX;
        entity.y += entity.velocityY;
        entity.z += entity.velocityZ;
        entity.onGround = false;
        entity.horizontallyBlocked = false;
        return;
    }
    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved = entityCollision::collideWithStep(
        blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ,
        entity.tuning != nullptr ? entity.attributeWithModifiers("minecraft:step_height") : kStepHeight,
        entity.onGround);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    const bool collidedY = moved[1] != entity.velocityY;
    entity.onGround = collidedY && entity.velocityY < 0.0;
    entity.horizontallyBlocked = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (collidedY) {
        entity.velocityY = 0.0;
    }
}

} // namespace

void travelAir(world::WorldState& world, ServerEntity& entity, const Input& input, double speed, double gravity,
               bool omnidirectional, bool noPhysics) {
    const world::WorldState::BlockReadScope readScope{world};
    const double blockFriction =
        entity.onGround ? static_cast<double>(registry::blockMovement::frictionOf(blockUnder(world, entity))) : 1.0;
    addInput3(entity, input.strafe, input.up, input.forward, frictionInfluencedSpeed(entity, speed, blockFriction));
    moveBy(world, entity, noPhysics);
    entity.velocityY -= gravity;
    const double horizontalDrag = blockFriction * kAirDrag;
    entity.velocityX *= horizontalDrag;
    entity.velocityY *= omnidirectional ? kAirDrag : kVerticalDrag;
    entity.velocityZ *= horizontalDrag;
}

void travelFlying(world::WorldState& world, ServerEntity& entity, const Input& input, float airSpeed,
                  world::Submersion in, bool noPhysics) {
    // parity: `LivingEntity.travelFlying`.
    constexpr double kFluidInput = static_cast<double>(0.02F);
    constexpr double kWaterKept = static_cast<double>(0.8F);
    constexpr double kLavaKept = static_cast<double>(0.5F);
    const bool fluid = in == world::Submersion::Water || in == world::Submersion::Lava;
    addInput3(entity, input.strafe, input.up, input.forward, fluid ? kFluidInput : static_cast<double>(airSpeed));
    moveBy(world, entity, noPhysics);
    const double kept =
        in == world::Submersion::Water ? kWaterKept : (in == world::Submersion::Lava ? kLavaKept : kAirDrag);
    entity.velocityX *= kept;
    entity.velocityY *= kept;
    entity.velocityZ *= kept;
}

void travel(world::WorldState& world, ServerEntity& entity, double forward, double strafe, double speed,
            double gravity) {
    const world::WorldState::BlockReadScope readScope{world};
    const double blockFriction =
        entity.onGround ? static_cast<double>(registry::blockMovement::frictionOf(blockUnder(world, entity))) : 1.0;
    addInput(entity, forward, strafe, frictionInfluencedSpeed(entity, speed, blockFriction));

    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved = entityCollision::collideWithStep(
        blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ,
        // parity: `Frog`, `Axolotl` and `Turtle` step a whole block and never jump on a walk.
        entity.tuning != nullptr || entity.type().path() == "frog" || entity.type().path() == "axolotl" ||
                entity.type().path() == "turtle"
            ? entity.attributeWithModifiers("minecraft:step_height")
            : kStepHeight,
        entity.onGround);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    const bool collidedY = moved[1] != entity.velocityY;
    entity.onGround = collidedY && entity.velocityY < 0.0;
    const bool blockedSideways = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (collidedY) {
        entity.velocityY = 0.0;
    }

    // parity: gravity comes off after the move, and the drag after that; a long jump keeps it all.
    entity.velocityY -= entity.noGravity
                            ? 0.0
                            : (entity.tuning != nullptr ? entity.attributeWithModifiers("minecraft:gravity") : gravity);
    const double horizontalDrag = entity.discardFriction ? 1.0 : blockFriction * kAirDrag;
    entity.velocityX *= horizontalDrag;
    entity.velocityY *= kVerticalDrag;
    entity.velocityZ *= horizontalDrag;
    entity.horizontallyBlocked = blockedSideways;
}

void travelInWater(world::WorldState& world, ServerEntity& entity, double forward, double strafe) {
    const world::WorldState::BlockReadScope readScope{world};
    addInput(entity, forward, strafe, kWaterInput);
    const double before = entity.y;

    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved =
        entityCollision::collide(blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    entity.onGround = moved[1] != entity.velocityY && entity.velocityY < 0.0;
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    entity.horizontallyBlocked = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (moved[1] != entity.velocityY) {
        entity.velocityY = 0.0;
    }

    entity.velocityX *= kWaterDrag;
    entity.velocityZ *= kWaterDrag;
    // parity: `getFluidFallingAdjustedMovement`, a sixteenth of the gravity while sinking.
    entity.velocityY = (entity.velocityY * kVerticalWaterDrag) - (kGravity / kSinkShare);
    // parity: `LivingEntity.travelInWater` hops against a bank there is room on top of.
    const bool trying = std::exchange(entity.fluidJumping, false) || !entity.passengerIds.empty() ||
                        (entity.targetId.has_value() && entity.type().path() == "drowned");
    if (entity.horizontallyBlocked && trying) {
        const double rise = entity.velocityY + 0.6 - entity.y + before;
        const Aabb above = Aabb::of(entity.x + entity.velocityX, entity.y + rise, entity.z + entity.velocityZ,
                                    entity.width(), entity.height());
        const std::optional<std::int32_t> there =
            world.blockState(static_cast<std::int32_t>(std::floor(entity.x + entity.velocityX)),
                             static_cast<std::int32_t>(std::floor(entity.y + rise)),
                             static_cast<std::int32_t>(std::floor(entity.z + entity.velocityZ)));
        if (!entityCollision::collides(blocksOf(world), above) &&
            !(there.has_value() && registry::blockFluids::hasWaterFluid(*there))) {
            entity.velocityY = 0.3;
        }
    }
}

void moveByVelocity(world::WorldState& world, ServerEntity& entity) {
    const world::WorldState::BlockReadScope readScope{world};
    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved =
        entityCollision::collide(blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    entity.onGround = moved[1] != entity.velocityY && entity.velocityY < 0.0;
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    entity.horizontallyBlocked = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (moved[1] != entity.velocityY) {
        entity.velocityY = 0.0;
    }
}

void travelInWaterFish(world::WorldState& world, ServerEntity& entity, double forward, bool noTarget) {
    // parity: `moveRelative(0.01F, input)`, `move`, then 0.9 of the speed kept on every axis.
    constexpr double kFishInput = 0.01;
    constexpr double kFishDrag = 0.9;
    constexpr double kFishSink = 0.005;
    const world::WorldState::BlockReadScope readScope{world};
    addInput(entity, forward, 0.0, kFishInput);

    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved =
        entityCollision::collide(blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    entity.onGround = moved[1] != entity.velocityY && entity.velocityY < 0.0;
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    entity.horizontallyBlocked = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (moved[1] != entity.velocityY) {
        entity.velocityY = 0.0;
    }

    entity.velocityX *= kFishDrag;
    entity.velocityY *= kFishDrag;
    entity.velocityZ *= kFishDrag;
    if (noTarget) {
        entity.velocityY -= kFishSink;
    }
}

void travelInWaterGuardian(world::WorldState& world, ServerEntity& entity, double forward, bool moving, bool noTarget) {
    // parity: `moveRelative(0.1F, input)`, `move`, then 0.9 of the speed kept on every axis.
    constexpr double kGuardianInput = 0.1;
    constexpr double kGuardianDrag = 0.9;
    constexpr double kGuardianSink = 0.005;
    const world::WorldState::BlockReadScope readScope{world};
    addInput(entity, forward, 0.0, kGuardianInput);

    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved =
        entityCollision::collide(blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    entity.onGround = moved[1] != entity.velocityY && entity.velocityY < 0.0;
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    entity.horizontallyBlocked = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (moved[1] != entity.velocityY) {
        entity.velocityY = 0.0;
    }

    entity.velocityX *= kGuardianDrag;
    entity.velocityY *= kGuardianDrag;
    entity.velocityZ *= kGuardianDrag;
    if (!moving && noTarget) {
        entity.velocityY -= kGuardianSink;
    }
}

void swimStep(world::WorldState& world, ServerEntity& entity, double forward, double up, double speed) {
    const world::WorldState::BlockReadScope readScope{world};
    const double length = (forward * forward) + (up * up);
    if (length >= 1.0e-7) {
        const double scale = length > 1.0 ? speed / std::sqrt(length) : speed;
        const double radians = static_cast<double>(entity.yaw) * std::numbers::pi / 180.0;
        entity.velocityX -= forward * scale * std::sin(radians);
        entity.velocityY += up * scale;
        entity.velocityZ += forward * scale * std::cos(radians);
    }
    const Aabb box = Aabb::of(entity.x, entity.y, entity.z, entity.width(), entity.height());
    const std::array<double, 3> moved =
        entityCollision::collide(blocksOf(world), box, entity.velocityX, entity.velocityY, entity.velocityZ);
    entity.x += moved[0];
    entity.y += moved[1];
    entity.z += moved[2];
    entity.onGround = moved[1] != entity.velocityY && entity.velocityY < 0.0;
    const bool collidedX = !nearlyEqual(moved[0], entity.velocityX);
    const bool collidedZ = !nearlyEqual(moved[2], entity.velocityZ);
    entity.horizontallyBlocked = collidedX || collidedZ;
    if (collidedX) {
        entity.velocityX = 0.0;
    }
    if (collidedZ) {
        entity.velocityZ = 0.0;
    }
    if (moved[1] != entity.velocityY) {
        entity.velocityY = 0.0;
    }
}

void travelSwimming(world::WorldState& world, ServerEntity& entity, double forward, double up, double speed,
                    bool sinks) {
    constexpr double kKept = 0.9;
    constexpr double kSink = 0.005;
    swimStep(world, entity, forward, up, speed);
    entity.velocityX *= kKept;
    entity.velocityY *= kKept;
    entity.velocityZ *= kKept;
    if (sinks) {
        entity.velocityY -= kSink;
    }
}

void jump(world::WorldState& world, ServerEntity& entity) {
    if (!entity.onGround) {
        return;
    }
    // parity: `LivingEntity.aiStep` asks `EntityJumpEvent` right before `jumpFromGround`.
    if (!world.events().allowed(&server::plugins::pluginEventTypes::entityJump,
                                [&](server::plugins::PluginEvent& event) {
                                    plugins::hookEvents::entity(event, world.eventWorld(), entity);
                                })) {
        return;
    }
    const double power =
        entity.tuning != nullptr ? entity.attributeWithModifiers("minecraft:jump_strength") : kJumpPower;
    entity.velocityY = power * static_cast<double>(registry::blockMovement::jumpFactorOf(blockUnder(world, entity)));
}

} // namespace basalt::server::runtime::entity::livingMovement
