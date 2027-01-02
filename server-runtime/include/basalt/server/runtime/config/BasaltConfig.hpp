#pragma once

#include <basalt/server/remote/RemoteSettings.hpp>
#include <basalt/server/runtime/config/ConfigDirectory.hpp>
#include <basalt/server/runtime/config/ServerTuning.hpp>
#include <basalt/wire/auth/forwarding/ProxyForwarding.hpp>
#include <basalt/wire/common/JavaChoice.hpp>
#include <basalt/wire/common/logging/LogLevel.hpp>
#include <basalt/wire/common/logging/Logger.hpp>
#include <basalt/wire/common/toml/Toml.hpp>
#include <basalt/wire/packhost/PackSettings.hpp>

#include <cstdint>
#include <expected>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::runtime::config {

enum class ColorMode : std::uint8_t { Auto, Always, Never };

[[nodiscard]] std::string_view colorModeName(ColorMode mode) noexcept;

struct BasaltConfig {
    static constexpr std::string_view kFileName = "server.toml";

    bool javaEnabled = true;
    std::int32_t port = 25565;
    std::string javaBind = "0.0.0.0";
    bool javaDualStack = false;

    bool bedrockEnabled = true;
    std::int32_t bedrockPort = 19132;
    std::string bedrockPrefix = ".";
    /// "both", "raknet" or "nethernet": which transports Bedrock clients may connect over.
    std::string bedrockTransport = "both";
    /// UDP port of NetherNet's WebRTC traffic; 0 picks one that does not clash with RakNet's.
    std::int32_t bedrockNetherNetPort = 0;
    /// The address NetherNet tells clients to send to; empty uses the one they reached the server on.
    std::string bedrockAdvertiseAddress;
    std::int32_t maxPlayers = 80;
    bool onlineMode = true;
    bool offlineSkins = true;
    /// parity: `enforce-secure-profile`, which only matters in online mode.
    bool enforceSecureProfile = true;
    /// parity: `bug-report-link`; empty sends no server links.
    std::string bugReportLink;
    wire::packhost::PackSettings resourcePacks;
    std::string gamemode = "survival";
    bool whitelist = false;
    /// parity: `pause-when-empty-seconds`.
    std::int32_t pauseWhenEmptySeconds = 60;
    /// parity: `spawn-protection`.
    std::int32_t spawnProtection = 16;
    bool updateChecker = true;
    wire::auth::forwarding::ProxyForwarding forwarding;
    remote::RemoteSettings remote;
    ServerTuning tuning;
    wire::common::LogLevel logLevel = wire::common::LogLevel::Info;
    bool logToFile = true;
    std::int32_t logKeepDays = 14;
    ColorMode logColor = ColorMode::Auto;
    bool generationMetrics = false;

    bool regional = false;
    std::int32_t regionThreads = 0;

    bool pluginsEnabled = true;
    std::int64_t pluginMemoryBytes = 32LL * 1024 * 1024;
    std::int64_t pluginLuaInstructionsPerTurn = 250000;
    wire::common::JavaChoice pluginJava;
    std::map<std::string, std::vector<std::string>, std::less<>> pluginAllowances;
    std::string orphanData = "warn";
    std::vector<std::string> pluginTrustedKeys;
    /// Where `/plugins install` downloads from. Empty turns those commands off.
    std::string pluginMarketplace = "https://basaltmc.org";
    /// A file with the CA to trust for the marketplace, for one behind a private authority.
    std::string pluginMarketplaceCaFile;

    /// parity: `initial-enabled-packs` and `initial-disabled-packs`.
    std::vector<std::string> initialEnabledPacks{"vanilla"};
    std::vector<std::string> initialDisabledPacks;

    /// parity: `function-permission-level`, what a function's commands may do.
    std::int32_t functionPermissionLevel = 2;

    [[nodiscard]] static std::expected<BasaltConfig, std::string> fromToml(const wire::common::toml::TomlTable& root,
                                                                           std::string_view path);

    [[nodiscard]] static std::expected<BasaltConfig, std::string>
    load(const ConfigDirectory& directory = ConfigDirectory{},
         const std::string& legacyPropertiesPath = "server.properties",
         const wire::common::Logger& logger = wire::common::Logger{"Config"}, bool announce = true);

    [[nodiscard]] static std::expected<BasaltConfig, std::string>
    peek(const ConfigDirectory& directory = ConfigDirectory{},
         const std::string& legacyPropertiesPath = "server.properties");

    [[nodiscard]] static std::optional<std::string>
    legacyMotd(const std::string& legacyPropertiesPath = "server.properties");
};

[[nodiscard]] std::map<std::string, std::string, std::less<>> parseJavaProperties(std::string_view text);

[[nodiscard]] std::string mergeLegacyProperties(std::string_view templateText,
                                                const std::map<std::string, std::string, std::less<>>& legacy);

} // namespace basalt::server::runtime::config
