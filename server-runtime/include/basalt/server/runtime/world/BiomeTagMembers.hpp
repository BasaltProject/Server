#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace basalt::server::runtime::world::biomeTagMembers {

/// Installs the reader of vanilla's data entries, once at startup.
void install(std::function<std::optional<std::string>(std::string_view)> readEntry);

/// parity: `Holder.is(TagKey)` for a biome, false while no reader is installed or the tag is unknown.
[[nodiscard]] bool contains(const std::string& tag, const std::string& biome);

} // namespace basalt::server::runtime::world::biomeTagMembers
