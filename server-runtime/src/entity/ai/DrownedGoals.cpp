#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/DrownedGoals.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <cmath>
#include <numbers>
#include <optional>
#include <string_view>

namespace basalt::server::runtime::entity::ai {
namespace {

/// parity: `Level.isBrightOutside`.
constexpr std::int32_t kDarkSky = 4;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

[[nodiscard]] bool bright(const MobContext& mob) { return mob.skyDarken < kDarkSky; }

[[nodiscard]] std::string_view pathAt(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = mob.world.blockState(x, y, z);
    const wire::common::Identifier* block =
        state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
    return block == nullptr ? std::string_view{} : std::string_view{block->path()};
}

} // namespace

namespace drowned {

bool fairGame(const MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return false;
    }
    if (!bright(mob)) {
        return true;
    }
    if (target->entity != nullptr) {
        return inWater(mob.world, *target->entity);
    }
    const PlayerView* player = target->playerId.has_value() ? mob.playerById(*target->playerId) : nullptr;
    return player != nullptr && player->inWater;
}

bool wantsToSwim(const ServerEntity& mob) {
    const mobMisc::State* held = mobMisc::peek(mob);
    return (held != nullptr && held->searchingForLand) || mob.targetInWater;
}

} // namespace drowned

bool DrownedGoToWaterGoal::canUse(MobContext& mob) {
    if (!bright(mob) || inWater(mob.world, mob.mob)) {
        return false;
    }
    for (std::int32_t attempt = 0; attempt < 10; ++attempt) {
        const std::int32_t x = blockOf(mob.mob.x) + mob.random.nextInt(20) - 10;
        const std::int32_t y = blockOf(mob.mob.y) + 2 - mob.random.nextInt(8);
        const std::int32_t z = blockOf(mob.mob.z) + mob.random.nextInt(20) - 10;
        if (pathAt(mob, x, y, z) == "water") {
            wanted_ = {x + 0.5, static_cast<double>(y), z + 0.5};
            return true;
        }
    }
    return false;
}

bool DrownedGoToWaterGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void DrownedGoToWaterGoal::start(MobContext& mob) {
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], 1.0));
}

bool DrownedGoToBeachGoal::canUse(MobContext& mob) {
    return MoveToBlockGoal::canUse(mob) && !bright(mob) && inWater(mob.world, mob.mob) &&
           mob.mob.y >= static_cast<double>(mob.seaLevel - 3);
}

void DrownedGoToBeachGoal::start(MobContext& mob) {
    mobMisc::of(mob.mob).searchingForLand = false;
    MoveToBlockGoal::start(mob);
}

bool DrownedGoToBeachGoal::isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = mob.world.blockState(x, y, z);
    return state.has_value() && pathAt(mob, x, y + 1, z) == "air" && pathAt(mob, x, y + 2, z) == "air" &&
           server::registry::blockShapes::isSolidRender(*state);
}

bool DrownedSwimUpGoal::canUse(MobContext& mob) {
    return !bright(mob) && inWater(mob.world, mob.mob) && mob.mob.y < static_cast<double>(mob.seaLevel - 2);
}

bool DrownedSwimUpGoal::canContinueToUse(MobContext& mob) { return canUse(mob) && !stuck_; }

void DrownedSwimUpGoal::start(MobContext& mob) {
    mobMisc::of(mob.mob).searchingForLand = true;
    stuck_ = false;
}

void DrownedSwimUpGoal::stop(MobContext& mob) { mobMisc::of(mob.mob).searchingForLand = false; }

void DrownedSwimUpGoal::tick(MobContext& mob) {
    const auto top = static_cast<double>(mob.seaLevel - 1);
    bool close = navigation::isDone(mob.mob);
    if (!close && mob.mob.walkTarget.has_value()) {
        const std::array<double, 3>& to = *mob.mob.walkTarget;
        close = mob.distanceSquaredTo(std::floor(to[0]), std::floor(to[1]), std::floor(to[2])) < 4.0;
    }
    if (mob.mob.y >= top || !close) {
        return;
    }
    constexpr double kHalfPi = static_cast<double>(std::numbers::pi_v<float> / 2.0F);
    const std::optional<randomPos::Spot> next =
        randomPos::defaultPosTowards(mob.world, mob.mob, mob.random, 4, 8, {mob.mob.x, top, mob.mob.z}, kHalfPi);
    if (!next.has_value()) {
        stuck_ = true;
        return;
    }
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, (*next)[0], (*next)[1], (*next)[2], 1.0));
}

} // namespace basalt::server::runtime::entity::ai
