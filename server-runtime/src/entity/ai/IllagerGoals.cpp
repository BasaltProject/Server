#include <basalt/server/runtime/entity/MobBreathing.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/IllagerGoals.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr float kLookSpeed = 30.0F;
constexpr double kEyeShare = 0.85;

} // namespace

CrossbowAttackGoal::CrossbowAttackGoal(double speedModifier, double attackRadius)
    : speedModifier_(speedModifier), attackRadius_(attackRadius) {}

bool CrossbowAttackGoal::canUse(MobContext& mob) {
    return targetOf(mob).has_value() && mobEquipment::holds(mob.mob, "crossbow");
}

bool CrossbowAttackGoal::canContinueToUse(MobContext& mob) { return canUse(mob); }

void CrossbowAttackGoal::stop(MobContext& mob) {
    state_ = State::Uncharged;
    charge_ = 0;
    attackDelay_ = 0;
    seeTime_ = 0;
    mob.actions.setCharging(mob.mob, false);
    navigation::stop(mob.mob);
    mob.mob.targetId.reset();
}

void CrossbowAttackGoal::tick(MobContext& mob) {
    constexpr std::int32_t kChargeTicks = 25;
    constexpr std::int32_t kMinDelay = 20;
    constexpr std::int32_t kDelaySpread = 20;
    constexpr std::int32_t kSeeTime = 5;
    constexpr double kAimShare = 1.0 / 3.0;
    constexpr float kArrowPower = 1.0F;

    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const bool sighted = sees(mob, *target);
    if (sighted != (seeTime_ > 0)) {
        seeTime_ = 0;
    }
    seeTime_ += sighted ? 1 : -1;
    const bool needsToMove = (mob.distanceSquaredTo(target->x, target->y, target->z) > attackRadius_ * attackRadius_ ||
                              seeTime_ < kSeeTime) &&
                             attackDelay_ == 0;
    if (needsToMove) {
        if (--repathDelay_ <= 0) {
            // parity: half speed with a bolt drawn or loaded, a new path every one to two seconds.
            const double speed = state_ == State::Uncharged ? speedModifier_ : speedModifier_ * 0.5;
            static_cast<void>(navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, speed));
            repathDelay_ = 20 + mob.random.nextInt(21);
        }
    } else {
        repathDelay_ = 0;
        navigation::stop(mob.mob);
    }
    lookControl::lookAt(mob.mob, target->x, target->y + (target->height * kEyeShare), target->z, kLookSpeed);
    switch (state_) {
    case State::Uncharged:
        if (!needsToMove) {
            state_ = State::Charging;
            charge_ = 0;
            mob.actions.setCharging(mob.mob, true);
        }
        break;
    case State::Charging:
        if (++charge_ >= kChargeTicks) {
            state_ = State::Charged;
            attackDelay_ = kMinDelay + mob.random.nextInt(kDelaySpread);
            mob.actions.setCharging(mob.mob, false);
        }
        break;
    case State::Charged:
        if (--attackDelay_ == 0) {
            state_ = State::Ready;
        }
        break;
    case State::Ready:
        if (sighted) {
            mob.actions.shootArrow(mob.mob, target->x, target->y + (target->height * kAimShare), target->z,
                                   kArrowPower);
            state_ = State::Uncharged;
        }
        break;
    }
}

bool ThrowPotionGoal::canUse(MobContext& mob) { return targetOf(mob).has_value(); }

bool ThrowPotionGoal::canContinueToUse(MobContext& mob) { return targetOf(mob).has_value(); }

void ThrowPotionGoal::stop(MobContext& /*mob*/) {
    seeTime_ = 0;
    attackTime_ = -1;
}

void ThrowPotionGoal::tick(MobContext& mob) {
    // parity: `Witch.registerGoals`, `RangedAttackGoal(this, 1.0, 60, 10.0F)`.
    constexpr double kThrowRange = 10.0;
    constexpr double kSlownessRange = 8.0;
    constexpr double kWeaknessRange = 3.0;
    constexpr float kWeaknessChance = 0.25F;
    constexpr std::int32_t kThrowInterval = 60;
    constexpr std::int32_t kSeeTime = 5;
    constexpr double kPoisonHealth = 8.0;
    constexpr double kWalkSpeed = 1.0;

    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    const PlayerView* player = target->playerId.has_value() ? mob.playerById(*target->playerId) : nullptr;
    const bool sighted = player != nullptr ? mob.canSee(*player) : mob.canSee(*target->entity);
    seeTime_ = sighted ? seeTime_ + 1 : 0;
    const double distance = std::sqrt(mob.distanceSquaredTo(target->x, target->y, target->z));
    if (distance <= kThrowRange && seeTime_ >= kSeeTime) {
        navigation::stop(mob.mob);
    } else {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, target->x, target->y, target->z, kWalkSpeed));
    }
    lookControl::lookAt(mob.mob, target->x, target->y + (target->height * kEyeShare), target->z, kLookSpeed);
    if (--attackTime_ != 0) {
        if (attackTime_ < 0) {
            attackTime_ = kThrowInterval;
        }
        return;
    }
    attackTime_ = kThrowInterval;
    if (!sighted) {
        return;
    }
    // parity: `Witch.performRangedAttack`, no effect thrown twice at somebody who still has it.
    const auto has = [&](std::string_view effect) {
        if (player != nullptr) {
            return std::ranges::find(player->effects, effect) != player->effects.end();
        }
        return target->entity->effects.contains(wire::common::Identifier::vanilla(std::string{effect}));
    };
    const double health = player != nullptr ? player->health : target->entity->health;
    static constexpr std::array<std::string_view, 6> kRaiders{"pillager",   "vindicator", "evoker",
                                                              "illusioner", "witch",      "ravager"};
    const bool ally = player == nullptr && std::ranges::contains(kRaiders, target->entity->type().path());
    std::string_view potion = "harming";
    if (ally) {
        constexpr double kBadlyHurt = 4.0;
        potion = health <= kBadlyHurt ? "healing" : "regeneration";
    } else if (distance >= kSlownessRange && !has("slowness")) {
        potion = "slowness";
    } else if (health >= kPoisonHealth && !has("poison")) {
        potion = "poison";
    } else if (distance <= kWeaknessRange && !has("weakness") && mob.random.nextFloat() < kWeaknessChance) {
        potion = "weakness";
    }
    const double eye = player != nullptr ? static_cast<double>(player->sneaking ? 1.27F : 1.62F)
                                         : mobBreathing::eyeHeightOf(*target->entity);
    mob.actions.throwPotion(mob.mob, target->x, target->y + eye, target->z, potion);
    if (ally) {
        mob.mob.targetId.reset();
    }
}

bool CastingSpellGoal::canUse(MobContext& mob) { return mob.mob.spellType != 0; }

void CastingSpellGoal::start(MobContext& mob) { navigation::stop(mob.mob); }

void CastingSpellGoal::tick(MobContext& mob) {
    if (const std::optional<TargetView> target = targetOf(mob); target.has_value()) {
        lookControl::lookAt(mob.mob, target->x, target->y, target->z, kLookSpeed);
    }
}

CastSpellGoal::CastSpellGoal(Spell spell, std::int32_t castingTime, std::int32_t interval)
    : spell_(spell), castingTime_(castingTime), interval_(interval) {}

bool CastSpellGoal::canUse(MobContext& mob) {
    if (!targetOf(mob).has_value() || mob.mob.spellType != 0 || mob.mob.tickCount < nextCast_) {
        return false;
    }
    if (spell_ == Spell::Mirror) {
        return !mob.mob.effects.contains(wire::common::Identifier::vanilla("invisibility"));
    }
    // parity: `IllusionerBlindnessSpellGoal`, once for each target and only where it is harder than normal.
    constexpr float kHarderThan = 2.0F;
    return spell_ != Spell::Blindness ||
           (mob.mob.targetId != blinded_ && mob.actions.localDifficulty(mob.mob) > kHarderThan);
}

bool CastSpellGoal::canContinueToUse(MobContext& mob) { return targetOf(mob).has_value() && casting_ < castingTime_; }

void CastSpellGoal::start(MobContext& mob) {
    casting_ = 0;
    // parity: `SpellcasterUseSpellGoal.nextAttackTickCount`, counted from the start of the spell.
    nextCast_ = mob.mob.tickCount + interval_;
    if (spell_ == Spell::Blindness) {
        blinded_ = mob.mob.targetId;
    }
    // parity: `SpellcasterUseSpellGoal.getSpellPrepareSound`.
    switch (spell_) {
    case Spell::Fangs:
        mob.actions.mobSound(mob.mob, "entity.evoker.prepare_attack");
        break;
    case Spell::SummonVexes:
        mob.actions.mobSound(mob.mob, "entity.evoker.prepare_summon");
        break;
    case Spell::Mirror:
        mob.actions.mobSound(mob.mob, "entity.illusioner.prepare_mirror");
        break;
    case Spell::Blindness:
        mob.actions.mobSound(mob.mob, "entity.illusioner.prepare_blindness");
        break;
    }
    mob.actions.setCasting(mob.mob, true);
}

void CastSpellGoal::stop(MobContext& mob) { mob.actions.setCasting(mob.mob, false); }

void CastSpellGoal::tick(MobContext& mob) {
    /// parity: `EvokerSummonSpellGoal`.
    constexpr std::int32_t kVexCount = 3;
    constexpr std::int32_t kBlindnessTicks = 400;
    constexpr std::int32_t kMirrorTicks = 1200;

    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    lookControl::lookAt(mob.mob, target->x, target->y, target->z, kLookSpeed);
    // parity: `SpellcasterUseSpellGoal.getCastWarmupTime`, the arms stay up after the spell lands.
    constexpr std::int32_t kWarmup = 20;
    if (++casting_ != std::min(kWarmup, castingTime_)) {
        return;
    }
    // parity: `SpellcasterIllager.getCastingSoundEvent`, played right after the spell lands.
    mob.actions.mobSound(mob.mob, mob.mob.type().path() == "evoker" ? "entity.evoker.cast_spell"
                                                                    : "entity.illusioner.cast_spell");
    switch (spell_) {
    case Spell::Fangs:
        mob.actions.castFangs(mob.mob, target->x, target->y, target->z);
        break;
    case Spell::SummonVexes:
        mob.actions.summonVexes(mob.mob, kVexCount);
        break;
    case Spell::Mirror:
        mob.actions.selfEffect(mob.mob, "invisibility", kMirrorTicks);
        break;
    case Spell::Blindness:
        if (target->playerId.has_value()) {
            mob.actions.applyEffect(*target->playerId, "blindness", kBlindnessTicks, 0, mob.mob.entityId());
        }
        break;
    }
}

bool WololoSpellGoal::canUse(MobContext& mob) {
    constexpr double kRange = 16.0;
    constexpr double kHeight = 4.0;
    constexpr std::int8_t kBlue = 11;
    if (mob.mob.targetId.has_value() || mob.mob.spellType != 0 || mob.mob.tickCount < nextCast_ ||
        !mob.actions.mobGriefing(mob.mob)) {
        return false;
    }
    std::vector<const ServerEntity*> sheep;
    for (const ServerEntity* candidate : mob.entities) {
        if (candidate == nullptr || candidate->removed || candidate->health <= 0.0 ||
            candidate->type().path() != "sheep" || !candidate->sourceNbt.has_value() ||
            candidate->sourceNbt->getByte("Color") != kBlue) {
            continue;
        }
        if (std::abs(candidate->x - mob.mob.x) <= kRange && std::abs(candidate->z - mob.mob.z) <= kRange &&
            std::abs(candidate->y - mob.mob.y) <= kHeight &&
            mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z) <= kRange * kRange) {
            sheep.push_back(candidate);
        }
    }
    if (sheep.empty()) {
        return false;
    }
    mobMisc::of(mob.mob).wololoTarget =
        sheep[static_cast<std::size_t>(mob.random.nextInt(static_cast<std::int32_t>(sheep.size())))]->entityId();
    return true;
}

bool WololoSpellGoal::canContinueToUse(MobContext& mob) {
    const mobMisc::State* misc = mobMisc::peek(mob.mob);
    return misc != nullptr && misc->wololoTarget.has_value() && warmup_ > 0;
}

void WololoSpellGoal::start(MobContext& mob) {
    constexpr std::int32_t kWarmup = 40;
    constexpr std::int32_t kInterval = 140;
    warmup_ = adjustedTickDelay(kWarmup);
    nextCast_ = mob.mob.tickCount + kInterval;
    mob.actions.mobSound(mob.mob, "entity.evoker.prepare_wololo");
    mob.actions.setCasting(mob.mob, true);
}

void WololoSpellGoal::stop(MobContext& mob) {
    mob.actions.setCasting(mob.mob, false);
    mobMisc::of(mob.mob).wololoTarget.reset();
}

void WololoSpellGoal::tick(MobContext& mob) {
    if (--warmup_ != 0) {
        return;
    }
    mob.actions.mobSound(mob.mob, "entity.evoker.cast_spell");
    if (const mobMisc::State* misc = mobMisc::peek(mob.mob); misc != nullptr && misc->wololoTarget.has_value()) {
        static_cast<void>(mob.actions.wololo(mob.mob, *misc->wololoTarget));
    }
}

} // namespace basalt::server::runtime::entity::ai
