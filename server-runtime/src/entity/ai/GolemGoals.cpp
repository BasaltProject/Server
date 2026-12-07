#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/GolemGoals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/entity/villager/VillagerBrain.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>
#include <basalt/server/runtime/world/poi/PoiManager.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>
#include <optional>
#include <vector>

namespace basalt::server::runtime::entity::ai {

namespace {

/// parity: `GolemRandomStrollInVillageGoal.getPositionTowardsVillagerWhoWantsGolem`.
[[nodiscard]] std::optional<randomPos::Spot> towardsVillager(MobContext& mob) {
    std::vector<const ServerEntity*> villagers;
    for (ServerEntity* other : mob.entities) {
        if (other != nullptr && !other->removed && other->type().path() == "villager" &&
            std::abs(other->x - mob.mob.x) <= 32.0 && std::abs(other->z - mob.mob.z) <= 32.0 &&
            villager::villagerBrain::wantsGolem(*other, mob.gameTime)) {
            villagers.push_back(other);
        }
    }
    if (villagers.empty()) {
        return std::nullopt;
    }
    const ServerEntity& chosen =
        *villagers[static_cast<std::size_t>(mob.random.nextInt(static_cast<std::int32_t>(villagers.size())))];
    return randomPos::landPosTowards(mob.world, mob.mob, mob.random, 10, 7, {chosen.x, chosen.y, chosen.z});
}

/// parity: `GolemRandomStrollInVillageGoal.getPositionTowardsPoi`, a taken point two sections around.
[[nodiscard]] std::optional<randomPos::Spot> towardsPoi(MobContext& mob) {
    constexpr std::int32_t kScan = 2;
    constexpr std::int32_t kReach = 8;
    world::poi::PoiManager& poi = mob.world.poi();
    const auto sectionOf = [](double at) { return static_cast<std::int32_t>(std::floor(at)) >> 4; };
    std::vector<std::array<std::int32_t, 3>> sections;
    for (std::int32_t dz = -kScan; dz <= kScan; ++dz) {
        for (std::int32_t dy = -kScan; dy <= kScan; ++dy) {
            for (std::int32_t dx = -kScan; dx <= kScan; ++dx) {
                const std::array<std::int32_t, 3> at{sectionOf(mob.mob.x) + dx, sectionOf(mob.mob.y) + dy,
                                                     sectionOf(mob.mob.z) + dz};
                if (poi.sectionsToVillage(at[0], at[1], at[2]) == 0) {
                    sections.push_back(at);
                }
            }
        }
    }
    if (sections.empty()) {
        return std::nullopt;
    }
    const std::array<std::int32_t, 3> chosen =
        sections[static_cast<std::size_t>(mob.random.nextInt(static_cast<std::int32_t>(sections.size())))];
    std::vector<world::poi::PoiRecord> records;
    poi.inRange(world::poi::poiTypes::kAll, {chosen[0] * 16 + kReach, chosen[1] * 16 + kReach, chosen[2] * 16 + kReach},
                kReach, world::poi::Occupancy::kIsOccupied, records);
    if (records.empty()) {
        return std::nullopt;
    }
    const world::poi::BlockPos at =
        records[static_cast<std::size_t>(mob.random.nextInt(static_cast<std::int32_t>(records.size())))].pos;
    return randomPos::landPosTowards(mob.world, mob.mob, mob.random, 10, 7,
                                     {at.x + 0.5, static_cast<double>(at.y), at.z + 0.5});
}

} // namespace

bool GolemVillageStrollGoal::canUse(MobContext& mob) {
    if (!navigation::isDone(mob.mob) || mob.random.nextInt(reducedTickDelay(240)) != 0) {
        return false;
    }
    std::optional<randomPos::Spot> spot;
    if (mob.random.nextFloat() >= 0.3F) {
        if (mob.random.nextFloat() < 0.7F) {
            spot = towardsVillager(mob);
            spot = spot.has_value() ? spot : towardsPoi(mob);
        } else {
            spot = towardsPoi(mob);
            spot = spot.has_value() ? spot : towardsVillager(mob);
        }
    }
    if (!spot.has_value()) {
        spot = randomPos::landPos(mob.world, mob.mob, mob.random, 10, 7);
    }
    if (spot.has_value()) {
        wanted_ = *spot;
    }
    return spot.has_value();
}

bool GolemVillageStrollGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void GolemVillageStrollGoal::start(MobContext& mob) {
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], 0.6));
}

void GolemVillageStrollGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

bool MoveBackToVillageGoal::canUse(MobContext& mob) {
    constexpr std::int32_t kInterval = 10;
    constexpr std::int32_t kRadius = 2;
    if (mob.random.nextInt(reducedTickDelay(kInterval)) != 0) {
        return false;
    }
    const auto blockOf = [](double at) { return static_cast<std::int32_t>(std::floor(at)); };
    const world::poi::BlockPos own{blockOf(mob.mob.x), blockOf(mob.mob.y), blockOf(mob.mob.z)};
    world::poi::PoiManager& poi = mob.world.poi();
    if (poi.isVillage(own)) {
        return false;
    }
    // parity: `BehaviorUtils.findSectionClosestToVillage`, the first of the closest, x running fastest.
    const std::array<std::int32_t, 3> section{own.x >> 4, own.y >> 4, own.z >> 4};
    std::int32_t closest = poi.sectionsToVillage(section[0], section[1], section[2]);
    std::optional<std::array<std::int32_t, 3>> best;
    for (std::int32_t dz = -kRadius; dz <= kRadius; ++dz) {
        for (std::int32_t dy = -kRadius; dy <= kRadius; ++dy) {
            for (std::int32_t dx = -kRadius; dx <= kRadius; ++dx) {
                const std::array<std::int32_t, 3> at{section[0] + dx, section[1] + dy, section[2] + dz};
                if (const std::int32_t away = poi.sectionsToVillage(at[0], at[1], at[2]); away < closest) {
                    closest = away;
                    best = at;
                }
            }
        }
    }
    if (!best.has_value()) {
        return false;
    }
    const randomPos::Spot centre{(*best)[0] * 16 + 8.5, (*best)[1] * 16 + 8.0, (*best)[2] * 16 + 8.5};
    const std::optional<randomPos::Spot> spot =
        randomPos::defaultPosTowards(mob.world, mob.mob, mob.random, 10, 7, centre, std::numbers::pi / 2.0);
    if (spot.has_value()) {
        wanted_ = *spot;
    }
    return spot.has_value();
}

bool MoveBackToVillageGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void MoveBackToVillageGoal::start(MobContext& mob) {
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], 0.6));
}

void MoveBackToVillageGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

bool OfferFlowerGoal::canUse(MobContext& mob) {
    constexpr std::int32_t kOdds = 8000;
    if (mob.skyDarken >= 4 || mob.random.nextInt(kOdds) != 0) {
        return false;
    }
    // parity: `getNearestEntity(CANDIDATE_FOR_IRON_GOLEM_GIFT, forNonCombat().range(6))`, box inflated 6, 2, 6.
    const ServerEntity* nearest = nullptr;
    double nearestDistance = 6.0 * 6.0;
    for (const ServerEntity* other : mob.entities) {
        if (other == nullptr || other->removed || other->dying ||
            (other->type().path() != "villager" && other->type().path() != "copper_golem") ||
            std::abs(other->x - mob.mob.x) > 6.0 || std::abs(other->y - mob.mob.y) > 2.0 ||
            std::abs(other->z - mob.mob.z) > 6.0) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(other->x, other->y, other->z);
        if (distance <= nearestDistance) {
            nearestDistance = distance;
            nearest = other;
        }
    }
    if (nearest == nullptr) {
        return false;
    }
    villager_ = nearest->entityId();
    return true;
}

void OfferFlowerGoal::start(MobContext& mob) {
    ticksLeft_ = adjustedTickDelay(400);
    mob.actions.entityEvent(mob.mob, 11);
}

void OfferFlowerGoal::stop(MobContext& mob) {
    const bool finished = ticksLeft_ == 0;
    ticksLeft_ = 0;
    mob.actions.entityEvent(mob.mob, 34);
    // parity: `OfferFlowerGoal.stop` crowns a copper golem with an empty antenna slot with the poppy.
    ServerEntity* golem = finished ? mob.entityById(villager_) : nullptr;
    if (golem == nullptr || golem->removed || golem->type().path() != "copper_golem" ||
        std::abs(golem->x - mob.mob.x) > 6.0 || std::abs(golem->y - mob.mob.y) > 2.0 ||
        std::abs(golem->z - mob.mob.z) > 6.0) {
        return;
    }
    if (!golem->sourceNbt.has_value()) {
        golem->sourceNbt.emplace();
    }
    wire::nbt::NbtCompound equipment;
    if (const wire::nbt::NbtCompound* old = golem->sourceNbt->getCompound("equipment"); old != nullptr) {
        equipment = *old;
    }
    if (equipment.getCompound("saddle") != nullptr) {
        return;
    }
    wire::nbt::NbtCompound poppy;
    poppy.putString("id", "minecraft:poppy");
    poppy.putInt("count", 1);
    equipment.set("saddle", wire::nbt::NbtTag::ofCompound(std::move(poppy)));
    golem->sourceNbt->set("equipment", wire::nbt::NbtTag::ofCompound(std::move(equipment)));
    wire::nbt::NbtCompound chances;
    if (const wire::nbt::NbtCompound* old = golem->sourceNbt->getCompound("drop_chances"); old != nullptr) {
        chances = *old;
    }
    chances.putFloat("saddle", 2.0F);
    golem->sourceNbt->set("drop_chances", wire::nbt::NbtTag::ofCompound(std::move(chances)));
    mob.actions.heldItemChanged(*golem);
}

void OfferFlowerGoal::tick(MobContext& mob) {
    --ticksLeft_;
    if (const ServerEntity* villager = mob.entityById(villager_); villager != nullptr) {
        lookControl::lookAt(mob.mob, villager->x, villager->y + 1.6, villager->z, 30.0F, 30.0F);
    }
}

bool MoveTowardsTargetGoal::canUse(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value() || mob.distanceSquaredTo(target->x, target->y, target->z) > within_ * within_) {
        return false;
    }
    constexpr double kHalfPi = static_cast<double>(std::numbers::pi_v<float> / 2.0F);
    const std::optional<randomPos::Spot> spot =
        randomPos::defaultPosTowards(mob.world, mob.mob, mob.random, 16, 7, {target->x, target->y, target->z}, kHalfPi);
    if (!spot.has_value()) {
        return false;
    }
    wanted_ = *spot;
    return true;
}

bool MoveTowardsTargetGoal::canContinueToUse(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    return !navigation::isDone(mob.mob) && target.has_value() &&
           mob.distanceSquaredTo(target->x, target->y, target->z) < within_ * within_;
}

void MoveTowardsTargetGoal::start(MobContext& mob) {
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, wanted_[0], wanted_[1], wanted_[2], speedModifier_));
}

bool DefendVillageTargetGoal::canUse(MobContext& mob) {
    constexpr double kAcross = 10.0;
    constexpr double kUp = 8.0;
    constexpr double kRange = 64.0;
    constexpr std::int32_t kHated = -100;
    const auto near = [&mob](double x, double y, double z) {
        return std::abs(x - mob.mob.x) <= kAcross + mob.mob.width() &&
               std::abs(z - mob.mob.z) <= kAcross + mob.mob.width() && y <= mob.mob.y + mob.mob.height() + kUp &&
               y >= mob.mob.y - kUp - 2.0;
    };
    found_.reset();
    for (ServerEntity* villager : mob.entities) {
        if (villager == nullptr || villager->removed || villager->type().path() != "villager" ||
            !near(villager->x, villager->y, villager->z)) {
            continue;
        }
        for (const PlayerView& player : mob.players) {
            if (player.targetable && near(player.x, player.y, player.z) &&
                mob.distanceSquaredTo(player.x, player.y, player.z) <= kRange * kRange && mob.canSee(player) &&
                villager::villagerBrain::reputationOf(*villager, player.uuid) <= kHated) {
                found_ = player.entityId;
            }
        }
    }
    return found_.has_value();
}

void DefendVillageTargetGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = found_;
}

std::optional<std::array<std::int32_t, 3>> MoveThroughVillageGoal::unvisitedNear(MobContext& mob, std::int32_t x,
                                                                                 std::int32_t y, std::int32_t z) const {
    constexpr std::int32_t kSearch = 10;
    std::vector<world::poi::PoiRecord> found;
    mob.world.poi().inRange(world::poi::poiTypes::kVillage, {x, y, z}, kSearch, world::poi::Occupancy::kIsOccupied,
                            found);
    for (const world::poi::PoiRecord& record : found) {
        const std::array<std::int32_t, 3> at{record.pos.x, record.pos.y, record.pos.z};
        if (!std::ranges::contains(visited_, at)) {
            return at;
        }
    }
    return std::nullopt;
}

bool MoveThroughVillageGoal::canUse(MobContext& mob) {
    constexpr std::size_t kRemembered = 15;
    constexpr std::int32_t kNear = 6;
    constexpr std::int32_t kDark = 4;
    if (visited_.size() > kRemembered) {
        visited_.erase(visited_.begin());
    }
    const auto own = [](double value) { return static_cast<std::int32_t>(std::floor(value)); };
    // parity: only by night, and only within six sections of a village.
    if (mob.skyDarken < kDark ||
        !mob.world.poi().isCloseToVillage({own(mob.mob.x), own(mob.mob.y), own(mob.mob.z)}, kNear)) {
        return false;
    }
    const std::optional<randomPos::Spot> spot =
        randomPos::landPos(mob.world, mob.mob, mob.random, 15, 7, [&](std::int32_t x, std::int32_t y, std::int32_t z) {
            constexpr double kNowhere = -std::numeric_limits<double>::infinity();
            if (!mob.world.poi().isVillage({x, y, z})) {
                return kNowhere;
            }
            const std::optional<std::array<std::int32_t, 3>> poi = unvisitedNear(mob, x, y, z);
            if (!poi.has_value()) {
                return kNowhere;
            }
            const double dx = (*poi)[0] - own(mob.mob.x);
            const double dy = (*poi)[1] - own(mob.mob.y);
            const double dz = (*poi)[2] - own(mob.mob.z);
            return -((dx * dx) + (dy * dy) + (dz * dz));
        });
    if (!spot.has_value()) {
        return false;
    }
    const auto found = unvisitedNear(mob, own((*spot)[0]), own((*spot)[1]), own((*spot)[2]));
    if (!found.has_value()) {
        return false;
    }
    poi_ = *found;
    return true;
}

bool MoveThroughVillageGoal::canContinueToUse(MobContext& mob) {
    constexpr double kArrived = 4.0;
    const double reach = mob.mob.width() + kArrived;
    return !navigation::isDone(mob.mob) &&
           mob.distanceSquaredTo(poi_[0] + 0.5, poi_[1] + 0.5, poi_[2] + 0.5) >= reach * reach;
}

void MoveThroughVillageGoal::start(MobContext& mob) {
    bool started = navigation::moveTo(mob.world, mob.mob, poi_[0], poi_[1], poi_[2], 1.0);
    if (!started) {
        constexpr double kHalfPi = 1.5707963705062866;
        const std::optional<randomPos::Spot> step =
            randomPos::defaultPosTowards(mob.world, mob.mob, mob.random, 10, 7,
                                         {poi_[0] + 0.5, static_cast<double>(poi_[1]), poi_[2] + 0.5}, kHalfPi);
        started = step.has_value() && navigation::moveTo(mob.world, mob.mob, (*step)[0], (*step)[1], (*step)[2], 1.0);
    }
    if (!started || !mob.mob.path.has_value()) {
        return;
    }
    // parity: the path is cut short at the first wooden door, so the door is dealt with before going on.
    for (const std::array<std::int32_t, 3>& node : *mob.mob.path) {
        const std::optional<std::int32_t> above = mob.world.blockState(node[0], node[1] + 1, node[2]);
        const wire::common::Identifier* block =
            above.has_value() ? server::registry::blockStateDefinitions::blockOf(*above) : nullptr;
        if (block != nullptr && block->path().ends_with("_door") && block->path() != "iron_door" &&
            block->path().find("copper") == std::string_view::npos) {
            const std::array<std::int32_t, 3> door = node;
            static_cast<void>(navigation::moveTo(mob.world, mob.mob, door[0], door[1], door[2], 1.0));
            return;
        }
    }
}

void MoveThroughVillageGoal::stop(MobContext& mob) {
    constexpr double kArrivedSquared = 16.0;
    if (navigation::isDone(mob.mob) ||
        mob.distanceSquaredTo(poi_[0] + 0.5, poi_[1] + 0.5, poi_[2] + 0.5) < kArrivedSquared) {
        visited_.push_back(poi_);
    }
}

} // namespace basalt::server::runtime::entity::ai
