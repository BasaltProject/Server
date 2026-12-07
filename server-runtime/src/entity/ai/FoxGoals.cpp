#include "GoalRegistration.hpp"

#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/FoxTrust.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/FoxGoals.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>
#include <basalt/server/runtime/world/poi/PoiManager.hpp>
#include <basalt/server/world/Chunk.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kPounceRangeSquared = 36.0;
/// parity: `Fox.isFullyCrouched`, a fifth of a block of crouch a tick up to three.
constexpr std::int32_t kCrouchTicks = 15;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

/// parity: `Fox.STALKABLE_PREY`.
[[nodiscard]] bool stalkable(const TargetView& target) {
    return target.entity != nullptr &&
           (target.entity->type().path() == "chicken" || target.entity->type().path() == "rabbit");
}

void setFlags(MobContext& mob, std::uint8_t bits, bool on) {
    mob.mob.foxFlags = static_cast<std::uint8_t>(on ? mob.mob.foxFlags | bits : mob.mob.foxFlags & ~bits);
}

[[nodiscard]] std::optional<world::DroppedItem> itemNear(MobContext& mob) {
    for (const world::DroppedItem& item : mob.world.nearbyItems(mob.mob.x, mob.mob.y, mob.mob.z, 10.0)) {
        if (item.canBePickedUpByMob() && std::abs(item.x - mob.mob.x) <= 8.4 && std::abs(item.y - mob.mob.y) <= 8.7 &&
            std::abs(item.z - mob.mob.z) <= 8.4) {
            return item;
        }
    }
    return std::nullopt;
}

/// parity: `FoxAlertableEntitiesSelector`, where a trusted player disturbs nobody.
[[nodiscard]] bool alerts(const MobContext& mob, const PlayerView& player) {
    return player.targetable && !player.sneaking && !foxTrust::trusts(mob.mob, player.uuid);
}

/// parity: `FoxBehaviorGoal.alertable`, anything within twelve blocks and six up or down that the selector takes.
[[nodiscard]] bool alertable(const MobContext& mob) {
    constexpr double kAlert = 12.0 * 12.0;
    constexpr double kHeight = 6.0;
    if (std::ranges::any_of(mob.players, [&mob](const PlayerView& player) {
            return alerts(mob, player) && mob.distanceSquaredTo(player.x, player.y, player.z) <= kAlert;
        })) {
        return true;
    }
    return std::ranges::any_of(mob.entities, [&mob](const ServerEntity* other) {
        if (other == nullptr || other == &mob.mob || other->removed || other->dying || !other->livingType() ||
            std::abs(other->y - mob.mob.y) > kHeight + mob.mob.height() ||
            mob.distanceSquaredTo(other->x, other->y, other->z) > kAlert) {
            return false;
        }
        const std::string_view path = other->type().path();
        if (path == "chicken" || path == "rabbit" || monsterNames().contains(path)) {
            return true;
        }
        return path != "fox" && path != "armor_stand" && !other->owner.has_value() && !other->sleeping;
    });
}

} // namespace

bool FoxStalkGoal::canUse(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    return !mob.mob.sleeping && target.has_value() && stalkable(*target) &&
           (mob.mob.foxFlags & (foxFlags::kCrouching | foxFlags::kPouncing)) == 0 &&
           mob.distanceSquaredTo(target->x, target->y, target->z) > kPounceRangeSquared;
}

void FoxStalkGoal::stop(MobContext& mob) {
    const bool ready = targetOf(mob).has_value();
    setFlags(mob, foxFlags::kCrouching | foxFlags::kInterested, ready);
    if (ready) {
        navigation::stop(mob.mob);
    }
}

void FoxStalkGoal::tick(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, target->x, target->y, target->z);
    if (mob.distanceSquaredTo(target->x, target->y, target->z) <= kPounceRangeSquared) {
        setFlags(mob, foxFlags::kCrouching | foxFlags::kInterested, true);
        navigation::stop(mob.mob);
    } else {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, 1.5));
    }
}

bool FoxPounceGoal::canUse(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if ((mob.mob.foxFlags & foxFlags::kCrouching) == 0 || !target.has_value()) {
        crouched_ = 0;
        setFlags(mob, foxFlags::kCrouching | foxFlags::kInterested, false);
        return false;
    }
    // The selector asks every other tick.
    crouched_ += 2;
    return crouched_ >= kCrouchTicks && mob.canSee(target->x, target->y + 0.5, target->z);
}

bool FoxPounceGoal::canContinueToUse(MobContext& mob) {
    return targetOf(mob).has_value() && (!mob.mob.onGround || mob.mob.velocityY * mob.mob.velocityY >= 0.05);
}

void FoxPounceGoal::start(MobContext& mob) {
    bit_ = false;
    setFlags(mob, foxFlags::kPouncing, true);
    setFlags(mob, foxFlags::kInterested, false);
    if (const std::optional<TargetView> target = targetOf(mob); target.has_value()) {
        const double dx = target->x - mob.mob.x;
        const double dy = target->y - mob.mob.y;
        const double dz = target->z - mob.mob.z;
        const double length = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
        if (length > 1.0E-5) {
            mob.mob.velocityX += dx / length * 0.8;
            mob.mob.velocityY += 0.9;
            mob.mob.velocityZ += dz / length * 0.8;
            mob.mob.onGround = false;
        }
    }
    navigation::stop(mob.mob);
}

void FoxPounceGoal::stop(MobContext& mob) {
    crouched_ = 0;
    setFlags(mob, foxFlags::kCrouching | foxFlags::kInterested | foxFlags::kPouncing, false);
}

void FoxPounceGoal::tick(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, target->x, target->y, target->z);
    // parity: `FoxPounceGoal.tick`, a leap that comes down into a snow layer ends there.
    if (mob.mob.onGround && mob.mob.velocityY != 0.0 && !bit_) {
        const std::optional<std::int32_t> state =
            mob.world.blockState(blockOf(mob.mob.x), blockOf(mob.mob.y), blockOf(mob.mob.z));
        const wire::common::Identifier* block =
            state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
        if (block != nullptr && block->path() == "snow") {
            setFlags(mob, foxFlags::kFaceplanted, true);
            mob.mob.targetId.reset();
            return;
        }
    }
    if (!bit_ && target->entity != nullptr && mob.distanceSquaredTo(target->x, target->y, target->z) <= 4.0) {
        bit_ = true;
        mob.actions.hurtMob(mob.mob, *target->entity,
                            static_cast<float>(mob.mob.attributeWithModifiers("minecraft:attack_damage")));
    }
}

bool FoxFaceplantGoal::canUse(MobContext& mob) { return (mob.mob.foxFlags & foxFlags::kFaceplanted) != 0; }

bool FoxFaceplantGoal::canContinueToUse(MobContext& mob) { return canUse(mob) && countdown_ > 0; }

void FoxFaceplantGoal::start(MobContext& mob) {
    constexpr std::int32_t kDown = 40;
    countdown_ = kDown;
    navigation::stop(mob.mob);
}

void FoxFaceplantGoal::stop(MobContext& mob) { setFlags(mob, foxFlags::kFaceplanted, false); }

void FoxFaceplantGoal::tick(MobContext& /*mob*/) { --countdown_; }

bool FoxSleepGoal::canSleep(MobContext& mob) {
    constexpr std::int32_t kWait = 140;
    if (countdown_ < 0) {
        countdown_ = mob.random.nextInt(reducedTickDelay(kWait));
    }
    if (countdown_ > 0) {
        --countdown_;
        return false;
    }
    if (!mob.hasSkylight || mob.skyDarken >= 4) {
        return false;
    }
    const std::int32_t x = blockOf(mob.mob.x);
    const std::int32_t z = blockOf(mob.mob.z);
    const server::world::Chunk* chunk = mob.world.chunkIfLoaded(x >> 4, z >> 4);
    if (chunk == nullptr || chunk->heightAt(x & 15, z & 15, server::world::HeightmapType::MotionBlocking) <=
                                blockOf(mob.mob.y + mob.mob.height())) {
        return false;
    }
    return !alertable(mob);
}

bool FoxSleepGoal::canUse(MobContext& mob) { return canSleep(mob); }

bool FoxSleepGoal::canContinueToUse(MobContext& mob) { return canSleep(mob); }

void FoxSleepGoal::start(MobContext& mob) {
    mob.mob.sleeping = true;
    setFlags(mob, foxFlags::kCrouching | foxFlags::kInterested, false);
    navigation::stop(mob.mob);
    mob.mob.moving = false;
}

void FoxSleepGoal::stop(MobContext& mob) {
    mob.mob.sleeping = false;
    countdown_ = -1;
}

bool FoxEatBerriesGoal::canUse(MobContext& mob) { return !mob.mob.sleeping && MoveToBlockGoal::canUse(mob); }

void FoxEatBerriesGoal::start(MobContext& mob) {
    waited_ = 0;
    MoveToBlockGoal::start(mob);
}

void FoxEatBerriesGoal::tick(MobContext& mob) {
    constexpr std::int32_t kWait = 40;
    if (reachedTarget()) {
        if (waited_ >= kWait) {
            mob.actions.pickBerries(mob.mob, targetBlock());
        } else {
            ++waited_;
        }
    } else if (mob.random.nextFloat() < 0.05F) {
        mob.actions.mobSound(mob.mob, "entity.fox.sniff");
    }
    MoveToBlockGoal::tick(mob);
}

bool FoxEatBerriesGoal::isValidTarget(MobContext& mob, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = mob.world.blockState(x, y, z);
    if (!state.has_value()) {
        return false;
    }
    const wire::common::Identifier* block = server::registry::blockStateDefinitions::blockOf(*state);
    if (block == nullptr) {
        return false;
    }
    // parity: `CaveVines.hasGlowBerries`.
    if (block->path() == "cave_vines" || block->path() == "cave_vines_plant") {
        return server::registry::blockStateDefinitions::propertiesOf(*state)["berries"] == "true";
    }
    if (block->path() != "sweet_berry_bush") {
        return false;
    }
    const std::string age = server::registry::blockStateDefinitions::propertiesOf(*state)["age"];
    return age == "2" || age == "3";
}

bool FoxShelterGoal::canUse(MobContext& mob) {
    if (mob.mob.sleeping || mob.mob.targetId.has_value()) {
        return false;
    }
    if (!mob.thundering) {
        if (interval_ > 0) {
            --interval_;
            return false;
        }
        interval_ = 100;
        if (mob.skyDarken >= 4) {
            return false;
        }
    }
    if (!navigation::seesSky(mob.world, blockOf(mob.mob.x), blockOf(mob.mob.y), blockOf(mob.mob.z))) {
        return false;
    }
    // parity: `FleeSunGoal.getHidePos`, ten random tries for a roofed spot.
    for (std::int32_t attempt = 0; attempt < 10; ++attempt) {
        const std::int32_t x = blockOf(mob.mob.x) + mob.random.nextInt(20) - 10;
        const std::int32_t y = blockOf(mob.mob.y) + mob.random.nextInt(6) - 3;
        const std::int32_t z = blockOf(mob.mob.z) + mob.random.nextInt(20) - 10;
        if (!navigation::seesSky(mob.world, x, y, z) && isPassable(mob.world, x, y, z)) {
            wanted_ = {x + 0.5, static_cast<double>(y), z + 0.5};
            return true;
        }
    }
    return false;
}

bool FoxShelterGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void FoxShelterGoal::start(MobContext& mob) {
    mob.mob.sitting = false;
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], 1.25));
}

namespace {

/// parity: `LivingEntity.getLastHurtByMob`, forgotten after a hundred ticks.
[[nodiscard]] bool recentlyHurt(const ServerEntity& fox) {
    constexpr std::int32_t kHurtMemory = 100;
    return fox.lastHurtByMob.has_value() && fox.tickCount - fox.lastHurtByMobTimestamp <= kHurtMemory;
}

} // namespace

bool FoxSearchItemsGoal::canUse(MobContext& mob) {
    return !mob.mob.targetId.has_value() && !mob.mob.sleeping && !recentlyHurt(mob.mob) &&
           !copperGolems::mainHand(mob.mob).has_value() && mob.random.nextInt(reducedTickDelay(10)) == 0 &&
           itemNear(mob).has_value();
}

bool FoxSearchItemsGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void FoxSearchItemsGoal::start(MobContext& mob) { tick(mob); }

void FoxSearchItemsGoal::tick(MobContext& mob) {
    if (copperGolems::mainHand(mob.mob).has_value()) {
        return;
    }
    if (const std::optional<world::DroppedItem> item = itemNear(mob); item.has_value()) {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, item->x, item->y, item->z, static_cast<double>(1.2F)));
    }
}

bool FoxPerchGoal::canUse(MobContext& mob) {
    if (recentlyHurt(mob.mob) || mob.random.nextFloat() >= 0.02F || mob.mob.sleeping || mob.mob.targetId.has_value() ||
        !navigation::isDone(mob.mob) || (mob.mob.foxFlags & (foxFlags::kCrouching | foxFlags::kPouncing)) != 0) {
        return false;
    }
    return !alertable(mob);
}

void FoxPerchGoal::nextLook(MobContext& mob) {
    const double turn = mob.random.nextDouble() * 6.283185307179586;
    lookX_ = std::cos(turn);
    lookZ_ = std::sin(turn);
    lookTicks_ = adjustedTickDelay(80 + mob.random.nextInt(20));
}

void FoxPerchGoal::start(MobContext& mob) {
    nextLook(mob);
    looksLeft_ = 2 + mob.random.nextInt(3);
    mob.mob.sitting = true;
    navigation::stop(mob.mob);
}

void FoxPerchGoal::stop(MobContext& mob) { mob.mob.sitting = false; }

void FoxPerchGoal::tick(MobContext& mob) {
    if (--lookTicks_ <= 0) {
        --looksLeft_;
        nextLook(mob);
    }
    lookControl::lookAt(mob.mob, mob.mob.x + lookX_, mob.mob.y + 0.4, mob.mob.z + lookZ_);
}

bool FoxVillageStrollGoal::canMove(const MobContext& mob) {
    return !mob.mob.sleeping && !mob.mob.sitting && !mob.mob.targetId.has_value();
}

bool FoxVillageStrollGoal::canUse(MobContext& mob) {
    constexpr std::int32_t kInterval = 200;
    constexpr std::int32_t kSections = 6;
    if (!mob.night || mob.random.nextInt(reducedTickDelay(kInterval)) != 0 || !canMove(mob)) {
        return false;
    }
    world::poi::PoiManager& poi = mob.world.poi();
    if (!poi.isCloseToVillage({blockOf(mob.mob.x), blockOf(mob.mob.y), blockOf(mob.mob.z)}, kSections)) {
        return false;
    }
    const std::optional<randomPos::Spot> spot = randomPos::landPos(
        mob.world, mob.mob, mob.random, 15, 7, [&poi](std::int32_t x, std::int32_t y, std::int32_t z) {
            return -static_cast<double>(poi.sectionsToVillage(x >> 4, y >> 4, z >> 4));
        });
    if (!spot.has_value()) {
        return false;
    }
    wanted_ = {blockOf((*spot)[0]), blockOf((*spot)[1]), blockOf((*spot)[2])};
    return true;
}

bool FoxVillageStrollGoal::canContinueToUse(MobContext& mob) {
    // parity: `FoxStrollThroughVillageGoal` lets go once the navigation heads elsewhere; the walk goes on.
    const auto& heading = mob.mob.walkTarget;
    return wanted_.has_value() && !navigation::isDone(mob.mob) && heading.has_value() &&
           blockOf((*heading)[0]) == (*wanted_)[0] && blockOf((*heading)[2]) == (*wanted_)[2] && canMove(mob);
}

void FoxVillageStrollGoal::start(MobContext& mob) {
    setFlags(mob, foxFlags::kCrouching | foxFlags::kInterested | foxFlags::kPouncing, false);
}

void FoxVillageStrollGoal::tick(MobContext& mob) {
    constexpr double kNear = 10.0;
    if (!wanted_.has_value() || !navigation::isDone(mob.mob)) {
        return;
    }
    const double x = (*wanted_)[0] + 0.5;
    const double y = (*wanted_)[1];
    const double z = (*wanted_)[2] + 0.5;
    if (mob.distanceSquaredTo(x, y + 0.5, z) < kNear * kNear) {
        return;
    }
    // parity: `FoxStrollThroughVillageGoal`, ten blocks towards a little short of the spot, on the surface.
    const double dx = (x + (0.4 * (mob.mob.x - x))) - mob.mob.x;
    const double dy = (y + (0.4 * (mob.mob.y - y))) - mob.mob.y;
    const double dz = (z + (0.4 * (mob.mob.z - z))) - mob.mob.z;
    const double length = std::sqrt((dx * dx) + (dy * dy) + (dz * dz));
    if (length < 1.0E-5) {
        return;
    }
    const auto surface = [&mob](std::int32_t atX, std::int32_t atZ, std::int32_t otherwise) {
        const server::world::Chunk* chunk = mob.world.chunkIfLoaded(atX >> 4, atZ >> 4);
        return chunk == nullptr
                   ? otherwise
                   : chunk->heightAt(atX & 15, atZ & 15, server::world::HeightmapType::MotionBlockingNoLeaves);
    };
    const std::int32_t stepX = blockOf(mob.mob.x + (dx / length * kNear));
    const std::int32_t stepZ = blockOf(mob.mob.z + (dz / length * kNear));
    const std::int32_t stepY = surface(stepX, stepZ, blockOf(mob.mob.y));
    if (!navigation::moveTo(mob.world, mob.mob, stepX, stepY, stepZ, 1.0)) {
        const std::int32_t aroundX = blockOf(mob.mob.x) - 8 + mob.random.nextInt(16);
        const std::int32_t aroundZ = blockOf(mob.mob.z) - 8 + mob.random.nextInt(16);
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, aroundX, surface(aroundX, aroundZ, blockOf(mob.mob.y)),
                                             aroundZ, 1.0));
    }
}

bool FoxDefendTrustedGoal::canUse(MobContext& mob) { return mob.mob.ownerHurtBy.has_value(); }

bool FoxDefendTrustedGoal::canContinueToUse(MobContext& mob) { return targetOf(mob).has_value(); }

void FoxDefendTrustedGoal::start(MobContext& mob) {
    mob.mob.targetId = mob.mob.ownerHurtBy;
    mob.mob.ownerHurtBy.reset();
    mob.mob.sleeping = false;
    setFlags(mob, foxFlags::kDefending, true);
    mob.actions.mobSound(mob.mob, "entity.fox.aggro");
}

void FoxDefendTrustedGoal::stop(MobContext& mob) {
    setFlags(mob, foxFlags::kDefending, false);
    mob.mob.targetId.reset();
}

} // namespace basalt::server::runtime::entity::ai
