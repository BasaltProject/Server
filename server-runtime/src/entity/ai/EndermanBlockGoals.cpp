#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/BlockRay.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/EndermanGoals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/BlockSurvival.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

namespace basalt::server::runtime::entity::ai {
namespace {

using Block = std::array<std::int32_t, 3>;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

[[nodiscard]] bool occupied(MobContext& mob, const Block& at) {
    const auto overlaps = [&at](double x, double y, double z, double width, double height) {
        const double half = width / 2.0;
        return x + half > at[0] && x - half < at[0] + 1 && y + height > at[1] && y < at[1] + 1 && z + half > at[2] &&
               z - half < at[2] + 1;
    };
    return std::ranges::any_of(mob.entities,
                               [&](const ServerEntity* other) {
                                   return other != &mob.mob && !other->removed &&
                                          overlaps(other->x, other->y, other->z, other->width(), other->height());
                               }) ||
           std::ranges::any_of(mob.players, [&](const PlayerView& player) {
               return !player.spectator && overlaps(player.x, player.y, player.z, player.width, player.height);
           });
}

} // namespace

bool EndermanTakeBlockGoal::canUse(MobContext& mob) {
    return !mob.mob.carriedBlock.has_value() && mob.actions.griefs(mob.mob) &&
           mob.random.nextInt(reducedTickDelay(20)) == 0;
}

void EndermanTakeBlockGoal::tick(MobContext& mob) {
    const Block at{blockOf(mob.mob.x - 2.0 + (mob.random.nextDouble() * 4.0)),
                   blockOf(mob.mob.y + (mob.random.nextDouble() * 3.0)),
                   blockOf(mob.mob.z - 2.0 + (mob.random.nextDouble() * 4.0))};
    const std::optional<std::int32_t> state = mob.world.blockState(at[0], at[1], at[2]);
    const wire::common::Identifier* block =
        state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
    if (block == nullptr || !mob.actions.blockTagged("minecraft:enderman_holdable", *block).value_or(false)) {
        return;
    }
    // parity: the ray from the middle of its own column has to reach that very block first.
    const double fromX = blockOf(mob.mob.x) + 0.5;
    const double fromZ = blockOf(mob.mob.z) + 0.5;
    const double height = at[1] + 0.5;
    const double toX = at[0] + 0.5;
    const double toZ = at[2] + 0.5;
    const double length = std::hypot(toX - fromX, toZ - fromZ);
    // The ray stops just short of the block, so that only what stands in front of it counts.
    const double share = length > 0.9 ? (length - 0.9) / length : 0.0;
    const blockRay::ClipViewer viewer{.feetY = mob.mob.y};
    if (share > 0.0 && blockRay::clips(mob.world, fromX, height, fromZ, fromX + ((toX - fromX) * share), height,
                                       fromZ + ((toZ - fromZ) * share), blockRay::ClipShape::Visual, viewer)) {
        return;
    }
    mob.actions.changeBlock(mob.mob, at, server::registry::blocks::air().stateId);
    if (mob.world.blockState(at[0], at[1], at[2]) != state) {
        mob.mob.carriedBlock = server::registry::blocks::defaultStateIdOf(*block);
    }
}

bool EndermanLeaveBlockGoal::canUse(MobContext& mob) {
    return mob.mob.carriedBlock.has_value() && mob.actions.griefs(mob.mob) &&
           mob.random.nextInt(reducedTickDelay(2000)) == 0;
}

void EndermanLeaveBlockGoal::tick(MobContext& mob) {
    const Block at{blockOf(mob.mob.x - 1.0 + (mob.random.nextDouble() * 2.0)),
                   blockOf(mob.mob.y + (mob.random.nextDouble() * 2.0)),
                   blockOf(mob.mob.z - 1.0 + (mob.random.nextDouble() * 2.0))};
    const std::optional<std::int32_t> target = mob.world.blockState(at[0], at[1], at[2]);
    const std::optional<std::int32_t> below = mob.world.blockState(at[0], at[1] - 1, at[2]);
    if (!mob.mob.carriedBlock.has_value() || !target.has_value() || !below.has_value() ||
        !server::registry::blocks::isAir(*target) || server::registry::blocks::isAir(*below)) {
        return;
    }
    // parity: `Block.updateFromNeighbourShapes` settles the carried state before anything is asked of it.
    const std::int32_t carried = mob.actions.settledBlock(mob.mob, at, *mob.mob.carriedBlock);
    const wire::common::Identifier* floor = server::registry::blockStateDefinitions::blockOf(*below);
    if ((floor != nullptr && floor->path() == "bedrock") || !server::registry::blockShapes::isFullCube(*below) ||
        !world::blockSurvival::isSupported(mob.world, at[0], at[1], at[2], carried) || occupied(mob, at)) {
        return;
    }
    mob.actions.changeBlock(mob.mob, at, carried);
    if (mob.world.blockState(at[0], at[1], at[2]) == carried) {
        mob.mob.carriedBlock.reset();
    }
}

} // namespace basalt::server::runtime::entity::ai
