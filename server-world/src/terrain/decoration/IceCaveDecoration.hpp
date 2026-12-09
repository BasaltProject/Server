#pragma once

#include <basalt/server/random/RandomSource.hpp>
#include <basalt/server/world/terrain/decoration/PlacementRegion.hpp>
#include <basalt/server/world/terrain/surface/SurfaceRuleEnvironment.hpp>

#include <cstdint>

namespace basalt::server::world::terrain::decoration::iceCaveDecoration {

enum class Feature : std::uint8_t { SnowLayers, IceCrystals, Crevasses };

/// Runs one placed feature of the ice caves over the region's chunk, with `random` already feature seeded.
void place(PlacementRegion& region, random::RandomSource& random, const surface::SurfaceRuleEnvironment& environment,
           Feature feature);

} // namespace basalt::server::world::terrain::decoration::iceCaveDecoration
