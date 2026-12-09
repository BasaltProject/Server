#pragma once

#include <basalt/server/world/climate/Climate.hpp>
#include <basalt/server/world/densityfunction/DensityFunction.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace basalt::server::world::densityfunction {
class RandomState;
class SamplerContext;
} // namespace basalt::server::world::densityfunction

namespace basalt::server::world::climate {

/// A box of quarts, in absolute quart coordinates.
struct QuartBox {
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
    std::int32_t sizeX = 0;
    std::int32_t sizeY = 0;
    std::int32_t sizeZ = 0;

    [[nodiscard]] constexpr std::size_t indexOf(std::int32_t quartX, std::int32_t quartY,
                                                std::int32_t quartZ) const noexcept {
        return static_cast<std::size_t>((quartY - y) + (((quartX - x) + ((quartZ - z) * sizeX)) * sizeY));
    }
};

/// parity: `ChunkGenerator.doCreateNoiseBiomes`, chunk by chunk and section by section with x slowest and z fastest,
/// the order the tree's last leaf, and so a tie between two equally distant biomes, depends on.
template <typename Visit>
void forEachQuartInVanillaOrder(const QuartBox& box, Visit&& visit) {
    const auto floorDiv4 = [](std::int32_t value) { return value >= 0 ? value / 4 : -((3 - value) / 4); };
    const std::int32_t lastX = box.x + box.sizeX - 1;
    const std::int32_t lastY = box.y + box.sizeY - 1;
    const std::int32_t lastZ = box.z + box.sizeZ - 1;
    for (std::int32_t chunkZ = floorDiv4(box.z); chunkZ <= floorDiv4(lastZ); ++chunkZ) {
        for (std::int32_t chunkX = floorDiv4(box.x); chunkX <= floorDiv4(lastX); ++chunkX) {
            for (std::int32_t section = floorDiv4(box.y); section <= floorDiv4(lastY); ++section) {
                for (std::int32_t x = chunkX * 4; x < chunkX * 4 + 4; ++x) {
                    for (std::int32_t y = section * 4; y < section * 4 + 4; ++y) {
                        for (std::int32_t z = chunkZ * 4; z < chunkZ * 4 + 4; ++z) {
                            if (x >= box.x && x <= lastX && y >= box.y && y <= lastY && z >= box.z && z <= lastZ) {
                                visit(x, y, z);
                            }
                        }
                    }
                }
            }
        }
    }
}

/// parity: `Climate.Sampler`.
class Sampler {
public:
    Sampler(densityfunction::RandomState& state, const densityfunction::Function& temperature,
            const densityfunction::Function& humidity, const densityfunction::Function& continentalness,
            const densityfunction::Function& erosion, const densityfunction::Function& depth,
            const densityfunction::Function& weirdness);

    [[nodiscard]] TargetPoint sample(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ,
                                     densityfunction::SamplerContext* context = nullptr) const;

    /// parity: `MultiNoiseBiomeSource.createResolverForChunk`, a volume rounds unlike single points.
    [[nodiscard]] std::vector<TargetPoint> sampleIn(const QuartBox& box,
                                                    densityfunction::SamplerContext* context = nullptr) const;

private:
    densityfunction::Sampler temperature_;
    densityfunction::Sampler humidity_;
    densityfunction::Sampler continentalness_;
    densityfunction::Sampler erosion_;
    densityfunction::Sampler depth_;
    densityfunction::Sampler weirdness_;
};

} // namespace basalt::server::world::climate
