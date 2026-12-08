#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/BlockSupport.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/FlyingMovement.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/FlyingGoals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>
#include <basalt/server/world/Chunk.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <optional>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr float kAttackLookSpeed = 30.0F;

/// parity: `Level.isEmptyBlock`, which is `isAir`.
[[nodiscard]] bool isAir(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = world.blockState(x, y, z);
    if (!state.has_value()) {
        return false;
    }
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(*state);
    return block != nullptr && (block->path() == "air" || block->path() == "cave_air" || block->path() == "void_air");
}

[[nodiscard]] bool conductsRedstone(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = world.blockState(x, y, z);
    return state.has_value() && registry::blockSupport::conductsRedstone(*state);
}

/// parity: `Entity.getEyePosition`'s height, with a player's standing 1.62.
[[nodiscard]] double eyeOf(const TargetView& target) {
    return target.entity != nullptr ? mobBreathing::eyeHeightOf(*target.entity) : static_cast<double>(1.62F);
}

void strike(MobContext& mob, const TargetView& target) {
    mob.actions.swing(mob.mob);
    const float damage = entityCombat::attackDamageOf(mob.mob);
    if (target.playerId.has_value()) {
        mob.actions.hurtPlayer(mob.mob, *target.playerId, damage);
    } else if (target.entity != nullptr) {
        mob.actions.hurtMob(mob.mob, *target.entity, damage);
    }
}

/// parity: `RandomFloatAroundGoal.isGoodTarget`: air with something solid within reach.
[[nodiscard]] bool nearBlocks(const world::WorldState& world, const std::array<double, 3>& at, std::int32_t distance) {
    const std::array<std::int32_t, 3> pos{static_cast<std::int32_t>(std::floor(at[0])),
                                          static_cast<std::int32_t>(std::floor(at[1])),
                                          static_cast<std::int32_t>(std::floor(at[2]))};
    if (!isAir(world, pos[0], pos[1], pos[2])) {
        return false;
    }
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        for (const std::int32_t sign : {-1, 1}) {
            for (std::int32_t step = 1; step < distance; ++step) {
                std::array<std::int32_t, 3> to = pos;
                to[static_cast<std::size_t>(axis)] += sign * step;
                if (world.blockState(to[0], to[1], to[2]).has_value() && !isAir(world, to[0], to[1], to[2])) {
                    return true;
                }
            }
        }
    }
    return false;
}

/// parity: `ItemTags.HAPPY_GHAST_TEMPT_ITEMS`, narrowed to its food once it wears a harness.
[[nodiscard]] bool temptsHappyGhast(const MobContext& mob, const wire::common::Identifier& item) {
    return item.path() == "snowball" ||
           (item.path().ends_with("_harness") && !mobEquipment::get(mob.mob, mobEquipment::Slot::Body).has_value());
}

} // namespace

bool HappyGhastTemptGoal::canUse(MobContext& mob) {
    if (mob.mob.age < 0 || mob.mob.stillTicks > 0) {
        return false;
    }
    if (calmDown_ > 0) {
        --calmDown_;
        return false;
    }
    const double range = mob.mob.attributeWithModifiers("minecraft:tempt_range");
    double best = range * range;
    player_.reset();
    for (const PlayerView& player : mob.players) {
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        const auto tempting = [&mob](const wire::common::Identifier& item) { return temptsHappyGhast(mob, item); };
        if (!player.spectator && distance <= best && player.holding(tempting)) {
            best = distance;
            player_ = player.entityId;
        }
    }
    return player_.has_value();
}

void HappyGhastTemptGoal::stop(MobContext& mob) {
    player_.reset();
    mob.mob.moving = false;
    calmDown_ = reducedTickDelay(100);
}

void HappyGhastTemptGoal::tick(MobContext& mob) {
    constexpr double kStopDistance = 7.0;
    const PlayerView* player = player_.has_value() ? mob.playerById(*player_) : nullptr;
    if (player == nullptr) {
        return;
    }
    lookControl::lookAt(mob.mob, player->x, player->y, player->z, kAttackLookSpeed);
    if (mob.distanceSquaredTo(player->x, player->y, player->z) < kStopDistance * kStopDistance) {
        mob.mob.moving = false;
        return;
    }
    const double share = mob.random.nextDouble();
    moveControl::setWanted(mob.mob, mob.mob.x + ((player->x - mob.mob.x) * share),
                           mob.mob.y + ((player->y + 1.62 - mob.mob.y) * share),
                           mob.mob.z + ((player->z - mob.mob.z) * share), 1.0);
}

bool GhastlingGoal::canUse(MobContext& mob) {
    if (mob.mob.age >= 0) {
        return false;
    }
    // parity: `AnimalPanic(2.0)`: a hit keeps it on the move for a hundred to a hundred and twenty ticks.
    if (mob.mob.panicTicks > 0 && panicLeft_ <= 0) {
        panicLeft_ = 100 + mob.random.nextInt(21);
    }
    // parity: the baby's navigation ends once it gets there, so that it can pick the next way.
    if (mob.mob.moving && mob.distanceSquaredTo(mob.mob.wantedX, mob.mob.wantedY, mob.mob.wantedZ) < 2.25) {
        mob.mob.moving = false;
        approaching_ = false;
    }
    // parity: `MoveToTargetSink`, the walk to somebody is over three blocks short of them.
    const auto arrived = [this, &mob](double x, double y, double z) {
        if (mob.distanceSquaredTo(x, y, z) > 9.0) {
            return false;
        }
        if (approaching_) {
            mob.mob.moving = false;
            approaching_ = false;
        }
        return true;
    };
    if (panicLeft_ > 0) {
        approaching_ = false;
        // The selector asks every other tick.
        panicLeft_ -= 2;
        wanted_ = {mob.mob.x + static_cast<double>(mob.random.nextInt(11) - 5),
                   mob.mob.y + static_cast<double>(mob.random.nextInt(9) - 4),
                   mob.mob.z + static_cast<double>(mob.random.nextInt(11) - 5)};
        speed_ = 2.0;
        return !mob.mob.moving;
    }
    // parity: `FollowTemptation`, up to three blocks off whoever holds a snowball.
    for (const PlayerView& player : mob.players) {
        const auto snowball = [](const wire::common::Identifier& item) { return item.path() == "snowball"; };
        if (!player.spectator && player.holding(snowball) &&
            mob.distanceSquaredTo(player.x, player.y, player.z) <= 256.0) {
            wanted_ = {player.x, player.y + 1.0, player.z};
            speed_ = 1.25;
            if (arrived(player.x, player.y, player.z) || mob.mob.moving) {
                return false;
            }
            approaching_ = true;
            return true;
        }
    }
    for (const PlayerView& player : mob.players) {
        if (approaching_ && !player.spectator && arrived(player.x, player.y, player.z)) {
            return false;
        }
    }
    if (mob.mob.moving) {
        return false;
    }
    // parity: `BabyFollowAdult` over three to sixteen blocks, players before grown ones.
    const auto inRange = [&mob](double x, double y, double z) {
        const double distance = mob.distanceSquaredTo(x, y, z);
        return distance > 9.0 && distance < 256.0;
    };
    for (const PlayerView& player : mob.players) {
        // parity: `NEAREST_VISIBLE_PLAYER`, so a wall in the way means nobody to follow.
        if (!player.spectator && inRange(player.x, player.y, player.z) && mob.canSee(player)) {
            wanted_ = {player.x, player.y + 1.0, player.z};
            speed_ = 1.1;
            approaching_ = true;
            return true;
        }
    }
    for (const ServerEntity* other : mob.entities) {
        if (other != nullptr && !other->removed && other->age >= 0 && other->type().path() == "happy_ghast" &&
            inRange(other->x, other->y, other->z) && mob.canSee(*other)) {
            wanted_ = {other->x, other->y, other->z};
            speed_ = 1.1;
            approaching_ = true;
            return true;
        }
    }
    if (mob.random.nextInt(reducedTickDelay(60)) != 0) {
        return false;
    }
    approaching_ = false;
    speed_ = 1.0;
    wanted_ = {mob.mob.x + static_cast<double>(mob.random.nextInt(11) - 5),
               mob.mob.y + static_cast<double>(mob.random.nextInt(5) - 2),
               mob.mob.z + static_cast<double>(mob.random.nextInt(11) - 5)};
    return true;
}

void GhastlingGoal::start(MobContext& mob) {
    // parity: `MoveToTargetSink` over `BabyFlyingPathNavigation`, no path means it does not move.
    navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], speed_);
}

bool GhastFloatGoal::canUse(MobContext& mob) {
    if (mob.mob.stillTicks > 0) {
        return false;
    }
    if (distanceToBlocks_ > 0 && mob.mob.age < 0) {
        return false;
    }
    if (!mob.mob.moving) {
        return true;
    }
    const double dx = mob.mob.wantedX - mob.mob.x;
    const double dy = mob.mob.wantedY - mob.mob.y;
    const double dz = mob.mob.wantedZ - mob.mob.z;
    const double distance = (dx * dx) + (dy * dy) + (dz * dz);
    return distance < 1.0 || distance > 3600.0;
}

void GhastFloatGoal::start(MobContext& mob) {
    // parity: `getSuitableFlyToPosition` with no distance to blocks.
    constexpr std::int32_t kAttempts = 64;
    constexpr float kRange = 16.0F;
    const auto roll = [&mob] {
        const double x = mob.mob.x + static_cast<double>(((mob.random.nextFloat() * 2.0F) - 1.0F) * kRange);
        const double y = mob.mob.y + static_cast<double>(((mob.random.nextFloat() * 2.0F) - 1.0F) * kRange);
        const double z = mob.mob.z + static_cast<double>(((mob.random.nextFloat() * 2.0F) - 1.0F) * kRange);
        return std::array<double, 3>{x, y, z};
    };
    std::optional<std::array<double, 3>> result;
    for (std::int32_t attempt = 0; attempt < kAttempts && !result.has_value(); ++attempt) {
        const std::array<double, 3> point = roll();
        if (distanceToBlocks_ > 0 && !nearBlocks(mob.world, point, distanceToBlocks_)) {
            continue;
        }
        if (!mob.mob.homePosition.has_value() || mob.mob.homeRadius <= 0) {
            result = point;
            break;
        }
        const double hx = point[0] - ((*mob.mob.homePosition)[0] + 0.5);
        const double hy = point[1] - ((*mob.mob.homePosition)[1] + 0.5);
        const double hz = point[2] - ((*mob.mob.homePosition)[2] + 0.5);
        const auto radius = static_cast<double>(mob.mob.homeRadius);
        if ((hx * hx) + (hy * hy) + (hz * hz) < radius * radius) {
            result = point;
        }
    }
    std::array<double, 3> point = result.has_value() ? *result : roll();
    if (!result.has_value()) {
        // parity: past the sixty-four tries it takes a free roll and keeps it below the terrain top.
        const std::int32_t bx = static_cast<std::int32_t>(std::floor(point[0]));
        const std::int32_t by = static_cast<std::int32_t>(std::floor(point[1]));
        const std::int32_t bz = static_cast<std::int32_t>(std::floor(point[2]));
        if (const server::world::Chunk* chunk = mob.world.chunkIfLoaded(bx >> 4, bz >> 4); chunk != nullptr) {
            const std::int32_t top = chunk->heightAt(bx & 15, bz & 15, server::world::HeightmapType::MotionBlocking);
            if (top < by && top > mob.minY) {
                point[1] = mob.mob.y - std::abs(mob.mob.y - point[1]);
            }
        }
    }
    moveControl::setWanted(mob.mob, point[0], point[1], point[2], 1.0);
}

void GhastLookGoal::tick(MobContext& mob) {
    // parity: `Ghast.faceMovementDirection`.
    constexpr float kDegrees = 180.0F / std::numbers::pi_v<float>;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        mob.mob.yaw = -static_cast<float>(std::atan2(mob.mob.velocityX, mob.mob.velocityZ)) * kDegrees;
    } else if (mob.distanceSquaredTo(target->x, target->y, target->z) < 4096.0) {
        mob.mob.yaw = -static_cast<float>(std::atan2(target->x - mob.mob.x, target->z - mob.mob.z)) * kDegrees;
    }
    mob.mob.headYaw = mob.mob.yaw;
}

bool FireballAttackGoal::canUse(MobContext& mob) { return targetOf(mob).has_value(); }

void FireballAttackGoal::stop(MobContext& mob) {
    chargeTime_ = 0;
    mob.actions.setCharging(mob.mob, false);
}

void FireballAttackGoal::tick(MobContext& mob) {
    /// parity: sixty-four blocks, twenty ticks of charge, forty of rest, and the tell at ten.
    constexpr double kRangeSquared = 4096.0;
    constexpr std::int32_t kChargeTicks = 20;
    constexpr std::int32_t kCooldownTicks = 40;
    constexpr std::int32_t kChargeTell = 10;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const bool sighted =
        target->playerId.has_value() ? mob.canSee(*mob.playerById(*target->playerId)) : mob.canSee(*target->entity);
    if (sighted && mob.distanceSquaredTo(target->x, target->y, target->z) < kRangeSquared) {
        lookControl::lookAt(mob.mob, target->x, target->y, target->z, kAttackLookSpeed);
        chargeTime_++;
        if (chargeTime_ == kChargeTicks) {
            mob.actions.shootFireball(mob.mob, target->x, target->y + (target->height / 2.0), target->z, true);
            chargeTime_ = -kCooldownTicks;
        }
    } else if (chargeTime_ > 0) {
        chargeTime_--;
    }
    mob.actions.setCharging(mob.mob, chargeTime_ > kChargeTell);
}

bool BlazeAttackGoal::canUse(MobContext& mob) { return targetOf(mob).has_value(); }

void BlazeAttackGoal::stop(MobContext& mob) {
    attackStep_ = 0;
    mob.actions.setCharging(mob.mob, false);
}

void BlazeAttackGoal::tick(MobContext& mob) {
    constexpr double kMeleeSquared = 4.0;
    constexpr std::int32_t kMeleeInterval = 20;
    constexpr std::int32_t kFirstDelay = 60;
    constexpr std::int32_t kBurstDelay = 6;
    constexpr std::int32_t kRestDelay = 100;
    constexpr std::int32_t kBurst = 4;
    constexpr float kBlazeLook = 10.0F;

    attackTime_--;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const double distance = mob.distanceSquaredTo(target->x, target->y, target->z);
    const double follow = mob.mob.attributeWithModifiers("minecraft:follow_range");
    // parity: `BlazeAttackGoal.tick`, which strikes and shoots only what it sees.
    const bool sighted = sees(mob, *target);
    lastSeen_ = sighted ? 0 : lastSeen_ + 1;
    if (distance < kMeleeSquared) {
        if (!sighted) {
            return;
        }
        if (attackTime_ <= 0) {
            attackTime_ = kMeleeInterval;
            strike(mob, *target);
        }
        moveControl::setWanted(mob.mob, target->x, target->y, target->z, 1.0);
        return;
    }
    if (distance < follow * follow && sighted) {
        if (attackTime_ <= 0) {
            attackStep_++;
            if (attackStep_ == 1) {
                attackTime_ = kFirstDelay;
                mob.actions.setCharging(mob.mob, true);
            } else if (attackStep_ <= kBurst) {
                attackTime_ = kBurstDelay;
            } else {
                attackTime_ = kRestDelay;
                attackStep_ = 0;
                mob.actions.setCharging(mob.mob, false);
            }
            if (attackStep_ > 1) {
                mob.actions.shootFireball(mob.mob, target->x, target->y + (target->height / 2.0), target->z, false);
            }
        }
        lookControl::lookAt(mob.mob, target->x, target->y + (target->height / 2.0), target->z, kBlazeLook, kBlazeLook);
        return;
    }
    if (lastSeen_ < 5) {
        moveControl::setWanted(mob.mob, target->x, target->y, target->z, 1.0);
    }
}

bool VexChargeGoal::canUse(MobContext& mob) {
    // parity: one in seven, not charging already, and farther than two blocks.
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value() || mob.mob.moving || mob.random.nextInt(reducedTickDelay(7)) != 0) {
        return false;
    }
    return mob.distanceSquaredTo(target->x, target->y, target->z) > 4.0;
}

bool VexChargeGoal::canContinueToUse(MobContext& mob) {
    return mob.mob.moving && mob.mob.charging && targetOf(mob).has_value();
}

void VexChargeGoal::start(MobContext& mob) {
    if (const std::optional<TargetView> target = targetOf(mob); target.has_value()) {
        moveControl::setWanted(mob.mob, target->x, target->y + eyeOf(*target), target->z, 1.0);
    }
    mob.actions.setCharging(mob.mob, true);
    mob.actions.mobSound(mob.mob, "entity.vex.charge");
}

void VexChargeGoal::stop(MobContext& mob) { mob.actions.setCharging(mob.mob, false); }

void VexChargeGoal::tick(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const double half = mob.mob.width() / 2.0;
    const double targetHalf = target->width / 2.0;
    const bool touching = mob.mob.x - half < target->x + targetHalf && mob.mob.x + half > target->x - targetHalf &&
                          mob.mob.y < target->y + target->height && mob.mob.y + mob.mob.height() > target->y &&
                          mob.mob.z - half < target->z + targetHalf && mob.mob.z + half > target->z - targetHalf;
    if (touching) {
        strike(mob, *target);
        mob.actions.setCharging(mob.mob, false);
    } else if (mob.distanceSquaredTo(target->x, target->y, target->z) < 9.0) {
        moveControl::setWanted(mob.mob, target->x, target->y + eyeOf(*target), target->z, 1.0);
    }
}

bool VexRandomMoveGoal::canUse(MobContext& mob) {
    return !mob.mob.moving && mob.random.nextInt(reducedTickDelay(7)) == 0;
}

void VexRandomMoveGoal::tick(MobContext& mob) {
    const std::array<std::int32_t, 3> origin = mob.mob.flight.boundOrigin.value_or(std::array<std::int32_t, 3>{
        static_cast<std::int32_t>(std::floor(mob.mob.x)), static_cast<std::int32_t>(std::floor(mob.mob.y)),
        static_cast<std::int32_t>(std::floor(mob.mob.z))});
    for (std::int32_t attempt = 0; attempt < 3; ++attempt) {
        const std::int32_t x = origin[0] + mob.random.nextInt(15) - 7;
        const std::int32_t y = origin[1] + mob.random.nextInt(11) - 5;
        const std::int32_t z = origin[2] + mob.random.nextInt(15) - 7;
        if (!isAir(mob.world, x, y, z)) {
            continue;
        }
        moveControl::setWanted(mob.mob, x + 0.5, y + 0.5, z + 0.5, 0.25);
        if (!mob.mob.targetId.has_value()) {
            lookControl::lookAt(mob.mob, x + 0.5, y + 0.5, z + 0.5, 180.0F, 20.0F);
        }
        break;
    }
}

void BatFlightGoal::tick(MobContext& mob) {
    ServerEntity& bat = mob.mob;
    const std::int32_t bx = static_cast<std::int32_t>(std::floor(bat.x));
    const std::int32_t by = static_cast<std::int32_t>(std::floor(bat.y));
    const std::int32_t bz = static_cast<std::int32_t>(std::floor(bat.z));
    if (bat.flight.resting) {
        if (conductsRedstone(mob.world, bx, by + 1, bz)) {
            if (mob.random.nextInt(200) == 0) {
                bat.headYaw = static_cast<float>(mob.random.nextInt(360));
            }
            // parity: `BAT_RESTING_TARGETING`, any non-spectator within four blocks wakes it.
            if (std::ranges::any_of(mob.players, [&mob](const PlayerView& player) {
                    return !player.spectator && mob.distanceSquaredTo(player.x, player.y, player.z) <= 16.0;
                })) {
                bat.flight.resting = false;
                mob.actions.poseChanged(bat);
                mob.actions.mobSound(bat, "entity.bat.takeoff");
            }
        } else {
            bat.flight.resting = false;
            mob.actions.poseChanged(bat);
            mob.actions.mobSound(bat, "entity.bat.takeoff");
        }
        return;
    }
    std::optional<std::array<std::int32_t, 3>>& target = bat.flight.batTarget;
    if (target.has_value() &&
        (!isAir(mob.world, (*target)[0], (*target)[1], (*target)[2]) || (*target)[1] <= mob.minY)) {
        target.reset();
    }
    const auto near = [&bat](const std::array<std::int32_t, 3>& at) {
        const double dx = at[0] + 0.5 - bat.x;
        const double dy = at[1] + 0.5 - bat.y;
        const double dz = at[2] + 0.5 - bat.z;
        return (dx * dx) + (dy * dy) + (dz * dz) < 4.0;
    };
    if (!target.has_value() || mob.random.nextInt(30) == 0 || near(*target)) {
        const double tx =
            bat.x + static_cast<double>(mob.random.nextInt(7)) - static_cast<double>(mob.random.nextInt(7));
        const double ty = bat.y + static_cast<double>(mob.random.nextInt(6)) - 2.0;
        const double tz =
            bat.z + static_cast<double>(mob.random.nextInt(7)) - static_cast<double>(mob.random.nextInt(7));
        target = std::array<std::int32_t, 3>{static_cast<std::int32_t>(std::floor(tx)),
                                             static_cast<std::int32_t>(std::floor(ty)),
                                             static_cast<std::int32_t>(std::floor(tz))};
    }
    const double dx = (*target)[0] + 0.5 - bat.x;
    const double dy = (*target)[1] + 0.1 - bat.y;
    const double dz = (*target)[2] + 0.5 - bat.z;
    const auto sign = [](double value) { return value > 0.0 ? 1.0 : (value < 0.0 ? -1.0 : 0.0); };
    bat.velocityX += ((sign(dx) * 0.5) - bat.velocityX) * static_cast<double>(0.1F);
    bat.velocityY += ((sign(dy) * static_cast<double>(0.7F)) - bat.velocityY) * static_cast<double>(0.1F);
    bat.velocityZ += ((sign(dz) * 0.5) - bat.velocityZ) * static_cast<double>(0.1F);
    const auto yaw = static_cast<float>(std::atan2(bat.velocityZ, bat.velocityX) * (180.0 / std::numbers::pi)) - 90.0F;
    bat.yaw += moveControl::wrapDegrees(yaw - bat.yaw);
    if (mob.random.nextInt(100) == 0 && conductsRedstone(mob.world, bx, by + 1, bz)) {
        bat.flight.resting = true;
        mob.actions.poseChanged(bat);
    }
}

namespace {

/// parity: `GuardianAttackGoal`: ten ticks of aim, then the beam lands at the attack duration.
constexpr std::int32_t kAimTicks = 10;
constexpr std::int32_t kBeamTicks = 80;
constexpr std::int32_t kElderBeamTicks = 60;
constexpr double kBeamMinDistanceSquared = 9.0;

[[nodiscard]] bool isElder(const ServerEntity& mob) { return mob.type().path() == "elder_guardian"; }

} // namespace

bool BeamAttackGoal::canUse(MobContext& mob) { return targetOf(mob).has_value(); }

bool BeamAttackGoal::canContinueToUse(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    return target.has_value() &&
           (isElder(mob.mob) || mob.distanceSquaredTo(target->x, target->y, target->z) > kBeamMinDistanceSquared);
}

void BeamAttackGoal::start(MobContext& mob) {
    mob.mob.beamTicks = -kAimTicks;
    navigation::stop(mob.mob);
}

void BeamAttackGoal::stop(MobContext& mob) {
    mob.actions.setBeamTarget(mob.mob, std::nullopt);
    mob.mob.beamTicks = 0;
    mob.mob.targetId.reset();
    mobMisc::of(mob.mob).strollTriggered = true;
}

void BeamAttackGoal::tick(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    navigation::stop(mob.mob);
    lookControl::lookAt(mob.mob, target->x, target->y, target->z, kAttackLookSpeed);
    if (!mob.canSee(target->x, target->y + 1.0, target->z)) {
        mob.mob.targetId.reset();
        return;
    }
    std::int32_t& attackTime = mob.mob.beamTicks;
    attackTime++;
    if (attackTime == 0) {
        mob.actions.setBeamTarget(mob.mob, mob.mob.targetId);
    } else if (attackTime >= (isElder(mob.mob) ? kElderBeamTicks : kBeamTicks)) {
        // parity: `GuardianAttackGoal`, magic and melee share the invulnerability window: the larger lands.
        const float damage = entityCombat::attackDamageOf(mob.mob);
        const float magic =
            1.0F + (mob.actions.hardDifficulty(mob.mob) ? 2.0F : 0.0F) + (isElder(mob.mob) ? 2.0F : 0.0F);
        mob.actions.hurtWithMagic(mob.mob, *mob.mob.targetId, magic);
        if (target->playerId.has_value()) {
            mob.actions.hurtPlayer(mob.mob, *target->playerId, damage);
        } else if (target->entity != nullptr) {
            mob.actions.hurtMob(mob.mob, *target->entity, damage);
        }
        mob.mob.targetId.reset();
    }
}

} // namespace basalt::server::runtime::entity::ai
