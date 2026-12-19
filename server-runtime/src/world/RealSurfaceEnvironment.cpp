#include <basalt/server/runtime/world/RealSurfaceEnvironment.hpp>
#include <basalt/server/world/climate/Sampler.hpp>

#include <map>
#include <mutex>
#include <unordered_map>

namespace basalt::server::runtime::world {

RealSurfaceEnvironment::RealSurfaceEnvironment(const server::world::terrain::NoiseRouter& router,
                                               std::int64_t biomeZoomSeed)
    : biomeZoomSeed_(biomeZoomSeed), biomeSource_(router, biomeZoomSeed) {}

const std::string& RealSurfaceEnvironment::nameOf(std::string_view biome) {
    // Surface rules ask for every column from every worker, so each thread keeps its own way to the shared names.
    thread_local std::unordered_map<std::string_view, const std::string*> known;
    if (const auto found = known.find(biome); found != known.end()) {
        return *found->second;
    }
    static std::mutex mutex;
    static std::map<std::string, std::string, std::less<>> names;
    const std::scoped_lock lock{mutex};
    auto entry = names.find(biome);
    if (entry == names.end()) {
        std::string full{biome};
        if (full.find(':') == std::string::npos) {
            full.insert(0, "minecraft:");
        }
        entry = names.emplace(std::string{biome}, std::move(full)).first;
    }
    known.emplace(entry->first, &entry->second);
    return entry->second;
}

const std::string& RealSurfaceEnvironment::biomeAt(std::int32_t x, std::int32_t y, std::int32_t z) const {
    return biomeAt(x, y, z, nullptr);
}

const std::string& RealSurfaceEnvironment::biomeAt(std::int32_t x, std::int32_t y, std::int32_t z,
                                                   server::world::densityfunction::SamplerContext* context) const {
    return nameOf(biomeSource_.blockBiomeAt(x, y, z, context));
}

const std::string& RealSurfaceEnvironment::noiseBiomeAt(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ,
                                                        server::world::densityfunction::SamplerContext* context) const {
    return nameOf(biomeSource_.biomeAtQuart(quartX, quartY, quartZ, context));
}

RealSurfaceEnvironment::NoiseLookup
RealSurfaceEnvironment::noiseBiomesIn(const server::world::climate::QuartBox& box,
                                      server::world::densityfunction::SamplerContext* context) const {
    const std::vector<server::world::climate::TargetPoint> targets = biomeSource_.climateIn(box, context);
    std::vector<const std::string*> names(targets.size());
    server::world::climate::forEachQuartInVanillaOrder(box, [&](std::int32_t x, std::int32_t y, std::int32_t z) {
        const std::size_t index = box.indexOf(x, y, z);
        names[index] = &nameOf(biomeSource_.biomeFor(targets[index]));
    });
    return [box, names = std::move(names)](std::int32_t x, std::int32_t y, std::int32_t z) -> const std::string& {
        return *names[box.indexOf(x, y, z)];
    };
}

} // namespace basalt::server::runtime::world
