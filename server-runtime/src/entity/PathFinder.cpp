#include "PathHeap.hpp"
#include "WalkNodes.hpp"

#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/PathFinder.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <string_view>
#include <unordered_map>

namespace basalt::server::runtime::entity::pathFinder {
namespace {

using Position = std::array<std::int32_t, 3>;

/// parity: `PathFinder`'s own 1.5 on the heuristic.
constexpr double kHeuristicWeight = 1.5;

[[nodiscard]] std::int32_t unpackX(std::int64_t packed) { return static_cast<std::int32_t>(packed >> 38); }

[[nodiscard]] std::int32_t unpackY(std::int64_t packed) { return static_cast<std::int32_t>(packed << 52 >> 52); }

[[nodiscard]] std::int32_t unpackZ(std::int64_t packed) { return static_cast<std::int32_t>(packed << 26 >> 38); }

[[nodiscard]] bool isOpen(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z,
                          bool doors = false) {
    const std::optional<std::int32_t> stateId = world.blockState(x, y, z);
    return stateId.has_value() && (registry::blockShapes::isEmptyShape(*stateId) || (doors && isMobDoor(*stateId)));
}

[[nodiscard]] bool standable(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, bool doors) {
    const std::optional<std::int32_t> ground = world.blockState(x, y - 1, z);
    if (!ground.has_value() || registry::blockShapes::isEmptyShape(*ground) || (doors && isMobDoor(*ground))) {
        return false;
    }
    return isOpen(world, x, y, z, doors) && isOpen(world, x, y + 1, z, doors);
}

} // namespace

RouteOptions bodied(const ServerEntity& mob, RouteOptions options) {
    options.width = mob.width();
    options.height = mob.height();
    options.stepHeight = mob.attributeWithModifiers("minecraft:step_height");
    options.passDoors = mob.navigationPassesDoors.value_or(true);
    options.at = std::array<double, 3>{mob.x, mob.y, mob.z};
    return options;
}

bool canStandAt(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    return standable(world, x, y, z, false);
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
    const world::WorldState::BlockReadScope readScope{world};
    if (targets.empty() || !world.blockState(fromX, fromY, fromZ).has_value()) {
        return std::nullopt;
    }

    struct Node {
        std::int64_t key = 0;
        std::int64_t cameFrom = -1;
        float g = 0.0F;
        float f = 0.0F;
        float walked = 0.0F;
        float cost = 0.0F;
        bool closed = false;
        bool open = false;
        std::size_t slot = 0;
    };

    struct Best {
        float h = std::numeric_limits<float>::max();
        std::int64_t node = 0;
        bool reached = false;
    };

    const auto distanceTo = [](const Position& one, const Position& other) {
        const auto dx = static_cast<float>(other[0] - one[0]);
        const auto dy = static_cast<float>(other[1] - one[1]);
        const auto dz = static_cast<float>(other[2] - one[2]);
        return std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    };
    const auto unpack = [](std::int64_t key) { return Position{unpackX(key), unpackY(key), unpackZ(key)}; };
    // Kept per thread so that a search reuses the buckets of the one before.
    thread_local std::unordered_map<std::int64_t, Node> nodes;
    nodes.clear();
    WalkNodes walk{world, options};
    std::vector<Best> best(targets.size());
    // parity: `getBestH`, which also remembers the node nearest each target.
    const auto bestH = [&](std::int64_t key) {
        const Position at = unpack(key);
        float h = std::numeric_limits<float>::max();
        for (std::size_t index = 0; index < targets.size(); ++index) {
            const float distance = distanceTo(at, targets[index]);
            if (distance < best[index].h) {
                best[index].h = distance;
                best[index].node = key;
            }
            h = std::min(h, distance);
        }
        return h;
    };
    const Position from = walk.start({fromX, fromY, fromZ});
    const std::int64_t start = WalkNodes::pack(from);

    thread_local PathHeap<Node> open;
    open.clear();
    {
        Node& first = nodes[start];
        first.key = start;
        first.f = bestH(start);
        first.open = true;
        open.insert(first);
    }
    std::int32_t count = 0;
    bool anyReached = false;
    while (!open.empty()) {
        // parity: `PathFinder.findPath` counts the node before it takes it off the heap.
        if (++count >= options.maxVisited) {
            break;
        }
        Node& node = open.pop();
        const std::int64_t current = node.key;
        node.closed = true;
        node.open = false;
        const Position at = unpack(current);
        for (std::size_t index = 0; index < targets.size(); ++index) {
            const Position& target = targets[index];
            const std::int32_t manhattan =
                std::abs(at[0] - target[0]) + std::abs(at[1] - target[1]) + std::abs(at[2] - target[2]);
            if (manhattan <= options.accuracy) {
                // parity: the path still ends at the node nearest the target, not at this one.
                best[index].reached = true;
                anyReached = true;
            }
        }
        if (anyReached) {
            break;
        }
        if (distanceTo(at, from) >= options.maxPathLength) {
            continue;
        }
        const float g = node.g;
        const float walked = node.walked;
        const float cost = node.cost;
        for (const WalkNodes::Node& neighbour : walk.neighbours(at, cost)) {
            const std::int64_t next = WalkNodes::pack(neighbour.at);
            const float distance = distanceTo(at, neighbour.at);
            const float nextWalked = walked + distance;
            const float tentative = g + distance + neighbour.cost;
            const auto known = nodes.find(next);
            const bool inOpen = known != nodes.end() && known->second.open;
            if (nextWalked >= options.maxPathLength ||
                (known != nodes.end() && (known->second.closed || (inOpen && tentative >= known->second.g)))) {
                continue;
            }
            Node& entry = nodes[next];
            entry.key = next;
            entry.cameFrom = current;
            entry.g = tentative;
            entry.walked = nextWalked;
            entry.cost = neighbour.cost;
            const float score = tentative + (bestH(next) * static_cast<float>(kHeuristicWeight));
            if (inOpen) {
                open.changeCost(entry, score);
            } else {
                entry.f = score;
                entry.open = true;
                open.insert(entry);
            }
        }
    }
    const auto build = [&](std::size_t index) {
        Route route;
        route.target = targets[index];
        route.reached = best[index].reached;
        for (std::int64_t key = best[index].node; key != -1 && key != start; key = nodes[key].cameFrom) {
            route.nodes.push_back(unpack(key));
        }
        std::ranges::reverse(route.nodes);
        return route;
    };
    std::optional<Route> chosen;
    float chosenDistance = std::numeric_limits<float>::max();
    for (std::size_t index = 0; index < targets.size(); ++index) {
        if (anyReached != best[index].reached) {
            continue;
        }
        Route route = build(index);
        const float distance = best[index].h;
        const bool better = !chosen.has_value() ||
                            (anyReached ? route.nodes.size() < chosen->nodes.size()
                                        : (distance < chosenDistance ||
                                           (distance == chosenDistance && route.nodes.size() < chosen->nodes.size())));
        if (better) {
            chosenDistance = distance;
            chosen = std::move(route);
        }
    }
    return chosen;
}

} // namespace basalt::server::runtime::entity::pathFinder
