#include <basalt/server/world/terrain/BiomeUpscaler.hpp>
#include <basalt/server/world/terrain/BiomeZoomer.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain::biomeUpscaler {
namespace {

// The chunk's 4 cells and one more on each side.
constexpr std::int32_t kSize = 6;

/// parity: `CachedChunkBiomeResolver`.
class Window {
public:
    Window(const Chunk& chunk, std::optional<std::int64_t> seed, const NoiseRegion& noiseRegion)
        : seed_(seed), minQuartX_(chunk.chunkX() * 4 - 1), minQuartY_((chunk.verticalBounds().minY() >> 2) - 1),
          minQuartZ_(chunk.chunkZ() * 4 - 1), height_(chunk.verticalBounds().height() / 4 + 2) {
        const std::size_t cells = static_cast<std::size_t>(kSize * kSize * height_);
        biomes_.resize(cells);
        if (seed_.has_value()) {
            offsets_.resize(cells);
            known_.assign(cells, false);
        }
        // parity: `PalettedContainer.fromInitializer`, ties in the biome search follow the order of the questions.
        fill(noiseRegion, 1, 5, 1, 5);
        constexpr std::array<std::pair<std::int32_t, std::int32_t>, 3> kSides = {{{0, 1}, {1, 5}, {5, 6}}};
        for (const auto& [fromX, toX] : kSides) {
            for (const auto& [fromZ, toZ] : kSides) {
                if (fromX != 1 || fromZ != 1) {
                    fill(noiseRegion, fromX, toX, fromZ, toZ);
                }
            }
        }
        for (std::int32_t x = 0; x < kSize; ++x) {
            for (std::int32_t z = 0; z < kSize; ++z) {
                biomes_[index(x, 0, z)] = biomes_[index(x, 1, z)];
                biomes_[index(x, height_ - 1, z)] = biomes_[index(x, height_ - 2, z)];
            }
        }
    }

    [[nodiscard]] std::int32_t at(std::int32_t x, std::int32_t y, std::int32_t z) const {
        return biomes_[index(x, y, z)];
    }

    [[nodiscard]] bool uniformAround(std::int32_t sectionY) const {
        const std::int32_t first = sectionY * 4;
        const std::int32_t biome = at(0, first, 0);
        for (std::int32_t x = 0; x < kSize; ++x) {
            for (std::int32_t z = 0; z < kSize; ++z) {
                const auto* column = &biomes_[index(x, first, z)];
                if (!std::all_of(column, column + kSize, [biome](std::int32_t other) { return other == biome; })) {
                    return false;
                }
            }
        }
        return true;
    }

    [[nodiscard]] bool uniformCell(std::int32_t x, std::int32_t y, std::int32_t z) const {
        const std::int32_t biome = at(x, y, z);
        return at(x, y, z + 1) == biome && at(x, y + 1, z) == biome && at(x, y + 1, z + 1) == biome &&
               at(x + 1, y, z) == biome && at(x + 1, y, z + 1) == biome && at(x + 1, y + 1, z) == biome &&
               at(x + 1, y + 1, z + 1) == biome;
    }

    /// The zoomed biome of a block given relative to the chunk's corner at the bottom of the world.
    [[nodiscard]] std::int32_t zoomed(std::int32_t blockX, std::int32_t blockY, std::int32_t blockZ) {
        const std::int32_t x = blockX - 2;
        const std::int32_t y = blockY - 2;
        const std::int32_t z = blockZ - 2;
        const std::int32_t parentX = (x >> 2) + 1;
        const std::int32_t parentY = (y >> 2) + 1;
        const std::int32_t parentZ = (z >> 2) + 1;
        const double fractionX = static_cast<double>(x & 3) / 4.0;
        const double fractionY = static_cast<double>(y & 3) / 4.0;
        const double fractionZ = static_cast<double>(z & 3) / 4.0;
        std::int32_t closest = 0;
        double best = std::numeric_limits<double>::infinity();
        for (std::int32_t corner = 0; corner < 8; ++corner) {
            const bool upperX = (corner & 4) != 0;
            const bool upperY = (corner & 2) != 0;
            const bool upperZ = (corner & 1) != 0;
            const BiomeZoomer::Offsets& offsets =
                offsetsAt(parentX + (upperX ? 1 : 0), parentY + (upperY ? 1 : 0), parentZ + (upperZ ? 1 : 0));
            const double dx = (upperX ? fractionX - 1.0 : fractionX) + offsets.x;
            const double dy = (upperY ? fractionY - 1.0 : fractionY) + offsets.y;
            const double dz = (upperZ ? fractionZ - 1.0 : fractionZ) + offsets.z;
            const double distance = dx * dx + dy * dy + dz * dz;
            if (best > distance) {
                closest = corner;
                best = distance;
            }
        }
        return at(parentX + ((closest & 4) != 0 ? 1 : 0), parentY + ((closest & 2) != 0 ? 1 : 0),
                  parentZ + ((closest & 1) != 0 ? 1 : 0));
    }

private:
    void fill(const NoiseRegion& noiseRegion, std::int32_t fromX, std::int32_t toX, std::int32_t fromZ,
              std::int32_t toZ) {
        const NoiseBiome noiseBiome = noiseRegion(minQuartX_ + fromX, minQuartZ_ + fromZ, toX - fromX, toZ - fromZ);
        for (std::int32_t section = 0; section < (height_ - 2) / 4; ++section) {
            for (std::int32_t x = fromX; x < toX; ++x) {
                for (std::int32_t y = section * 4 + 1; y < section * 4 + 5; ++y) {
                    for (std::int32_t z = fromZ; z < toZ; ++z) {
                        biomes_[index(x, y, z)] = noiseBiome(minQuartX_ + x, minQuartY_ + y, minQuartZ_ + z);
                    }
                }
            }
        }
    }

    [[nodiscard]] std::size_t index(std::int32_t x, std::int32_t y, std::int32_t z) const {
        return static_cast<std::size_t>((x * kSize + z) * height_ + y);
    }

    [[nodiscard]] const BiomeZoomer::Offsets& offsetsAt(std::int32_t x, std::int32_t y, std::int32_t z) {
        const std::size_t at = index(x, y, z);
        if (!known_[at]) {
            offsets_[at] = BiomeZoomer::offsetsAt(*seed_, minQuartX_ + x, minQuartY_ + y, minQuartZ_ + z);
            known_[at] = true;
        }
        return offsets_[at];
    }

    std::optional<std::int64_t> seed_;
    std::int32_t minQuartX_;
    std::int32_t minQuartY_;
    std::int32_t minQuartZ_;
    std::int32_t height_;
    std::vector<std::int32_t> biomes_;
    std::vector<BiomeZoomer::Offsets> offsets_;
    std::vector<bool> known_;
};

} // namespace

void upscale(Chunk& chunk, std::optional<std::int64_t> zoomSeed, const NoiseRegion& noiseRegion) {
    Window window{chunk, zoomSeed, noiseRegion};
    std::array<std::int32_t, ChunkSection::kBiomes> blocks{};
    for (std::int32_t section = 0; section < static_cast<std::int32_t>(chunk.sectionCount()); ++section) {
        ChunkSection& target = chunk.section(static_cast<std::size_t>(section));
        if (window.uniformAround(section)) {
            target.fillBiome(window.at(1, section * 4 + 1, 1));
            continue;
        }
        if (!zoomSeed.has_value()) {
            for (std::int32_t block = 0; block < static_cast<std::int32_t>(blocks.size()); ++block) {
                blocks[static_cast<std::size_t>(block)] = window.at(
                    ((block & 15) >> 2) + 1, section * 4 + ((block >> 8) >> 2) + 1, (((block >> 4) & 15) >> 2) + 1);
            }
            target.setBiomeIds(blocks);
            continue;
        }
        // parity: `fillUpscaledBiomes`, whole spans between eight equal noise biomes need no zoom.
        const auto first = [](std::int32_t cell) { return std::max(cell * 4 - 2, 0); };
        const auto last = [](std::int32_t cell) { return std::min(cell * 4 + 2, 16); };
        for (std::int32_t cellX = 0; cellX < 5; ++cellX) {
            for (std::int32_t cellZ = 0; cellZ < 5; ++cellZ) {
                for (std::int32_t cellY = 0; cellY < 5; ++cellY) {
                    const std::int32_t windowY = section * 4 + cellY;
                    const bool uniform = window.uniformCell(cellX, windowY, cellZ);
                    for (std::int32_t y = first(cellY); y < last(cellY); ++y) {
                        for (std::int32_t z = first(cellZ); z < last(cellZ); ++z) {
                            for (std::int32_t x = first(cellX); x < last(cellX); ++x) {
                                blocks[static_cast<std::size_t>((y << 8) | (z << 4) | x)] =
                                    uniform ? window.at(cellX, windowY, cellZ) : window.zoomed(x, section * 16 + y, z);
                            }
                        }
                    }
                }
            }
        }
        target.setBiomeIds(blocks);
    }
}

} // namespace basalt::server::world::terrain::biomeUpscaler
