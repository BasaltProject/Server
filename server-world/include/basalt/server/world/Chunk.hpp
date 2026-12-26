#pragma once

#include <basalt/server/world/ChunkHeight.hpp>
#include <basalt/server/world/ChunkSection.hpp>
#include <basalt/server/world/ChunkTypes.hpp>
#include <basalt/server/world/RelaxedCell.hpp>
#include <basalt/server/world/light/LightSection.hpp>
#include <basalt/server/world/structure/StructureBounds.hpp>

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

namespace basalt::server::world {

namespace terrain {
class ProtoRegion;
} // namespace terrain

namespace blending {
class BlendingData;
} // namespace blending

enum class HeightmapType : std::uint8_t {
    /// parity: `Heightmap.Types.WORLD_SURFACE(_WG)`, every non-air block and fluid.
    WorldSurface,
    /// parity: `Heightmap.Types.OCEAN_FLOOR(_WG)`, blocks that stop motion but not fluids.
    OceanFloor,
    /// parity: `Heightmap.Types.MOTION_BLOCKING`, motion-blocking blocks plus fluids.
    MotionBlocking,
    /// parity: `MOTION_BLOCKING_NO_LEAVES`, used by near-water firefly bushes.
    MotionBlockingNoLeaves,
};

inline constexpr std::size_t kHeightmapCount = 4;

[[nodiscard]] bool heightmapMatches(HeightmapType type, std::int32_t stateId);

/// parity: `BlockTags.BLOCKS_MOTION_IN_HEIGHTMAP(_NO_LEAVES)`, one flag per block state; applies to later queries.
void useHeightmapBlockSets(const std::vector<bool>& blocksMotion, const std::vector<bool>& blocksMotionNoLeaves);

/// Whether replacing one block state with another can move the light around it.
[[nodiscard]] bool changesLight(std::int32_t before, std::int32_t after);

using TickCells = std::unordered_map<std::uint32_t, std::vector<wire::common::Identifier>>;

class Chunk {
public:
    explicit Chunk(std::int32_t chunkX, std::int32_t chunkZ, ChunkHeight bounds = kOverworldHeight);

    [[nodiscard]] std::int32_t chunkX() const noexcept { return chunkX_; }

    [[nodiscard]] std::int32_t chunkZ() const noexcept { return chunkZ_; }

    [[nodiscard]] ChunkHeight verticalBounds() const noexcept { return bounds_; }

    [[nodiscard]] std::size_t sectionCount() const noexcept { return sections_.size(); }

    [[nodiscard]] ChunkSection& section(std::size_t index) { return sections_[index]; }

    [[nodiscard]] const ChunkSection& section(std::size_t index) const { return sections_[index]; }

    /// parity: nothing; before this a chunk belongs to the one task generating it and its sections take no lock.
    void share() noexcept {
        for (ChunkSection& section : sections_) {
            section.share();
        }
        light_->shared.store(true, std::memory_order_relaxed);
    }

    [[nodiscard]] std::int32_t blockStateId(std::int32_t x, std::int32_t y, std::int32_t z) const;

    enum class Light : std::uint8_t { Drop, Keep };

    /// `Keep` leaves the cached light for the caller to patch with `LightUpdate`.
    bool setBlockStateId(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId,
                         Light light = Light::Drop);

    /// Replaces a whole section at once: block entities of changed blocks go, heights and light are marked stale.
    void replaceSectionStates(std::size_t sectionIndex, std::span<const std::int32_t> next, Light light = Light::Drop);

    [[nodiscard]] bool isDirty() const noexcept { return dirty_; }

    void markDirty() noexcept { dirty_ = true; }

    void markClean() noexcept { dirty_ = false; }

    /// parity: `ChunkAccess.inhabitedTime`.
    [[nodiscard]] std::int64_t inhabitedTime() const noexcept { return inhabitedTime_; }

    void increaseInhabitedTime(std::int64_t delta = 1);

    void restoreInhabitedTime(std::int64_t value);

    /// The biome of a block: `x` and `z` inside the chunk, `y` in the world and clamped to its height.
    [[nodiscard]] std::int32_t biomeAt(std::int32_t x, std::int32_t y, std::int32_t z) const;

    void setBiomeAt(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t biomeId);

    /// The 4x4x4 cell view, with `quartY` counted from the bottom of the world.
    [[nodiscard]] std::int32_t cellBiomeId(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ) const;

    void setCellBiomeId(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ, std::int32_t biomeId);

    /// Loaded with only noise biomes, each cell filled with its own until they are upscaled.
    [[nodiscard]] bool needsBiomeUpscale() const noexcept { return needsBiomeUpscale_; }

    void setNeedsBiomeUpscale(bool needed) noexcept { needsBiomeUpscale_ = needed; }

    /// parity: the union of the section palettes that `applyBiomeDecoration` reads as `getBiomesWithin`.
    [[nodiscard]] bool hasBiome(std::int32_t biomeId) const;

    [[nodiscard]] std::vector<std::int32_t> heightmap(HeightmapType type = HeightmapType::MotionBlocking) const;

    [[nodiscard]] std::int32_t heightAt(std::int32_t x, std::int32_t z,
                                        HeightmapType type = HeightmapType::MotionBlocking) const;

    void freezeWorldgenHeights();

    /// The live height of a column of another chunk of the region being decorated, if there is one.
    [[nodiscard]] std::optional<std::int32_t> regionHeightAt(std::int32_t worldX, std::int32_t worldZ,
                                                             HeightmapType type) const;

    [[nodiscard]] std::int32_t worldgenHeightAt(std::int32_t x, std::int32_t z,
                                                HeightmapType type = HeightmapType::OceanFloor) const;

    void invalidateHeightmaps();

    using PackedLight = std::vector<light::LightSection>;

    [[nodiscard]] PackedLight skyLight(const std::function<PackedLight()>& compute);

    [[nodiscard]] PackedLight blockLight(const std::function<PackedLight()>& compute);

    using SharedLight = std::shared_ptr<const PackedLight>;

    struct VersionedLight {
        SharedLight light;
        std::uint64_t version = 0;
    };

    /// Like skyLight but shared, with a process-unique version that changes whenever the layer's content may have.
    [[nodiscard]] VersionedLight sharedSkyLight(const std::function<PackedLight()>& compute);

    [[nodiscard]] VersionedLight sharedBlockLight(const std::function<PackedLight()>& compute);

    /// The light as last computed, stale or not; null before the first computation.
    [[nodiscard]] SharedLight cachedSkyLight() const;

    [[nodiscard]] SharedLight cachedBlockLight() const;

    /// Whether a layer has been computed, without taking a reference to it.
    [[nodiscard]] bool hasCachedLight(bool sky) const noexcept {
        return (sky ? light_->hasSky : light_->hasBlock).load(std::memory_order_acquire);
    }

    void invalidateLight();

    /// Publishes a patched layer, or marks it stale if `base` is no longer what the chunk holds.
    void replaceLight(bool sky, const SharedLight& base, SharedLight patched);

    void markLightStale();

    /// Replaces one section's packed light of a layer that has been computed; the next recompute overwrites it.
    [[nodiscard]] bool storeLightSection(bool sky, std::size_t section, std::span<const std::uint8_t> bytes);

    [[nodiscard]] bool lightIsStale() const;

    [[nodiscard]] bool lightIsStale(bool sky) const;

    void setBlockEntity(ChunkBlockEntity blockEntity);

    [[nodiscard]] const ChunkBlockEntity* blockEntityAt(std::int32_t localX, std::int32_t y, std::int32_t localZ) const;

    [[nodiscard]] ChunkBlockEntity* blockEntityAt(std::int32_t localX, std::int32_t y, std::int32_t localZ);

    void removeBlockEntityAt(std::int32_t x, std::int32_t y, std::int32_t z);

    [[nodiscard]] std::vector<ChunkBlockEntity> blockEntities() const;

    /// Visits the block entities in insertion order without copying; the visitor must not change the chunk.
    template <typename Visitor>
    void forEachBlockEntity(Visitor&& visit) const {
        for (const std::int32_t key : blockEntityOrder_) {
            visit(blockEntities_.at(key));
        }
    }

    [[nodiscard]] std::size_t blockEntityCount() const noexcept { return blockEntities_.size(); }

    [[nodiscard]] std::size_t scheduledTickCount() const noexcept { return blockTicks_.size() + fluidTicks_.size(); }

    void scheduleBlockTick(const ChunkScheduledTick& tick);
    void scheduleFluidTick(const ChunkScheduledTick& tick);

    [[nodiscard]] std::span<const ChunkScheduledTick> scheduledBlockTicks() const noexcept { return blockTicks_; }

    [[nodiscard]] std::span<const ChunkScheduledTick> scheduledFluidTicks() const noexcept { return fluidTicks_; }

    /// parity: the jar books an absolute `triggerTick`.
    void openTurn();

    void advanceBlockTicks(std::vector<ChunkScheduledTick>& due);
    void advanceFluidTicks(std::vector<ChunkScheduledTick>& due);

    [[nodiscard]] std::span<const wire::nbt::NbtCompound> savedEntities() const noexcept { return savedEntities_; }

    [[nodiscard]] const wire::nbt::NbtCompound& pluginData() const noexcept { return pluginData_; }

    void setPluginData(wire::nbt::NbtCompound data) {
        pluginData_ = std::move(data);
        dirty_ = true;
    }

    /// Read back from storage already finished, so its blocks are final and nothing is settled over them.
    [[nodiscard]] bool loadedComplete() const noexcept { return loadedComplete_; }

    void markLoadedComplete() noexcept { loadedComplete_ = true; }

    /// A chunk saved before 1.18 keeps its terrain above zero and still needs the layers below it made.
    [[nodiscard]] bool needsRetrogen() const noexcept { return needsRetrogen_; }

    void setNeedsRetrogen(bool needed) noexcept { needsRetrogen_ = needed; }

    /// Whether this run made the chunk rather than read it; reading it tells the answer once, and then it is false.
    [[nodiscard]] bool takeFresh() noexcept {
        const bool was = fresh_;
        fresh_ = false;
        return was;
    }

    void markFresh() noexcept { fresh_ = true; }

    /// parity: `ChunkAccess.getBlendingData`, set on a chunk upgraded from before the 1.18 terrain.
    [[nodiscard]] const std::shared_ptr<blending::BlendingData>& blendingData() const noexcept { return blending_; }

    void setBlendingData(std::shared_ptr<blending::BlendingData> data) noexcept { blending_ = std::move(data); }

    void setSavedEntities(std::vector<wire::nbt::NbtCompound> entities);

    [[nodiscard]] std::vector<wire::nbt::NbtCompound> takeSavedEntities();

    void addGeneratedEntity(ChunkGeneratedEntity entity);

    [[nodiscard]] std::span<const ChunkGeneratedEntity> generatedEntities() const noexcept {
        return generatedEntities_;
    }

    [[nodiscard]] std::vector<ChunkGeneratedEntity>
    takeGeneratedEntitiesMatching(const std::function<bool(const ChunkGeneratedEntity&)>& predicate);

    [[nodiscard]] ChunkStage stage() const noexcept { return stage_; }

    void setStage(ChunkStage stage) noexcept { stage_ = stage; }

    [[nodiscard]] std::size_t residentBytes() const;

    void markFluidUpdate(std::int32_t worldX, std::int32_t y, std::int32_t worldZ);

    [[nodiscard]] std::span<const ChunkShapeUpdate> fluidUpdates() const { return fluidUpdates_; }

    void markShapeUpdate(std::int32_t worldX, std::int32_t y, std::int32_t worldZ);

    [[nodiscard]] std::span<const ChunkShapeUpdate> shapeUpdates() const { return shapeUpdates_; }

    /// parity: `Feature.markAboveForPostProcessing`.
    void markAboveForPostProcessing(std::int32_t worldX, std::int32_t y, std::int32_t worldZ);

    [[nodiscard]] std::int32_t decorationBlockStateId(std::int32_t worldX, std::int32_t y, std::int32_t worldZ) const;

    [[nodiscard]] std::optional<std::int32_t> queuedDecorationStateId(std::int32_t worldX, std::int32_t y,
                                                                      std::int32_t worldZ) const;

    void setDecorationBlockStateId(std::int32_t worldX, std::int32_t y, std::int32_t worldZ, std::int32_t stateId,
                                   std::optional<std::int32_t> expectedExternalStateId = std::nullopt,
                                   bool replaceAnyExternalState = false);

    [[nodiscard]] std::vector<ChunkGeneratedBlockWrite> takeGeneratedBlockWrites();

    void setDecorationBlockEntity(std::int32_t worldX, std::int32_t y, std::int32_t worldZ,
                                  std::int32_t expectedStateId, wire::common::Identifier type,
                                  wire::nbt::NbtCompound data);

    [[nodiscard]] std::vector<ChunkGeneratedBlockEntityWrite> takeGeneratedBlockEntityWrites();

    void scheduleDecorationBlockTick(std::int32_t worldX, std::int32_t y, std::int32_t worldZ,
                                     std::int32_t expectedStateId, wire::common::Identifier type, std::int32_t delay,
                                     std::int32_t priority = 0);

    [[nodiscard]] std::vector<ChunkGeneratedBlockTick> takeGeneratedBlockTicks();

    class BlockWriteObserverScope {
    public:
        using Observer = std::function<void(std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t)>;

        BlockWriteObserverScope(Chunk& chunk, Observer observer);
        ~BlockWriteObserverScope();
        BlockWriteObserverScope(const BlockWriteObserverScope&) = delete;
        BlockWriteObserverScope& operator=(const BlockWriteObserverScope&) = delete;
        BlockWriteObserverScope(BlockWriteObserverScope&&) = delete;
        BlockWriteObserverScope& operator=(BlockWriteObserverScope&&) = delete;

    private:
        Chunk* chunk_;
        Observer previous_;
    };

    class ExternalStateScope {
    public:
        using Reader = std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t, std::int32_t)>;

        ExternalStateScope(Chunk& chunk, Reader reader);
        ~ExternalStateScope();
        ExternalStateScope(const ExternalStateScope&) = delete;
        ExternalStateScope& operator=(const ExternalStateScope&) = delete;
        ExternalStateScope(ExternalStateScope&&) = delete;
        ExternalStateScope& operator=(ExternalStateScope&&) = delete;

    private:
        Chunk* chunk_;
        Reader previous_;
    };

    /// parity: `WorldGenRegion`.
    class RegionScope {
    public:
        RegionScope(Chunk& chunk, terrain::ProtoRegion& region);
        ~RegionScope();
        RegionScope(const RegionScope&) = delete;
        RegionScope& operator=(const RegionScope&) = delete;
        RegionScope(RegionScope&&) = delete;
        RegionScope& operator=(RegionScope&&) = delete;

    private:
        Chunk* chunk_;
        terrain::ProtoRegion* previous_;
    };

    class WritePolicyScope {
    public:
        WritePolicyScope(Chunk& chunk, GeneratedBlockWritePolicy policy);
        ~WritePolicyScope();
        WritePolicyScope(const WritePolicyScope&) = delete;
        WritePolicyScope& operator=(const WritePolicyScope&) = delete;
        WritePolicyScope(WritePolicyScope&&) = delete;
        WritePolicyScope& operator=(WritePolicyScope&&) = delete;

    private:
        Chunk* chunk_;
        GeneratedBlockWritePolicy previous_;
    };

    [[nodiscard]] structure::ChunkStructures& structures() noexcept { return structures_; }

    [[nodiscard]] const structure::ChunkStructures& structures() const noexcept { return structures_; }

    void addStructureStart(structure::StructureStartRecord start);

private:
    [[nodiscard]] std::size_t sectionIndexFor(std::int32_t y) const;

    [[nodiscard]] std::int32_t blockEntityKey(std::int32_t x, std::int32_t y, std::int32_t z) const;

    void updateHeights(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId);

    [[nodiscard]] std::unique_lock<std::mutex> lockHeights() const;
    [[nodiscard]] bool heightsReady() const;
    void ensureHeights() const;
    void markHeightsStale();
    void rebuildHeights() const;

    void scheduleTick(std::vector<ChunkScheduledTick>& ticks, TickCells& cells, const ChunkScheduledTick& tick);

    static void advance(std::vector<ChunkScheduledTick>& pending, TickCells& cells,
                        std::vector<ChunkScheduledTick>& due);

    std::int32_t chunkX_;
    std::int32_t chunkZ_;
    ChunkHeight bounds_;
    std::vector<ChunkSection> sections_;

    // parity: Heightmap, kept as blocks are written rather than rescanned on demand. Scanning cost.
    using Heights = std::array<std::vector<RelaxedCell<std::int32_t>>, kHeightmapCount>;
    mutable Heights heights_;
    std::optional<Heights> worldgenHeights_;

    std::map<std::int32_t, ChunkBlockEntity> blockEntities_;
    std::vector<std::int32_t> blockEntityOrder_;
    std::vector<ChunkGeneratedEntity> generatedEntities_;
    std::vector<wire::nbt::NbtCompound> savedEntities_;
    wire::nbt::NbtCompound pluginData_;
    bool loadedComplete_ = false;
    bool needsRetrogen_ = false;
    bool needsBiomeUpscale_ = false;
    bool fresh_ = false;
    std::shared_ptr<blending::BlendingData> blending_;
    std::vector<ChunkScheduledTick> blockTicks_;
    std::vector<ChunkScheduledTick> fluidTicks_;
    /// The types pending at each cell, so scheduling one does not scan the whole list.
    TickCells blockTickCells_;
    TickCells fluidTickCells_;
    structure::ChunkStructures structures_;

    std::vector<ChunkShapeUpdate> shapeUpdates_;
    std::vector<ChunkShapeUpdate> fluidUpdates_;
    std::vector<ChunkGeneratedBlockWrite> generatedBlockWrites_;
    std::vector<ChunkGeneratedBlockEntityWrite> generatedBlockEntityWrites_;
    std::vector<ChunkGeneratedBlockTick> generatedBlockTicks_;
    std::function<void(std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t)> blockWriteObserver_;
    std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t, std::int32_t)> externalDecorationState_;
    GeneratedBlockWritePolicy generatedBlockWritePolicy_ = GeneratedBlockWritePolicy::Exact;
    terrain::ProtoRegion* region_ = nullptr;
    ChunkStage stage_ = ChunkStage::Full;

#if defined(__cpp_lib_atomic_shared_ptr) && __cpp_lib_atomic_shared_ptr >= 201711L
    using AtomicSharedLight = std::atomic<SharedLight>;
#else
    // Older libc++ lacks atomic<shared_ptr>, so publish through the shared_ptr atomic operations.
    struct AtomicSharedLight {
        [[nodiscard]] SharedLight load() const { return std::atomic_load(&value_); }

        void store(SharedLight value) { std::atomic_store(&value_, std::move(value)); }

    private:
        SharedLight value_;
    };
#endif

    struct SharedState {
        std::mutex lock;
        std::mutex heightsLock;
        std::atomic<bool> heightsValid{true};
        std::atomic<bool> shared{false};
        AtomicSharedLight sky;
        AtomicSharedLight block;
        std::atomic<bool> hasSky{false};
        std::atomic<bool> hasBlock{false};
        std::atomic<bool> staleSky{false};
        std::atomic<bool> staleBlock{false};
        std::atomic<bool> touched{false};
        std::uint64_t skyVersion = 0;
        std::uint64_t blockVersion = 0;
    };

    std::unique_ptr<SharedState> light_ = std::make_unique<SharedState>();
    bool dirty_ = false;
    std::int64_t inhabitedTime_ = 0;
};

} // namespace basalt::server::world
