#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/world/terrain/NoiseChunk.hpp>
#include <basalt/server/world/terrain/NoiseColumnHeights.hpp>

namespace basalt::server::world::terrain {
namespace {

constexpr int kMemoBits = 12;
constexpr std::uint64_t kHeightMask = 0xFFF;

} // namespace

NoiseColumnHeights::NoiseColumnHeights(const NoiseRouter& router)
    : router_(&router), surfaces_(std::size_t{1} << kMemoBits), oceanFloors_(std::size_t{1} << kMemoBits) {
    for (HeightMemo* memo : {&surfaces_, &oceanFloors_}) {
        for (std::atomic<std::uint64_t>& slot : *memo) {
            slot.store(kHeightMask, std::memory_order_relaxed);
        }
    }
}

std::vector<std::int32_t> NoiseColumnHeights::column(std::int32_t x, std::int32_t z) const {
    NoiseChunk noiseChunk{*router_, nullptr,
                          densityfunction::DensityVolume{1, router_->height, 1, x, router_->minY, z}};
    const std::vector<float> density = noiseChunk.finalDensity();
    std::vector<std::int32_t> states(density.size());
    // parity: top down, the order the aquifer's own caches fill in.
    for (std::int32_t y = router_->height - 1; y >= 0; --y) {
        const std::optional<std::int32_t> substance = noiseChunk.aquifer().computeSubstance(
            x, router_->minY + y, z, static_cast<double>(density[static_cast<std::size_t>(y)]));
        states[static_cast<std::size_t>(y)] = substance.value_or(router_->defaultBlock);
    }
    return states;
}

template <typename Matches>
std::int32_t NoiseColumnHeights::heightOf(HeightMemo& memo, std::int32_t x, std::int32_t z, Matches matches) const {
    const std::uint64_t column = (static_cast<std::uint64_t>(static_cast<std::uint32_t>(x) & 0x3FFFFFFU) << 38) |
                                 (static_cast<std::uint64_t>(static_cast<std::uint32_t>(z) & 0x3FFFFFFU) << 12);
    std::atomic<std::uint64_t>& slot = memo[(column * 0x9E3779B97F4A7C15ULL) >> (64 - kMemoBits)];
    const std::uint64_t known = slot.load(std::memory_order_relaxed);
    if ((known & ~kHeightMask) == column && (known & kHeightMask) != kHeightMask) {
        return router_->minY + static_cast<std::int32_t>(known & kHeightMask);
    }
    const std::vector<std::int32_t> states = this->column(x, z);
    std::int32_t above = router_->height;
    while (above > 0 && !matches(states[static_cast<std::size_t>(above - 1)])) {
        --above;
    }
    if (static_cast<std::uint64_t>(above) < kHeightMask) {
        slot.store(column | static_cast<std::uint64_t>(above), std::memory_order_relaxed);
    }
    return router_->minY + above;
}

std::int32_t NoiseColumnHeights::surfaceHeight(std::int32_t x, std::int32_t z) const {
    return heightOf(surfaces_, x, z, [](std::int32_t state) { return !registry::blocks::isAir(state); });
}

std::int32_t NoiseColumnHeights::oceanFloorHeight(std::int32_t x, std::int32_t z) const {
    return heightOf(oceanFloors_, x, z, [](std::int32_t state) {
        return !registry::blocks::isAir(state) && !registry::blockFluids::hasFluid(state);
    });
}

bool NoiseColumnHeights::isSolid(std::int32_t x, std::int32_t y, std::int32_t z) const {
    if (y < router_->minY || y >= router_->minY + router_->height) {
        return false;
    }
    return column(x, z)[static_cast<std::size_t>(y - router_->minY)] == router_->defaultBlock;
}

} // namespace basalt::server::world::terrain
