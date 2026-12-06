#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/BrainIdleGoal.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr std::int32_t kWaitMin = 30;
constexpr std::int32_t kWaitMax = 60;
constexpr std::int32_t kLookMin = 45;
constexpr std::int32_t kLookMax = 90;

} // namespace

BrainIdleGoal::BrainIdleGoal(double speedModifier, double lookRange)
    : speedModifier_(speedModifier), lookRange_(lookRange) {}

void BrainIdleGoal::stop(MobContext& mob) {
    waiting_ = 0;
    lookEntity_.reset();
    navigation::stop(mob.mob);
}

void BrainIdleGoal::chooseLookTarget(MobContext& mob) {
    std::optional<std::int32_t> nearest;
    double nearestDistance = lookRange_ * lookRange_;
    for (const PlayerView& player : mob.players) {
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (!player.spectator && distance <= nearestDistance && mob.canSee(player)) {
            nearestDistance = distance;
            nearest = player.entityId;
        }
    }
    for (const ServerEntity* other : mob.entities) {
        if (other == &mob.mob || other->removed || other->dying || !other->livingType()) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(other->x, other->y, other->z);
        if (distance < nearestDistance && mob.canSee(*other)) {
            nearestDistance = distance;
            nearest = other->entityId();
        }
    }
    if (!nearest.has_value()) {
        return;
    }
    // parity: `SetEntityLookTargetSometimes.Ticker`, which only counts while something is in reach.
    if (lookCooldown_ == 0) {
        lookCooldown_ = 30 + mob.random.nextInt(31) - 1;
    } else if (--lookCooldown_ == 0) {
        lookEntity_ = nearest;
        lookTicks_ = 0;
        lookLimit_ = kLookMin + mob.random.nextInt(kLookMax + 1 - kLookMin);
    }
}

void BrainIdleGoal::runOne(MobContext& mob) {
    if (waiting_ > 0) {
        --waiting_;
        return;
    }
    // parity: `ShufflingList.shuffle` orders by -random^(1/weight): stroll 2, walk to the look target 2, wait 1.
    constexpr std::array<double, 3> kWeights{2.0, 2.0, 1.0};
    std::array<std::pair<double, std::size_t>, 3> drawn{};
    for (std::size_t index = 0; index < drawn.size(); ++index) {
        drawn[index] = {-std::pow(static_cast<double>(mob.random.nextFloat()), 1.0 / kWeights[index]), index};
    }
    std::ranges::stable_sort(drawn, {}, &std::pair<double, std::size_t>::first);
    const bool walking = !navigation::isDone(mob.mob);
    for (const auto& [key, choice] : drawn) {
        if (choice == 2) {
            waiting_ = kWaitMin + mob.random.nextInt(kWaitMax + 1 - kWaitMin);
            return;
        }
        if (walking) {
            continue;
        }
        if (choice == 0) {
            const randomPos::Weight weight = [&mob](std::int32_t x, std::int32_t y, std::int32_t z) -> double {
                return static_cast<double>(mob.actions.walkTargetValue(mob.mob, x, y, z));
            };
            if (const std::optional<randomPos::Spot> spot =
                    randomPos::landPos(mob.world, mob.mob, mob.random, 10, 7, weight);
                spot.has_value()) {
                static_cast<void>(
                    navigation::moveTo(mob.world, mob.mob, (*spot)[0], (*spot)[1], (*spot)[2], speedModifier_));
                return;
            }
            continue;
        }
        if (!lookEntity_.has_value()) {
            continue;
        }
        std::optional<std::array<double, 3>> at;
        if (const PlayerView* player = mob.playerById(*lookEntity_); player != nullptr) {
            at = {player->x, player->y, player->z};
        } else if (const ServerEntity* other = mob.entityById(*lookEntity_); other != nullptr) {
            at = {other->x, other->y, other->z};
        }
        if (at.has_value()) {
            static_cast<void>(navigation::moveTo(mob.world, mob.mob, (*at)[0], (*at)[1], (*at)[2], speedModifier_));
            return;
        }
    }
}

void BrainIdleGoal::tick(MobContext& mob) {
    if (!lookEntity_.has_value()) {
        chooseLookTarget(mob);
    }
    runOne(mob);
    if (!lookEntity_.has_value()) {
        return;
    }
    // parity: `LookAtTargetSink`.
    if (const PlayerView* player = mob.playerById(*lookEntity_); player != nullptr) {
        lookControl::lookAt(mob.mob, player->x, player->y + static_cast<double>(1.62F), player->z);
    } else if (const ServerEntity* other = mob.entityById(*lookEntity_);
               other != nullptr && !other->removed && !other->dying) {
        lookControl::lookAt(mob.mob, other->x, other->y + mobBreathing::eyeHeightOf(*other), other->z);
    } else {
        lookEntity_.reset();
        return;
    }
    if (++lookTicks_ > lookLimit_) {
        lookEntity_.reset();
    }
}

} // namespace basalt::server::runtime::entity::ai
