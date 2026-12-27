#pragma once

#include <basalt/wire/common/toml/Toml.hpp>

#include <atomic>
#include <cstdint>
#include <expected>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::runtime::config {

/// The few options an operator may change while the server runs; every connection reads them from here.
struct LiveTuning {
    std::atomic<bool> forceGamemode{false};
    std::atomic<bool> enforceWhitelist{false};
    std::atomic<bool> acceptsTransfers{false};
    std::atomic<bool> allowFlight{false};
    std::atomic<bool> statusReplies{true};
    std::atomic<std::int32_t> entityBroadcastRangePercentage{100};
};

struct ServerTuning {
    std::shared_ptr<LiveTuning> live = std::make_shared<LiveTuning>();

    std::string brand;
    std::vector<std::string> startupCommands;
    bool forceGamemode = false;
    std::string usernamePattern;
    bool acceptsTransfers = false;
    bool allowFlight = false;
    bool preventProxyConnections = false;
    bool enforceWhitelist = false;
    std::int32_t playerAutosaveSeconds = 0;
    std::int32_t playerIdleTimeoutMinutes = 0;
    std::int32_t entityBroadcastRangePercentage = 100;
    std::int32_t maxChainedNeighborUpdates = 1000000;
    std::int32_t maxWorldSize = 29999984;

    std::int32_t compressionThreshold = 256;
    std::int32_t compressionLevel = -1;
    std::int32_t maxJoinsPerTick = 0;
    std::int32_t opPermissionLevel = 4;
    bool broadcastConsoleToOps = true;
    bool broadcastRconToOps = true;
    bool statusReplies = true;
    bool proxyProtocol = false;
    bool tcpNoDelay = true;
    bool queryEnabled = false;
    std::int32_t queryPort = 25565;
    std::int32_t connectionThrottleMs = 0;
    std::int32_t maxConnectionsPerAddress = 0;

    bool restartOnCrash = true;
    bool keepPlayersOnRestart = true;

    std::int32_t watchdogSeconds = 60;
    std::int32_t chunkSendRate = 0;
    std::string timingsUrl = "https://basaltmc.org";
    std::string timingsCaFile;

    bool logIps = true;

    [[nodiscard]] static std::expected<ServerTuning, std::string> fromToml(const wire::common::toml::TomlTable& root,
                                                                           std::string_view path);
};

} // namespace basalt::server::runtime::config
