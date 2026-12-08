#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/PathFinder.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/WalkNodeEvaluator.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace basalt::server::runtime::entity::pathFinder {
namespace {

using Position = std::array<std::int32_t, 3>;

[[nodiscard]] bool isOpen(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> stateId = world.blockState(x, y, z);
    return stateId.has_value() && registry::blockShapes::isEmptyShape(*stateId);
}

} // namespace

std::int32_t maxFallDistance(const ServerEntity& mob, std::int32_t difficulty) {
    constexpr std::int32_t kComfortable = 3;
    if (!mob.targetId.has_value()) {
        return kComfortable;
    }
    const auto health = static_cast<float>(mob.health);
    if (mob.type().path() == "creeper") {
        return static_cast<std::int32_t>(std::floor(health - 1.0F + kComfortable));
    }
    const auto maxHealth = static_cast<float>(mob.attributeWithModifiers("minecraft:max_health"));
    std::int32_t sacrifice = static_cast<std::int32_t>(health - (maxHealth * 0.33F));
    sacrifice -= (3 - difficulty) * 4;
    return std::max(sacrifice, 0) + kComfortable;
}

RouteOptions bodied(const ServerEntity& mob, RouteOptions options) {
    options.width = mob.width();
    options.height = mob.height();
    options.stepHeight = mob.attributeWithModifiers("minecraft:step_height");
    options.passDoors = mob.navigationPassesDoors.value_or(true);
    // parity: `Camel` is the one mob that calls `setCanWalkOverFences(true)`.
    options.walkOverFences = mob.type().path() == "camel";
    options.border = mob.pathBorder;
    options.shallowBelow = mob.pathShallowBelow;
    options.at = std::array<double, 3>{mob.x, mob.y, mob.z};
    options.onGround = mob.onGround;
    options.maxFall = mob.pathFallLimit;
    return options;
}

bool canStandAt(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> ground = world.blockState(x, y - 1, z);
    return ground.has_value() && !registry::blockShapes::isEmptyShape(*ground) && isOpen(world, x, y, z) &&
           isOpen(world, x, y + 1, z);
}

std::array<std::int32_t, 3> amphibiousStartOf(world::WorldState& world, double x, double y, double z, double width,
                                              bool onGround, bool inWater) {
    if (!inWater) {
        return startOf(world, x, y, z, onGround);
    }
    const double half = width / 2.0;
    return {static_cast<std::int32_t>(std::floor(x - half)), static_cast<std::int32_t>(std::floor(y + 0.5)),
            static_cast<std::int32_t>(std::floor(z - half))};
}

bool isMobDoor(std::int32_t stateId) {
    // parity: `BlockTags.MOB_INTERACTABLE_DOORS`.
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    return block != nullptr && block->path().ends_with("_door") && block->path() != "iron_door";
}

std::array<std::int32_t, 3> startOf(world::WorldState& world, double x, double y, double z, bool onGround) {
    const auto blockX = static_cast<std::int32_t>(std::floor(x));
    const auto blockZ = static_cast<std::int32_t>(std::floor(z));
    if (onGround) {
        return {blockX, static_cast<std::int32_t>(std::floor(y + 0.5)), blockZ};
    }
    auto blockY = static_cast<std::int32_t>(std::floor(y + 1.0));
    for (std::int32_t step = 0; step < 64; ++step) {
        const std::optional<std::int32_t> below = world.blockState(blockX, blockY - 1, blockZ);
        if (!below.has_value() || (!registry::blocks::isAir(*below) && !registry::blockShapes::isEmptyShape(*below))) {
            break;
        }
        --blockY;
    }
    return {blockX, blockY, blockZ};
}

std::optional<Route> findRoute(world::WorldState& world, std::int32_t fromX, std::int32_t fromY, std::int32_t fromZ,
                               std::span<const Position> targets, const RouteOptions& options) {
    if (targets.empty() || !world.blockState(fromX, fromY, fromZ).has_value()) {
        return std::nullopt;
    }
    const bool known = options.at.has_value();
    walkNodes::WalkMob mob{.x = known ? (*options.at)[0] : fromX + 0.5,
                           .y = known ? (*options.at)[1] : static_cast<double>(fromY),
                           .z = known ? (*options.at)[2] : fromZ + 0.5,
                           .width = static_cast<float>(options.width),
                           .height = static_cast<float>(options.height),
                           .onGround = options.onGround,
                           .maxUpStep = static_cast<float>(options.stepHeight),
                           .maxFallDistance = options.maxFall,
                           .maluses = options.maluses,
                           .canFloat = options.floats,
                           .canPassDoors = options.passDoors,
                           .canOpenDoors = options.openDoors,
                           .canWalkOverFences = options.walkOverFences,
                           .amphibious = options.amphibious};
    // A mob measured in full sets out as vanilla would; a bare search from the square it was given.
    if (known && !options.amphibious) {
        const std::optional<std::int32_t> feet =
            world.blockState(static_cast<std::int32_t>(std::floor(mob.x)), static_cast<std::int32_t>(std::floor(mob.y)),
                             static_cast<std::int32_t>(std::floor(mob.z)));
        mob.inFloatableFluid = feet.has_value() && world::fluids::of(*feet) == world::Submersion::Water;
    } else {
        mob.start = Position{fromX, fromY, fromZ};
    }
    mob.border = options.border;
    mob.shallowBelow = options.shallowBelow;
    if (const server::world::Chunk* chunk = world.chunkIfLoaded(fromX >> 4, fromZ >> 4); chunk != nullptr) {
        mob.minY = chunk->verticalBounds().minY();
    }
    const walkNodes::Path path =
        walkNodes::findPath(world, mob, targets, options.maxPathLength, options.accuracy, options.maxVisited);
    if (path.nodes.empty()) {
        return std::nullopt;
    }
    Route route{.target = path.target, .reached = path.reached};
    for (std::size_t index = 1; index < path.nodes.size(); ++index) {
        route.nodes.push_back(path.nodes[index].at);
    }
    return route;
}

} // namespace basalt::server::runtime::entity::pathFinder
