#include "PendingChunkBatch.hpp"

#include <basalt/server/plugins/PluginEventTypes.hpp>
#include <basalt/server/plugins/PluginHookEventTypes.hpp>
#include <basalt/server/registry/Registries.hpp>
#include <basalt/server/runtime/ChunkStreamer.hpp>
#include <basalt/server/runtime/ClientSession.hpp>
#include <basalt/server/runtime/command/CommandDispatcher.hpp>
#include <basalt/server/runtime/command/CommandEnvironment.hpp>
#include <basalt/server/runtime/config/GroupsConfig.hpp>
#include <basalt/server/runtime/permission/ServerPermissions.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/plugins/EventSink.hpp>
#include <basalt/server/runtime/world/AntiXray.hpp>
#include <basalt/server/runtime/world/ChunkGenerationQueue.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/world/ChunkDataCodec.hpp>
#include <basalt/server/world/light/LightWindow.hpp>
#include <basalt/wire/protocol/VarInt.hpp>
#include <basalt/wire/protocol/play/SimplePackets.hpp>
#include <basalt/wire/protocol/play/WorldPackets.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>

namespace basalt::server::runtime {
namespace {

using server::world::Chunk;
using server::world::ChunkPos;
using wire::common::Identifier;
using wire::protocol::play::ChunkBatchFinishedPacket;
using wire::protocol::play::ForgetLevelChunkPacket;
using wire::protocol::play::GameEventPacket;
using wire::protocol::play::MapChunkPacket;
using wire::protocol::play::SetChunkCacheCenterPacket;
using wire::protocol::play::SetChunkCacheRadiusPacket;
using wire::protocol::play::SetSimulationDistancePacket;
using wire::protocol::play::UpdateLightPacket;

/// parity: the square vanilla sends before it lets a player in, and how far ahead this one guesses.
constexpr std::int32_t kLoginChunkRadius = 2;
constexpr std::int32_t kPrefetchMarginChunks = 2;
constexpr std::int32_t kPrefetchPriorityPenalty = 1000;

} // namespace

ChunkStreamer::ChunkStreamer(ClientSession& owner)
    : desiredChunksPerTick(ClientSession::kInitialChunksPerTick), owner_(&owner) {}

std::int64_t ChunkStreamer::squaredDistanceToCenter(std::int32_t chunkX, std::int32_t chunkZ) const {
    const std::int64_t dx = chunkX - centerChunkX_;
    const std::int64_t dz = chunkZ - centerChunkZ_;
    return (dx * dx) + (dz * dz);
}

server::world::ChunkTracker::Delta ChunkStreamer::initialJoin(double x, double z, std::int32_t radius) {
    centerChunkX_ = static_cast<std::int32_t>(x) >> 4;
    centerChunkZ_ = static_cast<std::int32_t>(z) >> 4;
    viewRadius_ = radius;
    server::world::ChunkTracker::Delta initialChunks =
        chunkTracker_.update(centerChunkX_, centerChunkZ_, trackedRadius());
    owner_->sendCompressed(SetChunkCacheCenterPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        SetChunkCacheCenterPacket{.chunkX = centerChunkX_, .chunkZ = centerChunkZ_}.write(buffer);
    });
    owner_->sendCompressed(SetChunkCacheRadiusPacket::kId, [radius](wire::io::ByteBuffer& buffer) {
        SetChunkCacheRadiusPacket{.radius = radius}.write(buffer);
    });
    const world::LoadedWorld* current = owner_->currentWorld();
    const std::int32_t simulation =
        current == nullptr ? radius : current->tunables().simulationDistance.value_or(radius);
    owner_->sendCompressed(SetSimulationDistancePacket::kId, [simulation](wire::io::ByteBuffer& buffer) {
        SetSimulationDistancePacket{.simulationDistance = simulation}.write(buffer);
    });
    return initialChunks;
}

void ChunkStreamer::awaitSpawnChunks(double x, double z) {
    const std::int32_t centreX = static_cast<std::int32_t>(x) >> 4;
    const std::int32_t centreZ = static_cast<std::int32_t>(z) >> 4;
    std::vector<std::pair<std::int32_t, std::int32_t>> awaited;
    for (std::int32_t dx = -(kLoginChunkRadius + 1); dx <= kLoginChunkRadius + 1; dx++) {
        for (std::int32_t dz = -(kLoginChunkRadius + 1); dz <= kLoginChunkRadius + 1; dz++) {
            awaited.emplace_back(centreX + dx, centreZ + dz);
        }
    }
    std::ranges::sort(awaited, [centreX, centreZ](const auto& left, const auto& right) {
        const auto squared = [centreX, centreZ](const auto& at) {
            return ((at.first - centreX) * (at.first - centreX)) + ((at.second - centreZ) * (at.second - centreZ));
        };
        return squared(left) < squared(right);
    });
    static std::atomic<std::uint64_t> joins{0};
    spawnHold_ = "login:" + std::to_string(joins++);
    std::vector<std::int64_t> keys;
    keys.reserve(awaited.size());
    for (const auto& [chunkX, chunkZ] : awaited) {
        keys.push_back(world::ChunkGenerationQueue::pack(chunkX, chunkZ));
    }
    owner_->currentWorld()->holdChunks(spawnHold_, keys);
    // The outbound loop has not started, and a client drops a connection silent for thirty seconds.
    static_cast<void>(owner_->generationQueue().awaitAll(awaited, [this] { owner_->sendKeepAliveIfDue(); }));
}

void ChunkStreamer::sendInitialChunks(const server::world::ChunkTracker::Delta& initialChunks) {
    owner_->sendCompressed(GameEventPacket::kId, [](wire::io::ByteBuffer& buffer) {
        GameEventPacket{.event = GameEventPacket::kLevelChunksLoadStart, .param = 0.0F}.write(buffer);
    });
    std::vector<Chunk*> loginChunks;
    for (std::int32_t dx = -kLoginChunkRadius; dx <= kLoginChunkRadius; dx++) {
        for (std::int32_t dz = -kLoginChunkRadius; dz <= kLoginChunkRadius; dz++) {
            const std::int32_t chunkX = centerChunkX_ + dx;
            const std::int32_t chunkZ = centerChunkZ_ + dz;
            Chunk* chunk = owner_->world().chunkIfLoaded(chunkX, chunkZ);
            if (chunk != nullptr) {
                loginChunks.push_back(chunk);
            }
        }
    }
    std::ranges::sort(loginChunks, [this](const Chunk* left, const Chunk* right) {
        return squaredDistanceToCenter(left->chunkX(), left->chunkZ()) <
               squaredDistanceToCenter(right->chunkX(), right->chunkZ());
    });
    batchBypass_.reset();
    owner_->sendCompressed(wire::protocol::play::kChunkBatchStartId, [](wire::io::ByteBuffer&) {});
    for (Chunk* chunk : loginChunks) {
        sendChunk(*chunk);
    }
    owner_->sendCompressed(ChunkBatchFinishedPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        ChunkBatchFinishedPacket{.batchSize = static_cast<std::int32_t>(loginChunks.size())}.write(buffer);
    });

    std::set<std::pair<std::int32_t, std::int32_t>> sent;
    for (const Chunk* chunk : loginChunks) {
        sent.emplace(chunk->chunkX(), chunk->chunkZ());
    }
    owner_->currentWorld()->releaseChunks(spawnHold_);
    std::vector<ChunkPos> streaming;
    for (const ChunkPos& pos : initialChunks.toLoad) {
        if (!sent.contains({pos.x, pos.z})) {
            streaming.push_back(pos);
        }
    }
    {
        const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
        pendingChunks_.insert(pendingChunks_.end(), streaming.begin(), streaming.end());
    }
    for (const ChunkPos& pos : streaming) {
        owner_->generationQueue().request(pos.x, pos.z,
                                          static_cast<std::int32_t>(squaredDistanceToCenter(pos.x, pos.z)));
    }
}

void ChunkStreamer::forgetAll() {
    chunkTracker_.reset();
    const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
    pendingChunks_.clear();
}

void ChunkStreamer::resetForRespawn(double spawnX, double spawnZ) {
    centerChunkX_ = static_cast<std::int32_t>(spawnX) >> 4;
    centerChunkZ_ = static_cast<std::int32_t>(spawnZ) >> 4;
    chunkTracker_.reset();
    const server::world::ChunkTracker::Delta delta =
        chunkTracker_.update(centerChunkX_, centerChunkZ_, trackedRadius());
    owner_->sendCompressed(SetChunkCacheCenterPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        SetChunkCacheCenterPacket{.chunkX = centerChunkX_, .chunkZ = centerChunkZ_}.write(buffer);
    });
    owner_->sendCompressed(GameEventPacket::kId, [](wire::io::ByteBuffer& buffer) {
        GameEventPacket{.event = GameEventPacket::kLevelChunksLoadStart, .param = 0.0F}.write(buffer);
    });
    {
        const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
        pendingChunks_.insert(pendingChunks_.end(), delta.toLoad.begin(), delta.toLoad.end());
    }
    for (const ChunkPos& pos : delta.toLoad) {
        owner_->generationQueue().request(pos.x, pos.z,
                                          static_cast<std::int32_t>(squaredDistanceToCenter(pos.x, pos.z)));
    }
}

void ChunkStreamer::resetForWorldSwitch(double x, double z, std::int32_t radius) {
    centerChunkX_ = static_cast<std::int32_t>(x) >> 4;
    centerChunkZ_ = static_cast<std::int32_t>(z) >> 4;
    viewRadius_ = radius;
    chunkTracker_.reset();
    const server::world::ChunkTracker::Delta delta =
        chunkTracker_.update(centerChunkX_, centerChunkZ_, trackedRadius());
    owner_->sendCompressed(SetChunkCacheCenterPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        SetChunkCacheCenterPacket{.chunkX = centerChunkX_, .chunkZ = centerChunkZ_}.write(buffer);
    });
    owner_->sendCompressed(SetChunkCacheRadiusPacket::kId, [this](wire::io::ByteBuffer& buffer) {
        SetChunkCacheRadiusPacket{.radius = viewRadius_}.write(buffer);
    });
    owner_->sendCompressed(GameEventPacket::kId, [](wire::io::ByteBuffer& buffer) {
        GameEventPacket{.event = GameEventPacket::kLevelChunksLoadStart, .param = 0.0F}.write(buffer);
    });
    {
        const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
        pendingChunks_.clear();
        pendingChunks_.insert(pendingChunks_.end(), delta.toLoad.begin(), delta.toLoad.end());
    }
    for (const ChunkPos& pos : delta.toLoad) {
        owner_->generationQueue().request(pos.x, pos.z,
                                          static_cast<std::int32_t>(squaredDistanceToCenter(pos.x, pos.z)));
    }
}

void ChunkStreamer::resendChunk(std::int32_t chunkX, std::int32_t chunkZ) {
    world::LoadedWorld* world = owner_->currentWorld();
    Chunk* chunk = world == nullptr ? nullptr : world->state().chunkIfLoaded(chunkX, chunkZ);
    if (chunk == nullptr) {
        return;
    }
    batchBypass_.reset();
    owner_->sendPlayPacket(wire::protocol::play::kChunkBatchStartId, [](wire::io::ByteBuffer&) {});
    sendChunk(*chunk);
    owner_->sendPlayPacket(ChunkBatchFinishedPacket::kId, [](wire::io::ByteBuffer& buffer) {
        ChunkBatchFinishedPacket{.batchSize = 1}.write(buffer);
    });
}

void ChunkStreamer::sendBiomes(const std::vector<std::pair<std::int32_t, std::int32_t>>& chunks) {
    world::LoadedWorld* world = owner_->currentWorld();
    if (world == nullptr) {
        return;
    }
    std::vector<wire::protocol::play::ChunkBiomeData> columns;
    for (const auto& [chunkX, chunkZ] : chunks) {
        Chunk* chunk = world->state().chunkIfLoaded(chunkX, chunkZ);
        if (chunk == nullptr) {
            continue;
        }
        columns.push_back(wire::protocol::play::ChunkBiomeData{
            .chunkX = chunkX, .chunkZ = chunkZ, .biomes = server::world::chunkDataCodec::encodeBiomes(*chunk)});
    }
    if (columns.empty()) {
        return;
    }
    owner_->sendCompressed(wire::protocol::play::ChunksBiomesPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        wire::protocol::play::ChunksBiomesPacket{.chunks = columns}.write(buffer);
    });
}

bool ChunkStreamer::bypassesAntiXray(const world::AntiXray& antiXray) const {
    constexpr std::string_view kBypass = "basalt.antixray.bypass";
    const player::PlayerSession* session = owner_->playerSession();
    const command::CommandDispatcher* dispatcher = owner_->options().commands;
    if (!antiXray.usePermission() || session == nullptr || dispatcher == nullptr) {
        return false;
    }
    if (!batchBypass_.has_value()) {
        batchBypass_ = permission::has(*session, dispatcher->environment().groups(), kBypass);
    }
    return *batchBypass_;
}

namespace {

template <typename TypeOf>
void notifyChunk(ClientSession& owner, TypeOf type, std::int32_t chunkX, std::int32_t chunkZ) {
    const plugins::EventSink* events = owner.options().events;
    const player::PlayerSession* session = owner.playerSession();
    const world::LoadedWorld* world = owner.currentWorld();
    if (events == nullptr || session == nullptr || world == nullptr || !events->listening(type)) {
        return;
    }
    events->notify(type, [&](server::plugins::PluginEvent& event) {
        plugins::EventSink::player(event, *session);
        event.set("world", world->name());
        event.set("chunk_x", static_cast<std::int64_t>(chunkX));
        event.set("chunk_z", static_cast<std::int64_t>(chunkZ));
    });
}

} // namespace

void ChunkStreamer::sendChunk(Chunk& chunk) {
    world::LoadedWorld* world = owner_->currentWorld();
    const bool hasSkylight = world == nullptr || config::dimensionFacts(world->declaration().dimension).hasSkylight;
    const server::world::chunkDataCodec::LightBytes lightBytes = server::world::chunkDataCodec::encodeLightBytes(
        chunk, hasSkylight,
        server::world::light::LightWindow{chunk, [world](std::int32_t chunkX, std::int32_t chunkZ) -> const Chunk* {
                                              return world == nullptr ? nullptr
                                                                      : world->state().chunkIfLoaded(chunkX, chunkZ);
                                          }});
    static const std::size_t kEmptyLightBytes = [] {
        wire::io::ByteBuffer empty;
        wire::protocol::play::LightData{}.write(empty);
        return empty.readableBytes();
    }();
    std::vector<std::vector<std::int32_t>> obfuscated;
    if (const world::AntiXray* antiXray = world == nullptr ? nullptr : world->antiXray();
        antiXray != nullptr && !bypassesAntiXray(*antiXray)) {
        obfuscated =
            antiXray->obfuscate(chunk, [world](const std::int32_t chunkX, const std::int32_t chunkZ) -> const Chunk* {
                return world->state().chunkIfLoaded(chunkX, chunkZ);
            });
    }
    const std::int32_t chunkMinY = chunk.verticalBounds().minY();
    const auto hiddenAway = [&](const server::world::ChunkBlockEntity& blockEntity) {
        const auto section = static_cast<std::size_t>((blockEntity.y() - chunkMinY) >> 4);
        if (section >= obfuscated.size() || obfuscated[section].empty()) {
            return false;
        }
        const std::size_t at = static_cast<std::size_t>(((blockEntity.y() & 15) << 8) | (blockEntity.localZ() << 4) |
                                                        blockEntity.localX());
        return obfuscated[section][at] !=
               chunk.blockStateId(blockEntity.localX(), blockEntity.y(), blockEntity.localZ());
    };
    std::vector<wire::protocol::play::ChunkBlockEntityInfo> blockEntities;
    for (const auto& blockEntity : chunk.blockEntities()) {
        if (hiddenAway(blockEntity)) {
            continue;
        }
        const std::optional<std::int32_t> typeId = server::registry::blockEntityTypes::idOf(blockEntity.type());
        if (!typeId.has_value()) {
            if (loggedUnknownBlockEntities_.insert(blockEntity.type()).second) {
                owner_->logger().warn([&] {
                    return "No protocol ID for block entity type " + blockEntity.type().toString() +
                           "; leaving it out of the chunk.";
                });
            }
            continue;
        }
        blockEntities.push_back(wire::protocol::play::ChunkBlockEntityInfo{
            .packedXZ = static_cast<std::uint8_t>((blockEntity.localX() << 4) | blockEntity.localZ()),
            .y = static_cast<std::int16_t>(blockEntity.y()),
            .typeId = *typeId,
            .tag = blockEntity.data()});
    }
    const std::vector<std::uint8_t> chunkData = server::world::chunkDataCodec::encodeSections(chunk, obfuscated);
    const std::vector<std::int64_t> heightmap = server::world::chunkDataCodec::encodeHeightmap(chunk);
    owner_->sendDeduplicated(MapChunkPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        MapChunkPacket{.x = chunk.chunkX(),
                       .z = chunk.chunkZ(),
                       .heightmaps = {wire::protocol::play::Heightmap{
                           .type = wire::protocol::play::HeightmapType::MotionBlocking, .data = heightmap}},
                       .chunkData = chunkData,
                       .blockEntities = blockEntities}
            .write(buffer);
        buffer.trimTail(kEmptyLightBytes);
        buffer.writeBytes(*lightBytes);
    });
    owner_->sendDeduplicated(UpdateLightPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        wire::protocol::varInt::write(buffer, chunk.chunkX());
        wire::protocol::varInt::write(buffer, chunk.chunkZ());
        buffer.writeBytes(*lightBytes);
    });
    notifyChunk(*owner_, &server::plugins::pluginEventTypes::playerChunkLoad, chunk.chunkX(), chunk.chunkZ());
}

std::int32_t ChunkStreamer::trackedRadius() const {
    const std::int32_t cap = viewOverride_.value_or(viewRadius_);
    return std::clamp(requestedViewDistance_, kMinViewDistance, std::max(cap, kMinViewDistance));
}

std::vector<std::pair<std::int32_t, std::int32_t>> ChunkStreamer::sentChunks() const {
    const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
    std::vector<std::pair<std::int32_t, std::int32_t>> sent;
    for (const ChunkPos& pos : chunkTracker_.loaded()) {
        if (std::ranges::find(pendingChunks_, pos) == pendingChunks_.end()) {
            sent.emplace_back(pos.x, pos.z);
        }
    }
    return sent;
}

bool ChunkStreamer::sentToClient(const std::int32_t chunkX, const std::int32_t chunkZ) const {
    const ChunkPos pos{.x = chunkX, .z = chunkZ};
    const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
    return chunkTracker_.loaded().contains(pos) && std::ranges::find(pendingChunks_, pos) == pendingChunks_.end();
}

void ChunkStreamer::overrideViewDistance(const std::optional<std::int32_t> distance) {
    viewOverride_ = distance;
    if (const world::LoadedWorld* current = owner_->currentWorld(); distance.has_value() && current != nullptr) {
        // The unload sweep keeps the view distance plus its margin around a player, so a wider view would be cut off.
        viewOverride_ =
            std::min(*distance, current->settings().viewDistance + current->settings().rules.tuning.unloadMarginChunks);
    }
    const std::int32_t radius = viewOverride_.value_or(viewRadius_);
    owner_->sendCompressed(wire::protocol::play::SetChunkCacheRadiusPacket::kId,
                           [radius](wire::io::ByteBuffer& buffer) {
                               wire::protocol::play::SetChunkCacheRadiusPacket{.radius = radius}.write(buffer);
                           });
    if (viewRadius_ > 0) {
        applyDelta(chunkTracker_.update(centerChunkX_, centerChunkZ_, trackedRadius()));
    }
}

void ChunkStreamer::setRequestedViewDistance(std::int32_t distance) {
    if (distance == requestedViewDistance_) {
        return;
    }
    requestedViewDistance_ = distance;
    if (viewRadius_ > 0) {
        applyDelta(chunkTracker_.update(centerChunkX_, centerChunkZ_, trackedRadius()));
    }
}

void ChunkStreamer::applyDelta(const server::world::ChunkTracker::Delta& delta) {
    {
        const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
        pendingChunks_.insert(pendingChunks_.end(), delta.toLoad.begin(), delta.toLoad.end());
        for (const ChunkPos& pos : delta.toUnload) {
            std::erase(pendingChunks_, pos);
        }
    }
    for (const ChunkPos& pos : delta.toLoad) {
        owner_->generationQueue().request(pos.x, pos.z,
                                          static_cast<std::int32_t>(squaredDistanceToCenter(pos.x, pos.z)));
    }
    for (const ChunkPos& pos : delta.toUnload) {
        owner_->sendCompressed(ForgetLevelChunkPacket::kId, [&](wire::io::ByteBuffer& buffer) {
            ForgetLevelChunkPacket{.chunkX = pos.x, .chunkZ = pos.z}.write(buffer);
        });
        notifyChunk(*owner_, &server::plugins::pluginEventTypes::playerChunkUnload, pos.x, pos.z);
    }
}

void ChunkStreamer::streamChunksAround(double x, double z) {
    const std::int32_t chunkX = static_cast<std::int32_t>(x) >> 4;
    const std::int32_t chunkZ = static_cast<std::int32_t>(z) >> 4;
    if (chunkX == centerChunkX_ && chunkZ == centerChunkZ_) {
        return;
    }
    const std::int32_t previousCenterX = centerChunkX_;
    const std::int32_t previousCenterZ = centerChunkZ_;
    centerChunkX_ = chunkX;
    centerChunkZ_ = chunkZ;

    const server::world::ChunkTracker::Delta delta = chunkTracker_.update(chunkX, chunkZ, trackedRadius());
    if (delta.toLoad.empty() && delta.toUnload.empty()) {
        return;
    }
    owner_->sendCompressed(SetChunkCacheCenterPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        SetChunkCacheCenterPacket{.chunkX = chunkX, .chunkZ = chunkZ}.write(buffer);
    });
    {
        const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
        pendingChunks_.insert(pendingChunks_.end(), delta.toLoad.begin(), delta.toLoad.end());
        for (const ChunkPos& pos : delta.toUnload) {
            std::erase(pendingChunks_, pos);
        }
    }
    for (const ChunkPos& pos : delta.toLoad) {
        owner_->generationQueue().request(pos.x, pos.z,
                                          static_cast<std::int32_t>(squaredDistanceToCenter(pos.x, pos.z)));
    }
    prefetchAhead(chunkX, chunkZ, chunkX - previousCenterX, chunkZ - previousCenterZ);
    // Unloads go out at once: the client can drop what it no longer needs before replacements are built.
    for (const ChunkPos& pos : delta.toUnload) {
        owner_->sendCompressed(ForgetLevelChunkPacket::kId, [&](wire::io::ByteBuffer& buffer) {
            ForgetLevelChunkPacket{.chunkX = pos.x, .chunkZ = pos.z}.write(buffer);
        });
        notifyChunk(*owner_, &server::plugins::pluginEventTypes::playerChunkUnload, pos.x, pos.z);
    }
    // No flush: the outbound loop is the only drainer, so the requested rate holds and reads never stall on encoding.
}

void ChunkStreamer::prefetchAhead(std::int32_t chunkX, std::int32_t chunkZ, std::int32_t movedX, std::int32_t movedZ) {
    if (movedX == 0 && movedZ == 0) {
        return;
    }
    const std::int32_t stepX = std::clamp(movedX, -1, 1);
    const std::int32_t stepZ = std::clamp(movedZ, -1, 1);
    for (std::int32_t margin = 1; margin <= kPrefetchMarginChunks; margin++) {
        const std::int32_t aheadX = chunkX + (stepX * (viewRadius_ + margin));
        const std::int32_t aheadZ = chunkZ + (stepZ * (viewRadius_ + margin));
        for (std::int32_t offset = -viewRadius_; offset <= viewRadius_; offset++) {
            const std::int32_t x = stepX != 0 ? aheadX : chunkX + offset;
            const std::int32_t z = stepZ != 0 ? aheadZ : chunkZ + offset;
            owner_->generationQueue().request(
                x, z, static_cast<std::int32_t>(squaredDistanceToCenter(x, z)) + kPrefetchPriorityPenalty);
        }
    }
}

bool ChunkStreamer::neighboursLoaded(std::int32_t chunkX, std::int32_t chunkZ, bool askGenerator) {
    bool complete = true;
    for (std::int32_t offsetZ = -1; offsetZ <= 1; offsetZ++) {
        for (std::int32_t offsetX = -1; offsetX <= 1; offsetX++) {
            if (offsetX == 0 && offsetZ == 0) {
                continue;
            }
            const std::int32_t x = chunkX + offsetX;
            const std::int32_t z = chunkZ + offsetZ;
            if (owner_->world().isLoaded(x, z)) {
                continue;
            }
            complete = false;
            if (askGenerator) {
                owner_->generationQueue().request(x, z, static_cast<std::int32_t>(squaredDistanceToCenter(x, z)));
            }
        }
    }
    return complete;
}

std::int32_t ChunkStreamer::flushReadyChunks(std::int32_t limit) {
    if (owner_->state() != wire::protocol::ProtocolState::Play) {
        return 0;
    }
    std::vector<Chunk*> ready;
    {
        const std::lock_guard<std::mutex> guard{chunkStreamMutex_};
        if (pendingChunks_.empty()) {
            return 0;
        }
        // Asking the generator for every pending square each turn drowns it in locks.
        const bool askGenerator = retryCountdown_-- <= 0;
        if (askGenerator) {
            retryCountdown_ = 19;
        }
        std::ranges::sort(pendingChunks_, [this](const ChunkPos& left, const ChunkPos& right) {
            return squaredDistanceToCenter(left.x, left.z) < squaredDistanceToCenter(right.x, right.z);
        });
        ready =
            pendingChunkBatch::takeReady(pendingChunks_, limit, [this, askGenerator](const ChunkPos& pos) -> Chunk* {
                Chunk* chunk = owner_->world().chunkIfLoaded(pos.x, pos.z);
                if (chunk == nullptr) {
                    // Still generating, or evicted before delivery: retry without forgetting the pending send.
                    if (askGenerator) {
                        owner_->generationQueue().request(
                            pos.x, pos.z, static_cast<std::int32_t>(squaredDistanceToCenter(pos.x, pos.z)));
                    }
                    return nullptr;
                }
                if (!neighboursLoaded(pos.x, pos.z, askGenerator)) {
                    return nullptr;
                }
                return chunk;
            });
    }
    if (ready.empty()) {
        return 0;
    }
    batchBypass_.reset();
    owner_->sendCompressed(wire::protocol::play::kChunkBatchStartId, [](wire::io::ByteBuffer&) {});
    for (Chunk* chunk : ready) {
        sendChunk(*chunk);
    }
    owner_->sendCompressed(ChunkBatchFinishedPacket::kId, [&](wire::io::ByteBuffer& buffer) {
        ChunkBatchFinishedPacket{.batchSize = static_cast<std::int32_t>(ready.size())}.write(buffer);
    });
    return static_cast<std::int32_t>(ready.size());
}

} // namespace basalt::server::runtime
