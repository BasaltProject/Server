#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/BlockRay.hpp>
#include <basalt/server/runtime/entity/CreakingNavigation.hpp>
#include <basalt/server/runtime/entity/FlyingMovement.hpp>
#include <basalt/server/runtime/entity/FlyingPathFinder.hpp>
#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/Nautiluses.hpp>
#include <basalt/server/runtime/entity/PathFinder.hpp>
#include <basalt/server/runtime/entity/PathTypes.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/SwimPath.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goal.hpp>
#include <basalt/server/runtime/entity/ai/GoalSelector.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace basalt::server::runtime::entity::ai {
namespace {

namespace reg = server::registry;

constexpr double kDegrees = 180.0 / std::numbers::pi;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

[[nodiscard]] bool inLiquid(world::WorldState& world, const ServerEntity& mob) {
    const std::optional<std::int32_t> state = world.blockState(blockOf(mob.x), blockOf(mob.y), blockOf(mob.z));
    return state.has_value() && (reg::blockFluids::hasWaterFluid(*state) || inWater(world, mob) ||
                                 world::fluids::of(*state) == world::Submersion::Lava);
}

/// parity: `GroundPathNavigation.findSurfacePosition`: down to the ground from the air, up out of a solid block.
[[nodiscard]] std::array<std::int32_t, 3> surfaceTarget(world::WorldState& world, std::array<std::int32_t, 3> pos) {
    constexpr std::int32_t kScan = 64;
    const auto air = [&](std::int32_t y) {
        const std::optional<std::int32_t> state = world.blockState(pos[0], y, pos[2]);
        return state.has_value() && reg::blocks::isAir(*state);
    };
    if (air(pos[1])) {
        for (std::int32_t y = pos[1] - 1; y >= pos[1] - kScan; --y) {
            if (!air(y)) {
                return {pos[0], y + 1, pos[2]};
            }
        }
    }
    for (std::int32_t step = 0; step < kScan; ++step) {
        const std::optional<std::int32_t> state = world.blockState(pos[0], pos[1], pos[2]);
        if (!state.has_value() || !reg::blockShapes::isSolidState(*state)) {
            break;
        }
        ++pos[1];
    }
    return pos;
}

[[nodiscard]] std::optional<std::vector<std::array<std::int32_t, 3>>>
pathFor(world::WorldState& world, const ServerEntity& mob, double x, double y, double z, std::int32_t reachRange = 1) {
    // parity: `AmphibiousPathNavigation`.
    if (const std::string_view path = mob.type().path();
        path == "frog" || path == "axolotl" || path == "turtle" || path == "drowned") {
        const double range = mob.attributeWithModifiers("minecraft:follow_range");
        const std::array<std::int32_t, 3> start =
            pathFinder::amphibiousStartOf(world, mob.x, mob.y, mob.z, mob.width(), mob.onGround, inWater(world, mob));
        const std::array<std::array<std::int32_t, 3>, 1> targets{{{blockOf(x), blockOf(y + 0.5), blockOf(z)}}};
        const std::optional<pathFinder::Route> route =
            pathFinder::findRoute(world, start[0], start[1], start[2], targets,
                                  pathFinder::bodied(mob, {.accuracy = reachRange,
                                                           .maxPathLength = static_cast<float>(range),
                                                           .maxVisited = static_cast<std::int32_t>(range * 16.0),
                                                           .amphibious = true,
                                                           .maluses = pathTypes::of(mob.type())}));
        if (!route.has_value()) {
            return std::nullopt;
        }
        return route->nodes;
    }
    if (swimsSmoothly(mob) && !nautiluses::isNautilus(mob.type())) {
        // parity: `SwimNodeEvaluator.getStart`, the floor of the box's corner half a block up.
        const double half = mob.width() / 2.0;
        return swimPath::find(world, {blockOf(mob.x - half), blockOf(mob.y + 0.5), blockOf(mob.z - half)},
                              {blockOf(x), blockOf(y), blockOf(z)}, true);
    }
    // parity: `WaterBoundPathNavigation` over `SwimNodeEvaluator(false)`, water only and no breaching.
    if (isFish(mob) || isGuardian(mob) || nautiluses::isNautilus(mob.type())) {
        const double half = mob.width() / 2.0;
        return swimPath::find(world, {blockOf(mob.x - half), blockOf(mob.y + 0.5), blockOf(mob.z - half)},
                              {blockOf(x), blockOf(y), blockOf(z)}, false);
    }
    // parity: `FlyingPathNavigation`, and `HappyGhast.createBabyNavigation` for a young one.
    if (flyingMovement::usesFlyingPath(mob.type()) || (mob.type().path() == "happy_ghast" && mob.age < 0)) {
        const double range = mob.attributeWithModifiers("minecraft:follow_range");
        const flyingPathFinder::Footprint size{.width = static_cast<std::int32_t>(std::floor(mob.width() + 1.0)),
                                               .height = static_cast<std::int32_t>(std::floor(mob.height() + 1.0))};
        const flyingPathFinder::Mob flier{
            .maluses = pathTypes::of(mob.type(), mob.fireTicks > 0 || inWater(world, mob)),
            .at = std::array<std::int32_t, 3>{blockOf(mob.x), blockOf(mob.y), blockOf(mob.z)}};
        std::vector<std::array<std::int32_t, 3>> path = flyingPathFinder::find(
            world, size, {blockOf(mob.x), blockOf(mob.y + 0.5), blockOf(mob.z)}, {blockOf(x), blockOf(y), blockOf(z)},
            static_cast<std::int32_t>(range * 16.0), range, flier);
        return path;
    }
    // parity: `CopperGolem`'s navigation, forty-eight blocks long and through doors.
    if (mob.copperGolem != nullptr) {
        constexpr float kGolemPathLength = 48.0F;
        const std::array<std::int32_t, 3> start = pathFinder::startOf(world, mob.x, mob.y, mob.z, mob.onGround);
        const std::array<std::array<std::int32_t, 3>, 1> targets{{{blockOf(x), blockOf(y), blockOf(z)}}};
        const std::optional<pathFinder::Route> route = pathFinder::findRoute(
            world, start[0], start[1], start[2], targets,
            pathFinder::bodied(mob, {.accuracy = reachRange,
                                     .maxPathLength = kGolemPathLength,
                                     .maxVisited = static_cast<std::int32_t>(kGolemPathLength * 16.0F),
                                     .openDoors = true,
                                     .maluses = pathTypes::of(mob.type(), mob.fireTicks > 0 || inWater(world, mob))}));
        if (!route.has_value()) {
            return std::nullopt;
        }
        return route->nodes;
    }
    const std::string_view kind = mob.type().path();
    // parity: `Zombie.setCanBreakDoors` gives the navigation `setCanOpenDoors`.
    const bool breaksDoors = mob.sourceNbt.has_value() && mob.sourceNbt->getBoolean("CanBreakDoors");
    const bool opensDoors =
        mob.navigationOpensDoors.value_or(kind == "villager" || kind == "copper_golem" || breaksDoors) &&
        mob.navigationPassesDoors.value_or(true);
    // parity: `Villager` floats without a `FloatGoal`.
    const bool floats = mob.navigationFloats.value_or(
        kind == "villager" ||
        (mob.goals != nullptr && mob.goals->holds([](const Goal& goal) { return goal.floats(); })));
    // parity: `GroundPathNavigation.canUpdatePath`, no new path in mid air.
    if (!mob.onGround && !mob.vehicleId.has_value() && !inLiquid(world, mob)) {
        return std::nullopt;
    }
    // parity: `PathNavigation.getMaxPathLength` and the sixteen visited nodes per block of it.
    constexpr double kRequiredPathLength = 16.0;
    const double range = std::max(mob.attributeWithModifiers("minecraft:follow_range"), kRequiredPathLength);
    const std::array<std::int32_t, 3> start = pathFinder::startOf(world, mob.x, mob.y, mob.z, mob.onGround);
    const std::array<std::array<std::int32_t, 3>, 1> targets{
        {surfaceTarget(world, {blockOf(x), blockOf(y), blockOf(z)})}};
    const std::optional<pathFinder::Route> route = pathFinder::findRoute(
        world, start[0], start[1], start[2], targets,
        pathFinder::bodied(mob, {.accuracy = reachRange,
                                 .maxPathLength = static_cast<float>(range),
                                 .maxVisited = static_cast<std::int32_t>(range * 16.0),
                                 .openDoors = opensDoors,
                                 .floats = floats,
                                 .maluses = pathTypes::of(mob.type(), mob.fireTicks > 0 || inWater(world, mob))}));
    if (!route.has_value() || route->nodes.empty()) {
        return std::nullopt;
    }
    std::vector<std::array<std::int32_t, 3>> nodes = route->nodes;
    // parity: `GroundPathNavigation.trimPath` under `setAvoidSun`, for one that is not in the sun already.
    if (mob.navigationWatch.avoidsSun &&
        !navigation::seesSky(world, blockOf(mob.x), blockOf(mob.y + 0.5), blockOf(mob.z))) {
        const auto lit = std::ranges::find_if(
            nodes, [&world](const auto& node) { return navigation::seesSky(world, node[0], node[1], node[2]); });
        nodes.erase(lit, nodes.end());
    }
    return nodes;
}

} // namespace

namespace navigation {
namespace {

/// parity: `PathNavigation.maxDistanceToWaypoint`, which is the mob's own width or 0.75.
[[nodiscard]] double waypointRange(const ServerEntity& mob) {
    const double width = mob.width();
    return width > 0.75 ? width / 2.0 : 0.75 - width / 2.0;
}

[[nodiscard]] bool climbsWalls(const ServerEntity& mob) {
    const std::string_view path = mob.type().path();
    return path == "spider" || path == "cave_spider";
}

void rememberWallClimbTarget(ServerEntity& mob, const std::array<double, 3>& target) {
    if (climbsWalls(mob)) {
        mob.navigationWatch.wallClimbTarget = {blockOf(target[0]), blockOf(target[1]), blockOf(target[2])};
    }
}

/// parity: `WallClimberNavigation.tick` without a path, straight at the target until it is reached.
void tickWallClimb(ServerEntity& mob) {
    std::optional<std::array<std::int32_t, 3>>& target = mob.navigationWatch.wallClimbTarget;
    if (!target.has_value()) {
        return;
    }
    const auto within = [&mob, at = *target](double blockY) {
        const double dx = at[0] + 0.5 - mob.x;
        const double dy = blockY + 0.5 - mob.y;
        const double dz = at[2] + 0.5 - mob.z;
        return (dx * dx) + (dy * dy) + (dz * dz) < mob.width() * mob.width();
    };
    const std::array<std::int32_t, 3> at = *target;
    if (within(at[1]) || (mob.y > at[1] && within(std::floor(mob.y)))) {
        target.reset();
        return;
    }
    moveControl::setWanted(mob, at[0], at[1], at[2], mob.moveSpeed);
}

/// parity: `moveTo(Path, speed)`.
bool start(ServerEntity& mob, std::vector<std::array<std::int32_t, 3>> nodes, const std::array<double, 3>& target,
           double speedModifier, std::int32_t reachRange) {
    if (nodes.empty()) {
        return false;
    }
    resetStuckTimeout(mob);
    // parity: `PathNavigation.moveTo`, the same path again keeps its place and its stuck check.
    const bool changed = !mob.path.has_value() || *mob.path != nodes;
    if (changed) {
        mob.path = std::move(nodes);
        mob.pathIndex = 0;
        mob.navigationWatch.lastStuckCheck = mob.navigationWatch.tick;
        mob.navigationWatch.lastStuckCheckPos = {mob.x, mob.y, mob.z};
    }
    rememberWallClimbTarget(mob, target);
    mob.walkTarget = target;
    mob.navigationWatch.goal = target;
    mob.navigationWatch.reachRange = reachRange;
    mob.navigationWatch.blockVersion.reset();
    mob.moveSpeed = speedModifier;
    return true;
}

} // namespace

void resetStuckTimeout(ServerEntity& mob) {
    mob.navigationWatch.timeoutNode = {};
    mob.navigationWatch.timeoutTimer = 0;
    mob.navigationWatch.timeoutLimit = 0.0;
    mob.navigationWatch.stuck = false;
}

bool moveTo(world::WorldState& world, ServerEntity& mob, double x, double y, double z, double speedModifier,
            std::int32_t reachRange) {
    // parity: `Creaking.CreakingPathNavigation`, a navigation of its own.
    if (mob.creaking != nullptr) {
        return creakingNavigation::moveTo(world, mob, x, y, z, reachRange, speedModifier);
    }
    std::optional<std::vector<std::array<std::int32_t, 3>>> path = pathFor(world, mob, x, y, z, reachRange);
    if (!path.has_value() || path->empty()) {
        rememberWallClimbTarget(mob, {x, y, z});
        if (climbsWalls(mob)) {
            mob.moveSpeed = speedModifier;
        }
        return climbsWalls(mob);
    }
    return start(mob, std::move(*path), {x, y, z}, speedModifier, reachRange);
}

std::vector<std::array<std::int32_t, 3>> findPath(world::WorldState& world, ServerEntity& mob, double x, double y,
                                                  double z, std::int32_t reachRange) {
    std::optional<std::vector<std::array<std::int32_t, 3>>> path = pathFor(world, mob, x, y, z, reachRange);
    return path.has_value() ? std::move(*path) : std::vector<std::array<std::int32_t, 3>>{};
}

bool follow(ServerEntity& mob, std::vector<std::array<std::int32_t, 3>> nodes, const std::array<double, 3>& target,
            double speedModifier, std::int32_t reachRange) {
    return start(mob, std::move(nodes), target, speedModifier, reachRange);
}

bool isDone(const ServerEntity& mob) {
    return !mob.path.has_value() || mob.pathIndex >= static_cast<std::int32_t>(mob.path->size());
}

void stop(ServerEntity& mob) {
    mob.path.reset();
    mob.walkTarget.reset();
    mob.pathIndex = 0;
}

namespace {

/// parity: `PathNavigation` temp mob position, `WaterBoundPathNavigation` measures from the box centre.
[[nodiscard]] bool usesWaterNavigation(const ServerEntity& mob) {
    return isFish(mob) || isGuardian(mob) || mob.type().path() == "dolphin" || nautiluses::isNautilus(mob.type());
}

/// parity: `AmphibiousPathNavigation`, which measures from the box centre too.
[[nodiscard]] bool usesAmphibiousNavigation(const ServerEntity& mob) {
    const std::string_view path = mob.type().path();
    return path == "frog" || path == "axolotl" || path == "turtle" || path == "drowned";
}

/// parity: `Path.getEntityPosAtNode`.
[[nodiscard]] double nodeOffset(const ServerEntity& mob) {
    return static_cast<double>(static_cast<std::int32_t>(mob.width() + 1.0)) * 0.5;
}

/// parity: `PathNavigation.shouldTargetNextNodeInDirection` and both water `canMoveDirectly`.
[[nodiscard]] bool shouldTargetNextNode(world::WorldState& world, const ServerEntity& mob,
                                        const std::array<double, 3>& position) {
    const auto next = static_cast<std::size_t>(mob.pathIndex) + 1;
    if (next >= mob.path->size()) {
        return false;
    }
    const std::array<std::int32_t, 3>& current = (*mob.path)[static_cast<std::size_t>(mob.pathIndex)];
    const std::array<std::int32_t, 3>& after = (*mob.path)[next];
    const double toCurrentX = current[0] + nodeOffset(mob) - position[0];
    const double toCurrentY = current[1] - position[1];
    const double toCurrentZ = current[2] + nodeOffset(mob) - position[2];
    const double toCurrent = (toCurrentX * toCurrentX) + (toCurrentY * toCurrentY) + (toCurrentZ * toCurrentZ);
    if (toCurrent >= 4.0) {
        return false;
    }
    if (usesWaterNavigation(mob) || (usesAmphibiousNavigation(mob) && inWater(world, mob))) {
        // parity: `getNextEntityPos`, then `isClearForMovementBetween` with the collision shapes only.
        const double offset = nodeOffset(mob);
        const entity::blockRay::ClipViewer viewer{.feetY = mob.y};
        if (!entity::blockRay::clips(world, position[0], position[1], position[2], current[0] + offset,
                                     current[1] + (mob.height() * 0.5), current[2] + offset,
                                     entity::blockRay::ClipShape::Collider, viewer)) {
            return true;
        }
    }
    const double toNextX = after[0] + nodeOffset(mob) - position[0];
    const double toNextY = after[1] - position[1];
    const double toNextZ = after[2] + nodeOffset(mob) - position[2];
    const double toNext = (toNextX * toNextX) + (toNextY * toNextY) + (toNextZ * toNextZ);
    if (toNext >= toCurrent && toCurrent >= 0.5) {
        return false;
    }
    const double dot = (toCurrentX * toNextX) + (toCurrentY * toNextY) + (toCurrentZ * toNextZ);
    return dot / (std::sqrt(toCurrent) * std::sqrt(toNext)) < 0.0;
}

/// parity: `canCutCorner`, which a door node refuses.
[[nodiscard]] bool canCutCorner(world::WorldState& world, const std::array<std::int32_t, 3>& node) {
    const std::optional<std::int32_t> state = world.blockState(node[0], node[1], node[2]);
    return !state.has_value() || !pathFinder::isMobDoor(*state);
}

} // namespace

bool canUpdatePath(world::WorldState& world, const ServerEntity& mob) {
    if (isFish(mob) || isGuardian(mob) || mob.type().path() == "dolphin") {
        return inLiquid(world, mob);
    }
    return swimsSmoothly(mob) || usesAmphibiousNavigation(mob) || flyingMovement::usesFlyingPath(mob.type()) ||
           mob.onGround || mob.vehicleId.has_value() || inLiquid(world, mob);
}

void detectStuck(ServerEntity& mob, const std::array<double, 3>& position, std::int64_t time) {
    ServerEntity::NavigationWatch& watch = mob.navigationWatch;
    if (watch.tick - watch.lastStuckCheck > 100) {
        const float speed = mob.aiSpeed >= 1.0F ? mob.aiSpeed : mob.aiSpeed * mob.aiSpeed;
        const float threshold = speed * 100.0F * 0.25F;
        const double dx = position[0] - watch.lastStuckCheckPos[0];
        const double dy = position[1] - watch.lastStuckCheckPos[1];
        const double dz = position[2] - watch.lastStuckCheckPos[2];
        watch.stuck = (dx * dx) + (dy * dy) + (dz * dz) < static_cast<double>(threshold * threshold);
        if (watch.stuck) {
            stop(mob);
        }
        watch.lastStuckCheck = watch.tick;
        watch.lastStuckCheckPos = position;
    }
    if (isDone(mob)) {
        return;
    }
    const std::array<std::int32_t, 3>& node = (*mob.path)[static_cast<std::size_t>(mob.pathIndex)];
    if (node == watch.timeoutNode) {
        watch.timeoutTimer += time - watch.lastTimeoutCheck;
    } else {
        watch.timeoutNode = node;
        const double dx = position[0] - (node[0] + nodeOffset(mob));
        const double dy = position[1] - node[1];
        const double dz = position[2] - (node[2] + nodeOffset(mob));
        const double distance = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
        watch.timeoutLimit = mob.aiSpeed > 0.0F ? distance / static_cast<double>(mob.aiSpeed) * 20.0 : 0.0;
    }
    if (watch.timeoutLimit > 0.0 && static_cast<double>(watch.timeoutTimer) > watch.timeoutLimit * 3.0) {
        resetStuckTimeout(mob);
        stop(mob);
    }
    watch.lastTimeoutCheck = time;
}

void tick(world::WorldState& world, ServerEntity& mob) {
    if (mob.creaking != nullptr) {
        creakingNavigation::tick(world, mob);
        return;
    }
    mob.navigationWatch.tick++;
    followBlockChanges(world, mob);
    if (isDone(mob)) {
        if (mob.path.has_value()) {
            stop(mob);
        }
        tickWallClimb(mob);
        return;
    }
    // parity: `followThePath`: one node a tick at most, then the stuck check.
    const double range = waypointRange(mob);
    // parity: `WaterBoundPathNavigation.getMaxVerticalDistanceToWaypoint`.
    const bool amphibious = usesAmphibiousNavigation(mob);
    const double vertical = (swimsSmoothly(mob) && !amphibious) || isFish(mob) || isGuardian(mob) ? 0.5 : 1.0;
    const std::array<std::int32_t, 3>& current = (*mob.path)[static_cast<std::size_t>(mob.pathIndex)];
    const bool close = std::abs(mob.x - (current[0] + nodeOffset(mob))) < range &&
                       std::abs(mob.z - (current[2] + nodeOffset(mob))) < range &&
                       std::abs(mob.y - current[1]) < vertical;
    // parity: `PathNavigation.getTempMobPos`, the box centre in water and amphibious ones, else the feet.
    const bool centred = amphibious || usesWaterNavigation(mob);
    const std::array<double, 3> mobPos{mob.x, centred ? mob.y + (mob.height() * 0.5) : mob.y, mob.z};
    if (close || (canCutCorner(world, current) && shouldTargetNextNode(world, mob, mobPos))) {
        mob.pathIndex++;
        mob.navigationWatch.lastStuckCheck = mob.navigationWatch.tick;
        mob.navigationWatch.lastStuckCheckPos = mobPos;
    }
    detectStuck(mob, mobPos, mob.navigationWatch.tick);
    if (isDone(mob)) {
        stop(mob);
        return;
    }
    const std::array<std::int32_t, 3>& node = (*mob.path)[static_cast<std::size_t>(mob.pathIndex)];
    moveControl::setWanted(mob, node[0] + nodeOffset(mob), static_cast<double>(node[1]), node[2] + nodeOffset(mob),
                           mob.moveSpeed);
}

} // namespace navigation

namespace moveControl {
namespace {

/// parity: the 2.5e-7 under which vanilla calls it arrived.
constexpr double kArrived = 2.5000003e-7;
constexpr float kArrivedFloat = 2.5000003E-7F;

/// parity: `rotlerp`'s own ninety degrees a tick.
constexpr float kTurnRate = 90.0F;

/// parity: `Entity.isInWater` and `isEyeInFluid(WATER)` of a fish, which count the fluid state of the block.
[[nodiscard]] bool holdsWater(world::WorldState& world, double x, double y, double z) {
    const std::optional<std::int32_t> state = world.blockState(blockOf(x), blockOf(y), blockOf(z));
    return state.has_value() && reg::blockFluids::hasWaterFluid(*state);
}

/// parity: `FishMoveControl.tick` with `AbstractFish.travelInWater`.
void tickFish(world::WorldState& world, ServerEntity& mob, double speed) {
    constexpr double kLift = 0.005;
    constexpr float kSpeedLerp = 0.125F;
    constexpr double kClimb = 0.1;
    if (holdsWater(world, mob.x, mob.y + mobBreathing::eyeHeightOf(mob), mob.z)) {
        mob.velocityY += kLift;
    }
    if (mob.moving && !navigation::isDone(mob)) {
        const auto wanted = static_cast<float>(mob.moveSpeed * speed);
        mob.aiSpeed = mob.aiSpeed + (kSpeedLerp * (wanted - mob.aiSpeed));
        const double dx = mob.wantedX - mob.x;
        const double dy = mob.wantedY - mob.y;
        const double dz = mob.wantedZ - mob.z;
        if (dy != 0.0) {
            const double distance = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
            mob.velocityY += static_cast<double>(mob.aiSpeed) * (dy / distance) * kClimb;
        }
        if (dx != 0.0 || dz != 0.0) {
            mob.yaw = rotlerp(mob.yaw, static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F, kTurnRate);
        }
    } else {
        mob.aiSpeed = 0.0F;
    }
    mob.moving = false;
    // parity: `Mob.setSpeed` also sets the forward input to the same number.
    livingMovement::travelInWaterFish(world, mob, static_cast<double>(mob.aiSpeed), !mob.targetId.has_value());
}

/// parity: `GuardianMoveControl.tick` with `Guardian.travelInWater`.
void tickGuardian(world::WorldState& world, ServerEntity& mob, double speed) {
    constexpr float kSpeedLerp = 0.125F;
    constexpr double kLookLerp = 0.125;
    constexpr double kClimb = 0.1;
    bool moving = false;
    if (mob.moving && !navigation::isDone(mob)) {
        const double dx = mob.wantedX - mob.x;
        const double dy = mob.wantedY - mob.y;
        const double dz = mob.wantedZ - mob.z;
        const double length = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
        const double xd = dx / length;
        const double yd = dy / length;
        const double zd = dz / length;
        mob.yaw = rotlerp(mob.yaw, static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F, kTurnRate);
        const auto wanted = static_cast<float>(mob.moveSpeed * speed);
        const float newSpeed = mob.aiSpeed + (kSpeedLerp * (wanted - mob.aiSpeed));
        mob.aiSpeed = newSpeed;
        const double phase = static_cast<double>(mob.tickCount + mob.entityId());
        const double push = std::sin(phase * 0.5) * 0.05;
        const double yawRadians = static_cast<double>(mob.yaw) * std::numbers::pi / 180.0;
        const double cosYaw = std::cos(yawRadians);
        const double sinYaw = std::sin(yawRadians);
        const double yPush = std::sin(phase * 0.75) * 0.05;
        mob.velocityX += push * cosYaw;
        mob.velocityY += (yPush * (sinYaw + cosYaw) * 0.25) + (static_cast<double>(newSpeed) * yd * kClimb);
        mob.velocityZ += push * sinYaw;
        const double lookX = mob.x + (xd * 2.0);
        const double lookY = mob.y + mobBreathing::eyeHeightOf(mob) + (yd / length);
        const double lookZ = mob.z + (zd * 2.0);
        // parity: the look target eases an eighth of the way from the old one, or is the new one when not looking.
        if (mob.lookTicks > 0) {
            const double oldX = mob.lookX;
            const double oldY = mob.lookY;
            const double oldZ = mob.lookZ;
            lookControl::lookAt(mob, oldX + (kLookLerp * (lookX - oldX)), oldY + (kLookLerp * (lookY - oldY)),
                                oldZ + (kLookLerp * (lookZ - oldZ)));
        } else {
            lookControl::lookAt(mob, lookX, lookY, lookZ);
        }
        moving = true;
    } else {
        mob.aiSpeed = 0.0F;
    }
    mob.guardianMoving = moving;
    mob.moving = false;
    // parity: `Mob.setSpeed` also sets the forward input to the same number.
    livingMovement::travelInWaterGuardian(world, mob, static_cast<double>(mob.aiSpeed), moving,
                                          !mob.targetId.has_value());
}

} // namespace

void setWanted(ServerEntity& mob, double x, double y, double z, double speedModifier) {
    mob.wantedX = x;
    mob.wantedY = y;
    mob.wantedZ = z;
    mob.moveSpeed = speedModifier;
    mob.moving = true;
}

void setForward(ServerEntity& mob, double speedModifier) {
    mob.moveSpeed = speedModifier;
    mob.movingForward = true;
}

void strafe(ServerEntity& mob, double strafe, double forward, double speedModifier) {
    mob.strafing = true;
    mob.strafeRight = strafe;
    mob.strafeForward = forward;
    mob.moveSpeed = speedModifier;
}

void stop(ServerEntity& mob) {
    mob.moving = false;
    mob.movingForward = false;
}

float wrapDegrees(float degrees) {
    float wrapped = std::fmod(degrees, 360.0F);
    if (wrapped >= 180.0F) {
        wrapped -= 360.0F;
    }
    if (wrapped < -180.0F) {
        wrapped += 360.0F;
    }
    return wrapped;
}

float rotlerp(float from, float to, float max) {
    float difference = wrapDegrees(to - from);
    difference = std::clamp(difference, -max, max);
    return from + difference;
}

void tick(world::WorldState& world, ServerEntity& mob, double speed) {
    if (mob.type().path() == "turtle") {
        tickTurtle(world, mob, speed);
        return;
    }
    // parity: `Frog` and `Axolotl` keep their swimming `MoveControl` on land, which slows them down.
    if (swimsSmoothly(mob) || mob.type().path() == "frog" || mob.type().path() == "axolotl") {
        tickSwimming(world, mob, speed);
        return;
    }
    // parity: `Squid.travel` is `move(SELF, getDeltaMovement())`, in or out of water; `aiStep` owns drag and gravity.
    if (isSquid(mob)) {
        livingMovement::moveByVelocity(world, mob);
        mob.moving = false;
        return;
    }
    // parity: `AbstractFish.travel` swims only in water; out of it the land travel below runs.
    if (isFish(mob) && holdsWater(world, mob.x, mob.y, mob.z)) {
        tickFish(world, mob, speed);
        return;
    }
    // parity: `Guardian.travel` swims only in water; out of it the land travel below runs.
    if (isGuardian(mob) && holdsWater(world, mob.x, mob.y, mob.z)) {
        tickGuardian(world, mob, speed);
        return;
    }
    // parity: `GuardianMoveControl.tick` has no swim path out of water, it just `setMoving(false)`.
    if (isGuardian(mob)) {
        mob.guardianMoving = false;
    }
    if (mob.type().path() == "drowned" && tickDrowned(world, mob, speed)) {
        return;
    }
    // parity: `LivingEntity.travel` picks the fluid path first, with whatever `MoveControl` asked for.
    if (inWater(world, mob)) {
        double ahead = 0.0;
        const double dx = mob.wantedX - mob.x;
        const double dy = mob.wantedY - mob.y;
        const double dz = mob.wantedZ - mob.z;
        if (mob.moving && (dx * dx) + (dy * dy) + (dz * dz) >= kArrived) {
            mob.yaw = rotlerp(mob.yaw, static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F, kTurnRate);
            ahead = speed * mob.moveSpeed;
            mob.aiSpeed = static_cast<float>(ahead);
            // parity: `jumpInLiquid` for the step `MoveControl` wants to jump.
            if (dy > livingMovement::kStepHeight && (dx * dx) + (dz * dz) < std::max(1.0, mob.width())) {
                mob.velocityY += static_cast<double>(0.04F);
                mob.fluidJumping = true;
            }
        }
        livingMovement::travelInWater(world, mob, ahead, 0.0);
        mob.moving = false;
        return;
    }
    if (mob.type().path() == "rabbit") {
        tickRabbit(world, mob, speed);
        return;
    }
    if (mob.movingForward) {
        mob.movingForward = false;
        const double ahead = speed * mob.moveSpeed;
        livingMovement::travel(world, mob, ahead, 0.0, ahead);
        return;
    }
    if (mob.strafing) {
        // parity: `MoveControl.Operation.STRAFE`, `travel` on the raw strafe inputs at its speed.
        mob.strafing = false;
        const double amount = speed * mob.moveSpeed;
        mob.aiSpeed = static_cast<float>(amount);
        livingMovement::travel(world, mob, mob.strafeForward, mob.strafeRight, amount);
        return;
    }
    if (!mob.moving) {
        livingMovement::travel(world, mob, 0.0, 0.0, 0.0);
        return;
    }
    mob.moving = false;
    const double dx = mob.wantedX - mob.x;
    const double dy = mob.wantedY - mob.y;
    const double dz = mob.wantedZ - mob.z;
    if (dx * dx + dy * dy + dz * dz < kArrived) {
        livingMovement::travel(world, mob, 0.0, 0.0, 0.0);
        return;
    }
    const auto wanted = static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F;
    mob.yaw = rotlerp(mob.yaw, wanted, kTurnRate);
    // parity: `Mob.setSpeed` also sets the forward input to the same number.
    const double walk = speed * mob.moveSpeed;
    mob.aiSpeed = static_cast<float>(walk);
    // parity: the jump when the next step is above what the mob can climb or it stands inside a collision box.
    if (dy > livingMovement::kStepHeight && dx * dx + dz * dz < std::max(1.0, mob.width())) {
        livingMovement::jump(world, mob);
    } else if (mob.horizontallyBlocked && mob.onGround) {
        livingMovement::jump(world, mob);
    }
    livingMovement::travel(world, mob, walk, 0.0, walk);
}

void tickSwimming(world::WorldState& world, ServerEntity& mob, double speed) {
    // parity: `SmoothSwimmingMoveControl(85, 10, 0.02, 0.1, true)`; axolotl `0.1, 0.5, false`, nautilus `0.011, 0`.
    constexpr float kMaxTurnX = 85.0F;
    constexpr float kMaxTurnY = 10.0F;
    const bool axolotl = mob.type().path() == "axolotl";
    const bool nautilus = nautiluses::isNautilus(mob.type());
    const float kInWater = axolotl ? 0.1F : nautilus ? 0.011F : 0.02F;
    const float kOutOfWater = axolotl ? 0.5F : nautilus ? 0.0F : 0.1F;
    constexpr double kLift = 0.005;
    const bool wet = inWater(world, mob);
    if (wet && !axolotl) {
        mob.velocityY += kLift;
    }
    double forward = 0.0;
    double up = 0.0;
    double input = 0.0;
    if (mob.moving && !navigation::isDone(mob)) {
        const double dx = mob.wantedX - mob.x;
        const double dy = mob.wantedY - mob.y;
        const double dz = mob.wantedZ - mob.z;
        if ((dx * dx) + (dy * dy) + (dz * dz) >= static_cast<double>(kArrivedFloat)) {
            const float wanted = static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F;
            mob.yaw = rotlerp(mob.yaw, wanted, kMaxTurnY);
            mob.headYaw = mob.yaw;
            const auto full = static_cast<float>(mob.moveSpeed * speed);
            if (wet) {
                // parity: `AbstractFish.travelInWater` moves a tadpole at a hundredth, whatever its speed.
                input = static_cast<double>(isFish(mob) ? 0.01F : full * kInWater);
                const double flat = std::sqrt((dx * dx) + (dz * dz));
                if (std::abs(dy) > 1.0e-5 || flat > 1.0e-5) {
                    float pitch = -static_cast<float>(std::atan2(dy, flat) * kDegrees);
                    pitch = std::clamp(wrapDegrees(pitch), -kMaxTurnX, kMaxTurnX);
                    // parity: `MoveControl.rotateTowards`, five degrees a tick.
                    mob.pitch = mob.pitch + std::clamp(wrapDegrees(pitch - mob.pitch), -5.0F, 5.0F);
                }
                // parity: `zza`.
                const float radians = mob.pitch * std::numbers::pi_v<float> / 180.0F;
                forward = static_cast<double>(std::cos(radians) * full);
                up = -static_cast<double>(std::sin(radians) * full);
            } else {
                // parity: `getTurningSpeedFactor`, which slows it while it still has a turn to make.
                const float left = std::abs(wrapDegrees(mob.yaw - wanted));
                const float factor = 1.0F - std::clamp((left - 10.0F) / 50.0F, 0.0F, 1.0F);
                input = static_cast<double>(full * kOutOfWater * factor);
                forward = input;
            }
        }
    }
    mob.moving = false;
    // parity: `LivingEntity.applyInput`, which trims the forward input before the travel.
    forward *= static_cast<double>(0.98F);
    mob.swimForward = forward;
    mob.swimUp = up;
    if (wet) {
        // parity: `travelInWater` sinks dolphins and fish, not `Frog`, `Axolotl` or `AbstractNautilus`.
        const bool floats = axolotl || nautilus || mob.type().path() == "frog";
        livingMovement::travelSwimming(world, mob, forward, up, input, !floats && !mob.targetId.has_value());
    } else {
        livingMovement::travel(world, mob, forward, 0.0, input);
    }
}

} // namespace moveControl

namespace lookControl {
namespace {

/// parity: `LookControl.tick`.
constexpr float kDriftRate = 10.0F;
constexpr double kEyeShare = 0.85;
constexpr float kMaxHeadTurn = 75.0F;

} // namespace

void lookAt(ServerEntity& mob, double x, double y, double z, float maxYaw, float maxPitch) {
    mob.lookX = x;
    mob.lookY = y;
    mob.lookZ = z;
    mob.lookTicks = 2;
    mob.lookYawSpeed = maxYaw;
    mob.lookPitchSpeed = maxPitch;
}

void tick(ServerEntity& mob) {
    if (swimsSmoothly(mob)) {
        tickSwimming(mob);
        return;
    }
    if (mob.lookTicks > 0) {
        mob.lookTicks--;
        const double dx = mob.lookX - mob.x;
        const double dy = mob.lookY - (mob.y + mob.height() * kEyeShare);
        const double dz = mob.lookZ - mob.z;
        const double horizontal = std::sqrt(dx * dx + dz * dz);
        const auto wantedYaw = static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F;
        const auto wantedPitch = -static_cast<float>(std::atan2(dy, horizontal) * kDegrees);
        mob.headYaw = moveControl::rotlerp(mob.headYaw, wantedYaw, mob.lookYawSpeed);
        mob.pitch = moveControl::rotlerp(mob.pitch, wantedPitch, mob.lookPitchSpeed);
    } else {
        mob.headYaw = moveControl::rotlerp(mob.headYaw, mob.yaw, kDriftRate);
    }
    // parity: `clampHeadRotationToBody`, which is what stops a walking mob looking backwards.
    if (mob.path.has_value()) {
        mob.headYaw = moveControl::rotlerp(mob.headYaw, mob.yaw, kMaxHeadTurn);
    }
}

void tickSwimming(ServerEntity& mob) {
    // parity: `SmoothSwimmingLookControl`.
    constexpr float kHeadTiltY = 20.0F;
    constexpr float kHeadTiltX = 10.0F;
    constexpr float kLevelRate = 5.0F;
    const auto towards = [](float from, float to, float max) {
        return from + std::clamp(moveControl::wrapDegrees(to - from), -max, max);
    };
    if (mob.lookTicks > 0) {
        mob.lookTicks--;
        const double dx = mob.lookX - mob.x;
        const double dy = mob.lookY - (mob.y + mob.height() * kEyeShare);
        const double dz = mob.lookZ - mob.z;
        const double horizontal = std::sqrt(dx * dx + dz * dz);
        if (std::abs(dz) > 1.0e-5 || std::abs(dx) > 1.0e-5) {
            const auto wantedYaw = static_cast<float>(std::atan2(dz, dx) * kDegrees) - 90.0F;
            mob.headYaw = towards(mob.headYaw, wantedYaw + kHeadTiltY, mob.lookYawSpeed);
        }
        if (std::abs(dy) > 1.0e-5 || horizontal > 1.0e-5) {
            const auto wantedPitch = -static_cast<float>(std::atan2(dy, horizontal) * kDegrees);
            mob.pitch = towards(mob.pitch, wantedPitch + kHeadTiltX, mob.lookPitchSpeed);
        }
        return;
    }
    if (navigation::isDone(mob)) {
        mob.pitch = towards(mob.pitch, 0.0F, kLevelRate);
    }
    mob.headYaw = towards(mob.headYaw, mob.yaw, mob.lookYawSpeed);
}

} // namespace lookControl

bool swimsSmoothly(const ServerEntity& mob) {
    return mob.type().path() == "dolphin" || nautiluses::isNautilus(mob.type()) || mob.smoothSwimming;
}

bool isFish(const ServerEntity& mob) {
    const std::string_view path = mob.type().path();
    return path == "cod" || path == "salmon" || path == "tropical_fish" || path == "pufferfish" || path == "tadpole";
}

bool isGuardian(const ServerEntity& mob) {
    const std::string_view path = mob.type().path();
    return path == "guardian" || path == "elder_guardian";
}

bool isSquid(const ServerEntity& mob) {
    const std::string_view path = mob.type().path();
    return path == "squid" || path == "glow_squid";
}

bool inWater(world::WorldState& world, const ServerEntity& mob) {
    const std::optional<std::int32_t> state = world.blockState(blockOf(mob.x), blockOf(mob.y), blockOf(mob.z));
    if (!state.has_value()) {
        return false;
    }
    // parity: `Entity.isInWater`, which kelp and waterlogged blocks hold as well.
    return reg::blockFluids::hasWaterFluid(*state);
}

bool isPassable(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = world.blockState(x, y, z);
    return state.has_value() && reg::blockShapes::isEmptyShape(*state);
}

} // namespace basalt::server::runtime::entity::ai
