#include "DispenserSteps.hpp"

#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/registry/Registries.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/item/ItemWear.hpp>
#include <basalt/server/runtime/world/ComparatorReading.hpp>
#include <basalt/server/runtime/world/Containers.hpp>
#include <basalt/server/runtime/world/Crafters.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/Furnaces.hpp>
#include <basalt/server/runtime/world/Redstone.hpp>
#include <basalt/server/runtime/world/RedstoneComponents.hpp>
#include <basalt/server/runtime/world/Vibrations.hpp>

#include <map>

namespace basalt::server::runtime::world::dispensers {
namespace detail {

/// parity: `DefaultDispenseItemBehavior.spawnItem`, the shove it gives what it throws.
constexpr double kSpeedLow = 0.2;
constexpr double kSpeedSpread = 0.1;
constexpr double kThrowLift = 0.2;
constexpr double kSpreadPerAccuracy = 0.0172275;
constexpr double kDefaultAccuracy = 6.0;
constexpr double kDispenseReach = 0.7;
constexpr double kVerticalDrop = 0.125;
constexpr double kSidewaysDrop = 0.15625;

[[nodiscard]] std::string propertyOf(std::int32_t stateId, const std::string& name) {
    const std::map<std::string, std::string> properties = registry::blockStateDefinitions::propertiesOf(stateId);
    const auto found = properties.find(name);
    return found == properties.end() ? std::string{} : found->second;
}

[[nodiscard]] std::optional<std::int32_t> protocolTypeOf(const Hooks& hooks, const wire::common::Identifier& type) {
    if (hooks.protocolTypeOf) {
        return hooks.protocolTypeOf(type);
    }
    const registry::EntityTypeEntry* entry = registry::entityTypes::of(type);
    return entry == nullptr ? std::nullopt : std::optional{entry->protocolId};
}

[[nodiscard]] std::int32_t nextEntityId(const Hooks& hooks) {
    return hooks.allocateEntityId ? hooks.allocateEntityId() : 0;
}

/// parity: `hurtAndBreak(damage, level, null, ...)`.
std::optional<ItemStack> wornOnce(const ItemStack& stack, std::int32_t damage, random::RandomSource& random) {
    const storage::StoredItemStack held{
        .id = stack.item.toString(), .count = stack.count, .components = stack.components};
    const std::optional<storage::StoredItemStack> after = item::itemWear::hurt(held, damage, random);
    if (!after.has_value()) {
        return std::nullopt;
    }
    ItemStack left = stack;
    left.count = after->count;
    left.components = after->components;
    return left;
}

[[nodiscard]] std::optional<ItemStack> minusOne(const ItemStack& stack) {
    if (stack.count <= 1) {
        return std::nullopt;
    }
    ItemStack left = stack;
    left.count = stack.count - 1;
    return left;
}

wire::common::Identifier entityTypeFor(const ItemStack& stack) {
    if (const wire::nbt::NbtCompound* data = stack.components.getCompound("minecraft:entity_data"); data != nullptr) {
        if (const auto id = wire::common::Identifier::parse(data->getString("id"));
            data->find("id") != nullptr && id.has_value()) {
            return *id;
        }
    }
    return stack.item;
}

bool inFront(const Shot& shot, const entity::ServerEntity& entity) {
    const double half = entity.width() / 2.0;
    return entity.x + half > shot.tx && entity.x - half < shot.tx + 1 && entity.y + entity.height() > shot.ty &&
           entity.y < shot.ty + 1 && entity.z + half > shot.tz && entity.z - half < shot.tz + 1;
}

void heard(WorldState& world, const std::string_view event, const std::int32_t x, const std::int32_t y,
           const std::int32_t z, const std::int64_t gameTime) {
    if (!world.hasSculkSensorNear(x, y, z, vibrations::kCalibratedRange)) {
        return;
    }
    vibrations::emit(world, event, static_cast<double>(x) + 0.5, static_cast<double>(y) + 0.5,
                     static_cast<double>(z) + 0.5, gameTime);
}

void throwOut(const Shot& shot, const ItemStack& stack) {
    WorldState& world = shot.context.world;
    random::RandomSource& random = shot.context.random;
    const auto [context, hooks, x, y, z, out, tx, ty, tz] = shot;
    const double centreX = x + 0.5 + (kDispenseReach * registry::stepX(out));
    const double centreZ = z + 0.5 + (kDispenseReach * registry::stepZ(out));
    double centreY = y + 0.5 + (kDispenseReach * registry::stepY(out));
    centreY -= out == BlockFace::Up || out == BlockFace::Down ? kVerticalDrop : kSidewaysDrop;
    const double push = (random.nextDouble() * kSpeedSpread) + kSpeedLow;
    const double spread = kSpreadPerAccuracy * kDefaultAccuracy;
    // The three rolls are in this order because vanilla's are, and a braced list is sequenced.
    world.spawnItem(DroppedItem{.entityId = nextEntityId(hooks),
                                .uuid = wire::common::Uuid::random(),
                                .item = stack.item,
                                .count = 1,
                                .x = centreX,
                                .y = centreY,
                                .z = centreZ,
                                .velocityX = random.triangle(registry::stepX(out) * push, spread),
                                .velocityY = random.triangle(kThrowLift, spread),
                                .velocityZ = random.triangle(registry::stepZ(out) * push, spread),
                                .components = stack.components});
}

} // namespace detail

namespace {

using detail::ItemStack;
using detail::Outcome;
using detail::Shot;
using registry::BlockFace;

/// parity: `DispenserBlock`'s four ticks of delay.
constexpr std::int32_t kDelay = 4;

[[nodiscard]] bool isDispenser(std::string_view path) { return path == "dispenser" || path == "dropper"; }

[[nodiscard]] std::optional<BlockFace> faceOf(std::string_view facing) {
    if (facing == "down") {
        return BlockFace::Down;
    }
    if (facing == "up") {
        return BlockFace::Up;
    }
    if (facing == "north") {
        return BlockFace::North;
    }
    if (facing == "south") {
        return BlockFace::South;
    }
    if (facing == "west") {
        return BlockFace::West;
    }
    return facing == "east" ? std::optional{BlockFace::East} : std::nullopt;
}

[[nodiscard]] std::optional<std::int32_t> containerSizeOf(const Hooks& hooks, std::string_view path) {
    return hooks.containerSize ? hooks.containerSize(path) : containers::sizeOf(path);
}

/// parity: `DispenserBlockEntity.getRandomSlot`.
[[nodiscard]] std::optional<std::size_t> randomFullSlot(const blockInventory::Slots& slots,
                                                        random::RandomSource& random) {
    std::optional<std::size_t> chosen;
    std::int32_t seen = 0;
    for (std::size_t slot = 0; slot < slots.size(); ++slot) {
        if (!slots[slot].has_value()) {
            continue;
        }
        ++seen;
        if (random.nextInt(seen) == 0) {
            chosen = slot;
        }
    }
    return chosen;
}

struct Target {
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
    std::int32_t size = 0;
    std::string path;
};

[[nodiscard]] std::optional<Target> containerInFront(WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z,
                                                     BlockFace out, const Hooks& hooks) {
    const Target target{.x = x + registry::stepX(out), .y = y + registry::stepY(out), .z = z + registry::stepZ(out)};
    const std::optional<std::int32_t> stateId = world.blockState(target.x, target.y, target.z);
    if (!stateId.has_value()) {
        return std::nullopt;
    }
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(*stateId);
    if (block == nullptr) {
        return std::nullopt;
    }
    const std::optional<std::int32_t> size = containerSizeOf(hooks, block->path());
    if (!size.has_value()) {
        return std::nullopt;
    }
    return Target{.x = target.x, .y = target.y, .z = target.z, .size = *size, .path = std::string{block->path()}};
}

[[nodiscard]] bool insertOne(WorldState& world, const Target& into, const ItemStack& stack, BlockFace from,
                             const Hooks& hooks) {
    world.unpackLoot(into.x, into.y, into.z);
    server::world::Chunk* chunk = world.chunkIfLoaded(into.x >> 4, into.z >> 4);
    server::world::ChunkBlockEntity* blockEntity =
        chunk == nullptr ? nullptr : chunk->blockEntityAt(into.x & 15, into.y, into.z & 15);
    if (blockEntity == nullptr) {
        return false;
    }
    blockInventory::Slots slots = blockInventory::readFor(into.path, blockEntity->data(), into.size);
    // parity: `DropperBlock.dispenseFrom` hands the stack to `HopperBlockEntity.addItem`.
    for (const std::int32_t slot : containers::slotsForFace(into.path, into.size, from)) {
        if (slot < 0 || static_cast<std::size_t>(slot) >= slots.size()) {
            continue;
        }
        std::optional<ItemStack>& there = slots[static_cast<std::size_t>(slot)];
        if (there.has_value() && (there->item != stack.item || there->components != stack.components ||
                                  there->count >= containers::maxStackFor(into.path, stack))) {
            continue;
        }
        if (!containers::acceptsThroughFace(into.path, slot, stack.item, !there.has_value())) {
            continue;
        }
        if (into.path == crafters::block().path() && !crafters::accepts(blockEntity->data(), slots, slot, stack)) {
            continue;
        }
        const bool wasEmpty = !there.has_value();
        if (there.has_value()) {
            there->count += 1;
        } else {
            there = ItemStack{.item = stack.item, .count = 1, .components = stack.components};
        }
        blockInventory::writeFor(into.path, blockEntity->data(), slots);
        // parity: `tryMoveInItem` reaches `setItem` only when the slot it lands in was empty.
        if (wasEmpty && slot == furnaces::kInputSlot) {
            furnaces::inputChanged(into.path, blockEntity->data(), hooks.recipeFor);
        }
        chunk->markDirty();
        redstoneComponents::scheduleComparatorsAround(world, {}, into.x, into.y, into.z, comparatorReading::of(world));
        return true;
    }
    return false;
}

/// parity: `DispenserBlockEntity.insertItem`, the first stack that has room and then the first empty slot.
[[nodiscard]] bool keep(blockInventory::Slots& slots, const ItemStack& stack) {
    for (std::optional<ItemStack>& there : slots) {
        if (there.has_value() && there->item == stack.item && there->components == stack.components &&
            there->count < containers::maxStackFor("dispenser", stack)) {
            ++there->count;
            return true;
        }
    }
    for (std::optional<ItemStack>& there : slots) {
        if (!there.has_value()) {
            there = stack;
            return true;
        }
    }
    return false;
}

[[nodiscard]] BlockEffect smoke(BlockFace out) {
    return blockEffect::Effect{.type = blockEffect::Effect::kDispenserSmoke, .data = static_cast<std::int32_t>(out)};
}

[[nodiscard]] BlockEffect click(std::int32_t type) { return blockEffect::Effect{.type = type, .data = 0}; }

/// parity: `InsertIntoContainerDispenseBehavior`.
[[nodiscard]] Outcome insert(const Shot& shot, const ItemStack& stack) {
    const std::optional<Target> into =
        containerInFront(shot.context.world, shot.x, shot.y, shot.z, shot.out, shot.hooks);
    if (!into.has_value()) {
        return {};
    }
    Outcome done;
    done.silent = true;
    done.status = insertOne(shot.context.world, *into, stack, registry::opposite(shot.out), shot.hooks)
                      ? Outcome::Status::Success
                      : Outcome::Status::Stop;
    done.left = detail::minusOne(stack);
    return done;
}

[[nodiscard]] Outcome act(const Shot& shot, const DispenseStep& step, const ItemStack& stack) {
    switch (step.type) {
    case DispenseType::DropItem:
        detail::throwOut(shot, stack);
        return detail::success(detail::minusOne(stack));
    case DispenseType::InsertIntoContainer:
        return insert(shot, stack);
    default:
        return detail::actOnBlock(shot, step, stack);
    }
}

} // namespace

const wire::common::Identifier& tickType() {
    static const wire::common::Identifier instance = wire::common::Identifier::vanilla("dispenser");
    return instance;
}

std::optional<BlockChange> onNeighbourChange(WorldState& world, std::string_view worldName, std::int32_t x,
                                             std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> stateId = world.blockState(x, y, z);
    if (!stateId.has_value()) {
        return std::nullopt;
    }
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(*stateId);
    if (block == nullptr || !isDispenser(block->path())) {
        return std::nullopt;
    }
    const bool triggered = detail::propertyOf(*stateId, "triggered") == "true";
    const bool signal = redstone::bestNeighbourSignal(world, worldName, x, y, z) > 0 ||
                        redstone::bestNeighbourSignal(world, worldName, x, y + 1, z) > 0;
    if (signal == triggered) {
        return std::nullopt;
    }
    if (signal) {
        world.scheduleBlockTick(x, y, z, *block, kDelay);
    }
    const std::optional<std::int32_t> turned =
        registry::blockStateDefinitions::stateIdOf(*block, {{"triggered", signal ? "true" : "false"}}, *stateId);
    if (!turned.has_value() || !world.setBlockState(x, y, z, *turned)) {
        return std::nullopt;
    }
    return BlockChange{.x = x, .y = y, .z = z, .stateId = *turned};
}

Result fire(const fluidFlow::Context& context, std::int32_t x, std::int32_t y, std::int32_t z, const Hooks& hooks) {
    Result result;
    WorldState& world = context.world;
    const std::optional<std::int32_t> stateId = world.blockState(x, y, z);
    if (!stateId.has_value()) {
        return result;
    }
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(*stateId);
    if (block == nullptr || !isDispenser(block->path())) {
        return result;
    }
    // parity: `DispenserBlockEntity.getRandomSlot` unpacks its own table first.
    world.unpackLoot(x, y, z);
    server::world::Chunk* chunk = world.chunkIfLoaded(x >> 4, z >> 4);
    server::world::ChunkBlockEntity* blockEntity = chunk == nullptr ? nullptr : chunk->blockEntityAt(x & 15, y, z & 15);
    if (blockEntity == nullptr) {
        return result;
    }
    blockInventory::Slots slots = blockInventory::read(blockEntity->data(), kSize);
    const std::optional<std::size_t> slot = randomFullSlot(slots, context.random);
    if (!slot.has_value()) {
        // parity: `DispenserBlock.dispenseFrom`, which clicks at nothing when it is empty. That.
        if (!hooks.failedEffect || hooks.failedEffect()) {
            result.effects.emplace_back(blockEffect::Effect{.type = blockEffect::Effect::kDispenserFail, .data = 0});
        }
        detail::heard(world, "block_activate", x, y, z, hooks.gameTime);
        return result;
    }
    const std::optional<BlockFace> out = faceOf(detail::propertyOf(*stateId, "facing"));
    if (!out.has_value()) {
        return result;
    }
    const ItemStack stack = *slots[*slot];
    if (hooks.preDispense && !hooks.preDispense(stack, static_cast<std::int32_t>(*slot))) {
        return result;
    }
    if (hooks.dispensing && !hooks.dispensing(stack, *out)) {
        result.effects.emplace_back(blockEffect::Effect{.type = blockEffect::Effect::kDispenserDispense, .data = 0});
        result.effects.emplace_back(
            blockEffect::Effect{.type = blockEffect::Effect::kDispenserSmoke, .data = static_cast<std::int32_t>(*out)});
        return result;
    }

    RealDispenseBehaviors fallback;
    RealDispenseBehaviors& behaviors = hooks.behaviors != nullptr ? *hooks.behaviors : fallback;
    // parity: `DropperBlock.getDispenseMethod`.
    const std::vector<DispenseStep> steps = block->path() == "dropper"
                                                ? behaviors.of(wire::common::Identifier::vanilla("dropper"))
                                                : behaviors.forStack(stack);
    const Shot shot{.context = context,
                    .hooks = hooks,
                    .x = x,
                    .y = y,
                    .z = z,
                    .out = *out,
                    .tx = x + registry::stepX(*out),
                    .ty = y + registry::stepY(*out),
                    .tz = z + registry::stepZ(*out)};
    Outcome outcome;
    for (const DispenseStep& step : steps) {
        outcome = act(shot, step, stack);
        if (outcome.status != Outcome::Status::Failure) {
            break;
        }
    }
    // parity: `DispenserBlock.dispenseFrom` marks the container whatever the behaviour answered.
    chunk->markDirty();
    if (outcome.status != Outcome::Status::Success) {
        if (!outcome.silent) {
            result.effects.push_back(click(blockEffect::Effect::kDispenserFail));
            result.effects.push_back(smoke(*out));
        }
        return result;
    }
    if (!outcome.silent) {
        result.effects.push_back(smoke(*out));
        if (outcome.sounds.empty()) {
            result.effects.push_back(click(blockEffect::Effect::kDispenserDispense));
        }
    }
    result.effects.insert(result.effects.end(), outcome.sounds.begin(), outcome.sounds.end());
    if (outcome.change.has_value()) {
        result.changes.push_back(*outcome.change);
    }
    slots[*slot] = outcome.left;
    if (outcome.remainder.has_value()) {
        if (!slots[*slot].has_value()) {
            slots[*slot] = outcome.remainder;
        } else if (!keep(slots, *outcome.remainder)) {
            detail::throwOut(shot, *outcome.remainder);
            result.effects.push_back(click(blockEffect::Effect::kDispenserDispense));
            result.effects.push_back(smoke(*out));
        }
    }
    blockInventory::write(blockEntity->data(), slots);
    redstoneComponents::scheduleComparatorsAround(world, {}, x, y, z, comparatorReading::of(world));
    result.fired = true;
    return result;
}

} // namespace basalt::server::runtime::world::dispensers
