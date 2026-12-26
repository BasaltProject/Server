#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/terrain/ChunkTerrainBuilder.hpp>
#include <basalt/server/world/terrain/NoiseChunk.hpp>
#include <basalt/server/world/terrain/carver/Carvers.hpp>
#include <basalt/server/world/terrain/material/MaterialRules.hpp>

#include <algorithm>
#include <array>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace basalt::server::world::terrain {
namespace {

/// parity: `DimensionType.WAY_BELOW_MIN_Y`.
constexpr std::int32_t kWayBelowMinY = -32'512;
constexpr std::int32_t kNoSurface = std::numeric_limits<std::int32_t>::min();

[[nodiscard]] std::int32_t ceilingBelow(const NoiseColumn& column, std::int32_t index) {
    for (std::int32_t probe = index - 1; probe >= 0; --probe) {
        if (column.blocks[static_cast<std::size_t>(probe)] != kSolidBlock) {
            return probe + 1;
        }
    }
    return kWayBelowMinY;
}

/// How far down a chunk's columns keep their biome, passing over whole sections that hold a single one.
class BiomeRuns {
public:
    explicit BiomeRuns(const Chunk& chunk) : chunk_(&chunk), only_(chunk.sectionCount(), kMixed) {
        for (std::size_t at = 0; at < only_.size(); ++at) {
            const std::int32_t first = chunk.section(at).biomeId(0, 0, 0);
            if (!chunk.section(at).mayContainBiome([first](std::int32_t other) { return other != first; })) {
                only_[at] = first;
            }
        }
    }

    [[nodiscard]] std::int32_t downTo(std::int32_t x, std::int32_t y, std::int32_t z) const {
        const ChunkHeight bounds = chunk_->verticalBounds();
        const std::int32_t biome = chunk_->biomeAt(x, y, z);
        std::int32_t local = std::clamp(y, bounds.minY(), bounds.maxY()) - bounds.minY();
        while (local > 0) {
            const auto below = static_cast<std::size_t>((local - 1) >> 4);
            if (only_[below] == biome) {
                local = (local - 1) & ~15;
            } else if (only_[below] != kMixed || chunk_->section(below).biomeId(x, (local - 1) & 15, z) != biome) {
                return bounds.minY() + local;
            } else {
                --local;
            }
        }
        return material::Verdict::kWholeStretch;
    }

private:
    static constexpr std::int32_t kMixed = -1;

    const Chunk* chunk_;
    std::vector<std::int32_t> only_;
};

/// Gathers a chunk's blocks and hands each section over whole, instead of repacking its palette block by block.
class SectionWriter {
public:
    explicit SectionWriter(Chunk& chunk)
        : chunk_(&chunk), minY_(chunk.verticalBounds().minY()), touched_(chunk.sectionCount(), false) {
        states_.resize(touched_.size() * ChunkSection::kBlocks);
        for (std::size_t section = 0; section < touched_.size(); ++section) {
            chunk.section(section).copyBlockStateIdsInto(sectionAt(section));
        }
    }

    void set(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId) {
        const std::size_t at = indexOf(x, y, z);
        states_[at] = stateId;
        touched_[at / ChunkSection::kBlocks] = true;
    }

    [[nodiscard]] std::int32_t get(std::int32_t x, std::int32_t y, std::int32_t z) const {
        return states_[indexOf(x, y, z)];
    }

    void flush() {
        for (std::size_t section = 0; section < touched_.size(); ++section) {
            if (touched_[section]) {
                chunk_->replaceSectionStates(section, sectionAt(section));
            }
        }
    }

private:
    [[nodiscard]] std::size_t indexOf(std::int32_t x, std::int32_t y, std::int32_t z) const noexcept {
        return static_cast<std::size_t>((y - minY_) << 8 | z << 4 | x);
    }

    [[nodiscard]] std::span<std::int32_t> sectionAt(std::size_t section) {
        return std::span{states_}.subspan(section * ChunkSection::kBlocks, ChunkSection::kBlocks);
    }

    Chunk* chunk_;
    std::int32_t minY_;
    std::vector<bool> touched_;
    std::vector<std::int32_t> states_;
};

} // namespace

void buildChunkTerrain(Chunk& chunk, NoiseChunk& noiseChunk, const NoiseRouter& router,
                       const material::BiomeGetter& biomes, const carver::CarvingMask* mask, bool applyRules) {
    const densityfunction::DensityVolume& volume = noiseChunk.volume();
    const std::vector<float> density = noiseChunk.finalDensity();
    Aquifer& aquifer = noiseChunk.aquifer();
    const std::int32_t air = registry::blocks::air().stateId;
    const std::int32_t dirt = registry::blocks::named("dirt")->stateId;
    const std::int32_t water = registry::blocks::water().stateId;
    const std::int32_t bedrock = registry::blocks::bedrock().stateId;

    const std::int32_t openFrom = aquifer.openFrom();

    std::array<std::int32_t, 256> columnMax{};
    for (std::int32_t z = 0; z < volume.sizeZ; ++z) {
        for (std::int32_t x = 0; x < volume.sizeX; ++x) {
            std::int32_t y = volume.sizeY - 1;
            for (; y >= 0; --y) {
                const auto value = density[static_cast<std::size_t>(volume.indexUnchecked(x, y, z))];
                if (value > 0.0F) {
                    break;
                }
                if (volume.blockY(y) >= openFrom) {
                    continue;
                }
                const std::optional<std::int32_t> state = aquifer.computeSubstance(
                    volume.blockX(x), volume.blockY(y), volume.blockZ(z), static_cast<double>(value));
                if (!state.has_value() || *state != air) {
                    break;
                }
            }
            columnMax[static_cast<std::size_t>(x + z * 16)] = y;
        }
    }

    const std::int32_t highest = volume.minBlockY + *std::ranges::max_element(columnMax);
    const densityfunction::DensityVolume ruled{volume.sizeX,     std::max(highest - volume.minBlockY + 1, 1),
                                               volume.sizeZ,     volume.minBlockX,
                                               volume.minBlockY, volume.minBlockZ};
    material::MaterialSystem& system = *router.materialSystem;
    const material::BiomeReach biomeReach = [runs = BiomeRuns{chunk}](std::int32_t x, std::int32_t y, std::int32_t z) {
        return runs.downTo(x & 15, y, z & 15);
    };
    material::MaterialRuleContext context{system, *router.state, ruled,       noiseChunk.samplers(),
                                          biomes, biomeReach,    router.minY, router.height};
    const material::RuleEvaluator rule =
        applyRules ? router.materialRule->compile(context)
                   : [fallback = router.defaultBlock](std::int32_t, std::int32_t, std::int32_t) {
                         return std::optional<std::int32_t>{fallback};
                     };

    SectionWriter blocks{chunk};
    const std::int32_t minChunkY = chunk.verticalBounds().minY();
    const std::int32_t maxChunkY = chunk.verticalBounds().maxY();
    NoiseColumn column{volume.minBlockY, std::vector<std::int32_t>(static_cast<std::size_t>(volume.sizeY), air),
                       std::vector<bool>(static_cast<std::size_t>(volume.sizeY), false), -1};

    std::optional<std::int32_t> answer;
    for (std::int32_t x = 0; x < volume.sizeX; ++x) {
        for (std::int32_t z = 0; z < volume.sizeZ; ++z) {
            const std::int32_t blockX = volume.blockX(x);
            const std::int32_t blockZ = volume.blockZ(z);
            const auto maxAt = [&columnMax](std::int32_t atX, std::int32_t atZ) {
                return columnMax[static_cast<std::size_t>(atX + atZ * 16)];
            };
            std::ranges::fill(column.blocks, air);
            column.fluidUpdates.assign(column.blocks.size(), false);
            column.top = maxAt(x, z);
            for (std::int32_t y = 0; y <= column.top; ++y) {
                const auto value = density[static_cast<std::size_t>(volume.indexUnchecked(x, y, z))];
                if (value > 0.0F) {
                    column.blocks[static_cast<std::size_t>(y)] = kSolidBlock;
                    continue;
                }
                const std::optional<std::int32_t> state =
                    aquifer.computeSubstance(blockX, volume.blockY(y), blockZ, static_cast<double>(value));
                column.blocks[static_cast<std::size_t>(y)] = state.value_or(kSolidBlock);
                if (state.has_value() && *state != air && aquifer.shouldScheduleFluidUpdate() &&
                    registry::blockFluids::hasFluid(*state)) {
                    column.fluidUpdates[static_cast<std::size_t>(y)] = true;
                }
            }

            const std::int32_t initialHeight = volume.minBlockY + column.top + 1;
            const std::string& surfaceBiome = biomes(blockX, initialHeight, blockZ);
            if (applyRules && surfaceBiome == "minecraft:eroded_badlands") {
                system.extendErodedBadlands(column, blockX, blockZ);
            }

            const auto carvedAt = [mask, x, z](std::int32_t blockY) {
                return mask != nullptr && mask->carved(x, blockY, z);
            };
            context.updateXZ(blockX, blockZ, maxAt(std::min(x + 1, 15), z) - maxAt(std::max(x - 1, 0), z),
                             maxAt(x, std::min(z + 1, 15)) - maxAt(x, std::max(z - 1, 0)));
            std::int32_t solidAbove = 0;
            std::int32_t fluidHeight = kNoSurface;
            std::int32_t nextCeiling = std::numeric_limits<std::int32_t>::max();
            bool carvedTop = false;
            for (std::int32_t y = column.top; y >= 0; --y) {
                const std::int32_t blockY = volume.minBlockY + y;
                const bool replaceable = blockY >= minChunkY && blockY <= maxChunkY;
                const bool carved = carvedAt(blockY);
                const std::int32_t noiseBlock = column.blocks[static_cast<std::size_t>(y)];
                if (noiseBlock == air) {
                    solidAbove = 0;
                    fluidHeight = kNoSurface;
                    carvedTop = carvedTop && carved;
                    continue;
                }
                if (noiseBlock != kSolidBlock) {
                    if (fluidHeight == kNoSurface) {
                        fluidHeight = blockY + 1;
                    }
                    if (replaceable) {
                        blocks.set(x, blockY, z, noiseBlock);
                        if (column.fluidUpdates[static_cast<std::size_t>(y)]) {
                            chunk.markFluidUpdate(blockX, blockY, blockZ);
                        }
                    }
                    carvedTop = carvedTop && carved;
                    continue;
                }
                if (y <= nextCeiling) {
                    nextCeiling = ceilingBelow(column, y);
                }
                ++solidAbove;
                if (!replaceable) {
                    continue;
                }
                const std::int32_t solidBelow = y - nextCeiling + 1;
                context.updateY(solidAbove, solidBelow, fluidHeight, blockY);
                if (!context.ruleHolds()) {
                    context.beginRule();
                    answer = rule(blockX, blockY, blockZ);
                }
                std::optional<std::int32_t> block = answer;
                if (carved && block != bedrock) {
                    const std::optional<std::int32_t> substance = aquifer.computeSubstance(blockX, blockY, blockZ, 0.0);
                    if (substance.has_value()) {
                        carvedTop = carvedTop || solidAbove == 1;
                        if (*substance != air) {
                            blocks.set(x, blockY, z, *substance);
                            if (aquifer.shouldScheduleFluidUpdate()) {
                                chunk.markFluidUpdate(blockX, blockY, blockZ);
                            }
                        }
                        continue;
                    }
                }
                if (carvedTop) {
                    if (block == dirt) {
                        context.updateY(1, solidBelow, fluidHeight, blockY);
                        context.beginRule();
                        answer = rule(blockX, blockY, blockZ);
                        block = answer;
                    }
                    carvedTop = false;
                }
                if (block.has_value()) {
                    blocks.set(x, blockY, z, *block);
                    if (registry::blockFluids::hasFluid(*block)) {
                        chunk.markFluidUpdate(blockX, blockY, blockZ);
                    }
                }
            }

            if (applyRules &&
                (surfaceBiome == "minecraft:frozen_ocean" || surfaceBiome == "minecraft:deep_frozen_ocean")) {
                system.extendFrozenOcean(
                    context.minSurfaceLevel(), surfaceBiome, blockX, blockZ, initialHeight,
                    [&blocks, x, z, minChunkY, maxChunkY, air](std::int32_t y) {
                        return y >= minChunkY && y <= maxChunkY ? blocks.get(x, y, z) : air;
                    },
                    [&](std::int32_t y, std::int32_t state) {
                        if (y >= minChunkY && y <= maxChunkY && !carvedAt(y)) {
                            blocks.set(x, y, z, state);
                            if (state == water) {
                                chunk.markFluidUpdate(blockX, y, blockZ);
                            }
                        }
                    });
            }
        }
    }
    blocks.flush();
}

} // namespace basalt::server::world::terrain
