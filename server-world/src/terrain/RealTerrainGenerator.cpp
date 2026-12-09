#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/registry/World.hpp>
#include <basalt/server/world/ChunkHeight.hpp>
#include <basalt/server/world/GenerationMetrics.hpp>
#include <basalt/server/world/blending/Blender.hpp>
#include <basalt/server/world/climate/Sampler.hpp>
#include <basalt/server/world/terrain/BiomeUpscaler.hpp>
#include <basalt/server/world/terrain/BubbleColumnFormation.hpp>
#include <basalt/server/world/terrain/ChunkTerrainBuilder.hpp>
#include <basalt/server/world/terrain/NoiseChunk.hpp>
#include <basalt/server/world/terrain/RealTerrainGenerator.hpp>
#include <basalt/server/world/terrain/StructureBeardifier.hpp>
#include <basalt/server/world/terrain/carver/Carvers.hpp>
#include <basalt/server/world/terrain/decoration/CaveLocalModificationDecoration.hpp>
#include <basalt/server/world/terrain/decoration/CaveSpeleothemDecoration.hpp>
#include <basalt/server/world/terrain/decoration/DesertWellDecoration.hpp>
#include <basalt/server/world/terrain/decoration/ForestRockDecoration.hpp>
#include <basalt/server/world/terrain/decoration/FrozenOceanDecoration.hpp>
#include <basalt/server/world/terrain/decoration/IceSpikesDecoration.hpp>
#include <basalt/server/world/terrain/decoration/OverworldLakeDecoration.hpp>
#include <basalt/server/world/terrain/decoration/OverworldOreDecoration.hpp>
#include <basalt/server/world/terrain/decoration/OverworldSpringDecoration.hpp>
#include <basalt/server/world/terrain/decoration/OverworldUndergroundStructures.hpp>
#include <basalt/server/world/terrain/decoration/OverworldVegetalDecoration.hpp>
#include <basalt/server/world/terrain/decoration/SculkDecoration.hpp>
#include <basalt/server/world/terrain/decoration/SurfaceFreezingDecoration.hpp>
#include <basalt/server/world/terrain/decoration/tree/LeafDistances.hpp>
#include <basalt/server/world/terrain/material/MaterialRules.hpp>
#include <basalt/server/world/terrain/surface/ChunkBiomeEnvironment.hpp>

#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain::realTerrainGenerator {
namespace {

/// The names the biome step met, by id, so the surface reads the chunk's own biomes.
using BiomeNames = std::vector<std::pair<std::int32_t, const std::string*>>;

void fillBiomes(Chunk& chunk, const surface::SurfaceRuleEnvironment& environment,
                densityfunction::SamplerContext* context, const blending::Blender* blender, BiomeNames& names) {
    std::vector<std::pair<const std::string*, std::int32_t>> ids;
    const std::int32_t minQuartY = chunk.verticalBounds().minY() >> 2;
    const std::int32_t sizeY = chunk.verticalBounds().height() / 4;
    const auto idOf = [&](const std::string& biome) {
        for (const auto& [name, id] : ids) {
            if (name == &biome) {
                return id;
            }
        }
        std::int32_t id = 0;
        if (const auto parsed = wire::common::Identifier::parse(biome); parsed.has_value()) {
            id = registry::biomes::registry().idOf(*parsed).value_or(0);
        }
        ids.emplace_back(&biome, id);
        names.emplace_back(id, &biome);
        return id;
    };
    biomeUpscaler::upscale(
        chunk, environment.biomeZoomSeed(),
        [&](std::int32_t boxX, std::int32_t boxZ, std::int32_t sizeX, std::int32_t sizeZ) {
            const climate::QuartBox box{boxX, minQuartY, boxZ, sizeX, sizeY, sizeZ};
            return biomeUpscaler::NoiseBiome{[&, lookup = environment.noiseBiomesIn(box, context)](
                                                 std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ) {
                // parity: `Blender.getBiomeResolver`, an old chunk's biome wins close to its edge.
                if (blender != nullptr && !blender->isEmpty()) {
                    if (const std::optional<std::int32_t> blended = blender->blendBiome(quartX, quartY, quartZ);
                        blended.has_value()) {
                        return *blended;
                    }
                }
                return idOf(lookup(quartX, quartY, quartZ));
            }};
        });
}

} // namespace

GeneratedTerrain::GeneratedTerrain(Chunk chunk, std::unique_ptr<densityfunction::SamplerContext> cache,
                                   std::unique_ptr<surface::SurfaceRuleEnvironment> environment)
    : chunk_(std::move(chunk)), cache_(std::move(cache)), environment_(std::move(environment)) {}

namespace {
thread_local TerrainSteps tCurrentSteps;
} // namespace

TerrainStepsScope::TerrainStepsScope(TerrainSteps steps) noexcept : previous_(tCurrentSteps) { tCurrentSteps = steps; }

TerrainStepsScope::~TerrainStepsScope() { tCurrentSteps = previous_; }

GeneratedTerrain::~GeneratedTerrain() = default;
GeneratedTerrain::GeneratedTerrain(GeneratedTerrain&&) noexcept = default;
GeneratedTerrain& GeneratedTerrain::operator=(GeneratedTerrain&&) noexcept = default;

GeneratedTerrain buildTerrain(const NoiseRouter& router, const surface::SurfaceRuleEnvironment& environment,
                              Chunk chunk, densityfunction::Sampler beardifier, const blending::Blender* blender) {
    const std::int32_t chunkX = chunk.chunkX();
    const std::int32_t chunkZ = chunk.chunkZ();
    // parity: `ChunkGenerator.createBiomes` samples the climate through a cached context of its own.
    auto biomeContext = std::make_unique<densityfunction::SamplerContext>(
        densityfunction::SamplerContext::Options{.enableCaches = true});
    auto biomes = std::make_unique<surface::ChunkBiomeEnvironment>(environment, biomeContext.get(), chunkX, chunkZ,
                                                                   chunk.verticalBounds());
    BiomeNames biomeNames;
    generationMetrics::measure(generationMetrics::Phase::BiomeFill,
                               [&] { fillBiomes(chunk, *biomes, biomeContext.get(), blender, biomeNames); });
    NoiseChunk noiseChunk{router, std::move(beardifier),
                          densityfunction::DensityVolume{16, router.height, 16, chunkX * 16, router.minY, chunkZ * 16},
                          blender};
    const TerrainSteps steps = tCurrentSteps;
    std::optional<carver::CarvingMask> mask;
    generationMetrics::measure(generationMetrics::Phase::Carvers, [&] {
        if (!steps.caves) {
            return;
        }
        // parity: the carvers' biome is the uncached climate resolver's, not the chunk's container.
        const carver::CarverBiome carverBiome = [&biomes](std::int32_t quartX, std::int32_t quartY,
                                                          std::int32_t quartZ) -> const std::string& {
            return biomes->noiseBiomeAt(quartX, quartY, quartZ, nullptr);
        };
        mask = carver::carvingMask(chunk, router.state->seed(), router, *router.carvers, carverBiome,
                                   blender != nullptr ? &blender->carvingFilter() : nullptr);
    });
    const material::BiomeGetter biomeGetter = [&](std::int32_t x, std::int32_t y,
                                                  std::int32_t z) -> const std::string& {
        if ((x >> 4) == chunkX && (z >> 4) == chunkZ) {
            const std::int32_t id = chunk.biomeAt(x & 15, y, z & 15);
            for (const auto& [known, name] : biomeNames) {
                if (known == id) {
                    return *name;
                }
            }
        }
        return biomes->biomeAt(x, y, z);
    };
    generationMetrics::measure(generationMetrics::Phase::TerrainFill, [&] {
        if (steps.noise) {
            buildChunkTerrain(chunk, noiseChunk, router, biomeGetter, mask ? &*mask : nullptr, steps.surface);
        }
    });
    return GeneratedTerrain{std::move(chunk), std::move(biomeContext), std::move(biomes)};
}

GeneratedTerrain generateTerrain(const NoiseRouter& router, const surface::SurfaceRuleEnvironment& environment,
                                 std::int32_t chunkX, std::int32_t chunkZ, std::int64_t seed,
                                 const TerrainStructureGenerators& generators, const blending::Blender* blender) {
    // parity: one `Beardifier` per chunk, summing every structure that adapts the terrain.
    StructureBeard beard;
    for (VillageStructureGenerator* set : {generators.camp, generators.village}) {
        if (set != nullptr) {
            set->addBeard(beard, chunkX, chunkZ, seed);
        }
    }
    for (JigsawStructureGenerator* bearded :
         {generators.pillagerOutpost, generators.trailRuins, generators.ancientCity, generators.trialChamber}) {
        if (bearded != nullptr) {
            bearded->addBeard(beard, chunkX, chunkZ, seed);
        }
    }
    if (generators.stronghold != nullptr) {
        generators.stronghold->addBeard(beard, chunkX, chunkZ, seed);
    }
    GeneratedTerrain terrain =
        buildTerrain(router, environment, Chunk{chunkX, chunkZ}, structureBeardifier(std::move(beard)), blender);
    // parity: the `_WG` heightmaps stop updating here.
    terrain.chunk().freezeWorldgenHeights();
    return terrain;
}

void decorate(GeneratedTerrain& terrain, std::int64_t seed, const NeighbourTerrain* neighbours,
              const TerrainStructureGenerators& generators, const structure::TemplateLoader& templates) {
    Chunk& chunk = terrain.chunk();
    const surface::SurfaceRuleEnvironment& environment = terrain.environment();
    const auto externalState = [neighbours](std::int32_t x, std::int32_t y,
                                            std::int32_t z) -> std::optional<std::int32_t> {
        return neighbours == nullptr ? std::nullopt : neighbours->blockStateIdAt(x, y, z);
    };
    const auto externalOceanFloor = [neighbours](std::int32_t x, std::int32_t z) -> std::optional<std::int32_t> {
        return neighbours == nullptr ? std::nullopt : neighbours->oceanFloorHeightAt(x, z);
    };
    generationMetrics::measure(generationMetrics::Phase::Decoration, [&] {
        // parity: one `WorldgenRandom` decorates the whole chunk.
        const random::RandomSource::SharedGaussian sharedGaussian;
        // One reader for the whole phase, otherwise outside reads as air.
        const Chunk::ExternalStateScope scope{chunk, externalState};
        decoration::overworldLakeDecoration::decorate(chunk, seed, environment);
        decoration::frozenOceanDecoration::decorateLocalModifications(chunk, seed, environment);
        decoration::caveLocalModificationDecoration::decorate(chunk, seed, environment);
        decoration::forestRockDecoration::decorate(chunk, seed, environment);
        decoration::iceSpikesDecoration::decorate(chunk, seed, environment);
        decoration::desertWellDecoration::decorate(chunk, seed, environment, templates);
        // The fossil body takes its templates by name, while the world hands them out by identifier.
        const decoration::fossilFeature::TemplateLookup byName =
            templates ? decoration::fossilFeature::TemplateLookup{[&templates](std::string_view name) {
                const std::expected<wire::common::Identifier, wire::common::IdentifierError> parsed =
                    wire::common::Identifier::parse(name);
                return parsed.has_value() ? templates(*parsed) : nullptr;
            }}
                      : nullptr;
        // parity: vanilla interleaves a step's structures with its features.
        if (generators.buriedTreasure != nullptr) {
            generators.buriedTreasure->generateInto(chunk, seed);
        }
        if (generators.trailRuins != nullptr) {
            generators.trailRuins->generateInto(chunk, chunk.chunkX(), chunk.chunkZ(), seed);
        }
        if (generators.trialChamber != nullptr) {
            generators.trialChamber->generateInto(chunk, chunk.chunkX(), chunk.chunkZ(), seed);
        }
        if (generators.mineshaft != nullptr) {
            generators.mineshaft->generateInto(chunk, seed);
        }
        decoration::overworldUndergroundStructures::decorate(chunk, seed, environment, byName, externalOceanFloor);
        // parity: `surface_structures` is step 4 and follows step 3.
        if (generators.camp != nullptr) {
            generators.camp->generateInto(chunk, chunk.chunkX(), chunk.chunkZ(), seed);
        }
        if (generators.village != nullptr) {
            generators.village->generateInto(chunk, chunk.chunkX(), chunk.chunkZ(), seed);
        }
        if (generators.desertPyramid != nullptr) {
            generators.desertPyramid->generateInto(chunk, seed);
        }
        if (generators.jungleTemple != nullptr) {
            generators.jungleTemple->generateInto(chunk, seed);
        }
        if (generators.mansion != nullptr) {
            generators.mansion->generateInto(chunk, seed);
        }
        if (generators.oceanMonument != nullptr) {
            generators.oceanMonument->generateInto(chunk, seed);
        }
        if (generators.stronghold != nullptr) {
            generators.stronghold->generateInto(chunk, seed);
        }
        if (generators.ruinedPortal != nullptr) {
            generators.ruinedPortal->generateInto(chunk, seed);
        }
        if (generators.swampHut != nullptr) {
            generators.swampHut->generateInto(chunk, seed);
        }
        if (generators.shipwreck != nullptr) {
            generators.shipwreck->generateInto(chunk, seed);
        }
        if (generators.oceanRuin != nullptr) {
            generators.oceanRuin->generateInto(chunk, seed);
        }
        if (generators.igloo != nullptr) {
            generators.igloo->generateInto(chunk, seed);
        }
        if (generators.pillagerOutpost != nullptr) {
            generators.pillagerOutpost->generateInto(chunk, chunk.chunkX(), chunk.chunkZ(), seed);
        }

        decoration::frozenOceanDecoration::decorateSurfaceStructures(chunk, seed, environment);
        decoration::overworldOreDecoration::decorate(chunk, seed, environment, externalOceanFloor, externalState);
        if (generators.ancientCity != nullptr) {
            generators.ancientCity->generateInto(chunk, chunk.chunkX(), chunk.chunkZ(), seed);
        }
        const decoration::ExternalBiomeReader externalBiome = [neighbours](std::int32_t chunkX, std::int32_t chunkZ,
                                                                           std::int32_t biomeId) {
            return neighbours == nullptr ? std::nullopt : neighbours->chunkHasBiome(chunkX, chunkZ, biomeId);
        };
        decoration::sculkDecoration::decorate(chunk, seed, environment, externalState, externalBiome);
        decoration::caveSpeleothemDecoration::decorate(chunk, seed, environment, externalState, externalBiome);
        decoration::overworldOreDecoration::decorateInfested(chunk, seed, environment, externalOceanFloor,
                                                             externalState);
        decoration::overworldSpringDecoration::decorate(chunk, seed, environment, externalState);
        decoration::overworldVegetalDecoration::decorate(chunk, seed, environment, externalState);
    });
    bubbleColumnFormation::formInto(chunk);
    generationMetrics::measure(generationMetrics::Phase::SurfaceFreeze,
                               [&] { decoration::surfaceFreezingDecoration::decorate(chunk, environment); });
    if (generationMetrics::enabled()) {
        generationMetrics::countChunk();
    }
}

GeneratedTerrain adopt(const surface::SurfaceRuleEnvironment& environment, Chunk chunk) {
    auto context = std::make_unique<densityfunction::SamplerContext>(
        densityfunction::SamplerContext::Options{.enableCaches = true});
    auto biomes = std::make_unique<surface::ChunkBiomeEnvironment>(environment, context.get(), chunk.chunkX(),
                                                                   chunk.chunkZ(), chunk.verticalBounds());
    return GeneratedTerrain{std::move(chunk), std::move(context), std::move(biomes)};
}

Chunk generate(const NoiseRouter& router, const surface::SurfaceRuleEnvironment& environment, std::int32_t chunkX,
               std::int32_t chunkZ, std::int64_t seed, const TerrainStructureGenerators& generators,
               const structure::TemplateLoader& templates) {
    GeneratedTerrain terrain = generateTerrain(router, environment, chunkX, chunkZ, seed, generators);
    decorate(terrain, seed, nullptr, generators, templates);
    return std::move(terrain.chunk());
}

} // namespace basalt::server::world::terrain::realTerrainGenerator
