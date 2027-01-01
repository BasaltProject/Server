#pragma once

#include <basalt/wire/common/logging/Logger.hpp>

#include <expected>
#include <string>
#include <vector>

namespace basalt::server::runtime::bukkit {
struct BukkitRuntimeFiles {
    std::string shimLibjvm;
    std::string shimBootClasspath;
    std::string hotspotAgent;
    std::string runtimeJar;
    std::vector<std::string> libraries;
};

/// Unpacks the embedded runtime and fetches the libraries it lists, mod loader ones only when `mods`, or says why not.
[[nodiscard]] std::expected<BukkitRuntimeFiles, std::string> locateRuntime(const wire::common::Logger& logger,
                                                                           bool mods);
} // namespace basalt::server::runtime::bukkit
