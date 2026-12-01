#include "GoalRegistration.hpp"

#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/Shulkers.hpp>
#include <basalt/server/runtime/entity/ai/CompanionGoals.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <array>
#include <cmath>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kStopDistance = 3.0;
constexpr double kArea = 7.0;

} // namespace

bool FollowMobGoal::canUse(MobContext& mob) {
    followed_.reset();
    for (const ServerEntity* other : mob.entities) {
        if (other == &mob.mob || other->removed || other->dying || !other->livingType() ||
            other->type() == mob.mob.type() || other->type().path() == "armor_stand" ||
            other->effects.contains(wire::common::Identifier::vanilla("invisibility"))) {
            continue;
        }
        const double reach = ((mob.mob.width() + other->width()) / 2.0) + kArea;
        if (std::abs(other->x - mob.mob.x) < reach && std::abs(other->z - mob.mob.z) < reach &&
            std::abs(other->y - mob.mob.y) < mob.mob.height() + kArea) {
            followed_ = other->entityId();
            return true;
        }
    }
    return false;
}

bool FollowMobGoal::canContinueToUse(MobContext& mob) {
    const ServerEntity* other = followed_.has_value() ? mob.entityById(*followed_) : nullptr;
    return other != nullptr && !navigation::isDone(mob.mob) &&
           mob.distanceSquaredTo(other->x, other->y, other->z) > kStopDistance * kStopDistance;
}

void FollowMobGoal::start(MobContext& /*mob*/) { repath_ = 0; }

void FollowMobGoal::stop(MobContext& mob) {
    followed_.reset();
    navigation::stop(mob.mob);
}

void FollowMobGoal::tick(MobContext& mob) {
    const ServerEntity* other = followed_.has_value() ? mob.entityById(*followed_) : nullptr;
    if (other == nullptr || mob.mob.leashHolderId.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, other->x, other->y + mobBreathing::eyeHeightOf(*other), other->z, 10.0F);
    if (--repath_ > 0) {
        return;
    }
    repath_ = adjustedTickDelay(10);
    const double distance = mob.distanceSquaredTo(other->x, other->y, other->z);
    if (distance > kStopDistance * kStopDistance) {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, other->x, other->y, other->z, 1.0));
        return;
    }
    navigation::stop(mob.mob);
    // parity: it backs off from one that is too close or that is looking right at it.
    if (distance <= kStopDistance ||
        (other->lookX == mob.mob.x && other->lookY == mob.mob.y && other->lookZ == mob.mob.z)) {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, (2.0 * mob.mob.x) - other->x, mob.mob.y,
                                             (2.0 * mob.mob.z) - other->z, 1.0));
    }
}

bool ClimbPowderSnowGoal::canUse(MobContext& mob) {
    const auto pathAt = [&mob](double y) -> std::string_view {
        const std::optional<std::int32_t> state = mob.world.blockState(
            static_cast<std::int32_t>(std::floor(mob.mob.x)), static_cast<std::int32_t>(std::floor(y)),
            static_cast<std::int32_t>(std::floor(mob.mob.z)));
        const wire::common::Identifier* block =
            state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
        return block == nullptr ? std::string_view{} : std::string_view{block->path()};
    };
    if (pathAt(mob.mob.y) != "powder_snow") {
        return false;
    }
    const std::string_view above = pathAt(mob.mob.y + 1.0);
    return above == "powder_snow" || above == "air";
}

void ClimbPowderSnowGoal::tick(MobContext& mob) {
    // parity: the jump of `LivingEntity.travel` through powder snow for one that can walk on it.
    mob.mob.velocityY = 0.2;
}

bool ShulkerDefenseGoal::canUse(MobContext& mob) {
    constexpr double kShallow = 4.0;
    // parity: only on a team, which the mob being its own ally tells.
    if (mob.random.nextInt(reducedTickDelay(10)) != 0 || !mob.actions.allied(mob.mob, mob.mob.uuid().toString())) {
        return false;
    }
    const double range = mob.mob.attributeWithModifiers("minecraft:follow_range");
    const std::int32_t axis = server::registry::axisOf(shulkers::stateOf(mob.mob).attachFace);
    const std::array<double, 3> reach{axis == 0 ? kShallow : range, axis == 1 ? kShallow : range,
                                      axis == 2 ? kShallow : range};
    found_.reset();
    double best = range * range;
    for (const ServerEntity* other : mob.entities) {
        if (other == &mob.mob || other->removed || other->health <= 0.0 ||
            !enemyNames().contains(other->type().path()) || mob.actions.allied(mob.mob, other->uuid().toString()) ||
            std::abs(other->x - mob.mob.x) > reach[0] + 1.0 || std::abs(other->y - mob.mob.y) > reach[1] + 1.0 ||
            std::abs(other->z - mob.mob.z) > reach[2] + 1.0) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(other->x, other->y, other->z);
        if (distance <= best && mob.canSee(*other)) {
            best = distance;
            found_ = other->entityId();
        }
    }
    return found_.has_value();
}

void ShulkerDefenseGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = found_;
}

} // namespace basalt::server::runtime::entity::ai
