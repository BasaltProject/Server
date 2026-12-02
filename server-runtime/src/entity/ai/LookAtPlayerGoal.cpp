#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>

#include <cmath>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kPlayerEye = 1.62;

} // namespace

LookAtPlayerGoal::LookAtPlayerGoal(double lookDistance, float probability)
    : lookDistance_(lookDistance), probability_(probability) {}

LookAtPlayerGoal::LookAtPlayerGoal(double lookDistance, float probability, Mobs mobs)
    : lookDistance_(lookDistance), probability_(probability), mobs_(mobs) {}

std::optional<std::array<double, 3>> LookAtPlayerGoal::watched(MobContext& mob) const {
    if (!lookAt_.has_value()) {
        return std::nullopt;
    }
    if (!mobs_.has_value()) {
        const PlayerView* player = mob.playerById(*lookAt_);
        return player == nullptr ? std::nullopt
                                 : std::optional{std::array{player->x, player->y + kPlayerEye, player->z}};
    }
    const ServerEntity* other = mob.entityById(*lookAt_);
    if (other == nullptr || other->removed || other->dying) {
        return std::nullopt;
    }
    return std::array{other->x, other->y + mobBreathing::eyeHeightOf(*other), other->z};
}

bool LookAtPlayerGoal::canUse(MobContext& mob) {
    if (mob.random.nextFloat() >= probability_) {
        return false;
    }
    lookAt_.reset();
    double best = lookDistance_ * lookDistance_;
    if (!mobs_.has_value()) {
        // parity: `LookAtPlayerGoal.lookAtContext`: any player in sight but a spectator.
        for (const PlayerView& player : mob.players) {
            const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
            if (!player.spectator && distance <= best && mob.canSee(player)) {
                best = distance;
                lookAt_ = player.entityId;
            }
        }
        return lookAt_.has_value();
    }
    // parity: `LookAtPlayerGoal.canUse` searches its box inflated by the distance and three blocks up and down.
    for (const ServerEntity* other : mob.entities) {
        if (other == nullptr || other == &mob.mob || other->removed || other->dying || !other->livingType() ||
            (!mobs_->type.empty() && other->type().path() != mobs_->type) || other->type().path() == "armor_stand" ||
            std::abs(other->y - mob.mob.y) > 3.0 + mob.mob.height()) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(other->x, other->y, other->z);
        if (distance <= best && mob.canSee(*other)) {
            best = distance;
            lookAt_ = other->entityId();
        }
    }
    return lookAt_.has_value();
}

bool LookAtPlayerGoal::canContinueToUse(MobContext& mob) {
    const std::optional<std::array<double, 3>> at = watched(mob);
    if (!at.has_value() || lookTime_ <= 0) {
        return false;
    }
    // parity: the distance between the two entities, height and all, from feet to feet.
    double feet = (*at)[1] - kPlayerEye;
    if (mobs_.has_value()) {
        feet = mob.entityById(*lookAt_)->y;
    }
    return mob.distanceSquaredTo((*at)[0], feet, (*at)[2]) <= lookDistance_ * lookDistance_;
}

void LookAtPlayerGoal::start(MobContext& mob) { lookTime_ = adjustedTickDelay(40 + mob.random.nextInt(40)); }

void LookAtPlayerGoal::stop(MobContext& /*mob*/) { lookAt_.reset(); }

void LookAtPlayerGoal::tick(MobContext& mob) {
    const std::optional<std::array<double, 3>> at = watched(mob);
    if (!at.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, (*at)[0], (*at)[1], (*at)[2]);
    lookTime_--;
}

} // namespace basalt::server::runtime::entity::ai
