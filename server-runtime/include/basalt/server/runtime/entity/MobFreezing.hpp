#pragma once

#include <cstdint>

namespace basalt::server::runtime::entity {

class ServerEntity;

namespace mobFreezing {

inline constexpr std::int32_t kTicksRequired = 140;
inline constexpr std::uint8_t kTicksFrozenIndex = 7;

[[nodiscard]] bool wearsImmune(const ServerEntity& mob);

[[nodiscard]] bool canFreeze(const ServerEntity& mob);

/// One turn of frost; returns the freeze damage owed.
[[nodiscard]] float tick(ServerEntity& mob, bool inPowderSnow);

} // namespace mobFreezing

} // namespace basalt::server::runtime::entity
