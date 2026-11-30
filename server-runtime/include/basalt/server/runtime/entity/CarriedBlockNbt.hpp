#pragma once

#include <basalt/wire/nbt/NbtTag.hpp>

#include <cstdint>
#include <optional>

/// parity: an enderman's `carriedBlockState`, written as `BlockState.CODEC` writes one.
namespace basalt::server::runtime::entity::carriedBlockNbt {

[[nodiscard]] std::optional<std::int32_t> read(const wire::nbt::NbtCompound& tag);

void write(wire::nbt::NbtCompound& tag, std::optional<std::int32_t> stateId);

} // namespace basalt::server::runtime::entity::carriedBlockNbt
