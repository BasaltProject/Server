#include "DispenserSteps.hpp"

#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/BlockSupport.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/registry/Items.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/SulfurCubes.hpp>
#include <basalt/server/runtime/world/BlockEntityDefaults.hpp>
#include <basalt/server/runtime/world/BlockTransformers.hpp>
#include <basalt/server/runtime/world/BoneMeal.hpp>
#include <basalt/server/runtime/world/Buckets.hpp>
#include <basalt/server/runtime/world/DroppedItem.hpp>
#include <basalt/server/runtime/world/Fires.hpp>
#include <basalt/server/runtime/world/GameRules.hpp>
#include <basalt/server/runtime/world/MobBuckets.hpp>
#include <basalt/server/runtime/world/RealBlockTags.hpp>
#include <basalt/server/runtime/world/RespawnAnchors.hpp>
#include <basalt/server/runtime/world/Shulkers.hpp>

namespace basalt::server::runtime::world::dispensers::detail {
namespace {

/// parity: the `15` vanilla passes with `LevelEvent.PARTICLES_AND_SOUND_PLANT_GROWTH`.
constexpr std::int32_t kGrowthSparkles = 15;

/// parity: `BuiltInLootTables.HARVEST_BEEHIVE`.
constexpr std::int32_t kHoneycombs = 3;

/// parity: `BeehiveBlock.HONEY_LEVEL`'s full value.
constexpr std::int32_t kFullHive = 5;

/// parity: `EntityTypes.ITEM.getHeight() / 2` and `ItemEntity`'s own 0.2 upwards.
constexpr double kItemHalfHeight = 0.125;
constexpr double kPoppedUpwards = 0.2;

[[nodiscard]] wire::protocol::play::Direction directionOf(BlockFace face) {
    return static_cast<wire::protocol::play::Direction>(static_cast<std::uint8_t>(face));
}

[[nodiscard]] std::string_view nameOf(BlockFace face) {
    constexpr std::array<std::string_view, 6> kNames{"down", "up", "north", "south", "west", "east"};
    return kNames[static_cast<std::size_t>(face)];
}

/// parity: `CampfireBlock.canLight`.
[[nodiscard]] bool lightable(std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    if (block == nullptr) {
        return false;
    }
    const std::string_view path = block->path();
    const bool kind =
        path == "campfire" || path == "soul_campfire" || path.ends_with("candle") || path.ends_with("candle_cake");
    return kind && propertyOf(stateId, "lit") == "false" && propertyOf(stateId, "waterlogged") != "true";
}

[[nodiscard]] bool isTntBlock(std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    return block != nullptr && block->path() == "tnt";
}

[[nodiscard]] std::int32_t honeyOf(std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    if (block == nullptr || (block->path() != "beehive" && block->path() != "bee_nest")) {
        return -1;
    }
    const std::string level = propertyOf(stateId, "honey_level");
    return level.empty() ? -1 : std::stoi(level);
}

/// parity: `Block.popResource` with `BuiltInLootTables.HARVEST_BEEHIVE`.
void popHoneycombs(const fluidFlow::Context& context, std::int32_t x, std::int32_t y, std::int32_t z,
                   const Hooks& hooks) {
    if (!context.gameRules.get(gameRules::kBlockDrops)) {
        return;
    }
    const auto scatter = [&context] { return (context.random.nextDouble() * 0.5) - 0.25; };
    static_cast<void>(context.world.spawnItem(DroppedItem{.entityId = nextEntityId(hooks),
                                                          .uuid = wire::common::Uuid::random(),
                                                          .item = wire::common::Identifier::vanilla("honeycomb"),
                                                          .count = kHoneycombs,
                                                          .x = x + 0.5 + scatter(),
                                                          .y = y + 0.5 + scatter() - kItemHalfHeight,
                                                          .z = z + 0.5 + scatter(),
                                                          .velocityX = (context.random.nextDouble() * 0.2) - 0.1,
                                                          .velocityY = kPoppedUpwards,
                                                          .velocityZ = (context.random.nextDouble() * 0.2) - 0.1}));
}

[[nodiscard]] std::optional<std::int32_t> emptiedHive(const Shot& shot, std::int32_t target) {
    const std::optional<std::int32_t> emptied = registry::blockStateDefinitions::stateIdOf(
        *registry::blockStateDefinitions::blockOf(target), {{"honey_level", "0"}}, target);
    if (!emptied.has_value() || !shot.context.world.setBlockState(shot.tx, shot.ty, shot.tz, *emptied)) {
        return std::nullopt;
    }
    return emptied;
}

[[nodiscard]] BlockChange changeAt(const Shot& shot, std::int32_t stateId) {
    return BlockChange{.x = shot.tx, .y = shot.ty, .z = shot.tz, .stateId = stateId};
}

/// parity: `PotionContents.createItemStack(Items.POTION, Potions.WATER)`.
[[nodiscard]] ItemStack waterBottle() {
    wire::nbt::NbtCompound contents;
    contents.putString("potion", "minecraft:water");
    wire::nbt::NbtCompound components;
    components.set("minecraft:potion_contents", wire::nbt::NbtTag::ofCompound(std::move(contents)));
    return ItemStack{
        .item = wire::common::Identifier::vanilla("potion"), .count = 1, .components = std::move(components)};
}

[[nodiscard]] Outcome convertToMud(const Shot& shot, const ItemStack& stack) {
    const wire::nbt::NbtCompound* contents = stack.components.getCompound("minecraft:potion_contents");
    const std::optional<std::int32_t> target = shot.context.world.blockState(shot.tx, shot.ty, shot.tz);
    const wire::common::Identifier* block =
        target.has_value() ? registry::blockStateDefinitions::blockOf(*target) : nullptr;
    const registry::BlockState* mud = registry::blocks::named("mud");
    if (contents == nullptr || contents->getString("potion") != "minecraft:water" || block == nullptr ||
        !shot.hooks.convertsToMud || !shot.hooks.convertsToMud(*block) || mud == nullptr ||
        !shot.context.world.setBlockState(shot.tx, shot.ty, shot.tz, mud->stateId)) {
        return {};
    }
    heard(shot.context.world, "fluid_place", shot.x, shot.y, shot.z, shot.hooks.gameTime);
    Outcome done = success(minusOne(stack), changeAt(shot, mud->stateId));
    done.remainder = ItemStack{.item = wire::common::Identifier::vanilla("glass_bottle"), .count = 1};
    return done;
}

[[nodiscard]] Outcome fillBottle(const Shot& shot, const ItemStack& stack) {
    const std::optional<std::int32_t> target = shot.context.world.blockState(shot.tx, shot.ty, shot.tz);
    std::optional<ItemStack> filled;
    std::optional<BlockChange> change;
    if (target.has_value() && honeyOf(*target) >= kFullHive) {
        if (const std::optional<std::int32_t> emptied = emptiedHive(shot, *target); emptied.has_value()) {
            filled = ItemStack{.item = wire::common::Identifier::vanilla("honey_bottle"), .count = 1};
            change = changeAt(shot, *emptied);
            if (shot.hooks.releaseHive) {
                shot.hooks.releaseHive(shot.tx, shot.ty, shot.tz, *target);
            }
        }
    } else if (target.has_value() && registry::blockSupport::holdsWater(*target)) {
        filled = waterBottle();
    }
    if (!filled.has_value()) {
        return {};
    }
    heard(shot.context.world, "fluid_pickup", shot.x, shot.y, shot.z, shot.hooks.gameTime);
    Outcome done = success(minusOne(stack), change);
    done.remainder = std::move(filled);
    done.sounds.emplace_back(blockEffect::Sound{.name = "item.bottle.fill"});
    return done;
}

[[nodiscard]] Outcome useBucket(const Shot& shot, const wire::common::Identifier& item, const ItemStack& stack,
                                std::string_view event) {
    const std::optional<buckets::Result> result =
        buckets::useOn(shot.context, item, shot.tx, shot.ty, shot.tz, directionOf(shot.out), false);
    if (!result.has_value() || !result->replacement.has_value()) {
        return {};
    }
    heard(shot.context.world, event, shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
    Outcome done = success(minusOne(stack));
    done.remainder = ItemStack{.item = *result->replacement, .count = 1};
    return done;
}

[[nodiscard]] Outcome emptyBucket(const Shot& shot, const ItemStack& stack) {
    if (stack.item.path() == "bucket" || mobBuckets::ofItem(stack.item) != nullptr) {
        return {};
    }
    if (stack.item.path() == "powder_snow_bucket") {
        const std::optional<std::int32_t> target = shot.context.world.blockState(shot.tx, shot.ty, shot.tz);
        const registry::BlockState* snow = registry::blocks::named("powder_snow");
        if (!target.has_value() || !registry::blocks::isAir(*target) || snow == nullptr ||
            !shot.context.world.setBlockState(shot.tx, shot.ty, shot.tz, snow->stateId)) {
            return {};
        }
        heard(shot.context.world, "fluid_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
        Outcome done = success(minusOne(stack), changeAt(shot, snow->stateId));
        done.remainder = ItemStack{.item = buckets::emptyBucket(), .count = 1};
        return done;
    }
    return buckets::isBucket(stack.item) ? useBucket(shot, stack.item, stack, "fluid_place") : Outcome{};
}

[[nodiscard]] Outcome ignite(const Shot& shot, const ItemStack& stack) {
    WorldState& world = shot.context.world;
    const auto lit = [&shot, &stack](std::optional<BlockChange> change) {
        Outcome done = success(wornOnce(stack, 1, shot.context.random), std::move(change));
        done.sounds.emplace_back(blockEffect::Sound{.name = "item.flintandsteel.use",
                                                    .pitch = (shot.context.random.nextFloat() * 0.4F) + 0.8F});
        return done;
    };
    for (entity::ServerEntity* cube : world.entities()) {
        if (!cube->removed && entity::sulfurCubes::isSulfurCube(*cube) && inFront(shot, *cube) &&
            entity::sulfurCubes::canExplode(*cube) && shot.hooks.sulfurCube && shot.hooks.sulfurCube(*cube, stack)) {
            return lit(std::nullopt);
        }
    }
    const std::optional<std::int32_t> target = world.blockState(shot.tx, shot.ty, shot.tz);
    if (!target.has_value()) {
        return {};
    }
    if (fires::ignite(world, shot.tx, shot.ty, shot.tz, shot.context.random)) {
        heard(world, "block_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
        return lit(changeAt(shot, world.blockState(shot.tx, shot.ty, shot.tz).value_or(0)));
    }
    if (lightable(*target)) {
        const std::optional<std::int32_t> burning = registry::blockStateDefinitions::stateIdOf(
            *registry::blockStateDefinitions::blockOf(*target), {{"lit", "true"}}, *target);
        if (!burning.has_value() || !world.setBlockState(shot.tx, shot.ty, shot.tz, *burning)) {
            return {};
        }
        heard(world, "block_change", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
        return lit(changeAt(shot, *burning));
    }
    if (isTntBlock(*target) && shot.context.gameRules.get(gameRules::kTntExplodes) &&
        world.tntMayPrime(shot.tx, shot.ty, shot.tz, "dispenser")) {
        world.primeTnt(shot.tx, shot.ty, shot.tz, "prime_fuse");
        static_cast<void>(world.setBlockState(shot.tx, shot.ty, shot.tz, registry::blocks::air().stateId));
        return lit(changeAt(shot, registry::blocks::air().stateId));
    }
    return {};
}

/// parity: `ShulkerBoxDispenseBehavior` over `BlockItem.place`.
[[nodiscard]] Outcome placeBlock(const Shot& shot, const ItemStack& stack) {
    WorldState& world = shot.context.world;
    const std::optional<std::int32_t> target = world.blockState(shot.tx, shot.ty, shot.tz);
    const registry::BlockState* block = registry::blocks::named(stack.item.path());
    if (!target.has_value() || block == nullptr || !registry::blockShapes::isReplaceable(*target)) {
        return {};
    }
    const std::optional<std::int32_t> below = world.blockState(shot.tx, shot.ty - 1, shot.tz);
    const BlockFace face = below.has_value() && registry::blocks::isAir(*below) ? shot.out : BlockFace::Up;
    const bool shulker = shulkers::isShulkerBox(stack.item.path());
    const std::optional<std::int32_t> placed =
        shulker ? registry::blockStateDefinitions::stateIdOf(stack.item, {{"facing", std::string{nameOf(face)}}},
                                                             block->stateId)
                : std::optional{block->stateId};
    if (!placed.has_value() || !world.setBlockState(shot.tx, shot.ty, shot.tz, *placed)) {
        return {};
    }
    // parity: `Level.setBlock` gives the box its block entity.
    if (server::world::Chunk* chunk = world.chunkIfLoaded(shot.tx >> 4, shot.tz >> 4); shulker && chunk != nullptr) {
        wire::nbt::NbtCompound data = blockEntityDefaults::of(stack.item, *placed);
        if (const wire::nbt::NbtCompound* carried = stack.components.getCompound(shulkers::kContainer);
            carried != nullptr) {
            shulkers::restore(data, *carried);
        }
        chunk->setBlockEntity(
            server::world::ChunkBlockEntity{shot.tx & 15, shot.ty, shot.tz & 15, stack.item, std::move(data)});
        chunk->markDirty();
    }
    heard(world, "block_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
    return success(minusOne(stack), changeAt(shot, *placed));
}

/// parity: `SpawnGolemFromCarvedPumpkinDispenseBehavior`.
[[nodiscard]] Outcome spawnGolem(const Shot& shot, const ItemStack& stack) {
    const std::optional<std::int32_t> front = shot.context.world.blockState(shot.tx, shot.ty, shot.tz);
    if (!front.has_value() || !registry::blocks::isAir(*front) ||
        !golemPatterns::canComplete(shot.context.world, shot.tx, shot.ty, shot.tz, shot.hooks.isCopper)) {
        return {};
    }
    const registry::BlockState* pumpkin = registry::blocks::named("carved_pumpkin");
    if (pumpkin == nullptr || !shot.context.world.setBlockState(shot.tx, shot.ty, shot.tz, pumpkin->stateId)) {
        return {};
    }
    heard(shot.context.world, "block_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
    return success(minusOne(stack), BlockChange{.x = shot.tx, .y = shot.ty, .z = shot.tz, .stateId = pumpkin->stateId});
}

/// parity: `RotationSegment.convertToSegment(Direction)`.
[[nodiscard]] std::int32_t rotationOf(registry::BlockFace face) {
    switch (face) {
    case registry::BlockFace::East:
        return 4;
    case registry::BlockFace::South:
        return 8;
    case registry::BlockFace::West:
        return 12;
    default:
        return 0;
    }
}

/// parity: `SpawnWitherFromWitherSkeletonSkullDispenseBehavior`.
[[nodiscard]] Outcome spawnWither(const Shot& shot, const ItemStack& stack) {
    const std::optional<std::int32_t> front = shot.context.world.blockState(shot.tx, shot.ty, shot.tz);
    if (!front.has_value() || !registry::blocks::isAir(*front) ||
        !witherPatterns::canComplete(shot.context.world, shot.tx, shot.ty, shot.tz, shot.hooks.isWitherBase)) {
        return {};
    }
    const std::optional<std::int32_t> placed = registry::blockStateDefinitions::stateIdOf(
        stack.item, {{"rotation", std::to_string(rotationOf(shot.out))}}, std::nullopt);
    if (!placed.has_value() || !shot.context.world.setBlockState(shot.tx, shot.ty, shot.tz, *placed)) {
        return {};
    }
    // parity: `Level.setBlock` gives the skull its own block entity.
    if (server::world::Chunk* chunk = shot.context.world.chunkIfLoaded(shot.tx >> 4, shot.tz >> 4); chunk != nullptr) {
        chunk->setBlockEntity(server::world::ChunkBlockEntity{shot.tx & 15, shot.ty, shot.tz & 15, stack.item,
                                                              blockEntityDefaults::of(stack.item, *placed)});
        chunk->markDirty();
    }
    heard(shot.context.world, "block_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
    if (shot.hooks.skullPlaced) {
        shot.hooks.skullPlaced(shot.tx, shot.ty, shot.tz);
    }
    return success(minusOne(stack), BlockChange{.x = shot.tx, .y = shot.ty, .z = shot.tz, .stateId = *placed});
}

/// parity: `ShearDispenseBehavior`.
[[nodiscard]] Outcome shear(const Shot& shot, const ItemStack& stack) {
    const std::optional<std::int32_t> target = shot.context.world.blockState(shot.tx, shot.ty, shot.tz);
    if (target.has_value() && honeyOf(*target) >= kFullHive) {
        if (const std::optional<std::int32_t> emptied = emptiedHive(shot, *target); emptied.has_value()) {
            popHoneycombs(shot.context, shot.tx, shot.ty, shot.tz, shot.hooks);
            heard(shot.context.world, "shear", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
            if (shot.hooks.releaseHive) {
                shot.hooks.releaseHive(shot.tx, shot.ty, shot.tz, *target);
            }
            return success(wornOnce(stack, 1, shot.context.random), changeAt(shot, *emptied));
        }
    }
    if (shot.hooks.shearEntity && shot.hooks.shearEntity(shot.tx, shot.ty, shot.tz, stack)) {
        return success(wornOnce(stack, 1, shot.context.random));
    }
    return {};
}

/// parity: `TransformBlockDispenseBehavior`.
[[nodiscard]] Outcome transform(const Shot& shot, const DispenseStep& step, const ItemStack& stack) {
    if (shot.hooks.transformers == nullptr || !step.transformer.has_value()) {
        return {};
    }
    const RealBlockTransformers::Tagged tagged = [&shot](std::string_view tag, const wire::common::Identifier& block) {
        return shot.context.blockTags != nullptr && realBlockTags::contains(*shot.context.blockTags, tag, block);
    };
    const auto face = directionOf(registry::opposite(shot.out));
    for (const RealBlockTransformers::Transform& each : shot.hooks.transformers->of(*step.transformer)) {
        if (std::ranges::find(each.disallowedFaces, face) != each.disallowedFaces.end()) {
            continue;
        }
        const std::optional<std::int32_t> turned =
            RealBlockTransformers::stateFor(each, shot.context.world, shot.tx, shot.ty, shot.tz, tagged);
        if (!turned.has_value() || !shot.context.world.setBlockState(shot.tx, shot.ty, shot.tz, *turned)) {
            continue;
        }
        BlockChange change = changeAt(shot, *turned);
        if (each.particle == RealBlockTransformers::Particle::WaxOn) {
            change.effects.emplace_back(blockEffect::Effect{.type = blockEffect::Effect::kWaxOn, .data = 0});
        }
        if (!each.sound.empty()) {
            const std::string_view sound{each.sound};
            change.effects.emplace_back(
                blockEffect::Sound{.name = std::string{sound.starts_with("minecraft:") ? sound.substr(10) : sound}});
        }
        if (registry::itemStacking::maxStackSize(stack.item, stack.components) > 1) {
            return success(each.consumeOnUse ? minusOne(stack) : std::optional{stack}, change);
        }
        return success(wornOnce(stack, each.itemDamagePerUse, shot.context.random), change);
    }
    return {};
}

} // namespace

Outcome actOnBlock(const Shot& shot, const DispenseStep& step, const ItemStack& stack) {
    WorldState& world = shot.context.world;
    switch (step.type) {
    case DispenseType::ConvertToMud:
        return convertToMud(shot, stack);
    case DispenseType::FillBottle:
        return fillBottle(shot, stack);
    case DispenseType::FillBucket:
        return useBucket(shot, buckets::emptyBucket(), stack, "fluid_pickup");
    case DispenseType::EmptyBucket:
        return mobBuckets::ofItem(stack.item) != nullptr ? actOnEntity(shot, step, stack) : emptyBucket(shot, stack);
    case DispenseType::Ignite:
        return ignite(shot, stack);
    case DispenseType::PlaceBlock:
        return placeBlock(shot, stack);
    case DispenseType::SpawnGolem:
        return spawnGolem(shot, stack);
    case DispenseType::SpawnWither:
        return spawnWither(shot, stack);
    case DispenseType::Shear:
        return shear(shot, stack);
    case DispenseType::TransformBlock:
        return transform(shot, step, stack);
    case DispenseType::SpawnTnt: {
        if (!shot.context.gameRules.get(gameRules::kTntExplodes)) {
            return {};
        }
        world.primeTnt(shot.tx, shot.ty, shot.tz, "entity_place");
        Outcome done = success(minusOne(stack));
        done.silent = true;
        done.sounds.emplace_back(blockEffect::Sound{.name = "entity.tnt.primed"});
        return done;
    }
    case DispenseType::GrowPlant: {
        const std::optional<std::int32_t> target = world.blockState(shot.tx, shot.ty, shot.tz);
        if (!target.has_value() || !boneMeal::grows(world, *target)) {
            return {};
        }
        std::optional<BlockChange> grown = boneMeal::apply(world, shot.tx, shot.ty, shot.tz, shot.context.random);
        if (grown.has_value()) {
            grown->effects.emplace_back(
                blockEffect::Effect{.type = blockEffect::Effect::kPlantGrowth, .data = kGrowthSparkles});
        }
        return success(minusOne(stack), grown);
    }
    case DispenseType::ChargeRespawnAnchor: {
        const std::optional<std::int32_t> target = world.blockState(shot.tx, shot.ty, shot.tz);
        if (!target.has_value() || !respawnAnchors::isAnchor(*target)) {
            return {};
        }
        const std::optional<BlockChange> charged = respawnAnchors::charge(world, shot.tx, shot.ty, shot.tz);
        if (!charged.has_value()) {
            return Outcome{.status = Outcome::Status::Stop};
        }
        heard(world, "block_change", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
        return success(minusOne(stack), charged);
    }
    default:
        return actOnEntity(shot, step, stack);
    }
}

} // namespace basalt::server::runtime::world::dispensers::detail
