#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/entity/ai/TameGoals.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string_view>

namespace basalt::server::runtime::entity::ai {
namespace {

namespace reg = server::registry;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

} // namespace

bool PanicGoal::environmental(std::string_view cause) {
    static constexpr std::array<std::string_view, 9> kCauses{
        "cactus", "freeze", "hot_floor", "in_fire", "lava", "lightning_bolt", "on_fire", "sulfur_cube_hot", "fire"};
    return std::ranges::find(kCauses, cause) != kCauses.end();
}

std::optional<std::array<double, 3>> PanicGoal::waterNear(world::WorldState& world, const ServerEntity& mob,
                                                          std::int32_t across) {
    const std::int32_t x = blockOf(mob.x);
    const std::int32_t y = blockOf(mob.y);
    const std::int32_t z = blockOf(mob.z);
    if (const std::optional<std::int32_t> here = world.blockState(x, y, z);
        !here.has_value() || !reg::blockShapes::isEmptyShape(*here)) {
        return std::nullopt;
    }
    for (std::int32_t distance = 0; distance <= (2 * across) + 1; ++distance) {
        for (std::int32_t dx = -across; dx <= across; ++dx) {
            for (std::int32_t dy = -1; dy <= 1; ++dy) {
                const std::int32_t rest = distance - std::abs(dx) - std::abs(dy);
                if (rest < 0 || rest > across) {
                    continue;
                }
                for (const std::int32_t dz : {rest, -rest}) {
                    const std::optional<std::int32_t> state = world.blockState(x + dx, y + dy, z + dz);
                    if (state.has_value() && reg::blockFluids::hasWaterFluid(*state)) {
                        return std::array<double, 3>{static_cast<double>(x + dx), static_cast<double>(y + dy),
                                                     static_cast<double>(z + dz)};
                    }
                }
            }
        }
    }
    return std::nullopt;
}

PanicGoal::PanicGoal(double speedModifier, Causes causes, bool timed)
    : speedModifier_(speedModifier), causes_(causes), timed_(timed) {}

bool PanicGoal::canUse(MobContext& mob) {
    if (mob.mob.panicTicks <= 0) {
        return false;
    }
    if ((causes_ == Causes::Environmental || (causes_ == Causes::EnvironmentalWhenGrown && mob.mob.age >= 0)) &&
        !environmental(mob.mob.lastDamageCause)) {
        return false;
    }
    // parity: `Turtle.TurtlePanicGoal` looks for water burning or not, seven blocks out.
    const bool turtle = mob.mob.type().path() == "turtle";
    if (mob.mob.fireTicks > 0 || turtle) {
        if (const std::optional<std::array<double, 3>> water = waterNear(mob.world, mob.mob, turtle ? 7 : 5);
            water.has_value()) {
            wanted_ = water;
            return true;
        }
    }
    // parity: `PanicGoal.findRandomPosition`, `DefaultRandomPos.getPos(mob, 5, 4)`.
    wanted_ = randomPos::defaultPos(mob.world, mob.mob, mob.random, 5, 4);
    return wanted_.has_value();
}

bool PanicGoal::canContinueToUse(MobContext& mob) { return timed_ ? ticksLeft_ > 0 : !navigation::isDone(mob.mob); }

void PanicGoal::tick(MobContext& mob) {
    // parity: `TamableAnimalPanicGoal.tick`.
    followFarOwner(mob);
    if (!timed_) {
        return;
    }
    --ticksLeft_;
    if (navigation::isDone(mob.mob)) {
        if (const auto spot = randomPos::defaultPos(mob.world, mob.mob, mob.random, 5, 4); spot.has_value()) {
            static_cast<void>(
                navigation::moveTo(mob.world, mob.mob, (*spot)[0], (*spot)[1], (*spot)[2], speedModifier_));
        }
    }
}

void PanicGoal::start(MobContext& mob) {
    ticksLeft_ = timed_ ? 100 + mob.random.nextInt(21) : 0;
    if (wanted_.has_value()) {
        static_cast<void>(
            navigation::moveTo(mob.world, mob.mob, (*wanted_)[0], (*wanted_)[1], (*wanted_)[2], speedModifier_));
    }
}

void PanicGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

} // namespace basalt::server::runtime::entity::ai
