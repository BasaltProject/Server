#include <basalt/server/runtime/BasaltServer.hpp>
#include <basalt/server/runtime/bukkit/BukkitRuntimeFiles.hpp>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <format>
#include <future>
#include <string_view>

#ifdef BASALT_WITH_BUKKIT
#include <basalt/stratum/bukkit/BukkitHost.hpp>
#endif

namespace basalt::server::runtime {
#ifdef BASALT_WITH_BUKKIT
namespace {
[[nodiscard]] std::string lowered(std::string text) {
    std::ranges::transform(text, text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}
} // namespace
#endif

namespace {
constexpr std::string_view kModsFolder = "mods";
#ifdef BASALT_WITH_BUKKIT
// The class path folder Stratum fills with the mods' classes and the server classes their mixins change
constexpr std::string_view kModsClasses = ".basalt/mods/classes";
#endif

[[nodiscard]] std::size_t countJars(std::string_view folder) {
    std::error_code error;
    std::size_t jars = 0;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(folder, error)) {
        jars += entry.path().extension() == ".jar" ? 1 : 0;
    }
    return jars;
}
} // namespace

void BasaltServer::startBukkit() {
    if (!config_->pluginsEnabled) {
        return;
    }
    const std::string folder = plugins_->services().paths().packages();
    bukkit::JavaPluginScan scan = bukkit::scanJavaPlugins(folder);
    for (const std::string& stranger : scan.strangers) {
        logger_.warn(
            [&] { return std::format("{}/{} is not a plugin (no plugin.yml), so it is ignored.", folder, stranger); });
    }
    std::error_code ignored;
    if (std::filesystem::is_directory("plugins-bukkit", ignored) &&
        !bukkit::scanJavaPlugins("plugins-bukkit").plugins.empty()) {
        logger_.warn([&] { return std::format("plugins-bukkit/ is no longer read: move its jars into {}/.", folder); });
    }
    const std::size_t mods = countJars(kModsFolder);
    if (scan.plugins.empty() && mods == 0) {
        return;
    }
    javaPlugins_ = std::move(scan.plugins);
    const std::size_t count = javaPlugins_.size();
#ifdef BASALT_WITH_BUKKIT
    const wire::common::Logger bukkitLogger{"Bukkit"};
    const std::expected<bukkit::BukkitRuntimeFiles, std::string> files = bukkit::locateRuntime(bukkitLogger, mods > 0);
    if (!files.has_value()) {
        logger_.error([&] {
            return std::format("{} Bukkit plugin(s) and {} mod(s) cannot load: {}.", count, mods, files.error());
        });
        return;
    }
    stratum::bukkit::BukkitOptions options{.java = config_->pluginJava,
                                           .shimLibjvm = files->shimLibjvm,
                                           .shimBootClasspath = files->shimBootClasspath,
                                           .hotspotAgent = files->hotspotAgent,
                                           .runtimeJar = files->runtimeJar,
                                           .libraries = files->libraries,
                                           .pluginsFolder = folder};
    if (mods > 0) {
        std::error_code failed;
        std::filesystem::create_directories(kModsClasses, failed);
        options.leadingClasspath = kModsClasses;
    }
    std::expected<std::unique_ptr<stratum::bukkit::BukkitHost>, std::string> host =
        stratum::bukkit::BukkitHost::start(options, *plugins_);
    if (!host.has_value()) {
        logger_.error([&host] { return "Bukkit compatibility could not start: " + host.error(); });
        return;
    }
    bukkit_ = std::shared_ptr<stratum::bukkit::BukkitHost>(std::move(*host));
#else
    logger_.warn([&] {
        return std::format("{} Bukkit plugin(s) and {} mod(s) cannot load: this build has no Java support, so use an "
                           "official release.",
                           count, mods);
    });
#endif
}

void BasaltServer::collectJavaGarbage() const {
#ifdef BASALT_WITH_BUKKIT
    if (bukkit_ != nullptr) {
        static_cast<const stratum::bukkit::BukkitHost*>(bukkit_.get())->collectGarbage();
    }
#endif
}

std::vector<std::string> BasaltServer::javaProfile() const {
#ifdef BASALT_WITH_BUKKIT
    if (bukkit_ != nullptr) {
        return static_cast<const stratum::bukkit::BukkitHost*>(bukkit_.get())->sampledThreads();
    }
#endif
    return {};
}

void BasaltServer::enableBukkit() {
#ifdef BASALT_WITH_BUKKIT
    if (bukkit_ == nullptr) {
        return;
    }
    auto* host = static_cast<stratum::bukkit::BukkitHost*>(bukkit_.get());
    std::promise<void> done;
    std::future<void> finished = done.get_future();
    worldRegistry_->scheduler().global().schedule(0, [this, host, &done] {
        host->enable();
        for (const stratum::bukkit::BukkitHost::PluginState& state : host->plugins()) {
            for (bukkit::JavaPluginJar& jar : javaPlugins_) {
                if (lowered(jar.name) == lowered(state.name)) {
                    jar.loaded = state.enabled;
                    jar.version = state.version;
                }
            }
        }
        done.set_value();
    });
    finished.wait();
#endif
}
} // namespace basalt::server::runtime
