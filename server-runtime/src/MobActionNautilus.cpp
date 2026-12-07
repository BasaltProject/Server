#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/Nautiluses.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/RealEntityTypeTags.hpp>
#include <basalt/server/runtime/world/RealItemTags.hpp>
#include <basalt/wire/common/Mth.hpp>

#include <algorithm>
#include <cmath>
#include <memory>

namespace basalt::server::runtime {
namespace {

using entity::ServerEntity;
using player::PlayerSession;
namespace nautiluses = entity::nautiluses;
namespace kit = entity::ai::brainKit;
using nautiluses::NautilusState;

constexpr std::int32_t kChargeRest = 80;
constexpr std::int32_t kChargeRun = 60;
constexpr double kChargeReach = 12.0;
constexpr double kTargetReach = 11.0;
constexpr std::int64_t kAnger = 400;

[[nodiscard]] double squared(double x, double y, double z) { return (x * x) + (y * y) + (z * z); }

} // namespace

namespace entity::nautiluses {

NautilusState& stateOf(ServerEntity& nautilus) {
    if (nautilus.nautilus == nullptr) {
        nautilus.nautilus = std::make_shared<NautilusState>();
    }
    return *nautilus.nautilus;
}

} // namespace entity::nautiluses

void MobActionSystem::tickNautilus(world::LoadedWorld& world, entity::ai::MobContext& context) {
    ServerEntity& mob = context.mob;
    NautilusState& state = nautiluses::stateOf(mob);
    const bool zombie = mob.type().path() == "zombie_nautilus";
    const std::int64_t now = context.gameTime;
    if (!state.seeded) {
        // parity: `NautilusAi.initMemories`, from `finalizeSpawn`.
        state.seeded = true;
        state.attackCooldown = zombie ? 0 : 2400 + context.random.nextInt(1201);
    }
    if (mob.hurtBy.has_value()) {
        // parity: `AbstractNautilus.hurtServer`.
        state.angryAt.setFor(*std::exchange(mob.hurtBy, std::nullopt), now, kAnger);
    }
    const bool panicking = !zombie && kit::panic(context, state.motion, state.panicTicks, 1.6F);
    // parity: `AbstractNautilus.checkRestriction`, a tame one keeps near the spot it was last left to roam from.
    if (!zombie && mob.owner.has_value() && !mob.leashHolderId.has_value() && !mob.leashKnotAt.has_value() &&
        mob.passengerIds.empty()) {
        const wire::nbt::NbtCompound* equipment =
            mob.sourceNbt.has_value() ? mob.sourceNbt->getCompound("equipment") : nullptr;
        const bool saddled = equipment != nullptr && equipment->getCompound("saddle") != nullptr;
        const std::int32_t radius = mob.age >= 0 && !saddled ? 32 : 16;
        const std::array<std::int32_t, 3> here{wire::common::mth::floor(mob.x), wire::common::mth::floor(mob.y),
                                               wire::common::mth::floor(mob.z)};
        bool near = false;
        if (mob.homePosition.has_value()) {
            const double reach = static_cast<double>(radius + 8);
            const auto dx = static_cast<double>((*mob.homePosition)[0] - here[0]);
            const auto dy = static_cast<double>((*mob.homePosition)[1] - here[1]);
            const auto dz = static_cast<double>((*mob.homePosition)[2] - here[2]);
            near = (dx * dx) + (dy * dy) + (dz * dz) < reach * reach;
        }
        if (!near || mob.homeRadius != radius) {
            mob.homePosition = here;
            mob.homeRadius = radius;
        }
    }
    for (std::int32_t* countdown : {&state.temptation.cooldown, &state.chargeCooldown, &state.attackCooldown}) {
        // parity: `CountDownCooldownTicks`; the temptation one counts down inside `tempt`.
        if (countdown != &state.temptation.cooldown && *countdown > 0) {
            --*countdown;
        }
    }
    const bool fighting = mob.targetId.has_value() && !state.temptation.following && !state.breedTarget.has_value() &&
                          state.chargeCooldown == 0;
    if (fighting) {
        nautilusCharges(world, context, state, zombie ? 0.5 : 0.6);
    } else {
        state.chargeTicks = 0;
        if (!zombie) {
            state.breedTarget = kit::makeLove(context, state.motion, state.look, 0.4F, 2);
        }
        if (!state.breedTarget.has_value()) {
            static_cast<void>(kit::tempt(
                context, state.motion, state.look, state.temptation, zombie ? 0.9F : 1.3F,
                [this](const wire::common::Identifier& item) {
                    return options_.itemTags != nullptr &&
                           world::realItemTags::contains(*options_.itemTags, "minecraft:nautilus_food", item);
                },
                mob.age < 0 ? 2.5 : 3.5));
        }
        const bool wet = entity::ai::inWater(context.world, mob);
        if (!mob.targetId.has_value() && !state.breedTarget.has_value() && wet && mob.age >= 0 &&
            !mob.owner.has_value()) {
            mob.targetId = nautilusPrey(context, state);
        }
        // parity: `NautilusAi`, its ordered gate: a swim somewhere, or else a walk to what it looks at.
        if (!panicking && !state.motion.walk.has_value()) {
            if (const std::optional<kit::Vec> spot = wet ? kit::swimSpot(context) : std::nullopt; spot.has_value()) {
                kit::walkTo(state.motion, *spot, 1.0F, 0);
            } else if (state.look.entity.has_value()) {
                if (const auto at = kit::positionOf(context, *state.look.entity, false); at.has_value()) {
                    kit::walkTo(state.motion, *at, 1.0F, 3);
                }
            }
        }
    }
    kit::moveToTarget(context, state.motion);
    kit::lookAtTarget(context, state.look);
}

std::optional<std::int32_t> MobActionSystem::nautilusPrey(entity::ai::MobContext& context, NautilusState& state) {
    // parity: `NautilusAi.findNearestValidAttackTarget`.
    if (const std::int32_t* angry = state.angryAt.get(context.gameTime); angry != nullptr) {
        if (const entity::ai::PlayerView* player = context.playerById(*angry); player != nullptr) {
            if (player->targetable && player->inWater) {
                return *angry;
            }
        } else if (const ServerEntity* other = context.world.entity(*angry);
                   other != nullptr && !other->dying && entity::ai::inWater(context.world, *other)) {
            return *angry;
        }
    }
    if (state.attackCooldown > 0) {
        return std::nullopt;
    }
    state.attackCooldown = 2400 + context.random.nextInt(1201);
    if (context.random.nextFloat() < 0.5F || options_.entityTags == nullptr) {
        return std::nullopt;
    }
    const auto& hostiles = world::realEntityTypeTags::membersOf(*options_.entityTags,
                                                                wire::common::Identifier::vanilla("nautilus_hostiles"));
    std::optional<std::int32_t> nearest;
    double best = 0.0;
    for (const kit::Seen& seen : kit::nearby(context, context.mob.attributeWithModifiers("minecraft:follow_range"))) {
        if (seen.mob != nullptr && hostiles.contains(seen.mob->type()) &&
            entity::ai::inWater(context.world, *seen.mob) && (!nearest.has_value() || seen.distanceSquared < best)) {
            nearest = seen.id;
            best = seen.distanceSquared;
        }
    }
    return nearest;
}

void MobActionSystem::nautilusCharges(world::LoadedWorld& world, entity::ai::MobContext& context, NautilusState& state,
                                      double speed) {
    ServerEntity& mob = context.mob;
    const std::optional<entity::ai::TargetView> target = entity::ai::targetOf(context);
    const auto stop = [&] {
        state.chargeTicks = 0;
        state.chargeCooldown = kChargeRest;
        mob.targetId.reset();
    };
    if (!target.has_value() || mob.owner.has_value() ||
        squared(target->x - mob.x, target->y - mob.y, target->z - mob.z) >= kTargetReach * kTargetReach ||
        !context.canSee(target->x, target->y + 1.0, target->z)) {
        stop();
        return;
    }
    if (state.chargeTicks == 0) {
        state.motion.walk.reset();
        entity::ai::navigation::stop(mob);
        state.chargeFrom = {mob.x, mob.y, mob.z};
        const double dx = target->x - mob.x;
        const double dy = target->y - mob.y;
        const double dz = target->z - mob.z;
        const double length = std::sqrt(squared(dx, dy, dz));
        const double scale = length < 1.0E-5 ? 0.0 : speed / length;
        state.chargeVelocity = {dx * scale, dy * scale, dz * scale};
        playSound(world, mob, "entity." + std::string{mob.type().path()} + ".dash");
    }
    if (++state.chargeTicks > kChargeRun || squared(mob.x - state.chargeFrom[0], mob.y - state.chargeFrom[1],
                                                    mob.z - state.chargeFrom[2]) >= kChargeReach * kChargeReach) {
        stop();
        return;
    }
    state.look = kit::Look{.entity = mob.targetId};
    mob.yaw =
        static_cast<float>(std::atan2(target->z - mob.z, target->x - mob.x) * 180.0 / 3.14159265358979323846) - 90.0F;
    mob.velocityX = state.chargeVelocity[0];
    mob.velocityY = state.chargeVelocity[1];
    mob.velocityZ = state.chargeVelocity[2];
    for (const kit::Seen& seen : kit::nearby(context, 3.0)) {
        const double width = seen.player != nullptr ? seen.player->width : seen.mob->width();
        const double height = seen.player != nullptr ? seen.player->height : seen.mob->height();
        const double x = seen.player != nullptr ? seen.player->x : seen.mob->x;
        const double y = seen.player != nullptr ? seen.player->y : seen.mob->y;
        const double z = seen.player != nullptr ? seen.player->z : seen.mob->z;
        const double apart = (mob.width() + width) / 2.0;
        // parity: `ChargeAttack` passes over whoever rides it.
        if (std::ranges::contains(mob.passengerIds, seen.id) || (seen.player != nullptr && !seen.player->targetable) ||
            std::abs(x - mob.x) >= apart || std::abs(z - mob.z) >= apart || y >= mob.y + mob.height() ||
            y + height <= mob.y) {
            continue;
        }
        nautilusRams(world, mob, seen.id, speed);
        stop();
        return;
    }
}

void MobActionSystem::nautilusRams(world::LoadedWorld& world, ServerEntity& mob, std::int32_t targetId, double speed) {
    // parity: `ChargeAttack.dealDamageToTarget` and `dealKnockBack`.
    const float damage = static_cast<float>(mob.attributeWithModifiers("minecraft:attack_damage"));
    const auto level = [&mob](std::string_view effect) {
        const auto found = mob.effects.find(wire::common::Identifier::vanilla(std::string{effect}));
        return found == mob.effects.end() ? 0 : found->second.amplifier + 1;
    };
    // parity: `ChargeAttack.dealKnockBack` adds a quarter for each level of speed and takes one for each of slowness.
    const double boost = 0.25 * static_cast<double>(level("speed") - level("slowness"));
    const double power =
        (std::clamp(speed * mob.attributeWithModifiers("minecraft:movement_speed"), 0.2, 2.0) + boost) * 2.0;
    const double radians = static_cast<double>(mob.yaw) * 3.14159265358979323846 / 180.0;
    const double kx = std::sin(radians);
    const double kz = -std::cos(radians);
    if (ServerEntity* other = world.state().entity(targetId); other != nullptr) {
        hurtMob(mob, *other, damage);
        const double resisted = power * (1.0 - other->attributeWithModifiers("minecraft:knockback_resistance"));
        if (resisted > 0.0) {
            other->velocityX = (other->velocityX / 2.0) - (kx * resisted);
            other->velocityY = other->onGround ? std::min(0.4, (other->velocityY / 2.0) + resisted) : other->velocityY;
            other->velocityZ = (other->velocityZ / 2.0) - (kz * resisted);
        }
    } else {
        for (PlayerSession* session : watchersOf(world)) {
            if (session->entityId() == targetId) {
                hurtPlayer(mob, targetId, damage);
                if (session->connection().pushBack) {
                    session->connection().pushBack(-kx * power, std::min(0.4, power), -kz * power, mob.yaw);
                }
            }
        }
    }
    mob.velocityX *= 0.6;
    mob.velocityZ *= 0.6;
}

} // namespace basalt::server::runtime
