#pragma once

#include <array>
#include <cstdint>

namespace basalt::server::runtime::entity {

class ServerEntity;

namespace mobCombat {

[[nodiscard]] double attackReach();

inline constexpr std::int32_t kAttackInterval = 20;

[[nodiscard]] std::array<std::int32_t, 3> blockPosition(const ServerEntity& mob);

} // namespace mobCombat

} // namespace basalt::server::runtime::entity
