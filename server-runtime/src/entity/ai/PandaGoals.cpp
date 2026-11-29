#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/Pandas.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/PandaGoals.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <cmath>

namespace basalt::server::runtime::entity::ai {
namespace {

[[nodiscard]] bool inWaterNow(MobContext& mob) { return inWater(mob.world, mob.mob); }

[[nodiscard]] bool restsOn(MobContext& mob) {
    // parity: `PandaSitGoal` and `PandaLieOnBackGoal` give up by chance; a lazy one only on the rarer roll.
    if (inWaterNow(mob) || (pandas::variant(mob.mob) != "lazy" && mob.random.nextInt(300) == 1)) {
        return false;
    }
    return mob.random.nextInt(1000) != 1;
}

[[nodiscard]] std::optional<world::DroppedItem> foodNear(MobContext& mob, double range) {
    for (const world::DroppedItem& item : mob.world.nearbyItems(mob.mob.x, mob.mob.y, mob.mob.z, range + 2.0)) {
        if ((item.item.path() == "bamboo" || item.item.path() == "cake") && item.canBePickedUpByMob() &&
            std::abs(item.x - mob.mob.x) <= range + 0.65 && std::abs(item.y - mob.mob.y) <= range + 1.25 &&
            std::abs(item.z - mob.mob.z) <= range + 0.65) {
            return item;
        }
    }
    return std::nullopt;
}

} // namespace

bool PandaSitGoal::canUse(MobContext& mob) {
    if (cooldown_ > mob.mob.tickCount || mob.mob.age < 0 || inWaterNow(mob) || !pandas::canAct(mob.mob) ||
        mob.mob.pandaUnhappy > 0) {
        return false;
    }
    return copperGolems::mainHand(mob.mob).has_value() || foodNear(mob, 6.0).has_value();
}

bool PandaSitGoal::canContinueToUse(MobContext& mob) { return restsOn(mob); }

void PandaSitGoal::start(MobContext& mob) {
    cooldown_ = 0;
    if (copperGolems::mainHand(mob.mob).has_value()) {
        tick(mob);
    } else if (const std::optional<world::DroppedItem> food = foodNear(mob, 8.0); food.has_value()) {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, food->x, food->y, food->z, static_cast<double>(1.2F)));
    }
}

void PandaSitGoal::tick(MobContext& mob) {
    if ((mob.mob.pandaFlags & pandas::kSitting) == 0 && copperGolems::mainHand(mob.mob).has_value() &&
        !inWaterNow(mob)) {
        navigation::stop(mob.mob);
        mob.mob.pandaFlags |= pandas::kSitting;
    }
}

void PandaSitGoal::stop(MobContext& mob) {
    if (copperGolems::mainHand(mob.mob).has_value()) {
        mob.actions.dropMainHand(mob.mob);
        const std::int32_t seconds = 10 + mob.random.nextInt(pandas::variant(mob.mob) == "lazy" ? 50 : 150);
        cooldown_ = mob.mob.tickCount + (seconds * 20);
    }
    mob.mob.pandaFlags &= static_cast<std::uint8_t>(~pandas::kSitting);
}

bool PandaLieOnBackGoal::canUse(MobContext& mob) {
    return cooldown_ < mob.mob.tickCount && pandas::variant(mob.mob) == "lazy" && pandas::canAct(mob.mob) &&
           mob.random.nextInt(reducedTickDelay(400)) == 1;
}

bool PandaLieOnBackGoal::canContinueToUse(MobContext& mob) { return restsOn(mob); }

void PandaLieOnBackGoal::start(MobContext& mob) {
    cooldown_ = 0;
    mob.mob.pandaFlags |= pandas::kOnBack;
}

void PandaLieOnBackGoal::stop(MobContext& mob) {
    mob.mob.pandaFlags &= static_cast<std::uint8_t>(~pandas::kOnBack);
    cooldown_ = mob.mob.tickCount + 200;
}

bool PandaSneezeGoal::canUse(MobContext& mob) {
    if (mob.mob.age >= 0 || !pandas::canAct(mob.mob)) {
        return false;
    }
    return (pandas::variant(mob.mob) == "weak" && mob.random.nextInt(reducedTickDelay(500)) == 1) ||
           mob.random.nextInt(reducedTickDelay(6000)) == 1;
}

void PandaSneezeGoal::start(MobContext& mob) { mob.mob.pandaFlags |= pandas::kSneezing; }

bool PandaRollGoal::canUse(MobContext& mob) {
    const bool playful = pandas::variant(mob.mob) == "playful";
    if ((mob.mob.age >= 0 && !playful) || !mob.mob.onGround || !pandas::canAct(mob.mob)) {
        return false;
    }
    const float radians = mob.mob.yaw * 0.017453292F;
    const float dx = -std::sin(radians);
    const float dz = std::cos(radians);
    const auto step = [](float value) { return std::abs(value) > 0.5F ? (value > 0.0F ? 1 : -1) : 0; };
    const std::optional<std::int32_t> ahead =
        mob.world.blockState(static_cast<std::int32_t>(std::floor(mob.mob.x)) + step(dx),
                             static_cast<std::int32_t>(std::floor(mob.mob.y)) - 1,
                             static_cast<std::int32_t>(std::floor(mob.mob.z)) + step(dz));
    if (ahead.has_value() && *ahead == 0) {
        return true;
    }
    return (playful && mob.random.nextInt(reducedTickDelay(60)) == 1) || mob.random.nextInt(reducedTickDelay(500)) == 1;
}

void PandaRollGoal::start(MobContext& mob) { mob.mob.pandaFlags |= pandas::kRolling; }

} // namespace basalt::server::runtime::entity::ai
