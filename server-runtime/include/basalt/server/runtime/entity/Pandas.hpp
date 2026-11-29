#pragma once

#include <cstdint>
#include <string_view>

namespace basalt::server::runtime::entity {

class ServerEntity;

/// parity: `Panda`'s flags, genes and what they let it do.
namespace pandas {

inline constexpr std::uint8_t kSneezing = 2;
inline constexpr std::uint8_t kRolling = 4;
inline constexpr std::uint8_t kSitting = 8;
inline constexpr std::uint8_t kOnBack = 16;

[[nodiscard]] bool isPanda(const ServerEntity& mob);

/// parity: `Gene.getVariantFromGenes`: a recessive gene needs both copies.
[[nodiscard]] std::string_view variant(const ServerEntity& panda);

/// parity: `Panda.canPerformAction`.
[[nodiscard]] bool canAct(const ServerEntity& panda);

} // namespace pandas

} // namespace basalt::server::runtime::entity
