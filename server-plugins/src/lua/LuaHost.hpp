#pragma once

#include "../wasm/WasmState.hpp"

#include <memory>

namespace basalt::server::plugins::lua {
/// Runs `source` in a sandbox whose imports are the ones of `state`, the same a WASM module links.
[[nodiscard]] wire::wasm::Result<std::unique_ptr<wire::wasm::Guest>>
createLuaHost(wasm::State& state, std::string source, std::size_t memoryBytes, std::int64_t instructionsPerTurn);
} // namespace basalt::server::plugins::lua
