#pragma once

#include <basalt/server/world/Chunk.hpp>

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace basalt::server::world::light {

struct LightChange {
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
};

/// parity: `LightEngine.checkBlock` over a batch, patching light that is already computed.
class LightUpdate {
public:
    using Chunks = std::function<Chunk*(std::int32_t chunkX, std::int32_t chunkZ)>;

    /// Patches every chunk that holds light and answers the loaded ones it reached that hold none.
    static std::vector<Chunk*> apply(const Chunks& chunks, std::span<const LightChange> changes, bool hasSkylight);
};

} // namespace basalt::server::world::light
