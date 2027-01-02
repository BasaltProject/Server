#include <basalt/server/runtime/command/ArgumentTypes.hpp>
#include <basalt/server/runtime/plugins/PluginsCommand.hpp>

#include <algorithm>
#include <utility>

namespace basalt::server::runtime::plugins {
namespace {
using wire::market::Line;
using wire::market::Say;
using wire::market::Tone;
using wire::text::Component;

Component componentOf(const Line& line) {
    const auto color = line.tone == Tone::Good  ? wire::text::kGreen
                       : line.tone == Tone::Bad ? wire::text::kRed
                                                : wire::text::kGray;
    Component text = Component::text(line.text, color);
    if (line.url.empty()) {
        return text;
    }
    return text.append(Component::text(" " + line.url, wire::text::kAqua)
                           .underlined()
                           .clickEvent(wire::text::ClickEvent::openUrl(line.url)));
}

std::string argumentOf(const command::CommandContext& context, std::string_view name) {
    const std::string* value = context.get<std::string>(name);
    return value == nullptr ? std::string{} : *value;
}
} // namespace

Say PluginsCommand::sayTo(const command::CommandContext& context) const {
    const player::PlayerSession* player = context.source().player();
    const std::string requester = player == nullptr ? std::string{} : player->uuid().toString();
    return [this, requester](const Line& line) {
        market_.postToPlugins([this, requester, message = componentOf(line)] { market_.tell(requester, message); });
    };
}

void PluginsCommand::loadChanged(const std::vector<std::string>& ids, const Say& say) const {
    // Unloading one takes down the ones that depend on it, which then have to come back too.
    std::vector<std::string> stopped;
    for (const std::string& id : ids) {
        for (std::string& gone : host_->unload(id)) {
            stopped.push_back(std::move(gone));
        }
    }
    const server::plugins::PluginLoadReport report = host_->loadAll();
    for (const std::string& id : report.loaded) {
        say({Tone::Good, "Loaded " + id + "."});
    }
    for (const auto& [what, why] : report.refused) {
        const bool concerns =
            std::ranges::find(ids, what) != ids.end() || std::ranges::find(stopped, what) != stopped.end();
        if (concerns) {
            say({Tone::Bad, what + " did not load: " + why + "."});
        }
    }
}

void PluginsCommand::buildMarket(const command::CommandNodeBuilder& root) const {
    static_cast<void>(root.literal("search", [this](const command::CommandNodeBuilder& node) {
        node.executes([this](const command::CommandContext& context) {
            desk_->search({}, sayTo(context));
            return 1;
        });
        static_cast<void>(
            node.argument("query", command::greedyStringArgument(), [this](const command::CommandNodeBuilder& asked) {
                asked.executes([this](const command::CommandContext& context) {
                    desk_->search(argumentOf(context, "query"), sayTo(context));
                    return 1;
                });
            }));
    }));

    static_cast<void>(root.literal("install", [this](const command::CommandNodeBuilder& node) {
        static_cast<void>(
            node.argument("plugin", command::wordArgument(), [this](const command::CommandNodeBuilder& named) {
                const auto install = [this](const command::CommandContext& context) {
                    desk_->install(argumentOf(context, "plugin"), argumentOf(context, "version"), sayTo(context));
                    return 1;
                };
                named.executes(install);
                static_cast<void>(
                    named.argument("version", command::greedyStringArgument(),
                                   [install](const command::CommandNodeBuilder& exact) { exact.executes(install); }));
            }));
    }));

    static_cast<void>(root.literal("update", [this](const command::CommandNodeBuilder& node) {
        const auto update = [this](const command::CommandContext& context) {
            desk_->update(argumentOf(context, "plugin"), sayTo(context));
            return 1;
        };
        node.executes(update);
        static_cast<void>(
            node.argument("plugin", command::wordArgument(),
                          [update](const command::CommandNodeBuilder& named) { named.executes(update); }));
    }));

    static_cast<void>(root.literal("login", [this](const command::CommandNodeBuilder& node) {
        node.executes([this](const command::CommandContext& context) {
            desk_->login(sayTo(context));
            return 1;
        });
    }));

    static_cast<void>(root.literal("logout", [this](const command::CommandNodeBuilder& node) {
        node.executes([this](const command::CommandContext& context) {
            desk_->logout(sayTo(context));
            return 1;
        });
    }));
}

} // namespace basalt::server::runtime::plugins
