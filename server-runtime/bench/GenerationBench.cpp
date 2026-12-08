#include <basalt/server/assets/ServerJarAssets.hpp>
#include <basalt/server/runtime/VanillaGameData.hpp>
#include <basalt/server/runtime/world/VanillaWorldGeneratorFactory.hpp>
#include <basalt/server/runtime/world/WorldLight.hpp>
#include <basalt/server/world/GenerationMetrics.hpp>
#include <basalt/server/world/LeafDistances.hpp>
#include <basalt/server/world/terrain/ProtoChunks.hpp>

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace basalt::server;

namespace {

constexpr std::string_view kVersion = "26.3";
constexpr std::int64_t kSeed = 8'675'309;

/// Distant squares, so one run crosses several kinds of terrain.
constexpr std::int32_t kAreas[][2] = {{0, 0}, {640, -320}, {-1500, 900}, {4000, 4000}};

using Finished = std::map<std::pair<std::int32_t, std::int32_t>, world::Chunk>;

double generate(world::terrain::ProtoChunks& chunks, std::int32_t originX, std::int32_t originZ, std::int32_t side,
                unsigned threads, Finished& out) {
    for (std::int32_t x = 0; x < side; ++x) {
        for (std::int32_t z = 0; z < side; ++z) {
            chunks.demand(originX + x, originZ + z, x * side + z);
        }
    }
    const auto total = static_cast<std::size_t>(side) * static_cast<std::size_t>(side);
    std::atomic<std::size_t> finished{0};
    std::mutex outMutex;
    const auto work = [&] {
        while (finished.load() < total) {
            if (!chunks.step()) {
                std::this_thread::yield();
            }
            for (world::Chunk& chunk : chunks.takeFinished()) {
                const std::lock_guard lock{outMutex};
                out.insert_or_assign({chunk.chunkX(), chunk.chunkZ()}, std::move(chunk));
                ++finished;
            }
        }
    };
    const auto start = std::chrono::steady_clock::now();
    {
        std::vector<std::jthread> workers;
        for (unsigned i = 1; i < threads; ++i) {
            workers.emplace_back(work);
        }
        work();
    }
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

/// The light the server precomputes for every chunk whose eight neighbours are there.
std::pair<double, std::int64_t> light(Finished& chunks) {
    double seconds = 0.0;
    std::int64_t lit = 0;
    for (auto& [at, chunk] : chunks) {
        std::array<world::Chunk*, 9> window{};
        bool complete = true;
        for (std::size_t i = 0; i < window.size() && complete; ++i) {
            const auto found = chunks.find(
                {at.first + static_cast<std::int32_t>(i % 3) - 1, at.second + static_cast<std::int32_t>(i / 3) - 1});
            complete = found != chunks.end();
            window[i] = complete ? &found->second : nullptr;
        }
        if (complete) {
            const auto start = std::chrono::steady_clock::now();
            runtime::world::worldLight::precompute(window, true);
            seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            ++lit;
        }
    }
    return {seconds, lit};
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fputs("usage: generation-bench <data-dir> [server.jar] [side] [threads]\n", stderr);
        return 2;
    }
    const std::string root = argv[1];
    const std::string jarPath = argc > 2 ? argv[2] : "";
    const std::int32_t side = argc > 3 ? std::atoi(argv[3]) : 24;
    const auto threads = static_cast<unsigned>(argc > 4 ? std::atoi(argv[4]) : 1);

    const auto jar =
        assets::ServerJarAssets::open(kVersion, root, [&]() -> std::expected<std::string, assets::AssetError> {
            // Unpacking deletes the archive it was given, so it gets a copy.
            const std::string copy = root + "/server.jar";
            std::error_code error;
            std::filesystem::create_directories(root, error);
            std::filesystem::copy_file(jarPath, copy, std::filesystem::copy_options::overwrite_existing, error);
            if (error) {
                return std::unexpected(assets::AssetError{"cannot read the server jar: " + error.message()});
            }
            return copy;
        });
    if (!jar.has_value()) {
        std::fprintf(stderr, "%s\n", jar.error().message.c_str());
        return 1;
    }

    const runtime::VanillaGameData::Jar hooks = runtime::VanillaGameData::jarOf(&*jar);
    runtime::world::VanillaWorldGeneratorFactory factory{
        {.readText = hooks.readText, .readEntry = hooks.readEntry, .dataIds = hooks.dataIds}};
    runtime::config::WorldDeclaration declaration;
    runtime::world::WorldMetadata metadata;
    metadata.seed = kSeed;
    runtime::world::VanillaWorldGeneratorFactory::Generators generators = factory.create(declaration, metadata);
    if (!generators.pipeline.terrain) {
        std::fputs("the jar does not supply the overworld\n", stderr);
        return 1;
    }
    generators.pipeline.finish = [](world::Chunk& chunk, bool) { world::leafDistances::assign(chunk); };
    world::terrain::ProtoChunks chunks{generators.pipeline, 4096};

    Finished warmup;
    static_cast<void>(generate(chunks, 20'000, 20'000, 4, threads, warmup));
    namespace metrics = world::generationMetrics;
    metrics::setEnabled(true);
    metrics::reset();

    double seconds = 0.0;
    double lightSeconds = 0.0;
    std::int64_t lit = 0;
    for (const auto& area : kAreas) {
        Finished finished;
        seconds += generate(chunks, area[0], area[1], side, threads, finished);
        const auto [spent, count] = light(finished);
        lightSeconds += spent;
        lit += count;
    }

    const auto full = static_cast<std::int64_t>(std::size(kAreas)) * side * side;
    const double lightPerChunk = lightSeconds / static_cast<double>(lit);
    const double threadSeconds = seconds * threads + lightPerChunk * static_cast<double>(full);
    std::printf("full chunks=%lld threads=%u seconds=%.2f chunksPerSecond=%.1f msPerChunk=%.3f\n",
                static_cast<long long>(full), threads, seconds, static_cast<double>(full) / seconds,
                seconds * threads * 1000.0 / static_cast<double>(full));
    std::printf("light msPerChunk=%.3f (%lld chunks)\n", lightPerChunk * 1000.0, static_cast<long long>(lit));
    std::printf("%s\n", metrics::report().c_str());
    double delegable = 0.0;
    for (const metrics::Phase phase : metrics::kDelegablePhases) {
        const double share = static_cast<double>(metrics::phaseNanos(phase)) / 1e9 / threadSeconds;
        std::printf("share %-22s %5.1f %%\n", std::string{metrics::phaseName(phase)}.c_str(), share * 100.0);
        delegable += share;
    }
    std::printf("share %-22s %5.1f %%\n", "DELEGABLE", delegable * 100.0);
    return 0;
}
