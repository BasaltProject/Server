#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/runtime/entity/EntityCollision.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/WalkNodeEvaluator.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/TameGoals.hpp>

#include <cmath>
#include <utility>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kPlayerEye = 1.62;
constexpr float kLookSpeed = 10.0F;

} // namespace

const PlayerView* ownerOf(const MobContext& mob) {
    if (!mob.mob.owner.has_value()) {
        return nullptr;
    }
    for (const PlayerView& player : mob.players) {
        if (player.uuid == *mob.mob.owner) {
            return &player;
        }
    }
    return nullptr;
}

bool SitWhenOrderedToGoal::canUse(MobContext& mob) {
    if ((!mob.mob.sitting && !mob.mob.owner.has_value()) || !mob.mob.onGround || inWater(mob.world, mob.mob)) {
        return false;
    }
    // parity: a pet whose owner is nowhere sits whether it was told to or not.
    return (mob.mob.owner.has_value() && ownerOf(mob) == nullptr) || mob.mob.sitting;
}

bool SitWhenOrderedToGoal::canContinueToUse(MobContext& mob) { return canUse(mob); }

void SitWhenOrderedToGoal::start(MobContext& mob) { navigation::stop(mob.mob); }

FollowOwnerGoal::FollowOwnerGoal(double speedModifier, double startDistance, double stopDistance)
    : speedModifier_(speedModifier), startDistance_(startDistance), stopDistance_(stopDistance) {}

namespace {

/// parity: `TamableAnimal.unableToMoveToOwner`.
[[nodiscard]] bool held(const MobContext& mob) {
    return mob.mob.sitting || mob.mob.vehicleId.has_value() || mob.mob.leashHolderId.has_value();
}

/// parity: `TamableAnimal.teleportToAroundBlockPos`, ten tries two or three squares aside of the owner.
void teleportBeside(MobContext& mob, const PlayerView& owner) {
    constexpr std::int32_t kTries = 10;
    for (std::int32_t attempt = 0; attempt < kTries; ++attempt) {
        const std::int32_t dx = mob.random.nextInt(7) - 3;
        const std::int32_t dz = mob.random.nextInt(7) - 3;
        if (std::abs(dx) < 2 && std::abs(dz) < 2) {
            continue;
        }
        const std::int32_t dy = mob.random.nextInt(3) - 1;
        const walkNodes::Position at{static_cast<std::int32_t>(std::floor(owner.x)) + dx,
                                     static_cast<std::int32_t>(std::floor(owner.y)) + dy,
                                     static_cast<std::int32_t>(std::floor(owner.z)) + dz};
        if (walkNodes::staticType(mob.world, at) != pathTypes::PathType::Walkable) {
            continue;
        }
        const std::optional<std::int32_t> below = mob.world.blockState(at[0], at[1] - 1, at[2]);
        const wire::common::Identifier* floor =
            below.has_value() ? server::registry::blockStateDefinitions::blockOf(*below) : nullptr;
        if (mob.mob.type().path() != "parrot" && floor != nullptr && floor->path().ends_with("_leaves")) {
            continue;
        }
        const double x = at[0] + 0.5;
        const double y = at[1];
        const double z = at[2] + 0.5;
        const double half = mob.mob.width() / 2.0;
        if (entityCollision::collides(
                [&mob](std::int32_t bx, std::int32_t by, std::int32_t bz) { return mob.world.blockState(bx, by, bz); },
                Aabb{.minX = x - half,
                     .minY = y,
                     .minZ = z - half,
                     .maxX = x + half,
                     .maxY = y + mob.mob.height(),
                     .maxZ = z + half}) ||
            !mob.actions.mayTeleport(mob.mob, x, y, z, "follow_owner")) {
            continue;
        }
        mob.mob.x = x;
        mob.mob.y = y;
        mob.mob.z = z;
        navigation::stop(mob.mob);
        mob.actions.teleported(mob.mob);
        return;
    }
}

/// parity: `TamableAnimal.shouldTryTeleportToOwner`, twelve blocks off in the same dimension.
[[nodiscard]] bool farFrom(const MobContext& mob, const PlayerView& owner) {
    constexpr double kTeleportSquared = 144.0;
    return mob.distanceSquaredTo(owner.x, owner.y, owner.z) >= kTeleportSquared;
}

} // namespace

void followFarOwner(MobContext& mob) {
    const std::string_view path = mob.mob.type().path();
    if ((path != "wolf" && path != "cat" && path != "parrot") || held(mob)) {
        return;
    }
    if (const PlayerView* owner = ownerOf(mob); owner != nullptr && farFrom(mob, *owner)) {
        teleportBeside(mob, *owner);
    }
}

bool FollowOwnerGoal::canUse(MobContext& mob) {
    if (held(mob)) {
        return false;
    }
    const PlayerView* owner = ownerOf(mob);
    return owner != nullptr && mob.distanceSquaredTo(owner->x, owner->y, owner->z) >= startDistance_ * startDistance_;
}

bool FollowOwnerGoal::canContinueToUse(MobContext& mob) {
    if (held(mob) || (repathCooldown_ > 0 && navigation::isDone(mob.mob))) {
        return false;
    }
    const PlayerView* owner = ownerOf(mob);
    return owner != nullptr && mob.distanceSquaredTo(owner->x, owner->y, owner->z) > stopDistance_ * stopDistance_;
}

void FollowOwnerGoal::start(MobContext& /*mob*/) { repathCooldown_ = 0; }

void FollowOwnerGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

void FollowOwnerGoal::tick(MobContext& mob) {
    const PlayerView* owner = ownerOf(mob);
    if (owner == nullptr) {
        return;
    }
    const bool far = farFrom(mob, *owner);
    if (!far) {
        lookControl::lookAt(mob.mob, owner->x, owner->y + kPlayerEye, owner->z, kLookSpeed);
    }
    if (--repathCooldown_ > 0) {
        return;
    }
    repathCooldown_ = adjustedTickDelay(10);
    if (far) {
        followFarOwner(mob);
        return;
    }
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, owner->x, owner->y, owner->z, speedModifier_));
}

BegGoal::BegGoal(double lookDistance, std::set<std::string, std::less<>> items)
    : lookDistance_(lookDistance), items_(std::move(items)) {}

bool BegGoal::canUse(MobContext& mob) {
    player_.reset();
    double bestDistance = 0.0;
    for (const PlayerView& player : mob.players) {
        if (player.spectator || !player.holding([this](const auto& item) { return items_.contains(item.path()); })) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (distance > lookDistance_ * lookDistance_) {
            continue;
        }
        if (player_.has_value() && distance >= bestDistance) {
            continue;
        }
        bestDistance = distance;
        player_ = player.entityId;
    }
    return player_.has_value();
}

bool BegGoal::canContinueToUse(MobContext& mob) {
    const PlayerView* holder = player_.has_value() ? mob.playerById(*player_) : nullptr;
    if (holder == nullptr || mob.distanceSquaredTo(holder->x, holder->y, holder->z) > lookDistance_ * lookDistance_) {
        return false;
    }
    return begTime_ > 0 && holder->holding([this](const auto& item) { return items_.contains(item.path()); });
}

void BegGoal::start(MobContext& mob) {
    // parity: `BegGoal.start`, forty to eighty ticks of it.
    begTime_ = 40 + mob.random.nextInt(40);
    mob.mob.begging = true;
}

void BegGoal::stop(MobContext& mob) {
    mob.mob.begging = false;
    player_.reset();
}

void BegGoal::tick(MobContext& mob) {
    const PlayerView* holder = player_.has_value() ? mob.playerById(*player_) : nullptr;
    if (holder == nullptr) {
        return;
    }
    lookControl::lookAt(mob.mob, holder->x, holder->y + kPlayerEye, holder->z, kLookSpeed);
    begTime_--;
}

namespace {

/// parity: `Wolf.wantsToAttack`; every other pet takes on anything.
[[nodiscard]] bool wantsToAttack(const MobContext& mob, std::int32_t targetId) {
    if (mob.mob.type().path() != "wolf") {
        return true;
    }
    const ServerEntity* target = mob.entityById(targetId);
    if (target == nullptr) {
        return true;
    }
    const std::string_view path = target->type().path();
    if (path == "creeper" || path == "ghast" || path == "armor_stand") {
        return false;
    }
    if (path == "wolf") {
        return !target->owner.has_value() || target->owner != mob.mob.owner;
    }
    return !target->tamedHorse && !target->owner.has_value();
}

/// parity: `TargetGoal.canContinueToUse`, let go past the follow range.
[[nodiscard]] bool withinFollowRange(const MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    const double range = mob.mob.attributeWithModifiers("minecraft:follow_range");
    return target.has_value() && mob.distanceSquaredTo(target->x, target->y, target->z) <= range * range;
}

} // namespace

bool OwnerHurtByTargetGoal::canUse(MobContext& mob) {
    return mob.mob.owner.has_value() && !mob.mob.sitting && mob.mob.ownerHurtBy.has_value() &&
           wantsToAttack(mob, *mob.mob.ownerHurtBy);
}

bool OwnerHurtByTargetGoal::canContinueToUse(MobContext& mob) { return withinFollowRange(mob); }

void OwnerHurtByTargetGoal::start(MobContext& mob) {
    mob.mob.targetId = mob.mob.ownerHurtBy;
    mob.mob.ownerHurtBy.reset();
}

void OwnerHurtByTargetGoal::stop(MobContext& mob) { mob.mob.targetId.reset(); }

bool OwnerHurtTargetGoal::canUse(MobContext& mob) {
    return mob.mob.owner.has_value() && !mob.mob.sitting && mob.mob.ownerHurt.has_value() &&
           wantsToAttack(mob, *mob.mob.ownerHurt);
}

bool OwnerHurtTargetGoal::canContinueToUse(MobContext& mob) { return withinFollowRange(mob); }

void OwnerHurtTargetGoal::start(MobContext& mob) {
    mob.mob.targetId = mob.mob.ownerHurt;
    mob.mob.ownerHurt.reset();
}

void OwnerHurtTargetGoal::stop(MobContext& mob) { mob.mob.targetId.reset(); }

} // namespace basalt::server::runtime::entity::ai
