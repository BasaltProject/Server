#pragma once

#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace basalt::server::world::terrain {

inline constexpr std::int32_t kVegetalDecorationStep = 9;

[[nodiscard]] inline std::int32_t stateIdOf(std::string_view path) {
    const registry::BlockState* found = registry::blocks::named(path);
    if (found == nullptr) {
        throw std::runtime_error{"unknown block '" + std::string{path} + "'"};
    }
    return found->stateId;
}

[[nodiscard]] inline std::string pathOf(std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    return block == nullptr ? std::string{} : std::string{block->path()};
}

[[nodiscard]] inline std::string_view biomePath(std::string_view id) {
    const std::size_t colon = id.find(':');
    return colon == std::string_view::npos ? id : id.substr(colon + 1);
}

/// parity: `matching_fluids` for `minecraft:water`, which flowing water is not.
[[nodiscard]] inline bool isSourceWaterFluid(std::int32_t stateId) {
    if (!registry::blockFluids::hasWaterFluid(stateId)) {
        return false;
    }
    const auto properties = registry::blockStateDefinitions::propertiesOf(stateId);
    const auto level = properties.find("level");
    return level == properties.end() || level->second == "0";
}

} // namespace basalt::server::world::terrain
