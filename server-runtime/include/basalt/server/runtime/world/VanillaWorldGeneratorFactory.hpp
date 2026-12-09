#pragma once

#include <basalt/server/runtime/config/WorldsConfig.hpp>
#include <basalt/server/runtime/world/StructureLocator.hpp>
#include <basalt/server/runtime/world/StructurePlacer.hpp>
#include <basalt/server/runtime/world/StructureTemplates.hpp>
#include <basalt/server/runtime/world/WorldMetadata.hpp>
#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/densityfunction/DensityFunctionJson.hpp>
#include <basalt/server/world/terrain/ProtoChunks.hpp>
#include <basalt/wire/common/logging/Logger.hpp>

#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain {
class StrongholdStructureGenerator;
class VillageStructureGenerator;
} // namespace basalt::server::world::terrain

namespace basalt::server::world::terrain {
struct NoiseRouter;
}

namespace basalt::server::runtime::world {

class VanillaWorldGeneratorFactory {
public:
    /// Callbacks rather than `ServerJarAssets`: only this needs the operator's copy of the game, and a test has none.
    struct Jar {
        std::function<std::optional<std::string>(std::string_view name)> readText;
        StructureTemplates::ReadEntry readEntry;
        StructureTemplates::DataIds dataIds;
    };

    /// The pipeline is unset when the jar cannot supply what the dimension needs.
    struct Generators {
        std::shared_ptr<void> lifetime;
        /// The loading, finishing and saving hooks are the world's.
        server::world::terrain::ProtoChunks::Hooks pipeline;
        /// parity: `ChunkGenerator.spawnOriginalMobs`, run once the chunk is full.
        std::function<void(server::world::Chunk&, std::int64_t gameTime, const std::string& difficulty)> spawnMobs;
        server::world::terrain::VillageStructureGenerator* villages = nullptr;
        server::world::terrain::VillageStructureGenerator* camps = nullptr;
        std::vector<StructureLocator> locators;
        std::vector<StructurePlacer> placers;
        server::world::terrain::StrongholdStructureGenerator* strongholds = nullptr;
        /// parity: `randomState().sampler().findSpawnPosition()`, in chunk coordinates.
        std::function<std::pair<std::int32_t, std::int32_t>()> spawnChunk;
        /// The biome source's own answer at a quart, as a registry id.
        std::function<std::int32_t(std::int32_t, std::int32_t, std::int32_t)> noiseBiome;
        /// The overworld's router, for `/locate biome`; null elsewhere.
        const server::world::terrain::NoiseRouter* router = nullptr;
    };

    struct CacheStats {
        std::size_t templates = 0;
        std::int64_t templateBlocks = 0;
        std::size_t assemblies = 0;
        std::int64_t assemblyPieces = 0;
    };

    explicit VanillaWorldGeneratorFactory(Jar jar, wire::common::Logger logger = wire::common::Logger{"Worldgen"});

    VanillaWorldGeneratorFactory(const VanillaWorldGeneratorFactory&) = delete;
    VanillaWorldGeneratorFactory& operator=(const VanillaWorldGeneratorFactory&) = delete;
    ~VanillaWorldGeneratorFactory();

    [[nodiscard]] CacheStats cacheStats() const;

    /// The noise router of a `noise_settings` for a seed, shared between callers; null when the jar lacks it.
    [[nodiscard]] std::shared_ptr<const server::world::terrain::NoiseRouter> router(std::string_view settings,
                                                                                    std::int64_t seed);

    [[nodiscard]] Generators create(const config::WorldDeclaration& declaration, const WorldMetadata& metadata,
                                    bool generateStructures = true);

private:
    struct Built;

    /// `settings` is the `noise_settings` the preset names: overworld, amplified or large_biomes.
    [[nodiscard]] Generators overworld(std::int64_t seed, bool spawnMobs, std::string_view settings);
    [[nodiscard]] server::world::densityfunction::WorldgenReader worldgenReader() const;
    /// parity: the `flat` preset.
    [[nodiscard]] Generators flat(std::int64_t seed, bool spawnMobs);
    [[nodiscard]] Generators nether(std::int64_t seed, bool spawnMobs);
    [[nodiscard]] Generators end(std::int64_t seed);

    Jar jar_;
    wire::common::Logger logger_;
    bool structuresEnabled_ = true;
    /// Statistics do not keep unloaded worlds and generation caches alive.
    std::vector<std::weak_ptr<Built>> built_;
    std::mutex routersMutex_;
    std::vector<std::pair<std::string, std::shared_ptr<const server::world::terrain::NoiseRouter>>> routers_;
};

} // namespace basalt::server::runtime::world
