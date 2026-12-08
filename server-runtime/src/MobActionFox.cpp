#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/ItemFood.hpp>
#include <basalt/server/registry/Registries.hpp>
#include <basalt/server/runtime/BlockChangeBroadcaster.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/MobOverrides.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/plugins/HookEvents.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/GameRules.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/wire/protocol/play/EntityPackets.hpp>

#include <array>
#include <cmath>
#include <string>

namespace basalt::server::runtime {

void MobActionSystem::tickFox(world::LoadedWorld& world, entity::ServerEntity& fox) {
    if (fox.noAi) {
        return;
    }
    const std::optional<server::world::loot::ItemStack> held = entity::copperGolems::mainHand(fox);
    // parity: `Fox.aiStep`, which eats what is in its mouth once it has gone six hundred ticks without.
    entity::mobMisc::State& misc = entity::mobMisc::of(fox);
    ++misc.foxSinceEaten;
    if (held.has_value() && !fox.targetId.has_value() && fox.onGround && !fox.sleeping) {
        const server::registry::FoodValue* food = server::registry::itemFood::of(held->item);
        if (food != nullptr && misc.foxSinceEaten > 600) {
            random::RandomSource random = freshRandom();
            for (const server::registry::ConsumeEffect& effect : food->effects) {
                if (const auto* apply = effect.as<server::registry::ConsumeEffect::Apply>();
                    apply != nullptr && random.nextFloat() < apply->probability) {
                    selfEffect(fox, apply->effect.path(), apply->durationTicks);
                }
            }
            entity::copperGolems::setMainHand(
                fox,
                food->remainder.has_value()
                    ? std::optional{server::world::loot::ItemStack{.item = *food->remainder, .count = 1}}
                    : std::nullopt,
                true);
            heldItemChanged(fox);
            misc.foxSinceEaten = 0;
        } else if (food != nullptr && misc.foxSinceEaten > 560 && freshRandom().nextFloat() < 0.1F) {
            mobSound(fox, "entity.fox.eat");
            entityEvent(fox, 45);
        }
    }
    // parity: `Fox.pickUpItem`: one of the stack into an empty mouth, the rest left where it was.
    if (held.has_value() || !fox.canPickUpLoot ||
        !entity::mobOverrides::griefing(fox, world.gameRules().get(world::gameRules::kMobGriefing))) {
        return;
    }
    for (const world::DroppedItem& item : world.state().nearbyItems(fox.x, fox.y, fox.z, 3.0)) {
        if (!item.canBePickedUpByMob() || item.count <= 0 || std::abs(item.x - fox.x) > 1.3 + 0.125 ||
            std::abs(item.z - fox.z) > 1.3 + 0.125 || item.y + 0.25 < fox.y || item.y > fox.y + fox.height()) {
            continue;
        }
        const std::optional<world::DroppedItem> taken = world.state().removeItem(item.entityId);
        if (!taken.has_value()) {
            continue;
        }
        if (taken->count > 1) {
            world::DroppedItem rest = *taken;
            rest.entityId = players_->allocateEntityId();
            rest.uuid = wire::common::Uuid::random();
            rest.count = taken->count - 1;
            world.state().spawnItem(std::move(rest));
        }
        entity::copperGolems::setMainHand(
            fox, server::world::loot::ItemStack{.item = taken->item, .count = 1, .components = taken->components},
            true);
        heldItemChanged(fox);
        const wire::protocol::play::TakeItemEntityPacket packet{
            .collectedEntityId = taken->entityId, .collectorEntityId = fox.entityId(), .pickupItemCount = 1};
        for (player::PlayerSession* player : watchersOf(world)) {
            if (player->connection().sendPlayPacket) {
                player->connection().sendPlayPacket(wire::protocol::play::TakeItemEntityPacket::kId,
                                                    [&packet](wire::io::ByteBuffer& buffer) { packet.write(buffer); });
            }
        }
        return;
    }
}

void MobActionSystem::pickBerries(entity::ServerEntity& fox, const std::array<std::int32_t, 3>& bush) {
    world::LoadedWorld* world = worldOf(fox);
    if (world == nullptr ||
        !entity::mobOverrides::griefing(fox, world->gameRules().get(world::gameRules::kMobGriefing))) {
        return;
    }
    namespace states = server::registry::blockStateDefinitions;
    const std::optional<std::int32_t> before = world->state().blockState(bush[0], bush[1], bush[2]);
    const wire::common::Identifier* block = before.has_value() ? states::blockOf(*before) : nullptr;
    // parity: `CaveVines.use`, the glow berries off a vine, which the fox leaves lying where they fall.
    if (block != nullptr && (block->path() == "cave_vines" || block->path() == "cave_vines_plant")) {
        if (states::propertiesOf(*before)["berries"] != "true") {
            return;
        }
        const std::optional<std::int32_t> picked = states::stateIdOf(*block, {{"berries", "false"}}, *before);
        if (!picked.has_value() ||
            !plugins::hookEvents::changeBlockAllowed(world->events(), world->name(), fox, bush[0], bush[1], bush[2],
                                                     *before, *picked, "harvest") ||
            !world->state().setBlockState(bush[0], bush[1], bush[2], *picked)) {
            return;
        }
        broadcaster_->announceBlock(watchersOf(*world),
                                    world::BlockChange{.x = bush[0], .y = bush[1], .z = bush[2], .stateId = *picked});
        world->state().spawnItem(world::DroppedItem{.entityId = players_->allocateEntityId(),
                                                    .uuid = wire::common::Uuid::random(),
                                                    .item = wire::common::Identifier::vanilla("glow_berries"),
                                                    .count = 1,
                                                    .x = bush[0] + 0.5,
                                                    .y = bush[1] + 0.5,
                                                    .z = bush[2] + 0.5});
        random::RandomSource pitch = freshRandom();
        playSound(*world, fox, "block.cave_vines.pick_berries", 1.0F, 0.8F + (pitch.nextFloat() * 0.4F),
                  wire::protocol::play::SoundSource::Blocks);
        return;
    }
    if (block == nullptr || block->path() != "sweet_berry_bush") {
        return;
    }
    const std::string age = states::propertiesOf(*before)["age"];
    if (age != "2" && age != "3") {
        return;
    }
    const std::optional<std::int32_t> picked = states::stateIdOf(*block, {{"age", "1"}}, *before);
    if (!picked.has_value() ||
        !plugins::hookEvents::changeBlockAllowed(world->events(), world->name(), fox, bush[0], bush[1], bush[2],
                                                 *before, *picked, "harvest") ||
        !world->state().setBlockState(bush[0], bush[1], bush[2], *picked)) {
        return;
    }
    broadcaster_->announceBlock(watchersOf(*world),
                                world::BlockChange{.x = bush[0], .y = bush[1], .z = bush[2], .stateId = *picked});
    const wire::common::Identifier berries = wire::common::Identifier::vanilla("sweet_berries");
    std::int32_t count = 1 + freshRandom().nextInt(2) + (age == "3" ? 1 : 0);
    if (!entity::copperGolems::mainHand(fox).has_value()) {
        entity::copperGolems::setMainHand(fox, server::world::loot::ItemStack{.item = berries, .count = 1}, true);
        heldItemChanged(fox);
        --count;
    }
    if (count > 0) {
        world->state().spawnItem(world::DroppedItem{.entityId = players_->allocateEntityId(),
                                                    .uuid = wire::common::Uuid::random(),
                                                    .item = berries,
                                                    .count = count,
                                                    .x = bush[0] + 0.5,
                                                    .y = bush[1] + 0.5,
                                                    .z = bush[2] + 0.5});
    }
    playSound(*world, fox, "block.sweet_berry_bush.pick_berries");
}

} // namespace basalt::server::runtime
