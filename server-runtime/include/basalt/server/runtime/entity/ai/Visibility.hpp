#pragma once

#include <cstdint>
#include <string_view>

namespace basalt::server::runtime::entity {

class ServerEntity;

namespace ai {

struct PlayerView;

/// parity: `LivingEntity.getVisibilityPercent`, the share of the follow range at which `looker` notices someone.
[[nodiscard]] double visibility(std::string_view looker, bool sneaking, bool invisible, std::int32_t armorPieces,
                                std::string_view headItem);

[[nodiscard]] double visibility(const ServerEntity& looker, const PlayerView& player);

[[nodiscard]] double visibility(const ServerEntity& looker, const ServerEntity& target);

} // namespace ai

} // namespace basalt::server::runtime::entity
