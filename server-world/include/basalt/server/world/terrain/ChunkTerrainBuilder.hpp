#pragma once

#include <basalt/server/world/terrain/material/MaterialRules.hpp>

namespace basalt::server::world {
class Chunk;
}

namespace basalt::server::world::terrain {

class NoiseChunk;
struct NoiseRouter;

namespace carver {
struct CarvingMask;
}

/// parity: `ChunkTerrainBuilder.fillChunk`: noise, material rules and carvers in one pass down each column.
void buildChunkTerrain(Chunk& chunk, NoiseChunk& noiseChunk, const NoiseRouter& router,
                       const material::BiomeGetter& biomes, const carver::CarvingMask* mask, bool applyRules);

} // namespace basalt::server::world::terrain
