#pragma once

#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/blending/Blender.hpp>
#include <basalt/server/world/terrain/RealTerrainGenerator.hpp>

#include <atomic>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain {

class ProtoRegion;

/// parity: `ChunkPyramid.GENERATION_PYRAMID` from `TERRAIN` to `FULL`.
class ProtoChunks {
public:
    struct Stored {
        Chunk chunk;
        ChunkStage stage = ChunkStage::Full;
    };

    struct Hooks {
        std::function<std::optional<Stored>(std::int32_t, std::int32_t)> load;
        std::function<realTerrainGenerator::GeneratedTerrain(std::int32_t, std::int32_t, const blending::Blender*)>
            terrain;
        /// The blender a new chunk next to old ones generates with; null when there is nothing to blend.
        std::function<std::shared_ptr<const blending::Blender>(std::int32_t, std::int32_t)> blender;
        std::function<realTerrainGenerator::GeneratedTerrain(Chunk)> adopt;
        std::function<void(realTerrainGenerator::GeneratedTerrain&, ProtoRegion&)> decorate;
        std::function<void(Chunk&, bool generated)> finish;
        std::function<void(std::vector<Chunk>)> persist;
    };

    static constexpr std::int32_t kImmediate = std::numeric_limits<std::int32_t>::min();

    static constexpr std::size_t kDefaultCapacity = 1024;

    explicit ProtoChunks(Hooks hooks, std::size_t capacity = kDefaultCapacity);
    ~ProtoChunks();
    ProtoChunks(const ProtoChunks&) = delete;
    ProtoChunks& operator=(const ProtoChunks&) = delete;
    ProtoChunks(ProtoChunks&&) = delete;
    ProtoChunks& operator=(ProtoChunks&&) = delete;

    void demand(std::int32_t chunkX, std::int32_t chunkZ, std::int32_t priority);

    /// parity: `ChunkMap.FORCED_TICKET_LEVEL`: `fullRadius` rings full, decorated out to `decorateRadius`.
    void demandArea(std::int32_t chunkX, std::int32_t chunkZ, std::int32_t fullRadius, std::int32_t decorateRadius,
                    std::int32_t priority);

    void releaseArea(std::int32_t chunkX, std::int32_t chunkZ);

    std::size_t retainWhere(const std::function<bool(std::int32_t, std::int32_t)>& keep);

    bool step();

    [[nodiscard]] std::vector<Chunk> takeFinished();

    /// Cheap, lock-free: whether `takeFinished` may have something.
    [[nodiscard]] bool hasFinished() const noexcept { return unclaimed_.load(std::memory_order_acquire); }

    [[nodiscard]] std::optional<Chunk> generateNow(std::int32_t chunkX, std::int32_t chunkZ,
                                                   const std::function<void()>& requested = {});

    [[nodiscard]] std::unordered_set<std::int64_t> pendingKeys() const;

    [[nodiscard]] std::size_t pendingCount() const;

    [[nodiscard]] std::size_t protoCount() const;

    void clearDemands();

    [[nodiscard]] bool busy() const;

    void persistAll();

    [[nodiscard]] static std::int64_t key(std::int32_t chunkX, std::int32_t chunkZ);

private:
    struct Entry;
    struct Request;

    struct Area {
        std::int32_t priority = 0;
        std::int32_t fullRadius = 0;
        std::int32_t decorateRadius = 0;
    };
    struct Task;

    // parity: `ChunkGenerationTask` order is the executor's in vanilla; here priority, then x, then z.
    struct Order {
        std::int32_t priority = 0;
        std::int32_t x = 0;
        std::int32_t z = 0;
        std::int32_t sequence = 0;
        auto operator<=>(const Order&) const = default;
    };

    void refreshWants();
    void addUnit(std::int32_t priority, std::int64_t at, std::int32_t full, std::int32_t outer);
    void wantDecoration(std::int64_t at, const Order& order);
    void wantTerrain(std::int64_t at, std::int32_t priority);
    void dropDecorationWant(std::int64_t at);
    void dropTerrainWant(std::int64_t at);
    void lowerRequest(std::int64_t at, std::int32_t priority, bool member);
    void resolved(std::int64_t at);
    void requestGone(std::int64_t at);
    void addReadyAreas(std::int64_t at);
    void addArea(std::int64_t at, const Area& area);
    [[nodiscard]] bool finishMayRun(std::int64_t at) const;
    [[nodiscard]] std::optional<Task> pick();
    [[nodiscard]] std::optional<Task> pickFinish();
    [[nodiscard]] std::optional<Task> pickDecoration();
    [[nodiscard]] bool decorationMayRun(std::int64_t chunk, const std::unordered_set<std::int64_t>& earlier) const;
    void runTask(Task& task);
    [[nodiscard]] std::vector<Chunk> evict();
    void persistOutside(std::vector<Chunk> chunks);

    Hooks hooks_;
    std::size_t capacity_;
    std::size_t evictAt_ = 0;
    mutable std::mutex mutex_;

    struct Demand {
        std::int64_t at;
        std::int32_t priority;
    };

    void drainInbox();
    mutable std::mutex inboxMutex_;
    std::vector<Demand> inbox_;
    std::atomic<std::size_t> inboxSize_{0};
    mutable std::atomic<std::size_t> knownPending_{0};
    std::unordered_map<std::int64_t, std::unique_ptr<Entry>> entries_;
    std::unordered_map<std::int64_t, Request> requests_;
    std::unordered_map<std::int64_t, Area> areas_;
    std::unordered_set<std::int64_t> full_;
    std::unordered_set<std::int64_t> busy_;
    std::unordered_set<std::int64_t> decorating_;
    std::unordered_set<std::int64_t> persisting_;
    std::unordered_map<std::int64_t, Order> decorationWants_;
    std::set<std::pair<Order, std::int64_t>> decorationQueue_;
    std::unordered_map<std::int64_t, std::int32_t> terrainWants_;
    std::set<std::tuple<std::int32_t, std::int32_t, std::int32_t>> terrainQueue_;
    std::set<std::pair<std::int32_t, std::int64_t>> resolveQueue_;
    std::unordered_set<std::int64_t> unresolved_;
    std::unordered_set<std::int64_t> finishable_;
    std::int32_t widestArea_ = 0;
    // Only a demand taken back needs the wants built again; everything else updates them in place.
    bool wantsStale_ = false;
    std::uint64_t clock_ = 0;

    struct Finished {
        std::int64_t key = 0;
        Chunk chunk;
        bool waited = false;
    };

    std::vector<Finished> finished_;
    std::atomic<bool> unclaimed_{false};
};

} // namespace basalt::server::world::terrain
