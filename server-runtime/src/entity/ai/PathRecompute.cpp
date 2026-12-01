#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <optional>
#include <utility>
#include <vector>

namespace basalt::server::runtime::entity::ai::navigation {
namespace {

/// parity: `PathNavigation.recomputePath`, once a second at most.
void recompute(world::WorldState& world, ServerEntity& mob) {
    constexpr std::int32_t kInterval = 20;
    ServerEntity::NavigationWatch& watch = mob.navigationWatch;
    if (watch.tick - watch.lastRecompute <= kInterval || !canUpdatePath(world, mob)) {
        watch.delayedRecompute = true;
        return;
    }
    if (!watch.goal.has_value()) {
        return;
    }
    mob.path.reset();
    const std::array<double, 3>& goal = *watch.goal;
    std::vector<std::array<std::int32_t, 3>> nodes = findPath(world, mob, goal[0], goal[1], goal[2], watch.reachRange);
    if (!nodes.empty()) {
        mob.path = std::move(nodes);
        mob.pathIndex = 0;
        resetStuckTimeout(mob);
    }
    watch.lastRecompute = watch.tick;
    watch.delayedRecompute = false;
}

} // namespace

bool seesSky(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const server::world::Chunk* chunk = world.chunkIfLoaded(x >> 4, z >> 4);
    return chunk != nullptr && chunk->heightAt(x & 15, z & 15, server::world::HeightmapType::MotionBlocking) <= y;
}

bool canReach(world::WorldState& world, ServerEntity& mob, double x, double y, double z) {
    const std::vector<std::array<std::int32_t, 3>> path = findPath(world, mob, x, y, z);
    if (path.empty()) {
        return false;
    }
    const std::array<std::int32_t, 3> target{static_cast<std::int32_t>(std::floor(x)),
                                             static_cast<std::int32_t>(std::floor(y)),
                                             static_cast<std::int32_t>(std::floor(z))};
    const std::array<std::int32_t, 3>& end = path.back();
    const std::int32_t aside = std::abs(end[0] - target[0]) + std::abs(end[2] - target[2]);
    const std::int32_t up = end[1] - target[1];
    // parity: `Path.canReach`; a target in the air is brought down to the ground first.
    const std::optional<std::int32_t> there = world.blockState(target[0], target[1], target[2]);
    const bool dropped = up < 0 && there.has_value() && server::registry::blocks::isAir(*there);
    return aside + (dropped ? 0 : std::abs(up)) <= 1;
}

bool shouldRecompute(const ServerEntity& mob, const std::array<std::int32_t, 3>& changed) {
    if (isDone(mob) || mob.path->empty()) {
        return false;
    }
    const std::array<std::int32_t, 3>& end = mob.path->back();
    const double dx = changed[0] + 0.5 - ((end[0] + mob.x) / 2.0);
    const double dy = changed[1] + 0.5 - ((end[1] + mob.y) / 2.0);
    const double dz = changed[2] + 0.5 - ((end[2] + mob.z) / 2.0);
    const auto left = static_cast<double>(mob.path->size() - static_cast<std::size_t>(mob.pathIndex));
    return (dx * dx) + (dy * dy) + (dz * dz) < left * left;
}

void followBlockChanges(world::WorldState& world, ServerEntity& mob) {
    ServerEntity::NavigationWatch& watch = mob.navigationWatch;
    const std::uint64_t version = world.blockVersion();
    if (!isDone(mob) && watch.blockVersion != version) {
        std::vector<std::array<std::int32_t, 3>> changed;
        bool overflowed = false;
        const bool fresh = !watch.blockVersion.has_value();
        watch.shapeChanges = world.shapeChangesSince(watch.shapeChanges, changed, overflowed);
        watch.blockVersion = version;
        // parity: `ServerLevel.sendBlockUpdated`, which skips a navigation already waiting to recompute.
        if (!fresh && !watch.delayedRecompute &&
            (overflowed || std::ranges::any_of(changed, [&mob](const auto& at) { return shouldRecompute(mob, at); }))) {
            recompute(world, mob);
        }
    }
    // parity: `PathNavigation.tick` first runs a recomputation that had to wait.
    if (watch.delayedRecompute) {
        recompute(world, mob);
    }
}

} // namespace basalt::server::runtime::entity::ai::navigation
