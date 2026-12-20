#include "LuaHost.hpp"

#include "LuaPrelude.hpp"

#include <basalt/wire/lua/LuaGuest.hpp>

#include <algorithm>

namespace basalt::server::plugins::lua {
wire::wasm::Result<std::unique_ptr<wire::wasm::Guest>>
createLuaHost(wasm::State& state, std::string source, std::size_t memoryBytes, std::int64_t instructionsPerTurn) {
    LoadedPlugin* plugin = state.plugin;
    wire::lua::LuaGuestOptions options;
    options.name = plugin->manifest.id;
    options.imports = state.imports;
    options.abi = wire::lua::serverAbi();
    options.modules = {{"basalt", kPreludeText},
                       {"basalt.storage", kStorageText},
                       {"basalt.worlds", kWorldsText},
                       {"basalt.entities", kEntitiesText},
                       {"basalt.inventory", kInventoryText},
                       {"basalt.hud", kHudText},
                       {"basalt.ui", kUiText},
                       {"basalt.items", kItemsText},
                       {"basalt.packets", kPacketsText},
                       {"basalt.services", kServicesText},
                       {"basalt.control", kControlText}};
    options.main = std::move(source);
    options.limits = {.instructionsPerTurn = instructionsPerTurn, .memoryBytes = memoryBytes};
    options.sources = [plugin](std::string_view name) -> std::optional<std::vector<std::uint8_t>> {
        std::string path{name};
        if (path.empty() || path.front() == '.' || path.find("..") != std::string::npos ||
            path.find_first_of("/\\:") != std::string::npos) {
            return std::nullopt;
        }
        std::ranges::replace(path, '.', '/');
        return plugin->pkg->read(path + ".lua");
    };
    options.profiling = [host = state.host] { return host->profiler().enabled(); };
    options.print = [plugin](std::string_view line) { plugin->log.info([line] { return std::string{line}; }); };
    return wire::lua::createLuaGuest(std::move(options));
}
} // namespace basalt::server::plugins::lua
