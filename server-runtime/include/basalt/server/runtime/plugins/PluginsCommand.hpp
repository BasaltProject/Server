#pragma once

#include <basalt/server/plugins/PluginHost.hpp>
#include <basalt/server/runtime/bukkit/JavaPluginScan.hpp>
#include <basalt/server/runtime/command/CommandDispatcher.hpp>
#include <basalt/wire/market/MarketDesk.hpp>

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace basalt::server::runtime::plugins {

/// What the marketplace subcommands need from the server.
struct MarketHooks {
    /// An empty address leaves the subcommands out.
    wire::market::MarketSettings settings;
    /// Hands a task to the thread plugins live on.
    std::function<void(std::function<void()>)> postToPlugins;
    /// Delivers a message to whoever asked: the player with that uuid, or the console when it is empty.
    std::function<void(const std::string& requester, const wire::text::Component&)> tell;
};

class PluginsCommand final : public command::Command {
public:
    explicit PluginsCommand(server::plugins::PluginHost& host,
                            std::function<std::optional<std::string>()> databasePath = {},
                            std::function<std::vector<bukkit::JavaPluginJar>()> javaPlugins = {},
                            MarketHooks market = {});

    void build(const command::CommandNodeBuilder& root) const override;

private:
    [[nodiscard]] std::int32_t listOrphans(const command::CommandContext& context) const;

    [[nodiscard]] std::int32_t purge(const command::CommandContext& context, bool dryRun) const;

    [[nodiscard]] std::optional<std::string> backup() const;

    void buildMarket(const command::CommandNodeBuilder& root) const;

    [[nodiscard]] wire::market::Say sayTo(const command::CommandContext& context) const;

    /// Loads what was just downloaded, in place of the versions that were running.
    void loadChanged(const std::vector<std::string>& ids, const wire::market::Say& say) const;

    server::plugins::PluginHost* host_;
    std::function<std::optional<std::string>()> databasePath_;
    std::function<std::vector<bukkit::JavaPluginJar>()> javaPlugins_;
    MarketHooks market_;
    std::unique_ptr<wire::market::MarketDesk> desk_;
};

} // namespace basalt::server::runtime::plugins
