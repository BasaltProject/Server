#pragma once

#include <basalt/server/runtime/world/BlockChange.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <cstdint>
#include <vector>

namespace basalt::server::runtime::world::brittleIce {

/// parity: `BrittleIceBlock.stepOn`; the booked tick is only its cooldown.
void stepOn(WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, std::vector<BlockChange>& changes);

[[nodiscard]] bool isBrittleIce(std::int32_t stateId);

} // namespace basalt::server::runtime::world::brittleIce
