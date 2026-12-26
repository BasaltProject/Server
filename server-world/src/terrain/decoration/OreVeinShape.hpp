#pragma once

#include <basalt/wire/common/Mth.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace basalt::server::world::terrain::decoration {

struct OreSphere {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double radius = 0.0;
};

struct OreVeinBox {
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
    std::int32_t sizeXZ = 0;
    std::int32_t sizeY = 0;
};

/// parity: `OreFeature`'s own pass that drops a sphere wholly inside another.
void removeContainedSpheres(std::span<OreSphere> spheres);

/// parity: `OreFeature.doPlace`'s walk: each block once, by sphere, then x, y and z, from `lowest` to `highest`.
template <typename Visit>
void forEachVeinBlock(std::span<const OreSphere> spheres, const OreVeinBox& box, std::int32_t lowest,
                      std::int32_t highest, Visit&& visit) {
    namespace mth = wire::common::mth;
    // A row of z is one word: the codec stops a vein at size 64, whose box is 26 wide.
    constexpr std::size_t kWidest = 64;
    thread_local std::vector<std::uint64_t> tested;
    tested.assign(static_cast<std::size_t>(box.sizeXZ + 1) * static_cast<std::size_t>(box.sizeY + 1), 0);
    std::array<double, kWidest> alongY{};
    std::array<double, kWidest> alongZ{};
    for (const OreSphere& sphere : spheres) {
        const double radius = sphere.radius;
        if (radius < 0.0) {
            continue;
        }
        const std::int32_t minX = std::max(mth::floor(sphere.x - radius), box.x);
        const std::int32_t minY = std::max(mth::floor(sphere.y - radius), box.y);
        const std::int32_t minZ = std::max(mth::floor(sphere.z - radius), box.z);
        const std::int32_t maxX = std::max(mth::floor(sphere.x + radius), minX);
        const std::int32_t maxY = std::max(mth::floor(sphere.y + radius), minY);
        const std::int32_t maxZ = std::max(mth::floor(sphere.z + radius), minZ);
        // parity: distances are divided by the radius before comparing, which differs from squared in floating point.
        const auto squared = [radius](std::int32_t block, double center) {
            const double distance = (block + 0.5 - center) / radius;
            return distance * distance;
        };
        for (std::int32_t y = minY; y <= maxY; ++y) {
            alongY[static_cast<std::size_t>(y - minY)] = squared(y, sphere.y);
        }
        for (std::int32_t z = minZ; z <= maxZ; ++z) {
            alongZ[static_cast<std::size_t>(z - minZ)] = squared(z, sphere.z);
        }
        for (std::int32_t x = minX; x <= maxX; ++x) {
            const double alongX = squared(x, sphere.x);
            if (alongX >= 1.0) {
                continue;
            }
            for (std::int32_t y = std::max(minY, lowest); y <= std::min(maxY, highest); ++y) {
                const double inPlane = alongX + alongY[static_cast<std::size_t>(y - minY)];
                if (inPlane >= 1.0) {
                    continue;
                }
                std::uint64_t row = 0;
                for (std::int32_t z = minZ; z <= maxZ; ++z) {
                    const bool inside = inPlane + alongZ[static_cast<std::size_t>(z - minZ)] < 1.0;
                    row |= static_cast<std::uint64_t>(inside ? 1 : 0) << (z - box.z);
                }
                std::uint64_t& seen = tested[static_cast<std::size_t>((x - box.x) * (box.sizeY + 1) + y - box.y)];
                for (std::uint64_t fresh = row & ~seen; fresh != 0; fresh &= fresh - 1) {
                    visit(x, y, box.z + std::countr_zero(fresh));
                }
                seen |= row;
            }
        }
    }
}

} // namespace basalt::server::world::terrain::decoration
