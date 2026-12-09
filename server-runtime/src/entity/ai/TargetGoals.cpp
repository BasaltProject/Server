#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/runtime/entity/Axolotls.hpp>
#include <basalt/server/runtime/entity/BlockRay.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/Hoglins.hpp>
#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/MobCombat.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/MobRules.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/WardenBrain.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/DrownedGoals.hpp>
#include <basalt/server/runtime/entity/ai/TargetGoals.hpp>
#include <basalt/server/runtime/entity/ai/Visibility.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>

namespace basalt::server::runtime::entity::ai {
namespace {

namespace reg = server::registry;

constexpr double kEyeShare = 0.85;

/// parity: `HurtByTargetGoal.start` sets `unseenMemoryTicks` to three hundred.
constexpr std::int32_t kHurtByUnseenMemory = 300;

/// parity: `getLightLevelDependentMagicValue() >= 0.5`, which is light twelve and up.
constexpr std::int32_t kDarkness = 12;

[[nodiscard]] double followRange(const MobContext& mob) {
    return mob.mob.attributeWithModifiers("minecraft:follow_range");
}

/// parity: `TargetingConditions.test` squared, the range cut by how visible the target is but never under two.
[[nodiscard]] double noticed(double range, double visibility) {
    constexpr double kLeastVisible = 2.0;
    const double visible = std::max(range * visibility, kLeastVisible);
    return visible * visible;
}

/// parity: `TargetingConditions.test` for combat against a player.
[[nodiscard]] bool attackable(const MobContext& mob, const PlayerView& player, double range, bool mustSee) {
    return player.targetable &&
           mob.distanceSquaredTo(player.x, player.y, player.z) <= noticed(range, visibility(mob.mob, player)) &&
           !mob.actions.allied(mob.mob, player.name) && (!mustSee || mob.canSee(player));
}

[[nodiscard]] bool attackable(const MobContext& mob, const ServerEntity& target, double range) {
    return mob.distanceSquaredTo(target.x, target.y, target.z) <= noticed(range, visibility(mob.mob, target)) &&
           !mob.actions.allied(mob.mob, target.uuid().toString());
}

[[nodiscard]] std::optional<std::int32_t> nearestVisiblePlayer(const MobContext& mob, double range) {
    std::optional<std::int32_t> found;
    double best = std::numeric_limits<double>::max();
    for (const PlayerView& player : mob.players) {
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (distance < best && attackable(mob, player, range, true)) {
            best = distance;
            found = player.entityId;
        }
    }
    return found;
}

} // namespace

bool TargetGoal::canContinueToUse(MobContext& mob) {
    const std::optional<TargetView> target = targetOf(mob);
    if (mob.mob.type().path() == "drowned" && target.has_value()) {
        const PlayerView* swimmer = target->playerId.has_value() ? mob.playerById(*target->playerId) : nullptr;
        mob.mob.targetInWater =
            swimmer != nullptr ? swimmer->inWater : target->entity != nullptr && inWater(mob.world, *target->entity);
        mob.mob.targetAbove = target->y > mob.mob.y;
    }
    if (!target.has_value() || (target->entity != nullptr && target->entity->health <= 0.0)) {
        return false;
    }
    const double range = followRange(mob);
    if (mob.distanceSquaredTo(target->x, target->y, target->z) > range * range) {
        return false;
    }
    if (target->entity != nullptr && target->entity->axolotl != nullptr && axolotls::playingDead(*target->entity)) {
        return false;
    }
    // parity: `TargetGoal.canContinueToUse` lets go of a team mate.
    const PlayerView* player = target->playerId.has_value() ? mob.playerById(*target->playerId) : nullptr;
    if (player != nullptr ? mob.actions.allied(mob.mob, player->name)
                          : mob.actions.allied(mob.mob, target->entity->uuid().toString())) {
        return false;
    }
    if (!mustSee_) {
        return true;
    }
    if (player != nullptr ? mob.canSee(*player) : mob.canSee(*target->entity)) {
        unseenTicks_ = 0;
        return true;
    }
    return ++unseenTicks_ <= reducedTickDelay(unseenMemory_);
}

void TargetGoal::start(MobContext& /*mob*/) { unseenTicks_ = 0; }

void TargetGoal::stop(MobContext& mob) { mob.mob.targetId.reset(); }

NearestAttackablePlayerGoal::NearestAttackablePlayerGoal(std::int32_t randomInterval, bool needsDarkness,
                                                         std::int32_t unseenMemory)
    : TargetGoal(true, unseenMemory), randomInterval_(randomInterval), needsDarkness_(needsDarkness) {}

bool NearestAttackablePlayerGoal::canUse(MobContext& mob) {
    if (mob.mob.healCooldown > 0) {
        return false;
    }
    if (randomInterval_ > 0 && mob.random.nextInt(reducedTickDelay(randomInterval_)) != 0) {
        return false;
    }
    if (needsDarkness_ && mob.lightLevel() >= kDarkness) {
        return false;
    }
    found_ = nearestVisiblePlayer(mob, followRange(mob));
    // parity: `Ghast`, `Slime` and `MagmaCube` hunt only a player within four blocks of their own height.
    if (const std::string_view path = mob.mob.type().path();
        found_.has_value() && (path == "ghast" || path == "slime" || path == "magma_cube")) {
        const PlayerView* player = mob.playerById(*found_);
        if (player == nullptr || std::abs(player->y - mob.mob.y) > 4.0) {
            found_.reset();
        }
    }
    // parity: `Drowned.okTarget` as the selector of its player goal.
    if (found_.has_value() && mob.mob.type().path() == "drowned" && mob.skyDarken < 4) {
        const PlayerView* player = mob.playerById(*found_);
        if (player == nullptr || !player->inWater) {
            found_.reset();
        }
    }
    return found_.has_value();
}

void NearestAttackablePlayerGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = found_;
}

NearestAttackableEntityGoal::NearestAttackableEntityGoal(std::set<std::string, std::less<>> targets, bool mustSee,
                                                         std::int32_t randomInterval, std::int32_t unseenMemory,
                                                         bool wildOnly)
    : TargetGoal(mustSee, unseenMemory), targets_(std::move(targets)), randomInterval_(randomInterval),
      wildOnly_(wildOnly) {
    for (const std::string& name : targets_) {
        key_ += name;
        key_ += ',';
    }
}

namespace {

/// parity: `LivingEntity.canBeSeenAsEnemy`, which nobody invulnerable is, nor an axolotl playing dead.
[[nodiscard]] bool invulnerable(const ServerEntity& entity) {
    return (entity.axolotl != nullptr && axolotls::playingDead(entity)) ||
           (entity.sourceNbt.has_value() && entity.sourceNbt->getBoolean("Invulnerable"));
}

[[nodiscard]] std::optional<std::int32_t> nearestOf(MobContext& mob, const std::set<std::string, std::less<>>& targets,
                                                    const std::string& key) {
    const double range = followRange(mob);
    std::optional<std::int32_t> best;
    double bestDistance = range * range;
    const world::EntityRegistry::Matches typed =
        mob.world.entitySnapshotMatching(mob.entities, key, [&targets](const ServerEntity& candidate) {
            return targets.contains(candidate.type().path());
        });
    for (const ServerEntity* candidate : *typed) {
        if (candidate == &mob.mob || candidate->removed || candidate->health <= 0.0 || invulnerable(*candidate)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        // parity: `TargetingConditions.forCombat`, which asks for sight whatever the goal keeps afterwards.
        if (distance > bestDistance || !attackable(mob, *candidate, range) || !mob.canSee(*candidate)) {
            continue;
        }
        bestDistance = distance;
        best = candidate->entityId();
    }
    return best;
}

[[nodiscard]] bool wrongFox(const ServerEntity& fox, FoxOnly wanted) {
    const bool snow = fox.sourceNbt.has_value() && fox.sourceNbt->getString("Type") == "snow";
    return snow != wanted.snow;
}

} // namespace

bool NearestAttackableEntityGoal::canUse(MobContext& mob) {
    if ((fox_.has_value() && wrongFox(mob.mob, *fox_)) || (wildOnly_ && mob.mob.owner.has_value()) ||
        (grownOnly_ && mob.mob.age < 0)) {
        return false;
    }
    if (randomInterval_ > 0 && mob.random.nextInt(reducedTickDelay(randomInterval_)) != 0) {
        return false;
    }
    if (mob.mob.type().path().ends_with("spider") && mob.lightLevel() >= kDarkness) {
        return false;
    }
    found_ = nearestOf(mob, targets_, key_);
    return found_.has_value();
}

void NearestAttackableEntityGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = found_;
}

bool HatchlingTargetGoal::canUse(MobContext& mob) {
    if ((fox_.has_value() && wrongFox(mob.mob, *fox_)) || (wildOnly_ && mob.mob.owner.has_value()) ||
        mob.random.nextInt(reducedTickDelay(NearestAttackableEntityGoal::kDefaultInterval)) != 0) {
        return false;
    }
    static const std::set<std::string, std::less<>> kTurtles{"turtle"};
    static const std::string kKey = "turtle,";
    const double range = followRange(mob);
    double best = range * range;
    found_.reset();
    const world::EntityRegistry::Matches turtles = mob.world.entitySnapshotMatching(
        mob.entities, kKey, [](const ServerEntity& candidate) { return kTurtles.contains(candidate.type().path()); });
    for (const ServerEntity* turtle : *turtles) {
        if (turtle->removed || turtle->health <= 0.0 || turtle->age >= 0 || invulnerable(*turtle) ||
            inWater(mob.world, *turtle)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(turtle->x, turtle->y, turtle->z);
        if (distance <= best && attackable(mob, *turtle, range) && mob.canSee(*turtle)) {
            best = distance;
            found_ = turtle->entityId();
        }
    }
    return found_.has_value();
}

void HatchlingTargetGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = found_;
}

namespace {

/// parity: `GuardianAttackSelector`, beyond `distanceToSqr > 9.0`.
constexpr double kGuardianMinDistanceSquared = 9.0;

[[nodiscard]] std::optional<std::int32_t> guardianTarget(MobContext& mob) {
    static const std::set<std::string, std::less<>> kTargets{"squid", "glow_squid", "axolotl"};
    static const std::string kKey = "axolotl,glow_squid,squid,";
    const double range = followRange(mob);
    double best = range * range;
    std::optional<std::int32_t> found;
    const world::EntityRegistry::Matches typed = mob.world.entitySnapshotMatching(
        mob.entities, kKey, [](const ServerEntity& candidate) { return kTargets.contains(candidate.type().path()); });
    for (const ServerEntity* candidate : *typed) {
        if (candidate == &mob.mob || candidate->removed || candidate->health <= 0.0) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        if (distance > best || distance <= kGuardianMinDistanceSquared || !attackable(mob, *candidate, range) ||
            !mob.canSee(*candidate)) {
            continue;
        }
        best = distance;
        found = candidate->entityId();
    }
    for (const PlayerView& player : mob.players) {
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (distance > best || distance <= kGuardianMinDistanceSquared || !attackable(mob, player, range, true)) {
            continue;
        }
        best = distance;
        found = player.entityId;
    }
    return found;
}

} // namespace

GuardianTargetGoal::GuardianTargetGoal(std::int32_t randomInterval)
    : TargetGoal(true), randomInterval_(randomInterval) {}

bool GuardianTargetGoal::canUse(MobContext& mob) {
    if (randomInterval_ > 0 && mob.random.nextInt(reducedTickDelay(randomInterval_)) != 0) {
        return false;
    }
    return guardianTarget(mob).has_value();
}

void GuardianTargetGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = guardianTarget(mob);
}

namespace {

[[nodiscard]] bool isJohnny(const ServerEntity& vindicator) {
    return vindicator.sourceNbt.has_value() && vindicator.sourceNbt->getBoolean("Johnny");
}

/// parity: `LivingEntity.attackable`, which an armor stand refuses.
[[nodiscard]] std::optional<std::int32_t> johnnyTarget(MobContext& mob, bool zoglin) {
    const double range = followRange(mob);
    double best = range * range;
    std::optional<std::int32_t> found;
    for (const ServerEntity* candidate : mob.entities) {
        if (candidate == nullptr || candidate == &mob.mob || candidate->removed || candidate->health <= 0.0 ||
            !candidate->livingType() || candidate->type().path() == "armor_stand" ||
            (zoglin && (candidate->type().path() == "zoglin" || candidate->type().path() == "creeper")) ||
            !attackable(mob, *candidate, range) || !mob.canSee(*candidate)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        if (distance <= best) {
            best = distance;
            found = candidate->entityId();
        }
    }
    for (const PlayerView& player : mob.players) {
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (distance <= best && attackable(mob, player, range, true)) {
            best = distance;
            found = player.entityId;
        }
    }
    return found;
}

} // namespace

bool JohnnyAttackGoal::canUse(MobContext& mob) {
    return (zoglin_ || isJohnny(mob.mob)) && johnnyTarget(mob, zoglin_).has_value();
}

void JohnnyAttackGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = johnnyTarget(mob, zoglin_);
}

HurtByTargetGoal::HurtByTargetGoal(Types ignoreDamageFrom, bool alertOthers, Types ignoreAlert)
    : TargetGoal(true, kHurtByUnseenMemory), ignoreDamageFrom_(std::move(ignoreDamageFrom)), alertOthers_(alertOthers),
      ignoreAlert_(std::move(ignoreAlert)) {}

bool HurtByTargetGoal::canUse(MobContext& mob) {
    if (!mob.mob.hurtBy.has_value()) {
        return false;
    }
    if (const PlayerView* player = mob.playerById(*mob.mob.hurtBy); player != nullptr && !player->targetable) {
        mob.mob.hurtBy.reset();
        return false;
    }
    // parity: `TargetingConditions.forCombat` spares a team mate, however visible.
    if (const PlayerView* player = mob.playerById(*mob.mob.hurtBy); player != nullptr) {
        if (mob.actions.allied(mob.mob, player->name)) {
            return false;
        }
    } else if (const ServerEntity* by = mob.entityById(*mob.mob.hurtBy);
               by != nullptr && mob.actions.allied(mob.mob, by->uuid().toString())) {
        return false;
    }
    // parity: under `universal_anger` a player's hit is left to `ResetUniversalAngerTargetGoal`.
    if (mob.universalAnger && mob.playerById(*mob.mob.hurtBy) != nullptr) {
        mob.mob.hurtBy.reset();
        return false;
    }
    // parity: a hit from one of the ignored types is let pass, and forgotten.
    if (const ServerEntity* by = mob.entityById(*mob.mob.hurtBy);
        by != nullptr && ignoreDamageFrom_.contains(by->type().path())) {
        mob.mob.hurtBy.reset();
        return false;
    }
    return true;
}

bool HurtByTargetGoal::canContinueToUse(MobContext& mob) {
    // parity: `HurtByTargetGoal`, another hit by the one it is already after does not start it over.
    if (mob.mob.hurtBy.has_value() && mob.mob.hurtBy == mob.mob.targetId) {
        mob.mob.hurtBy.reset();
    }
    return TargetGoal::canContinueToUse(mob);
}

void HurtByTargetGoal::start(MobContext& mob) {
    TargetGoal::start(mob);
    mob.mob.targetId = mob.mob.hurtBy;
    mob.mob.hurtBy.reset();
    const bool cub = cubCalls_ && mob.mob.age < 0;
    if ((!alertOthers_ && !cub) || !mob.mob.targetId.has_value()) {
        return;
    }
    // parity: `Mob.hasLineOfSight`, eye to eye within 128 blocks.
    if (alertInSight_) {
        std::optional<std::array<double, 3>> eyes;
        if (const PlayerView* player = mob.playerById(*mob.mob.targetId); player != nullptr) {
            eyes = std::array<double, 3>{player->x, player->y + 1.62, player->z};
        } else if (const ServerEntity* by = mob.entityById(*mob.mob.targetId); by != nullptr) {
            eyes = std::array<double, 3>{by->x, by->y + mobBreathing::eyeHeightOf(*by), by->z};
        }
        const double ownEyes = mob.mob.y + mobBreathing::eyeHeightOf(mob.mob);
        if (!eyes.has_value() || mob.distanceSquaredTo((*eyes)[0], (*eyes)[1], (*eyes)[2]) > 128.0 * 128.0 ||
            blockRay::cast(mob.world, mob.mob.x, ownEyes, mob.mob.z, (*eyes)[0], (*eyes)[1], (*eyes)[2]).has_value()) {
            return;
        }
    }
    // parity: `alertOthers`.
    const double within = followRange(mob);
    for (ServerEntity* other : mob.entities) {
        // parity: `getEntitiesOfClass`, which for a zombie takes in its subclasses.
        const bool kin = other->type() == mob.mob.type() ||
                         (mob.mob.type().path() == "zombie" &&
                          (other->type().path() == "husk" || other->type().path() == "drowned" ||
                           other->type().path() == "zombie_villager" || other->type().path() == "frostbite"));
        if (other == &mob.mob || other->removed || other->dying || !kin || other->targetId.has_value() ||
            ignoreAlert_.contains(other->type().path()) || (cub && other->age < 0)) {
            continue;
        }
        if (other->x + (other->width() / 2.0) < mob.mob.x - within ||
            other->x - (other->width() / 2.0) > mob.mob.x + 1.0 + within ||
            other->y + other->height() < mob.mob.y - 10.0 || other->y > mob.mob.y + 11.0 ||
            other->z + (other->width() / 2.0) < mob.mob.z - within ||
            other->z - (other->width() / 2.0) > mob.mob.z + 1.0 + within) {
            continue;
        }
        if (mob.mob.owner.has_value() && other->owner != mob.mob.owner) {
            continue;
        }
        other->targetId = mob.mob.targetId;
    }
    if (cub) {
        mob.mob.targetId.reset();
    }
}

MeleeAttackGoal::MeleeAttackGoal(double speedModifier, bool followUnseen, std::string_view unlessHolding,
                                 bool letsGoInLight)
    : speedModifier_(speedModifier), followUnseen_(followUnseen), unlessHolding_(unlessHolding),
      letsGoInLight_(letsGoInLight) {}

bool MeleeAttackGoal::withinReach(const MobContext& mob, const TargetView& target) {
    const double reach =
        reg::entityTypeShapes::widthOf(mob.mob.type()) / 2.0 + mobCombat::attackReach() + target.width / 2.0;
    if (std::abs(target.x - mob.mob.x) > reach || std::abs(target.z - mob.mob.z) > reach) {
        return false;
    }
    return target.y <= mob.mob.y + reg::entityTypeShapes::heightOf(mob.mob.type()) &&
           target.y + target.height >= mob.mob.y;
}

namespace {

/// parity: `DrownedAttackGoal`, which only goes for fair game.
[[nodiscard]] bool spares(const MobContext& mob) {
    return mob.mob.type().path() == "drowned" && !drowned::fairGame(mob);
}

} // namespace

bool MeleeAttackGoal::canUse(MobContext& mob) {
    if (spares(mob)) {
        return false;
    }
    // parity: `Fox.FoxMeleeAttackGoal`, never from a crouch, a pounce or its sleep.
    if (mob.mob.type().path() == "fox" && (mob.mob.sleeping || (mob.mob.foxFlags & (4 | 16)) != 0)) {
        return false;
    }
    // parity: `MeleeAttackGoal.canUse`, one check every twenty ticks.
    constexpr std::int64_t kCanUseCooldown = 20;
    if (mob.gameTime - lastCanUseCheck_ < kCanUseCooldown) {
        return false;
    }
    lastCanUseCheck_ = mob.gameTime;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value() || (!unlessHolding_.empty() && mobEquipment::holds(mob.mob, unlessHolding_))) {
        return false;
    }
    // parity: `MeleeAttackGoal.canUse` paths all the way to the target's own block.
    path_ = navigation::findPath(mob.world, mob.mob, target->x, target->y, target->z, 0);
    return !path_.empty() || withinReach(mob, *target);
}

bool MeleeAttackGoal::canContinueToUse(MobContext& mob) {
    if (spares(mob)) {
        return false;
    }
    // parity: `Spider.SpiderAttackGoal`, where a brightness of a half or more is a light level of twelve.
    constexpr std::int32_t kBright = 12;
    if (letsGoInLight_ && mob.lightLevel() >= kBright && mob.random.nextInt(100) == 0) {
        mob.mob.targetId.reset();
        return false;
    }
    if (!targetOf(mob).has_value() || (!unlessHolding_.empty() && mobEquipment::holds(mob.mob, unlessHolding_))) {
        return false;
    }
    return followUnseen_ || !navigation::isDone(mob.mob);
}

void MeleeAttackGoal::start(MobContext& mob) {
    if (const std::optional<TargetView> target = targetOf(mob); target.has_value() && !path_.empty()) {
        static_cast<void>(
            navigation::follow(mob.mob, std::move(path_), {target->x, target->y, target->z}, speedModifier_, 0));
    }
    path_.clear();
    pathedTarget_ = {};
    repathCooldown_ = 0;
    mob.mob.aggressive = true;
    // parity: `Zoglin.updateActivity` growls as it moves into the fight activity.
    if (mob.mob.type().path() == "zoglin") {
        mob.actions.mobSound(mob.mob, "entity.zoglin.angry");
    }
}

void MeleeAttackGoal::stop(MobContext& mob) {
    if (mob.mob.misc != nullptr) {
        mob.mob.misc->polarStanding = false;
    }
    mob.mob.aggressive = false;
    navigation::stop(mob.mob);
}

void MeleeAttackGoal::tick(MobContext& mob) {
    constexpr float kRepathChance = 0.05F;
    constexpr std::int32_t kRepathMin = 4;
    constexpr std::int32_t kRepathSpread = 7;
    constexpr double kFarSquared = 1024.0;
    constexpr double kNearSquared = 256.0;
    constexpr std::int32_t kFarPenalty = 10;
    constexpr std::int32_t kNearPenalty = 5;
    constexpr std::int32_t kNoPathPenalty = 15;
    constexpr float kLookSpeed = 30.0F;

    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, target->x, target->y + target->height * kEyeShare, target->z, kLookSpeed);
    const bool sighted =
        target->playerId.has_value() ? mob.canSee(*mob.playerById(*target->playerId)) : mob.canSee(*target->entity);
    repathCooldown_ = std::max(repathCooldown_ - 1, 0);
    const auto moved = [&] {
        const double dx = target->x - pathedTarget_[0];
        const double dy = target->y - pathedTarget_[1];
        const double dz = target->z - pathedTarget_[2];
        return pathedTarget_ == std::array<double, 3>{} || dx * dx + dy * dy + dz * dz >= 1.0 ||
               mob.random.nextFloat() < kRepathChance;
    };
    if ((followUnseen_ || sighted) && repathCooldown_ <= 0 && moved()) {
        pathedTarget_ = {target->x, target->y, target->z};
        repathCooldown_ = kRepathMin + mob.random.nextInt(kRepathSpread);
        const double distance = mob.distanceSquaredTo(target->x, target->y, target->z);
        if (distance > kFarSquared) {
            repathCooldown_ += kFarPenalty;
        } else if (distance > kNearSquared) {
            repathCooldown_ += kNearPenalty;
        }
        if (!navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, speedModifier_)) {
            repathCooldown_ += kNoPathPenalty;
        }
    }
    if (mob.mob.type().path() == "polar_bear") {
        // parity: `PolarBear.PolarBearMeleeAttackGoal`, up on its hind legs just before the swipe.
        constexpr std::int32_t kWarningInterval = 40;
        constexpr std::int32_t kStandTicks = 10;
        constexpr double kStandReach = 3.0;
        mobMisc::State& bear = mobMisc::of(mob.mob);
        bear.polarWarning = std::max(bear.polarWarning - 1, 0);
        const double reach = target->width + kStandReach;
        if (mob.mob.attackCooldown <= 0 && withinReach(mob, *target)) {
            bear.polarStanding = false;
        } else if (mob.distanceSquaredTo(target->x, target->y, target->z) < reach * reach) {
            if (mob.mob.attackCooldown <= 0) {
                bear.polarStanding = false;
                mob.mob.attackCooldown = mobCombat::kAttackInterval;
            }
            if (mob.mob.attackCooldown <= kStandTicks) {
                bear.polarStanding = true;
                if (bear.polarWarning <= 0) {
                    mob.actions.mobSound(mob.mob, "entity.polar_bear.warning");
                    bear.polarWarning = kWarningInterval;
                }
            }
        } else {
            mob.mob.attackCooldown = mobCombat::kAttackInterval;
            bear.polarStanding = false;
        }
    }
    if (mob.mob.attackCooldown > 0 || !withinReach(mob, *target) || !sighted) {
        return;
    }
    // parity: `Zoglin`'s `MeleeAttack`, forty ticks for an adult and fifteen for a baby; `WardenAi`'s is eighteen.
    constexpr std::int32_t kWardenInterval = 18;
    constexpr std::int32_t kFrostbiteInterval = 30;
    mob.mob.attackCooldown = mob.mob.type().path() == "warden"      ? kWardenInterval
                             : mob.mob.type().path() == "frostbite" ? kFrostbiteInterval
                             : mob.mob.type().path() != "zoglin"    ? mobCombat::kAttackInterval
                             : mob.mob.age < 0                      ? hoglins::kBabyAttackInterval
                                                                    : hoglins::kAttackInterval;
    mob.actions.swing(mob.mob);
    const float damage = entityCombat::attackDamageOf(mob.mob);
    if (target->playerId.has_value()) {
        mob.actions.hurtPlayer(mob.mob, *target->playerId, damage);
    } else if (target->entity != nullptr) {
        mob.actions.hurtMob(mob.mob, *target->entity, damage);
    }
    // parity: `Panda.doHurtTarget` and `PandaHurtByTargetGoal`: only an aggressive one goes on after a bite.
    if (mob.mob.type().path() == "panda" &&
        (!mob.mob.sourceNbt.has_value() || mob.mob.sourceNbt->getString("MainGene") != "aggressive")) {
        mob.mob.targetId.reset();
    }
}

bool CopyOwnerTargetGoal::canUse(MobContext& mob) {
    const ServerEntity* owner = mob.mob.ownerId.has_value() ? mob.entityById(*mob.mob.ownerId) : nullptr;
    return owner != nullptr && owner->targetId.has_value() && owner->targetId != mob.mob.targetId;
}

void CopyOwnerTargetGoal::start(MobContext& mob) {
    if (const ServerEntity* owner = mob.entityById(*mob.mob.ownerId); owner != nullptr) {
        mob.mob.targetId = owner->targetId;
    }
}

namespace {

// It must still be here and worth hitting: a creative, spectating, logged-out or dead suspect is nobody to walk to.
[[nodiscard]] bool worthHitting(MobContext& mob, std::int32_t id) {
    if (const PlayerView* player = mob.playerById(id); player != nullptr) {
        return player->targetable;
    }
    return mob.entityById(id) != nullptr;
}

[[nodiscard]] std::optional<std::int32_t> suspect(MobContext& mob) {
    const std::optional<std::int32_t> angriest =
        wardens::target(mob.mob, [&mob](std::int32_t id) { return mob.playerById(id) != nullptr; });
    return angriest.has_value() && worthHitting(mob, *angriest) ? angriest : std::nullopt;
}

} // namespace

bool WardenBusyGoal::canUse(MobContext& mob) {
    const wardenBrain::WardenState* state = mob.mob.warden.get();
    return state != nullptr && (wardenBrain::isDiggingOrEmerging(mob.mob) || state->roarTicks > 0);
}

void WardenBusyGoal::start(MobContext& mob) { navigation::stop(mob.mob); }

bool AngerTargetGoal::canUse(MobContext& mob) { return suspect(mob).has_value(); }

bool AngerTargetGoal::canContinueToUse(MobContext& mob) { return suspect(mob).has_value(); }

void AngerTargetGoal::start(MobContext& mob) { tick(mob); }

void AngerTargetGoal::stop(MobContext& mob) { mob.mob.targetId.reset(); }

void AngerTargetGoal::tick(MobContext& mob) {
    const std::optional<std::int32_t> angriest = suspect(mob);
    // parity: `StartAttacking` only looks while there is no target, and `StopAttackingIfTargetInvalid` lets it go.
    if (mob.mob.targetId.has_value()) {
        if (!angriest.has_value() || !worthHitting(mob, *mob.mob.targetId)) {
            mob.mob.targetId.reset();
        }
        return;
    }
    // parity: `SetRoarTarget`.
    if (angriest.has_value()) {
        if (!wardenBrain::isBusy(mob.mob)) {
            mob.actions.wardenRoar(mob.mob, *angriest);
        }
        return;
    }
}

} // namespace basalt::server::runtime::entity::ai
