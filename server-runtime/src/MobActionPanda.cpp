#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/MobOverrides.hpp>
#include <basalt/server/runtime/entity/Pandas.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/GameRules.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/wire/protocol/play/EntityPackets.hpp>

#include <cmath>

namespace basalt::server::runtime {
namespace {

using entity::ServerEntity;
namespace pandas = entity::pandas;

constexpr std::int32_t kRollSteps = 32;
constexpr std::int32_t kSneezeTicks = 20;

} // namespace

void MobActionSystem::dropMainHand(ServerEntity& mob) {
    world::LoadedWorld* world = worldOf(mob);
    const std::optional<server::world::loot::ItemStack> held = entity::copperGolems::mainHand(mob);
    if (world == nullptr || !held.has_value()) {
        return;
    }
    world->state().spawnItem(world::DroppedItem{.entityId = players_->allocateEntityId(),
                                                .uuid = wire::common::Uuid::random(),
                                                .item = held->item,
                                                .count = held->count,
                                                .x = mob.x,
                                                .y = mob.y,
                                                .z = mob.z,
                                                .components = held->components});
    entity::copperGolems::setMainHand(mob, std::nullopt, false);
    heldItemChanged(mob);
}

void MobActionSystem::tickPanda(world::LoadedWorld& world, ServerEntity& panda, random::RandomSource& random) {
    if (panda.noAi) {
        return;
    }
    entity::mobMisc::State& misc = entity::mobMisc::of(panda);
    const std::string_view gene = pandas::variant(panda);
    // parity: `Panda.tick`, the head shake running out.
    panda.pandaUnhappy = std::max(panda.pandaUnhappy - 1, 0);
    // parity: `Panda.tick`: a worried one sits out a thunderstorm.
    if (gene == "worried") {
        const bool scared = world.weather().thundering && !entity::ai::inWater(world.state(), panda);
        if (scared) {
            panda.pandaFlags |= pandas::kSitting;
            panda.pandaEat = 0;
        } else if (misc.pandaScared) {
            panda.pandaFlags &= static_cast<std::uint8_t>(~pandas::kSitting);
        }
        misc.pandaScared = scared;
    }
    if (panda.hurtBy.has_value() || panda.panicTicks > 0) {
        panda.pandaFlags &= static_cast<std::uint8_t>(~pandas::kSitting);
    }
    if ((panda.pandaFlags & pandas::kSneezing) != 0 && ++panda.pandaSneeze > kSneezeTicks) {
        panda.pandaFlags &= static_cast<std::uint8_t>(~pandas::kSneezing);
        panda.pandaSneeze = 0;
        playSound(world, panda, "entity.panda.sneeze");
        for (ServerEntity* other : world.state().entities()) {
            if (other->age >= 0 && other->onGround && pandas::isPanda(*other) && pandas::canAct(*other) &&
                std::abs(other->x - panda.x) <= 10.0 && std::abs(other->z - panda.z) <= 10.0 &&
                std::abs(other->y - panda.y) <= 10.0) {
                entity::livingMovement::jump(world.state(), *other);
            }
        }
        // parity: `BuiltInLootTables.PANDA_SNEEZE`, a slime ball one time in seven hundred.
        if (random.nextInt(700) == 0) {
            world.state().spawnItem(world::DroppedItem{.entityId = players_->allocateEntityId(),
                                                       .uuid = wire::common::Uuid::random(),
                                                       .item = wire::common::Identifier::vanilla("slime_ball"),
                                                       .count = 1,
                                                       .x = panda.x,
                                                       .y = panda.y,
                                                       .z = panda.z});
        }
    } else if (panda.pandaSneeze == 1) {
        playSound(world, panda, "entity.panda.pre_sneeze");
    }
    // parity: `Panda.handleRoll`.
    if ((panda.pandaFlags & pandas::kRolling) != 0) {
        const std::int32_t step = ++misc.pandaRoll;
        if (step > kRollSteps) {
            panda.pandaFlags &= static_cast<std::uint8_t>(~pandas::kRolling);
        } else if (step == 1) {
            const float radians = panda.yaw * 0.017453292F;
            const double push = panda.age < 0 ? 0.1 : 0.2;
            misc.pandaRollX = panda.velocityX - (static_cast<double>(std::sin(radians)) * push);
            misc.pandaRollZ = panda.velocityZ + (static_cast<double>(std::cos(radians)) * push);
            panda.velocityX = misc.pandaRollX;
            panda.velocityY = 0.27;
            panda.velocityZ = misc.pandaRollZ;
        } else if (step == 7 || step == 15 || step == 23) {
            panda.velocityX = 0.0;
            panda.velocityY = panda.onGround ? 0.27 : panda.velocityY;
            panda.velocityZ = 0.0;
        } else {
            panda.velocityX = misc.pandaRollX;
            panda.velocityZ = misc.pandaRollZ;
        }
    } else {
        misc.pandaRoll = 0;
    }
    // parity: `Panda.pickUpItem`, bamboo or cake into an empty paw.
    std::optional<server::world::loot::ItemStack> held = entity::copperGolems::mainHand(panda);
    if (!held.has_value() && panda.canPickUpLoot &&
        entity::mobOverrides::griefing(panda, world.gameRules().get(world::gameRules::kMobGriefing))) {
        for (const world::DroppedItem& item : world.state().nearbyItems(panda.x, panda.y, panda.z, 4.0)) {
            if ((item.item.path() != "bamboo" && item.item.path() != "cake") || !item.canBePickedUpByMob() ||
                std::abs(item.x - panda.x) > 1.65 + 0.125 || std::abs(item.z - panda.z) > 1.65 + 0.125 ||
                item.y + 0.25 < panda.y || item.y > panda.y + panda.height()) {
                continue;
            }
            const std::optional<world::DroppedItem> taken = world.state().removeItem(item.entityId);
            if (!taken.has_value()) {
                continue;
            }
            held = server::world::loot::ItemStack{
                .item = taken->item, .count = taken->count, .components = taken->components};
            entity::copperGolems::setMainHand(panda, held, true);
            heldItemChanged(panda);
            const wire::protocol::play::TakeItemEntityPacket packet{.collectedEntityId = taken->entityId,
                                                                    .collectorEntityId = panda.entityId(),
                                                                    .pickupItemCount = taken->count};
            for (player::PlayerSession* player : watchersOf(world)) {
                if (player->connection().sendPlayPacket) {
                    player->connection().sendPlayPacket(
                        wire::protocol::play::TakeItemEntityPacket::kId,
                        [&packet](wire::io::ByteBuffer& buffer) { packet.write(buffer); });
                }
            }
            break;
        }
    }
    // parity: `Panda.handleEating`.
    const bool sitting = (panda.pandaFlags & pandas::kSitting) != 0;
    if (panda.pandaEat == 0 && sitting && !misc.pandaScared && held.has_value() && random.nextInt(80) == 1) {
        panda.pandaEat = 1;
    } else if (!held.has_value() || !sitting) {
        panda.pandaEat = 0;
    }
    if (panda.pandaEat > 0) {
        if (panda.pandaEat % 5 == 0) {
            playSound(world, panda, "entity.panda.eat");
        }
        if (panda.pandaEat > 80 && random.nextInt(20) == 1) {
            if (panda.pandaEat > 100 && held.has_value()) {
                entity::copperGolems::setMainHand(panda, std::nullopt, false);
                heldItemChanged(panda);
                panda.pandaFlags &= static_cast<std::uint8_t>(~pandas::kSitting);
            }
            panda.pandaEat = 0;
            return;
        }
        ++panda.pandaEat;
    }
    // parity: `PandaMoveControl`: one that is sitting, lying or eating goes nowhere.
    if ((panda.pandaFlags & (pandas::kSitting | pandas::kOnBack)) != 0 || panda.pandaEat > 0) {
        entity::ai::navigation::stop(panda);
    }
}

} // namespace basalt::server::runtime
