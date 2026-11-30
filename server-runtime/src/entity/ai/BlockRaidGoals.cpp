#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/BlockRaidGoals.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <array>
#include <cmath>
#include <optional>
#include <string_view>

namespace basalt::server::runtime::entity::ai {
namespace {

using Block = std::array<std::int32_t, 3>;

[[nodiscard]] std::string_view pathAt(MobContext& mob, const Block& at) {
    const std::optional<std::int32_t> state = mob.world.blockState(at[0], at[1], at[2]);
    const wire::common::Identifier* block =
        state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
    return block == nullptr ? std::string_view{} : std::string_view{block->path()};
}

/// parity: `CarrotBlock.isMaxAge`.
[[nodiscard]] bool ripeCarrots(MobContext& mob, const Block& at) {
    const std::optional<std::int32_t> state = mob.world.blockState(at[0], at[1], at[2]);
    if (!state.has_value() || pathAt(mob, at) != "carrots") {
        return false;
    }
    const auto properties = server::registry::blockStateDefinitions::propertiesOf(*state);
    const auto age = properties.find("age");
    return age != properties.end() && age->second == "7";
}

} // namespace

TrampleTurtleEggGoal::TrampleTurtleEggGoal() : MoveToBlockGoal(1.0, 24, 3) {}

bool TrampleTurtleEggGoal::canUse(MobContext& mob) {
    if (!mob.actions.griefs(mob.mob)) {
        return false;
    }
    if (nextStartTick_ > 0) {
        --nextStartTick_;
        return false;
    }
    if (findNearestBlock(mob)) {
        nextStartTick_ = reducedTickDelay(20);
        return true;
    }
    nextStartTick_ = nextStartTick(mob);
    return false;
}

void TrampleTurtleEggGoal::start(MobContext& mob) {
    MoveToBlockGoal::start(mob);
    reachedTicks_ = 0;
}

void TrampleTurtleEggGoal::tick(MobContext& mob) {
    MoveToBlockGoal::tick(mob);
    if (!reachedTarget()) {
        return;
    }
    const Block feet{static_cast<std::int32_t>(std::floor(mob.mob.x)), static_cast<std::int32_t>(std::floor(mob.mob.y)),
                     static_cast<std::int32_t>(std::floor(mob.mob.z))};
    // parity: `getPosWithBlock`: its own square, below, west, east, north, south and two below.
    constexpr std::array<Block, 7> kAround{
        {{0, 0, 0}, {0, -1, 0}, {-1, 0, 0}, {1, 0, 0}, {0, 0, -1}, {0, 0, 1}, {0, -2, 0}}};
    for (const Block& offset : kAround) {
        const Block at{feet[0] + offset[0], feet[1] + offset[1], feet[2] + offset[2]};
        if (pathAt(mob, at) != "turtle_egg") {
            continue;
        }
        if (reachedTicks_ > 0) {
            mob.mob.velocityY = 0.3;
        }
        if (reachedTicks_ % 2 == 0) {
            mob.mob.velocityY = -0.3;
            if (reachedTicks_ % 6 == 0) {
                mob.actions.mobSound(mob.mob, "entity.zombie.destroy_egg");
            }
        }
        if (reachedTicks_ > 60) {
            mob.actions.changeBlock(mob.mob, at, server::registry::blocks::air().stateId);
            mob.actions.mobSound(mob.mob, "entity.turtle.egg_break");
        }
        ++reachedTicks_;
        return;
    }
}

bool TrampleTurtleEggGoal::isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    return pathAt(mob, {x, y, z}) == "turtle_egg" && pathAt(mob, {x, y + 1, z}) == "air" &&
           pathAt(mob, {x, y + 2, z}) == "air";
}

RaidGardenGoal::RaidGardenGoal() : MoveToBlockGoal(static_cast<double>(0.7F), 16) {}

bool RaidGardenGoal::canUse(MobContext& mob) {
    if (nextStartTick_ <= 0) {
        if (!mob.actions.griefs(mob.mob)) {
            return false;
        }
        canRaid_ = false;
        const mobMisc::State* held = mobMisc::peek(mob.mob);
        wantsToRaid_ = held == nullptr || held->moreCarrotTicks <= 0;
    }
    return MoveToBlockGoal::canUse(mob);
}

bool RaidGardenGoal::canContinueToUse(MobContext& mob) { return canRaid_ && MoveToBlockGoal::canContinueToUse(mob); }

void RaidGardenGoal::tick(MobContext& mob) {
    MoveToBlockGoal::tick(mob);
    const Block soil = targetBlock();
    lookControl::lookAt(mob.mob, soil[0] + 0.5, soil[1] + 1.0, soil[2] + 0.5, 10.0F);
    if (!reachedTarget()) {
        return;
    }
    const Block crop{soil[0], soil[1] + 1, soil[2]};
    const std::optional<std::int32_t> state = mob.world.blockState(crop[0], crop[1], crop[2]);
    if (canRaid_ && state.has_value() && pathAt(mob, crop) == "carrots") {
        const auto properties = server::registry::blockStateDefinitions::propertiesOf(*state);
        const auto age = properties.find("age");
        // parity: one age less, the states running in order of it.
        const bool bare = age == properties.end() || age->second == "0";
        mob.actions.changeBlock(mob.mob, crop, bare ? server::registry::blocks::air().stateId : *state - 1);
        mobMisc::of(mob.mob).moreCarrotTicks = 40;
    }
    canRaid_ = false;
    nextStartTick_ = 10;
}

bool RaidGardenGoal::isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    if (pathAt(mob, {x, y, z}) != "farmland" || !wantsToRaid_ || canRaid_ || !ripeCarrots(mob, {x, y + 1, z})) {
        return false;
    }
    canRaid_ = true;
    return true;
}

} // namespace basalt::server::runtime::entity::ai
