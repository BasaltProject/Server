#pragma once

#include <basalt/server/runtime/entity/PathTypes.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace basalt::server::runtime::entity {

class ServerEntity;

namespace pathFinder {

/// parity: `WalkNodeEvaluator`.
inline constexpr std::int32_t kMaxDrop = 3;

/// How many nodes one search may open before it gives up. parity: `PathFinder`'s own 200.
inline constexpr std::int32_t kMaxNodes = 200;

struct RouteOptions {
    std::int32_t accuracy = 0;
    float maxPathLength = 16.0F;
    std::int32_t maxVisited = 256;
    bool openDoors = false;
    bool amphibious = false;
    bool floats = false;
    bool passDoors = true;
    bool walkOverFences = false;
    /// parity: the world border a path may not cross, as minX, minZ, maxX, maxZ.
    std::optional<std::array<double, 4>> border;
    /// parity: `AmphibiousNodeEvaluator.prefersShallowSwimming`, the height below which water costs more.
    std::optional<std::int32_t> shallowBelow;
    double width = 0.6;
    double height = 1.8;
    double stepHeight = 0.6;
    std::int32_t maxFall = kMaxDrop;
    /// Where the mob stands, for the checks that need its real box.
    std::optional<std::array<double, 3>> at{};
    bool onGround = true;
    /// What each kind of square costs the mob, a negative one closing it.
    pathTypes::Maluses maluses = pathTypes::defaults();
};

struct Route {
    std::vector<std::array<std::int32_t, 3>> nodes;
    std::array<std::int32_t, 3> target{};
    bool reached = false;
};

/// The same options with the body that has to fit through, which is what `mob` measures.
[[nodiscard]] RouteOptions bodied(const ServerEntity& mob, RouteOptions options);

/// parity: `Mob.getMaxFallDistance` and the creeper's own, `difficulty` being its id.
[[nodiscard]] std::int32_t maxFallDistance(const ServerEntity& mob, std::int32_t difficulty);

[[nodiscard]] std::optional<Route> findRoute(world::WorldState& world, std::int32_t fromX, std::int32_t fromY,
                                             std::int32_t fromZ, std::span<const std::array<std::int32_t, 3>> targets,
                                             const RouteOptions& options);

/// parity: `WalkNodeEvaluator.getStart`.
[[nodiscard]] std::array<std::int32_t, 3> startOf(world::WorldState& world, double x, double y, double z,
                                                  bool onGround);

[[nodiscard]] std::array<std::int32_t, 3> amphibiousStartOf(world::WorldState& world, double x, double y, double z,
                                                            double width, bool onGround, bool inWater);

[[nodiscard]] bool isMobDoor(std::int32_t stateId);

[[nodiscard]] bool canStandAt(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z);

} // namespace pathFinder

} // namespace basalt::server::runtime::entity
