#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/registry/World.hpp>
#include <basalt/server/runtime/BlockChangeBroadcaster.hpp>
#include <basalt/server/runtime/RaidSystem.hpp>
#include <basalt/server/runtime/command/CommandEnvironment.hpp>
#include <basalt/server/runtime/entity/Raids.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/plugins/ServerWorldEnv.hpp>
#include <basalt/server/runtime/world/ChunkGenerationQueue.hpp>
#include <basalt/server/runtime/world/FluidCurrents.hpp>
#include <basalt/server/runtime/world/GrowthSupport.hpp>
#include <basalt/server/runtime/world/Lightning.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/SaplingGrowth.hpp>
#include <basalt/server/runtime/world/Vibrations.hpp>
#include <basalt/server/runtime/world/poi/PoiManager.hpp>
#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/terrain/ProtoRegion.hpp>
#include <basalt/server/world/terrain/decoration/PlacedFeatures.hpp>
#include <basalt/wire/common/json/Json.hpp>
#include <basalt/wire/nbt/NbtIO.hpp>
#include <basalt/wire/protocol/play/WorldPackets.hpp>
#include <basalt/wire/text/ComponentJson.hpp>

#include <algorithm>
#include <array>
#include <bit>

namespace basalt::server::runtime::plugins {
namespace {

constexpr float kMinClockRate = 1.0E-5F;
constexpr float kMaxClockRate = 1000.0F;

namespace reg = server::registry;

using server::plugins::PluginFluid;
using server::plugins::PluginPoi;
using server::plugins::PluginRaid;
using server::plugins::PluginSpawnTunables;
using server::plugins::PluginStructureStart;
using wire::common::Identifier;

[[nodiscard]] std::array<std::int32_t, 6> boxOf(const server::world::structure::StructureBoundingBox& box) {
    return {box.minX, box.minY, box.minZ, box.maxX, box.maxY, box.maxZ};
}

[[nodiscard]] std::string_view statusName(const entity::RaidStatus status) {
    switch (status) {
    case entity::RaidStatus::Victory:
        return "victory";
    case entity::RaidStatus::Loss:
        return "loss";
    case entity::RaidStatus::Stopped:
        return "stopped";
    case entity::RaidStatus::Ongoing:
        break;
    }
    return "ongoing";
}

} // namespace

std::vector<PluginStructureStart> ServerWorldEnv::structureStarts(const std::int32_t chunkX,
                                                                  const std::int32_t chunkZ) {
    std::vector<PluginStructureStart> out;
    const server::world::Chunk* chunk = world_->state().chunkIfLoaded(chunkX, chunkZ);
    if (chunk == nullptr) {
        return out;
    }
    for (const server::world::structure::StructureStartRecord& start : chunk->structures().starts()) {
        PluginStructureStart made{.structure = start.structure,
                                  .chunkX = start.chunkX,
                                  .chunkZ = start.chunkZ,
                                  .bounds = boxOf(start.fullBounds)};
        for (const server::world::structure::StructureBoundingBox& piece : start.pieces) {
            made.pieces.push_back(boxOf(piece));
        }
        out.push_back(std::move(made));
    }
    return out;
}

std::vector<PluginRaid> ServerWorldEnv::raids() {
    std::vector<PluginRaid> out;
    RaidSystem::raidsIn(*world_).forEachInTickOrder([&out](const std::int32_t id, entity::Raid& raid) {
        PluginRaid made{.id = id,
                        .started = raid.started,
                        .ticksActive = raid.ticksActive,
                        .omenLevel = raid.raidOmenLevel,
                        .center = raid.center,
                        .status = std::string{statusName(raid.status)},
                        .groupsSpawned = raid.groupsSpawned,
                        .totalGroups = raid.numGroups,
                        .totalHealth = raid.totalHealth,
                        .barTitle = wire::common::writeJson(wire::text::componentJson::serialize(raid.barName)),
                        .barColor = raid.barColor,
                        .barStyle = raid.barStyle,
                        .barFlags = raid.barFlags,
                        .barProgress = raid.barProgress,
                        .barVisible = raid.barVisible,
                        .barPlayers = std::vector<std::int32_t>(raid.barPlayers.begin(), raid.barPlayers.end())};
        for (const wire::common::Uuid& hero : raid.heroes) {
            made.heroes.push_back(hero.toString());
        }
        for (const auto& [wave, ids] : raid.groups) {
            made.raiders.insert(made.raiders.end(), ids.begin(), ids.end());
        }
        made.leaders.assign(raid.leaders.begin(), raid.leaders.end());
        out.push_back(std::move(made));
        return true;
    });
    return out;
}

bool ServerWorldEnv::raidBar(const std::int32_t id, const std::string_view action, const std::string_view text,
                             const std::int32_t value) {
    return hooks_->raidBar && hooks_->raidBar(*world_, id, action, text, value);
}

server::plugins::PluginClock ServerWorldEnv::clock() {
    const world::WorldClock& clock = world_->clock();
    server::plugins::PluginClock out{.totalTicks = clock.totalTicks(), .rate = clock.rate(), .paused = clock.paused()};
    for (const auto& [name, ticks] : world::WorldClock::timeMarkers()) {
        out.markers.emplace_back(std::string{name}, ticks);
    }
    return out;
}

bool ServerWorldEnv::setClockRate(const float rate) {
    if (!(rate >= kMinClockRate && rate <= kMaxClockRate)) {
        return false;
    }
    world_->clock().setRate(rate);
    if (hooks_->environment) {
        hooks_->environment().syncTime(*world_);
    }
    return true;
}

std::int32_t ServerWorldEnv::moveToTimeMarker(const std::string_view marker) {
    const std::optional<std::int32_t> ticks = world::WorldClock::markerTicks(marker);
    if (!ticks.has_value()) {
        return 0;
    }
    const std::int64_t target = world::WorldClock::timeOfNextMarker(world_->clock().totalTicks(), *ticks);
    const bool moved = target != world_->clock().totalTicks();
    world_->clock().setTotalTicks(target);
    if (hooks_->environment) {
        hooks_->environment().syncTime(*world_);
    }
    return moved ? 2 : 1;
}

std::int32_t ServerWorldEnv::raidControl(const std::int32_t id, const std::string_view action,
                                         const std::array<std::int32_t, 4>& arguments, const std::int32_t value) {
    return hooks_->raidControl ? hooks_->raidControl(*world_, id, action, arguments, value) : -1;
}

std::optional<std::vector<std::uint8_t>> ServerWorldEnv::raidValues(const std::int32_t id) {
    const entity::Raid* raid = RaidSystem::raidsIn(*world_).get(id);
    if (raid == nullptr) {
        return std::nullopt;
    }
    return wire::nbt::nbtIO::write(wire::nbt::NbtTag::ofCompound(raid->values));
}

bool ServerWorldEnv::setRaidValues(const std::int32_t id, const std::span<const std::uint8_t> nbt) {
    entity::Raid* raid = RaidSystem::raidsIn(*world_).get(id);
    const auto parsed = wire::nbt::nbtIO::read(nbt);
    const wire::nbt::NbtCompound* given = parsed.has_value() ? parsed->tag.get<wire::nbt::NbtCompound>() : nullptr;
    if (raid == nullptr || given == nullptr) {
        return false;
    }
    raid->values = *given;
    return true;
}

bool ServerWorldEnv::setRaid(const std::int32_t id, const std::int32_t omenLevel, const std::int32_t totalGroups) {
    entity::Raid* raid = RaidSystem::raidsIn(*world_).get(id);
    if (raid == nullptr) {
        return false;
    }
    raid->raidOmenLevel = std::clamp(omenLevel, 0, entity::Raid::kMaxOmenLevel);
    raid->numGroups = std::max(totalGroups, 0);
    RaidSystem::raidsIn(*world_).dirty = true;
    return true;
}

PluginFluid ServerWorldEnv::fluidAt(const std::int32_t x, const std::int32_t y, const std::int32_t z) {
    PluginFluid out;
    const std::optional<std::int32_t> state = world_->state().blockState(x, y, z);
    const Identifier* block = state.has_value() ? reg::blockStateDefinitions::blockOf(*state) : nullptr;
    if (block == nullptr) {
        return out;
    }
    const std::map<std::string, std::string> properties = reg::blockStateDefinitions::propertiesOf(*state);
    if (block->path() == "water" || block->path() == "lava") {
        const auto found = properties.find("level");
        const std::int32_t raw = found == properties.end() ? 0 : std::atoi(found->second.c_str());
        out.fluid = std::string{block->path()};
        out.source = raw == 0;
        out.falling = raw >= 8;
        out.level = raw == 0 || raw >= 8 ? 8 : 8 - raw;
        return out;
    }
    if (const auto logged = properties.find("waterlogged"); logged != properties.end() && logged->second == "true") {
        out = PluginFluid{.fluid = "water", .source = true, .level = 8, .falling = false};
    }
    return out;
}

std::array<double, 3> ServerWorldEnv::fluidFlow(const std::int32_t x, const std::int32_t y, const std::int32_t z) {
    world::WorldState& state = world_->state();
    const std::optional<std::int32_t> here = state.blockState(x, y, z);
    if (!here.has_value()) {
        return {};
    }
    const world::fluidCurrents::BlockAt blockAt = [&state](std::int32_t bx, std::int32_t by, std::int32_t bz) {
        return state.blockState(bx, by, bz);
    };
    return world::fluidCurrents::flowAt(blockAt, x, y, z, *here, hooks_ != nullptr ? hooks_->blockTags : nullptr);
}

std::optional<std::array<std::int32_t, 3>> ServerWorldEnv::lightningTarget(const std::int32_t x, const std::int32_t z) {
    return world::lightning::targetFor(world_->state(), x, z);
}

void ServerWorldEnv::gameEvent(const std::string_view event, const double x, const double y, const double z,
                               const std::string_view source) {
    world::vibrations::Source who;
    if (!source.empty()) {
        who.entity = wire::common::Uuid::parse(std::string{source});
    }
    constexpr std::string_view kVanillaPrefix = "minecraft:";
    world::vibrations::emit(world_->state(),
                            event.starts_with(kVanillaPrefix) ? event.substr(kVanillaPrefix.size()) : event, x, y, z,
                            world_->gameTime(), who);
}

bool ServerWorldEnv::growTree(const std::int32_t x, const std::int32_t y, const std::int32_t z,
                              const std::string_view sapling) {
    const std::optional<std::int32_t> sapState =
        reg::blockStateDefinitions::stateIdOf(Identifier::vanilla(std::string{sapling}), {{"stage", "1"}});
    const std::optional<std::int32_t> was = world_->state().blockState(x, y, z);
    if (!sapState.has_value() || !was.has_value() || !world::saplingGrowth::isSapling(*sapState)) {
        return false;
    }
    if (!world_->state().setBlockState(x, y, z, *sapState)) {
        return false;
    }
    random::RandomSource random = random::RandomSource::legacy(world_->gameTime() ^ (x * 31 + z));
    const std::vector<world::BlockChange> changes =
        world::saplingGrowth::advance(world_->state(), x, y, z, *sapState, random);
    if (changes.empty()) {
        static_cast<void>(world_->state().setBlockState(x, y, z, *was));
        return false;
    }
    if (BlockChangeBroadcaster* blocks = hooks_->blocks ? hooks_->blocks() : nullptr; blocks != nullptr) {
        for (const world::BlockChange& change : changes) {
            blocks->announceBlock(watchers(), change);
        }
    }
    return true;
}

std::optional<std::vector<server::plugins::PluginPlacedBlock>>
ServerWorldEnv::placeTree(const std::string_view tree, const std::int32_t x, const std::int32_t y, const std::int32_t z,
                          const bool apply) {
    random::RandomSource random =
        random::RandomSource::legacy(world_->gameTime() ^ (static_cast<std::int64_t>(x) * 31 + z) ^ y);
    const std::optional<std::vector<world::saplingGrowth::PlannedBlock>> planned =
        world::saplingGrowth::planTree(world_->state(), x, y, z, tree, random);
    if (!planned.has_value()) {
        return std::nullopt;
    }
    std::vector<server::plugins::PluginPlacedBlock> out;
    std::vector<world::BlockChange> changes;
    for (const world::saplingGrowth::PlannedBlock& block : *planned) {
        out.push_back({block.x, block.y, block.z, block.before, block.after});
        if (apply) {
            world::growthSupport::set(world_->state(), block.x, block.y, block.z, block.after, changes);
        }
    }
    if (BlockChangeBroadcaster* blocks = hooks_->blocks ? hooks_->blocks() : nullptr; blocks != nullptr) {
        for (const world::BlockChange& change : changes) {
            blocks->announceBlock(watchers(), change);
        }
    }
    return out;
}

std::optional<std::vector<server::plugins::PluginPlacedBlock>>
ServerWorldEnv::placeFeature(const std::string_view feature, const std::int32_t x, const std::int32_t y,
                             const std::int32_t z, const std::int64_t seed, const bool apply) {
    namespace decoration = server::world::terrain::decoration;
    const std::string text =
        feature.find(':') == std::string_view::npos ? "minecraft:" + std::string{feature} : std::string{feature};
    const auto id = wire::common::Identifier::parse(text);
    if (!id.has_value()) {
        return std::nullopt;
    }
    const decoration::placedFeatures::Placement* placement = decoration::placedFeatures::find(*id);
    const decoration::placedFeatures::ContextualPlacement* contextual = decoration::placedFeatures::contextual(*id);
    if (placement == nullptr && contextual == nullptr) {
        return std::nullopt;
    }
    server::world::Chunk& chunk = world_->state().getOrGenerateChunk(x >> 4, z >> 4);
    random::RandomSource random = random::RandomSource::worldgen(random::RandomSource::xoroshiro(seed));
    std::array<server::world::Chunk*, 9> around{};
    for (std::int32_t dx = -1; dx <= 1; ++dx) {
        for (std::int32_t dz = -1; dz <= 1; ++dz) {
            around[static_cast<std::size_t>(((dx + 1) * 3) + dz + 1)] =
                world_->state().chunkIfLoaded((x >> 4) + dx, (z >> 4) + dz);
        }
    }
    server::world::terrain::ProtoRegion region{x >> 4, z >> 4, around};
    const server::world::Chunk::RegionScope regionScope{chunk, region};
    std::vector<server::plugins::PluginPlacedBlock> out;
    std::vector<world::BlockChange> changes;
    {
        const server::world::Chunk::BlockWriteObserverScope observing{
            chunk, [&](const std::int32_t localX, const std::int32_t blockY, const std::int32_t localZ,
                       const std::int32_t before, const std::int32_t after) {
                if (before == after) {
                    return;
                }
                const std::int32_t worldX = chunk.chunkX() * 16 + localX;
                const std::int32_t worldZ = chunk.chunkZ() * 16 + localZ;
                out.push_back({worldX, blockY, worldZ, before, after});
                changes.push_back(world::BlockChange{.x = worldX, .y = blockY, .z = worldZ, .stateId = after});
            }};
        if (placement != nullptr) {
            (*placement)(chunk, random, x, y, z);
        } else {
            const decoration::placedFeatures::FeatureContext built{
                .seed = world_->metadata().seed,
                .surface = world_->surfaceEnvironment(),
                .blockStateAt = [this](std::int32_t bx, std::int32_t by, std::int32_t bz) {
                    return static_cast<std::int32_t>(
                        world_->state().blockState(bx, by, bz).value_or(server::registry::blocks::air().stateId));
                }};
            (*contextual)(chunk, random, x, y, z, built);
        }
    }
    if (!apply) {
        std::vector<world::BlockChange> undone;
        for (auto written = out.rbegin(); written != out.rend(); ++written) {
            world::growthSupport::set(world_->state(), written->x, written->y, written->z, written->before, undone);
        }
        return out;
    }
    if (BlockChangeBroadcaster* blocks = hooks_->blocks ? hooks_->blocks() : nullptr; blocks != nullptr) {
        for (const world::BlockChange& change : changes) {
            blocks->announceBlock(watchers(), change);
        }
    }
    return out;
}

std::vector<std::string> ServerWorldEnv::featureIds() {
    std::vector<std::string> out;
    for (const wire::common::Identifier& id : server::world::terrain::decoration::placedFeatures::ids()) {
        out.push_back(id.toString());
    }
    return out;
}

bool ServerWorldEnv::randomTick(const std::int32_t x, const std::int32_t y, const std::int32_t z) {
    return hooks_->randomTick && hooks_->randomTick(*world_, x, y, z);
}

std::int32_t ServerWorldEnv::tickableBlockEntityCount() {
    // parity: the block entity types whose block hands out a server-side ticker.
    static constexpr std::array<std::string_view, 24> kTicking{"furnace",        "blast_furnace",
                                                               "smoker",         "brewing_stand",
                                                               "hopper",         "beacon",
                                                               "bell",           "campfire",
                                                               "conduit",        "end_gateway",
                                                               "jukebox",        "mob_spawner",
                                                               "trial_spawner",  "vault",
                                                               "crafter",        "creaking_heart",
                                                               "sculk_sensor",   "calibrated_sculk_sensor",
                                                               "sculk_catalyst", "sculk_shrieker",
                                                               "shulker_box",    "daylight_detector",
                                                               "beehive",        "sign"};
    std::int32_t total = 0;
    for (const server::world::Chunk* chunk : world_->state().chunks()) {
        for (const server::world::ChunkBlockEntity& entity : chunk->blockEntities()) {
            const std::string_view path = entity.type().path();
            total += std::ranges::find(kTicking, path) != kTicking.end() || path.ends_with("_sign") ? 1 : 0;
        }
    }
    return total;
}

std::vector<PluginPoi> ServerWorldEnv::pointsOfInterest(const std::vector<std::string>& types, const std::int32_t x,
                                                        const std::int32_t y, const std::int32_t z,
                                                        const std::int32_t radius, const std::int32_t occupancy) {
    world::poi::PoiMask mask = 0;
    if (types.empty()) {
        mask = world::poi::poiTypes::kAll;
    }
    for (const std::string& name : types) {
        const std::string_view path = name.starts_with("minecraft:") ? std::string_view{name}.substr(10) : name;
        if (const std::optional<world::poi::PoiType> type = world::poi::poiTypes::byName(path); type.has_value()) {
            mask |= world::poi::maskOf(*type);
        }
    }
    std::vector<world::poi::PoiRecord> found;
    world_->state().poi().inRange(mask, world::poi::BlockPos{x, y, z}, radius,
                                  occupancy == 0   ? world::poi::Occupancy::kHasSpace
                                  : occupancy == 1 ? world::poi::Occupancy::kIsOccupied
                                                   : world::poi::Occupancy::kAny,
                                  found);
    std::vector<PluginPoi> out;
    for (const world::poi::PoiRecord& record : found) {
        out.push_back(PluginPoi{.type = "minecraft:" + std::string{world::poi::poiTypes::name(record.type)},
                                .x = record.pos.x,
                                .y = record.pos.y,
                                .z = record.pos.z,
                                .freeTickets = record.freeTickets});
    }
    return out;
}

std::optional<double> ServerWorldEnv::tunable(const std::string_view key) {
    const world::LoadedWorld::Tunables& held = world_->tunables();
    if (key == "void_damage") {
        return held.voidDamage ? 1.0 : 0.0;
    }
    if (key == "void_damage_amount") {
        return static_cast<double>(held.voidDamageAmount);
    }
    if (key == "void_damage_offset") {
        return held.voidDamageOffset;
    }
    if (key == "simulation_distance") {
        return static_cast<double>(held.simulationDistance.value_or(world_->settings().viewDistance));
    }
    if (key == "hardcore") {
        return world_->hardcore() ? 1.0 : 0.0;
    }
    if (key == "loot_refill") {
        return held.lootRefill ? 1.0 : 0.0;
    }
    if (key == "loot_reloot_seconds") {
        return static_cast<double>(held.lootRelootSeconds);
    }
    return std::nullopt;
}

bool ServerWorldEnv::setTunable(const std::string_view key, const double value) {
    world::LoadedWorld::Tunables& held = world_->tunables();
    if (key == "void_damage") {
        held.voidDamage = value != 0.0;
    } else if (key == "void_damage_amount") {
        held.voidDamageAmount = static_cast<float>(std::max(value, 0.0));
    } else if (key == "void_damage_offset") {
        held.voidDamageOffset = value;
    } else if (key == "loot_refill") {
        held.lootRefill = value != 0.0;
    } else if (key == "loot_reloot_seconds") {
        held.lootRelootSeconds = std::max(static_cast<std::int32_t>(value), -1);
    } else if (key == "hardcore") {
        world_->setHardcore(value != 0.0);
        if (world_->hardcore()) {
            for (player::PlayerSession* player : watchers()) {
                if (player->connection().setDifficulty) {
                    player->connection().setDifficulty(3, world_->difficultyLocked());
                }
            }
        }
    } else if (key == "simulation_distance") {
        held.simulationDistance = std::clamp(static_cast<std::int32_t>(value), 2, 32);
        for (player::PlayerSession* player : watchers()) {
            if (!player->extras.simulationDistance.has_value() && player->connection().sendPlayPacket) {
                const wire::protocol::play::SetSimulationDistancePacket packet{.simulationDistance =
                                                                                   *held.simulationDistance};
                player->connection().sendPlayPacket(wire::protocol::play::SetSimulationDistancePacket::kId,
                                                    [&packet](wire::io::ByteBuffer& buffer) { packet.write(buffer); });
            }
        }
    } else {
        return false;
    }
    return true;
}

PluginSpawnTunables ServerWorldEnv::spawnTunables() {
    const world::LoadedWorld::SpawnTunables& held = world_->spawnTunables();
    return PluginSpawnTunables{.limits = held.limits,
                               .ticksPer = held.ticksPer,
                               .allowMonsters = held.allowMonsters,
                               .allowAnimals = held.allowAnimals};
}

void ServerWorldEnv::setSpawnTunables(const PluginSpawnTunables& tunables) {
    world::LoadedWorld::SpawnTunables& held = world_->spawnTunables();
    held.limits = tunables.limits;
    held.ticksPer = tunables.ticksPer;
    held.allowMonsters = tunables.allowMonsters;
    held.allowAnimals = tunables.allowAnimals;
}

std::int32_t ServerWorldEnv::viewDistance() { return world_->settings().viewDistance; }

void ServerWorldEnv::setViewDistance(const std::int32_t chunks) { world_->setViewDistance(std::clamp(chunks, 2, 32)); }

std::int32_t ServerWorldEnv::seaLevel() { return config::dimensionFacts(world_->declaration().dimension).seaLevel; }

std::vector<std::int32_t> ServerWorldEnv::forcedChunks() {
    std::vector<std::int32_t> out;
    for (const std::int64_t key : world_->forcedChunks()) {
        out.push_back(world::ChunkGenerationQueue::unpackX(key));
        out.push_back(world::ChunkGenerationQueue::unpackZ(key));
    }
    return out;
}

void ServerWorldEnv::setChunkForced(const std::int32_t chunkX, const std::int32_t chunkZ, const bool forced) {
    const std::int64_t key = world::ChunkGenerationQueue::pack(chunkX, chunkZ);
    if (forced) {
        world_->forcedChunks().insert(key);
    } else {
        world_->forcedChunks().erase(key);
    }
}

std::array<std::int32_t, 3> ServerWorldEnv::weatherTimes() {
    const world::WorldWeather& weather = world_->weather();
    return {weather.rainTime, weather.thunderTime, weather.clearWeatherTime};
}

void ServerWorldEnv::setWeatherTimes(const std::int32_t rain, const std::int32_t thunder, const std::int32_t clear) {
    world::WorldWeather& weather = world_->weather();
    weather.rainTime = std::max(rain, 0);
    weather.thunderTime = std::max(thunder, 0);
    weather.clearWeatherTime = std::max(clear, 0);
}

std::int64_t ServerWorldEnv::randomSequence(const std::string_view id, const std::int32_t operation,
                                            const std::int64_t argument) {
    world::RandomSequences& sequences = world_->randomSequences();
    if (operation == 8) {
        return sequences.clear();
    }
    const auto name = wire::common::Identifier::parse(std::string{id});
    if (!name.has_value()) {
        return 0;
    }
    if (operation == 7) {
        sequences.reset(*name);
        return 0;
    }
    random::RandomSource& source = sequences.of(*name);
    switch (operation) {
    case 0:
        return source.nextInt();
    case 1:
        return source.nextInt(static_cast<std::int32_t>(argument));
    case 2:
        return source.nextLong();
    case 3:
        return source.nextBoolean() ? 1 : 0;
    case 4:
        return std::bit_cast<std::int32_t>(source.nextFloat());
    case 5:
        return std::bit_cast<std::int64_t>(source.nextDouble());
    case 6:
        return std::bit_cast<std::int64_t>(source.nextGaussian());
    default:
        return 0;
    }
}

std::int64_t ServerWorldEnv::inhabitedTime(const std::int32_t chunkX, const std::int32_t chunkZ) {
    const server::world::Chunk* chunk = world_->state().chunkIfLoaded(chunkX, chunkZ);
    return chunk == nullptr ? 0 : chunk->inhabitedTime();
}

void ServerWorldEnv::setInhabitedTime(const std::int32_t chunkX, const std::int32_t chunkZ, const std::int64_t ticks) {
    if (server::world::Chunk* chunk = world_->state().chunkIfLoaded(chunkX, chunkZ); chunk != nullptr) {
        chunk->increaseInhabitedTime(ticks - chunk->inhabitedTime());
    }
}

bool ServerWorldEnv::useChunkFill(ChunkFill fill) { return useChunkFill(std::move(fill), ChunkFillTraits{}); }

bool ServerWorldEnv::useChunkFill(ChunkFill fill, const ChunkFillTraits& traits) {
    std::vector<std::int32_t> biomeIds;
    for (const auto& [id, name] : reg::biomeIdsTable()) {
        biomeIds.push_back(id);
    }
    const bool compose = traits.vanillaTerrain;
    world_->setChunkFiller(
        [fill = std::move(fill), biomeIds = std::move(biomeIds),
         compose](const std::int32_t chunkX, const std::int32_t chunkZ, server::world::Chunk& chunk) {
            constexpr std::size_t kBlocks = server::world::ChunkSection::kBlocks;
            constexpr std::size_t kBiomes = 4 * 4 * 4;
            std::vector<std::int32_t> blocks;
            std::vector<std::int32_t> biomes;
            if (compose) {
                for (std::size_t index = 0; index < chunk.sectionCount(); ++index) {
                    const auto here = chunk.section(index).blockStateIds();
                    blocks.insert(blocks.end(), here.begin(), here.end());
                    for (std::int32_t cell = 0; cell < static_cast<std::int32_t>(kBiomes); ++cell) {
                        biomes.push_back(chunk.section(index).cellBiomeId(cell & 3, cell >> 4, (cell >> 2) & 3));
                    }
                }
                // The plugin counts biomes by their place in the table, so the ids go back to that.
                for (std::int32_t& biome : biomes) {
                    const auto at = std::ranges::find(biomeIds, biome);
                    biome = at == biomeIds.end() ? 0 : static_cast<std::int32_t>(at - biomeIds.begin());
                }
            }
            fill(chunkX, chunkZ, blocks, biomes);
            for (std::int32_t& biome : biomes) {
                biome = biome >= 0 && static_cast<std::size_t>(biome) < biomeIds.size()
                            ? biomeIds[static_cast<std::size_t>(biome)]
                            : biomeIds.front();
            }
            for (std::size_t index = 0; index < chunk.sectionCount(); ++index) {
                if (blocks.size() >= (index + 1) * kBlocks) {
                    chunk.section(index).setBlockStateIds(
                        std::span<const std::int32_t>{blocks}.subspan(index * kBlocks, kBlocks));
                }
                if (biomes.size() >= (index + 1) * kBiomes) {
                    for (std::int32_t cell = 0; cell < static_cast<std::int32_t>(kBiomes); ++cell) {
                        const std::int32_t biome = biomes[(index * kBiomes) + static_cast<std::size_t>(cell)];
                        if (biome != chunk.section(index).cellBiomeId(cell & 3, cell >> 4, (cell >> 2) & 3)) {
                            chunk.section(index).setCellBiomeId(cell & 3, cell >> 4, (cell >> 2) & 3, biome);
                        }
                    }
                }
            }
            chunk.invalidateHeightmaps();
        },
        world::LoadedWorld::FillerTraits{.vanillaTerrain = traits.vanillaTerrain,
                                         .decorations = traits.decorations,
                                         .structures = traits.structures,
                                         .mobs = traits.mobs,
                                         .noise = traits.noise,
                                         .surface = traits.surface,
                                         .caves = traits.caves});
    return true;
}

} // namespace basalt::server::runtime::plugins
