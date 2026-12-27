#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/registry/Items.hpp>
#include <basalt/server/runtime/entity/Allays.hpp>
#include <basalt/server/runtime/entity/Armadillos.hpp>
#include <basalt/server/runtime/entity/Attributes.hpp>
#include <basalt/server/runtime/entity/Bees.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/Creakings.hpp>
#include <basalt/server/runtime/entity/EnderDragon.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/Horses.hpp>
#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/MobSounds.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/Shulkers.hpp>
#include <basalt/server/runtime/entity/SulfurCubes.hpp>
#include <basalt/server/runtime/entity/WardenBrain.hpp>
#include <basalt/server/runtime/entity/WitherBoss.hpp>
#include <basalt/server/runtime/player/Combat.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <utility>

namespace basalt::server::runtime::entity::entityCombat {
namespace {

namespace reg = server::registry;

/// parity: `SulfurCubeArchetype.DEFAULT_KNOCKBACK_MODIFIERS`, the push a hit gives a cube it cannot hurt.
constexpr double kSulfurKnockback = 0.33;

[[nodiscard]] float attributeOf(const wire::common::Identifier& type, std::string_view name) {
    const std::optional<double> base = reg::entityAttributes::baseValue(type, name);
    return base.has_value() ? static_cast<float>(*base) : 0.0F;
}

/// parity: a mob's own `armor` and `armor_toughness` attributes.
[[nodiscard]] float afterArmour(const ServerEntity& entity, float amount, float fractionAdd) {
    const auto armour = static_cast<float>(entity.attributeWithModifiers("minecraft:armor"));
    if (armour <= 0.0F) {
        return amount;
    }
    return player::combat::afterArmour(
        amount, armour, static_cast<float>(entity.attributeWithModifiers("minecraft:armor_toughness")), fractionAdd);
}

/// parity: the `minecraft:is_fire` damage type tag, under the cause names callers use.
[[nodiscard]] bool isFireCause(std::string_view cause) {
    static constexpr std::array<std::string_view, 9> kFire{
        "fire",           "in_fire", "on_fire", "campfire", "lava", "hot_floor", "fireball", "unattributed_fireball",
        "sulfur_cube_hot"};
    return std::ranges::find(kFire, cause) != kFire.end();
}

/// parity: `LivingEntity.getLastDamageSource` forgets a hit after forty ticks.
constexpr std::int32_t kPanicMemoryTicks = 40;

/// parity: `DamageTypeTags.PANIC_CAUSES`, under the cause names callers use.
[[nodiscard]] bool isPanicCause(std::string_view cause) {
    static constexpr std::array<std::string_view, 29> kPanic{"cactus",
                                                             "freeze",
                                                             "hot_floor",
                                                             "sulfur_cube_hot",
                                                             "in_fire",
                                                             "lava",
                                                             "lightning_bolt",
                                                             "fire",
                                                             "on_fire",
                                                             "attack",
                                                             "projectile",
                                                             "dragon_breath",
                                                             "explosion",
                                                             "fireball",
                                                             "fireworks",
                                                             "indirect_magic",
                                                             "magic",
                                                             "mob_attack",
                                                             "mob_projectile",
                                                             "player_explosion",
                                                             "sonic_boom",
                                                             "sting",
                                                             "thrown",
                                                             "trident",
                                                             "unattributed_fireball",
                                                             "wind_charge",
                                                             "wither",
                                                             "wither_skull",
                                                             "spear"};
    return std::ranges::find(kPanic, cause) != kPanic.end();
}

/// parity: `DamageTypeTags.BYPASSES_ARMOR`, under the cause names callers use.
[[nodiscard]] bool bypassesArmour(std::string_view cause) {
    static constexpr std::array<std::string_view, 21> kBypass{
        "fire",   "on_fire",        "in_wall",      "cramming",     "drown",       "fly_into_wall",  "generic",
        "wither", "dragon_breath",  "starve",       "fall",         "ender_pearl", "freeze",         "stalagmite",
        "magic",  "indirect_magic", "out_of_world", "generic_kill", "sonic_boom",  "outside_border", "dry_out"};
    return std::ranges::find(kBypass, cause) != kBypass.end();
}

/// parity: the `minecraft:no_knockback` damage type tag, under the cause names callers use ("fire" is on_fire).
[[nodiscard]] bool isNoKnockbackCause(std::string_view cause) {
    static constexpr std::array<std::string_view, 31> kNoKnockback{"explosion",
                                                                   "player_explosion",
                                                                   "bad_respawn_point",
                                                                   "in_fire",
                                                                   "lightning_bolt",
                                                                   "on_fire",
                                                                   "lava",
                                                                   "hot_floor",
                                                                   "sulfur_cube_hot",
                                                                   "in_wall",
                                                                   "cramming",
                                                                   "drown",
                                                                   "starve",
                                                                   "cactus",
                                                                   "fall",
                                                                   "ender_pearl",
                                                                   "fly_into_wall",
                                                                   "out_of_world",
                                                                   "generic",
                                                                   "magic",
                                                                   "wither",
                                                                   "dragon_breath",
                                                                   "dry_out",
                                                                   "sweet_berry_bush",
                                                                   "freeze",
                                                                   "stalagmite",
                                                                   "outside_border",
                                                                   "generic_kill",
                                                                   "campfire",
                                                                   "spear",
                                                                   "fire"};
    constexpr std::string_view kVanillaPrefix = "minecraft:";
    if (cause.starts_with(kVanillaPrefix)) {
        cause.remove_prefix(kVanillaPrefix.size());
    }
    return std::ranges::find(kNoKnockback, cause) != kNoKnockback.end();
}

[[nodiscard]] std::array<double, 3> knockbackDelta(const ServerEntity& entity, double power, double towardsX,
                                                   double towardsZ) {
    const std::array<double, 3> moved = player::combat::knockback(
        power, towardsX, towardsZ, entity.velocityX, entity.velocityY, entity.velocityZ, entity.onGround,
        static_cast<double>(attributeOf(entity.type(), reg::entityAttributes::kKnockbackResistance)));
    return {moved[0] - entity.velocityX, moved[1] - entity.velocityY, moved[2] - entity.velocityZ};
}

} // namespace

void knockback(ServerEntity& entity, double power, double towardsX, double towardsZ) {
    // parity: `Creaking.knockback`, which a frozen creaking shrugs off.
    if (entity.creaking != nullptr && !entity.creaking->canMove) {
        return;
    }
    const std::array<double, 3> moved = player::combat::knockback(
        power, towardsX, towardsZ, entity.velocityX, entity.velocityY, entity.velocityZ, entity.onGround,
        static_cast<double>(attributeOf(entity.type(), reg::entityAttributes::kKnockbackResistance)));
    entity.velocityX = moved[0];
    entity.velocityY = moved[1];
    entity.velocityZ = moved[2];
}

std::array<double, 3> scaledDelta(const Knock& knock, double powerBefore) {
    if (!knock.recompute || powerBefore <= 0.0) {
        return knock.delta;
    }
    const double ratio = knock.power / powerBefore;
    return {knock.delta[0] * ratio, knock.delta[1] * ratio, knock.delta[2] * ratio};
}

void push(ServerEntity& entity, Knock knock, const Hooks* hooks) {
    const double before = knock.power;
    if (hooks != nullptr && hooks->knocked) {
        if (!hooks->knocked(entity, knock)) {
            return;
        }
        knock.delta = scaledDelta(knock, before);
    }
    entity.velocityX += knock.delta[0];
    entity.velocityY += knock.delta[1];
    entity.velocityZ += knock.delta[2];
}

void knockback(ServerEntity& entity, Knock knock, const Hooks* hooks) {
    if (entity.creaking != nullptr && !entity.creaking->canMove) {
        return;
    }
    knock.delta = knockbackDelta(entity, knock.power, knock.towardsX, knock.towardsZ);
    if (hooks != nullptr && hooks->knocked) {
        if (!hooks->knocked(entity, knock)) {
            return;
        }
        if (knock.recompute) {
            knock.delta = knockbackDelta(entity, knock.power, knock.towardsX, knock.towardsZ);
        }
    }
    entity.velocityX += knock.delta[0];
    entity.velocityY += knock.delta[1];
    entity.velocityZ += knock.delta[2];
}

Hooks swingHooks(const Hooks* hooks) {
    Hooks only;
    if (hooks != nullptr) {
        only.damaged = hooks->damaged;
        only.knocked = hooks->knocked;
    }
    return only;
}

void blame(ServerEntity& target, std::optional<std::int32_t> causingId, std::int32_t directId,
           const wire::common::Identifier& directType) {
    target.nextBlame = ServerEntity::Blame{.causingId = causingId, .directId = directId, .directType = directType};
}

std::int64_t nextRaidBarStamp() {
    static std::atomic<std::int64_t> clock{0};
    return ++clock;
}

Result hurt(ServerEntity& entity, float amount, std::optional<double> sourceX, std::optional<double> sourceZ,
            const Hooks& hooks, std::string_view cause, const std::optional<std::string>& attackerName,
            const bool byPlayer, const float armorFractionAdd) {
    const ServerEntity::Blame blamed = std::exchange(entity.nextBlame, {});
    // parity: `Raider.hurtServer` calls `updateBossbar` before anything else.
    if (entity.raidId.has_value()) {
        entity.raidHealthAtHurt = entity.health;
        entity.raidHurtStamp = nextRaidBarStamp();
    }
    if (entity.removed || entity.health <= 0.0) {
        return {};
    }
    // parity: `SulfurCube.hurtServer`, lit by fire or a blast and unhurt by a plain hit while it holds something.
    if (sulfurCubes::isSulfurCube(entity)) {
        sulfurCubes::primeOnHit(entity, cause);
        if (sulfurCubes::immuneTo(entity, cause)) {
            if (sourceX.has_value() && sourceZ.has_value()) {
                knockback(entity, kSulfurKnockback, *sourceX, *sourceZ);
            }
            return {};
        }
    }
    // parity: `Entity.isInvulnerableTo`, which only the void and `/kill` get past.
    if (entity.sourceNbt.has_value() && entity.sourceNbt->getBoolean("Invulnerable") && cause != "out_of_world" &&
        cause != "generic_kill") {
        return {};
    }
    // parity: `Entity.isInvulnerableTo` and `LivingEntity.hurtServer`: fire never hurts a fire-immune or resistant mob.
    if (isFireCause(cause) && (reg::entityTypeShapes::isFireImmune(entity.type()) ||
                               entity.effects.contains(wire::common::Identifier::vanilla("fire_resistance")))) {
        return {};
    }
    // parity: `Allay.hurtServer`, which the player it likes cannot hurt.
    if (entity.allay != nullptr && entity.allay->likedPlayerEntity.has_value() &&
        blamed.causingId == entity.allay->likedPlayerEntity) {
        return {};
    }
    // parity: `Armadillo.hurtServer`: rolled up, it takes one less and then half.
    if (armadillos::isScared(entity)) {
        amount = (amount - 1.0F) / 2.0F;
    }
    // parity: `Bee.hurtServer` stops pollinating before the hit is even weighed.
    if (entity.bee != nullptr) {
        entity.bee->pollinating = false;
    }
    // parity: `EnderDragon.hurtServer`.
    if (entity.dragon != nullptr) {
        const enderDragon::Part part = entity.dragon->hitPart.value_or(enderDragon::Part::Body);
        entity.dragon->hitPart.reset();
        const std::optional<float> onBody = enderDragon::damageFor(*entity.dragon, part, amount,
                                                                   // parity: `cannot_hurt_perching_ender_dragon`.
                                                                   cause == "projectile" || cause == "wind_charge" ||
                                                                       cause == "thrown" || cause == "trident");
        if (!onBody.has_value()) {
            return {};
        }
        if (!byPlayer && cause != "explosion") {
            return {.landed = true};
        }
        amount = *onBody;
    }
    // parity: `Warden.isInvulnerableTo`, untouchable while it is rising or burrowing.
    if (wardenBrain::isDiggingOrEmerging(entity) && cause != "out_of_world" && cause != "generic_kill") {
        return {};
    }
    // parity: `Creaking.hurtServer`: bound to a heart, only the heart can end it.
    if (creakings::isCreaking(entity.type()) && creakings::heartBound(entity) && cause != "out_of_world" &&
        cause != "generic_kill") {
        const bool living = blamed.directType.has_value() && reg::entityAttributes::isLiving(*blamed.directType);
        const bool projectile = blamed.directType.has_value() && !living && blamed.directType->path() != "tnt" &&
                                blamed.directType->path() != "tnt_minecart" &&
                                blamed.directType->path() != "falling_block" &&
                                blamed.directType->path() != "end_crystal";
        return {.landed = creakings::hurtBound(entity, living || projectile, byPlayer)};
    }
    if (entity.wither != nullptr) {
        const std::string_view attacker = attackerName.has_value() ? std::string_view{*attackerName} : "";
        const bool friendly = std::exchange(entity.wither->nextHitFromFriend, false) ||
                              (cause == "mob_attack" && attacker.starts_with("minecraft:") &&
                               witherBoss::isFriend(attacker.substr(attacker.find(':') + 1)));
        if (witherBoss::refuses(entity, *entity.wither,
                                {.fromWitherFriend = friendly,
                                 .arrowOrWindCharge = cause == "projectile" || cause == "wind_charge",
                                 .bypassesInvulnerability = cause == "out_of_world" || cause == "generic_kill",
                                 .witherImmuneType = cause == "drown"})) {
            return {};
        }
    }
    // parity: `Shulker.hurtServer`, whose closed shell turns an arrow away.
    if (entity.shulker != nullptr && entity.shulker->peek == 0 && blamed.directType.has_value() &&
        (blamed.directType->path() == "arrow" || blamed.directType->path() == "spectral_arrow")) {
        return {};
    }
    // Every mob hit comes through here; a plugin may veto or scale it but never sees a hit that was not going to land.
    if (hooks.damaged) {
        const std::optional<float> allowed =
            hooks.damaged(entity, amount, cause, attackerName, blamed.causingId, blamed.directId);
        if (!allowed.has_value() || *allowed <= 0.0F) {
            return {};
        }
        amount = *allowed;
    }
    float incoming = amount;
    const bool cooling = entity.hurtCooldown > entity.maxNoDamageTicks / 2;
    if (cooling) {
        if (amount <= entity.lastHurt) {
            return {};
        }
        incoming = amount - entity.lastHurt;
        entity.lastHurt = amount;
    } else {
        entity.lastHurt = amount;
        entity.hurtCooldown = entity.maxNoDamageTicks;
    }
    // parity: `hurtServer` remembers whoever caused a hit that got past the cooldown.
    if (blamed.causingId.has_value()) {
        entity.lastHurtByMob = blamed.causingId;
        entity.lastHurtByMobTimestamp = entity.tickCount;
    }
    const float reduced = bypassesArmour(cause) ? incoming : afterArmour(entity, incoming, armorFractionAdd);
    if (reduced <= 0.0F) {
        return {};
    }
    const double before = entity.health;
    // parity: `PanicGoal.shouldPanic` reads the last damage source, whatever dealt it.
    if (isPanicCause(cause)) {
        entity.panicTicks = std::max(entity.panicTicks, kPanicMemoryTicks);
    }
    entity.lastDamageCause = std::string{cause};
    // parity: `Wolf.hurtServer` and `Parrot.hurtServer`, a hit ends the order to sit.
    if (entity.type().path() == "wolf" || entity.type().path() == "parrot") {
        entity.sitting = false;
    }
    entity.damageMemoryTicks = kPanicMemoryTicks;
    entity.lastBlame = blamed;
    if (sourceX.has_value() && sourceZ.has_value()) {
        constexpr double kRadiansToDegrees = 180.0 / 3.14159265358979323846;
        entity.hurtDirection = static_cast<float>(
            std::atan2(*sourceZ - entity.z, *sourceX - entity.x) * kRadiansToDegrees - static_cast<double>(entity.yaw));
    }
    // parity: `CopperGolem.actuallyHurt`, which drops whatever pose it was working in.
    if (entity.copperGolem != nullptr) {
        entity.copperGolem->pose = copperGolems::Pose::Idle;
    }
    if (entity.shulker != nullptr) {
        entity.shulker->struckBy = blamed.directType.has_value() ? blamed.directType->path() : std::string{};
    }
    entity.health -= static_cast<double>(reduced);
    if (entity.combatRecords.size() >= ServerEntity::kMaxCombatRecords) {
        entity.combatRecords.erase(entity.combatRecords.begin());
    }
    entity.combatRecords.push_back(ServerEntity::CombatRecord{.damageType = cause.find(':') == std::string_view::npos
                                                                                ? "minecraft:" + std::string{cause}
                                                                                : std::string{cause},
                                                              .messageId = std::string{cause},
                                                              .directId = blamed.directId.value_or(-1),
                                                              .causeId = blamed.causingId.value_or(-1),
                                                              .damage = reduced,
                                                              .tick = entity.tickCount});
    bool died = entity.health <= 0.0;
    if (died) {
        entity.health = 0.0;
    }
    if (entity.dragon != nullptr) {
        // parity: `EnderDragon.handleKillingBlow`: a flying dragon is left on one health to die.
        if (died && enderDragon::refusesDeath(*entity.dragon)) {
            entity.health = 1.0;
            died = false;
        }
        enderDragon::afterHurt(*entity.dragon, static_cast<float>(before), static_cast<float>(entity.health));
    }
    // parity: `EnderDragon.knockback`.
    // parity: `setDeltaMovement`.
    const bool planted =
        (entity.dragon != nullptr && enderDragon::isSitting(entity.dragon->phase)) || entity.shulker != nullptr;
    if (!cooling && !planted && !isNoKnockbackCause(cause)) {
        knockback(entity,
                  Knock{.cause = blamed.directId.has_value() ? "entity_attack" : "damage",
                        .sourceId = blamed.directId,
                        .power = kDefaultKnockback,
                        .towardsX = sourceX.value_or(entity.x) - entity.x,
                        .towardsZ = sourceZ.value_or(entity.z) - entity.z},
                  &hooks);
    }
    if (entity.horse != nullptr) {
        entity.horse->hurt = true;
    }
    if (died && hooks.died) {
        hooks.died(entity, attackerName, blamed.causingId);
    }
    return {.landed = true, .died = died, .damage = reduced};
}

float attackDamageOf(const ServerEntity& entity) {
    double damage = entity.attributeWithModifiers(attribute::kAttackDamage);
    // parity: `Mob.doHurtTarget`, the held item's `attack_damage` counts as it does for a player.
    if (const std::optional<server::world::loot::ItemStack> held =
            mobEquipment::get(entity, mobEquipment::Slot::MainHand);
        held.has_value()) {
        if (const reg::WeaponStats* weapon = reg::itemWeapons::of(held->item); weapon != nullptr) {
            damage += weapon->attackDamage;
        }
    }
    return static_cast<float>(damage);
}

std::string hurtSound(const wire::common::Identifier& type) { return "entity." + type.path() + ".hurt"; }

std::string deathSound(const wire::common::Identifier& type) { return "entity." + type.path() + ".death"; }

std::string hurtSound(const ServerEntity& entity) {
    // parity: the sound variants' own hurt sounds.
    if (std::string variant = mobSounds::variantSound(entity, "hurt"); !variant.empty()) {
        return variant;
    }
    // parity: `Shulker.getHurtSound`, muffled with the lid shut.
    if (entity.shulker != nullptr && entity.shulker->peek == 0) {
        return "entity.shulker.hurt_closed";
    }
    return entity.copperGolem != nullptr ? std::string{copperGolems::hurtSound(entity.copperGolem->weather)}
                                         : hurtSound(entity.type());
}

std::string deathSound(const ServerEntity& entity) {
    if (std::string variant = mobSounds::variantSound(entity, "death"); !variant.empty()) {
        return variant;
    }
    return entity.copperGolem != nullptr ? std::string{copperGolems::deathSound(entity.copperGolem->weather)}
                                         : deathSound(entity.type());
}

void rememberPlayer(ServerEntity& entity, const wire::common::Uuid& player, const std::int32_t ticks) {
    entity.lastHurtByPlayer = player;
    entity.lastHurtByPlayerTime = ticks;
}

void tick(ServerEntity& entity) {
    if (entity.hurtCooldown > 0) {
        entity.hurtCooldown--;
    }
    if (entity.lastHurtByPlayerTime > 0) {
        entity.lastHurtByPlayerTime--;
    } else {
        entity.lastHurtByPlayer.reset();
    }
    if (entity.attackCooldown > 0) {
        entity.attackCooldown--;
    }
}

std::optional<std::string> kindNameKey(const ServerEntity& entity) {
    constexpr std::int32_t kEvilRabbit = 99;
    if (entity.type().path() == "rabbit" && entity.sourceNbt.has_value() &&
        entity.sourceNbt->getInt("RabbitType") == kEvilRabbit) {
        return "entity.minecraft.killer_bunny";
    }
    return std::nullopt;
}

wire::text::Component displayName(const ServerEntity& entity) {
    if (entity.customName.has_value()) {
        return wire::text::Component::text(*entity.customName);
    }
    if (const std::optional<std::string> key = kindNameKey(entity); key.has_value()) {
        return wire::text::Component::translatable(*key);
    }
    return wire::text::Component::translatable("entity.minecraft." + entity.type().path());
}

} // namespace basalt::server::runtime::entity::entityCombat
