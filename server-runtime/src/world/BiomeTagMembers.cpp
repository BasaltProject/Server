#include <basalt/server/runtime/world/BiomeTagLoader.hpp>
#include <basalt/server/runtime/world/BiomeTagMembers.hpp>

#include <memory>
#include <mutex>

namespace basalt::server::runtime::world::biomeTagMembers {
namespace {

std::mutex gLock;
std::unique_ptr<BiomeTagLoader> gLoader;

} // namespace

void install(std::function<std::optional<std::string>(std::string_view)> readEntry) {
    const std::scoped_lock lock{gLock};
    gLoader = std::make_unique<BiomeTagLoader>(std::move(readEntry));
}

bool contains(const std::string& tag, const std::string& biome) {
    const std::scoped_lock lock{gLock};
    if (gLoader == nullptr) {
        return false;
    }
    const std::set<std::string>& members = gLoader->biomesIn(tag);
    return members.contains(biome);
}

} // namespace basalt::server::runtime::world::biomeTagMembers
