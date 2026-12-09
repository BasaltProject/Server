#pragma once

#include <basalt/server/world/Chunk.hpp>

#include <cstdint>
#include <functional>
#include <optional>

namespace basalt::server::world::terrain::biomeUpscaler {

/// The noise biome id at absolute quart coordinates; `quartY` is already inside the chunk.
using NoiseBiome = std::function<std::int32_t(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ)>;

/// The lookup for one box of quart columns, asked before any biome inside it.
using NoiseRegion =
    std::function<NoiseBiome(std::int32_t quartX, std::int32_t quartZ, std::int32_t sizeX, std::int32_t sizeZ)>;

/// Fills the chunk's per-block biomes; without a zoom seed a block takes the biome of its own cell.
void upscale(Chunk& chunk, std::optional<std::int64_t> zoomSeed, const NoiseRegion& noiseRegion);

} // namespace basalt::server::world::terrain::biomeUpscaler
