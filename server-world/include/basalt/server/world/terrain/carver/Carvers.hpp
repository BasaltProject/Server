#pragma once

#include <basalt/server/world/densityfunction/DensityFunctionJson.hpp>

#include <cstdint>
#include <expected>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace basalt::server::random {
class RandomSource;
}

namespace basalt::server::world {
class Chunk;
}

namespace basalt::server::world::terrain {
class NoiseChunk;
struct NoiseRouter;
} // namespace basalt::server::world::terrain

namespace basalt::server::world::terrain::carver {

/// parity: `CarvingMask`, the carved blocks of one chunk, column by column.
struct CarvingMask {
    std::int32_t minY = 0;
    std::int32_t maxY = 0;
    std::vector<bool> bits;

    CarvingMask(std::int32_t min, std::int32_t max)
        : minY(min), maxY(max), bits(static_cast<std::size_t>(256 * (max - min + 1)), false) {}

    [[nodiscard]] std::int32_t height() const noexcept { return maxY - minY + 1; }

    [[nodiscard]] bool carved(std::int32_t x, std::int32_t y, std::int32_t z) const {
        return y >= minY && y <= maxY && bits[static_cast<std::size_t>(y - minY + (z + (x << 4)) * height())];
    }

    void set(std::int32_t x, std::int32_t y, std::int32_t z) {
        bits[static_cast<std::size_t>(y - minY + (z + (x << 4)) * height())] = true;
    }
};

/// parity: `WorldCarver`, a `cave` or `canyon` carver read from `worldgen/carver`.
class WorldCarver {
public:
    virtual ~WorldCarver() = default;

    [[nodiscard]] virtual bool isStartChunk(random::RandomSource& random) const = 0;

    virtual void carve(random::RandomSource& random, std::int32_t chunkX, std::int32_t chunkZ, std::int32_t sourceX,
                       std::int32_t sourceZ, std::int32_t minGenY, std::int32_t genDepth, CarvingMask& mask) const = 0;
};

using CarverBiome = std::function<const std::string&(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ)>;

class CarverRegistry {
public:
    explicit CarverRegistry(densityfunction::WorldgenReader reader);

    using Carvers = std::vector<std::shared_ptr<const WorldCarver>>;

    [[nodiscard]] const Carvers& forBiome(const std::string& biome);

    /// The carvers of every chunk up to `range` away, x first; `biomeAt` must be the world's own biome source.
    [[nodiscard]] std::vector<const Carvers*> around(std::int32_t chunkX, std::int32_t chunkZ, std::int32_t range,
                                                     const CarverBiome& biomeAt);

private:
    [[nodiscard]] std::shared_ptr<const WorldCarver> carver(const std::string& id);

    densityfunction::WorldgenReader reader_;
    std::shared_mutex mutex_;
    std::map<std::string, std::vector<std::shared_ptr<const WorldCarver>>, std::less<>> biomes_;
    std::map<std::string, std::shared_ptr<const WorldCarver>, std::less<>> carvers_;
    std::mutex sourcesMutex_;
    std::unordered_map<std::uint64_t, const Carvers*> sources_;
};

using CarvingFilter = std::function<bool(std::int32_t, std::int32_t, std::int32_t)>;

/// parity: `NoiseBasedChunkGenerator.generateCarvingMask`.
[[nodiscard]] CarvingMask carvingMask(const Chunk& chunk, std::int64_t seed, const NoiseRouter& router,
                                      CarverRegistry& registry, const CarverBiome& biomeAt,
                                      const CarvingFilter* filter = nullptr);

void carveShape(Chunk& chunk, const NoiseRouter& router, const CarverBiome& biomeAt);

} // namespace basalt::server::world::terrain::carver
