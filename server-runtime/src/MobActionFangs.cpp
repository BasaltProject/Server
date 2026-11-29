#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/Registries.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/EntityCollision.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/EvokerFangs.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/wire/common/Mth.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <numbers>
#include <vector>

namespace basalt::server::runtime {
namespace {

using entity::ServerEntity;
using player::PlayerSession;
namespace mth = wire::common::mth;

constexpr std::string_view kSoundFangs = "entity.evoker.prepare_attack";
constexpr float kFangDamage = 6.0F;
constexpr std::int32_t kStrikeTick = -8;
constexpr std::int8_t kSpikeEvent = 4;
/// parity: `EvokerFangs.tick`, half its half-block box grown by a fifth.
constexpr double kReach = 0.25 + 0.2;

constexpr std::array<std::string_view, 6> kIllagers{"pillager", "vindicator", "evoker", "illusioner", "ravager", "vex"};

struct Spot {
    double x = 0.0;
    double z = 0.0;
    double angle = 0.0;
    std::int32_t warmup = 0;
};

/// parity: `EvokerAttackSpellGoal.performSpellCasting`, two rings around a close target and a line to a far one.
[[nodiscard]] std::vector<Spot> fangSpots(const ServerEntity& evoker, double targetX, double targetZ) {
    constexpr double kCloseSquared = 9.0;
    constexpr double kOuterTurn = 1.2566371;
    const double dx = targetX - evoker.x;
    const double dz = targetZ - evoker.z;
    const double angle = std::atan2(dz, dx);
    std::vector<Spot> spots;
    const auto at = [&](double turn, double reach, std::int32_t warmup) {
        spots.push_back(Spot{.x = evoker.x + (std::cos(turn) * reach),
                             .z = evoker.z + (std::sin(turn) * reach),
                             .angle = turn,
                             .warmup = warmup});
    };
    if ((dx * dx) + (dz * dz) < kCloseSquared) {
        for (std::int32_t index = 0; index < 5; ++index) {
            at(angle + (index * std::numbers::pi * 0.4), 1.5, 0);
        }
        for (std::int32_t index = 0; index < 8; ++index) {
            at(angle + (index * std::numbers::pi / 4.0) + kOuterTurn, 2.5, 3);
        }
    } else {
        for (std::int32_t index = 0; index < 16; ++index) {
            at(angle, 1.25 * (index + 1), index);
        }
    }
    return spots;
}

/// parity: `EvokerAttackSpellGoal.createSpellEntity`, the first sturdy top at or under the higher feet.
[[nodiscard]] std::optional<double> groundUnder(const world::WorldState& world, double x, double z, double minY,
                                                double maxY) {
    const std::int32_t bx = mth::floor(x);
    const std::int32_t bz = mth::floor(z);
    for (std::int32_t y = mth::floor(maxY); y >= mth::floor(minY) - 1; --y) {
        const std::optional<std::int32_t> below = world.blockState(bx, y - 1, bz);
        if (!below.has_value() ||
            !server::registry::blockShapes::isFaceSturdy(*below, server::registry::BlockFace::Up)) {
            continue;
        }
        double top = 0.0;
        const entity::entityCollision::BlockAt blockAt = [&world](std::int32_t cx, std::int32_t cy, std::int32_t cz) {
            return world.blockState(cx, cy, cz);
        };
        const entity::Aabb cell{
            static_cast<double>(bx), static_cast<double>(y), static_cast<double>(bz), bx + 1.0, y + 1.0, bz + 1.0};
        for (const entity::Aabb& shape : entity::entityCollision::collidingBoxes(blockAt, cell.inflate(-1.0E-7))) {
            top = std::max(top, shape.maxY - y);
        }
        return y + top;
    }
    return std::nullopt;
}

} // namespace

void MobActionSystem::castFangs(ServerEntity& mob, double targetX, double targetY, double targetZ) {
    world::LoadedWorld* world = worldOf(mob);
    const server::registry::EntityTypeEntry* entry =
        server::registry::entityTypes::of(wire::common::Identifier::vanilla("evoker_fangs"));
    if (world == nullptr || entry == nullptr) {
        return;
    }
    for (const Spot& spot : fangSpots(mob, targetX, targetZ)) {
        const std::optional<double> y =
            groundUnder(world->state(), spot.x, spot.z, std::min(targetY, mob.y), std::max(targetY, mob.y) + 1.0);
        if (!y.has_value()) {
            continue;
        }
        const auto yaw = static_cast<float>(spot.angle * 180.0 / std::numbers::pi);
        auto fang = std::make_unique<ServerEntity>(players_->allocateEntityId(), wire::common::Uuid::random(),
                                                   entry->id, entry->protocolId, spot.x, *y, spot.z, yaw, 0.0F);
        fang->noGravity = true;
        fang->fangs = std::make_shared<entity::evokerFangs::State>(
            entity::evokerFangs::State{.warmup = spot.warmup, .ownerId = mob.entityId()});
        static_cast<void>(world->state().spawnEntity(std::move(fang)));
    }
    playSound(*world, mob, kSoundFangs);
}

void MobActionSystem::tickFangs(world::LoadedWorld& world, const std::vector<PlayerSession*>& watchers,
                                const std::vector<ServerEntity*>& living, ServerEntity& fang) {
    if (fang.fangs == nullptr) {
        // The warmup and owner are not saved, so a loaded fang is dropped.
        fang.removed = true;
        return;
    }
    entity::evokerFangs::State& state = *fang.fangs;
    if (--state.warmup >= 0) {
        return;
    }
    if (state.warmup == kStrikeTick) {
        ServerEntity* owner = world.state().entity(state.ownerId);
        const auto within = [&fang](double x, double y, double z, double width, double height) {
            const double reach = kReach + (width / 2.0);
            return std::abs(x - fang.x) < reach && std::abs(z - fang.z) < reach && y < fang.y + 0.8 &&
                   y + height > fang.y;
        };
        for (PlayerSession* player : watchers) {
            if (player->connection().hurt && within(player->x, player->y, player->z, 0.6, 1.8)) {
                player->connection().hurt(
                    kFangDamage, "mob", wire::common::Identifier::vanilla("indirect_magic"),
                    entity::DamageSource{.entityId = state.ownerId,
                                         .x = fang.x,
                                         .z = fang.z,
                                         .name = owner != nullptr
                                                     ? std::optional{entity::entityCombat::displayName(*owner)}
                                                     : std::nullopt});
            }
        }
        for (ServerEntity* other : living) {
            // parity: `EvokerFangs.dealDamageTo` never bites an ally of its owner.
            if (owner != nullptr && other != owner && !other->removed && other->health > 0.0 &&
                std::ranges::find(kIllagers, other->type().path()) == kIllagers.end() &&
                within(other->x, other->y, other->z, other->width(), other->height())) {
                hurtMob(*owner, *other, kFangDamage);
            }
        }
    }
    if (!state.spiked) {
        state.spiked = true;
        entityEvent(fang, kSpikeEvent);
    }
    if (--state.life < 0) {
        fang.removed = true;
    }
}

} // namespace basalt::server::runtime
