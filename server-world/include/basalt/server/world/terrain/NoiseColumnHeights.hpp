#pragma once

#include <basalt/server/world/terrain/NoiseRouterData.hpp>

#include <atomic>
#include <cstdint>
#include <vector>

namespace basalt::server::world::terrain {

/// parity: `NoiseBasedChunkGenerator.getBaseHeight` and `getBaseColumn`: one column's own.
class NoiseColumnHeights {
public:
    explicit NoiseColumnHeights(const NoiseRouter& router);

    /// parity: `WORLD_SURFACE_WG`, one above the topmost non-air block.
    [[nodiscard]] std::int32_t surfaceHeight(std::int32_t x, std::int32_t z) const;

    /// parity: `OCEAN_FLOOR_WG`, one above the topmost block that blocks motion.
    [[nodiscard]] std::int32_t oceanFloorHeight(std::int32_t x, std::int32_t z) const;

    [[nodiscard]] bool isSolid(std::int32_t x, std::int32_t y, std::int32_t z) const;

    [[nodiscard]] std::vector<std::int32_t> column(std::int32_t x, std::int32_t z) const;

private:
    /// Every chunk near a structure asks for the same columns; a slot packs the column and its height in one word.
    using HeightMemo = std::vector<std::atomic<std::uint64_t>>;

    template <typename Matches>
    [[nodiscard]] std::int32_t heightOf(HeightMemo& memo, std::int32_t x, std::int32_t z, Matches matches) const;

    const NoiseRouter* router_;
    mutable HeightMemo surfaces_;
    mutable HeightMemo oceanFloors_;
};

} // namespace basalt::server::world::terrain
