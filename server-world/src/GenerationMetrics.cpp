#include <basalt/server/world/GenerationMetrics.hpp>

#include <array>
#include <atomic>
#include <cstdint>
#include <string_view>
#include <vector>

namespace basalt::server::world {
namespace {

constexpr std::array<std::string_view, generationMetrics::kPhaseCount> kPhaseNames{
    "TERRAIN_FILL", "SURFACE_RULES", "CARVERS",       "STRUCTURES",     "DECORATION",    "SURFACE_FREEZE",
    "BIOME_FILL",   "NEIGHBOURS",    "FINAL_DENSITY", "CLIMATE_SAMPLE", "SURFACE_LEVEL", "VEIN_DENSITY"};

struct Counters {
    std::atomic<bool> enabled{false};
    std::array<std::atomic<std::int64_t>, generationMetrics::kPhaseCount> phaseNanos{};
    std::atomic<std::int64_t> chunks{0};
    std::atomic<std::int64_t> normalNoiseEvaluations{0};
    std::atomic<std::int64_t> biomeLookups{0};
    std::atomic<std::int64_t> biomeCandidatesScanned{0};
    std::atomic<std::int64_t> heightmapScans{0};
    std::atomic<std::int64_t> heightmapScanSteps{0};
};

void add(std::atomic<std::int64_t>& counter, std::int64_t amount = 1) noexcept {
    counter.fetch_add(amount, std::memory_order_relaxed);
}

Counters& counters() {
    static Counters state;
    return state;
}

[[nodiscard]] std::string padded(std::string_view name, std::size_t width) {
    std::string out{name};
    out.resize(std::max(out.size(), width), ' ');
    return out;
}

[[nodiscard]] std::string format(double value) {
    const auto scaled = static_cast<std::int64_t>(value * 1000.0);
    std::string fraction = std::to_string(scaled % 1000);
    fraction.insert(0, 3 - fraction.size(), '0');
    return std::to_string(scaled / 1000) + "." + fraction;
}

} // namespace

bool generationMetrics::enabled() noexcept { return counters().enabled.load(std::memory_order_relaxed); }

void generationMetrics::setEnabled(const bool value) noexcept {
    counters().enabled.store(value, std::memory_order_relaxed);
}

void generationMetrics::countChunk() noexcept { add(counters().chunks); }

void generationMetrics::countNormalNoise() noexcept { add(counters().normalNoiseEvaluations); }

void generationMetrics::countHeightmapScan(const std::int32_t steps) noexcept {
    add(counters().heightmapScans);
    add(counters().heightmapScanSteps, steps);
}

void generationMetrics::countBiomeLookup() noexcept { add(counters().biomeLookups); }

void generationMetrics::countClimateComparison() noexcept { add(counters().biomeCandidatesScanned); }

void generationMetrics::addPhaseNanos(const Phase phase, const std::int64_t nanos) noexcept {
    add(counters().phaseNanos[static_cast<std::size_t>(phase)], nanos);
}

std::int64_t generationMetrics::phaseNanos(const Phase phase) noexcept {
    return counters().phaseNanos[static_cast<std::size_t>(phase)].load(std::memory_order_relaxed);
}

std::string_view generationMetrics::phaseName(const Phase phase) noexcept {
    return kPhaseNames[static_cast<std::size_t>(phase)];
}

void generationMetrics::reset() noexcept {
    Counters& state = counters();
    for (std::atomic<std::int64_t>& nanos : state.phaseNanos) {
        nanos = 0;
    }
    state.chunks = 0;
    state.normalNoiseEvaluations = 0;
    state.biomeLookups = 0;
    state.biomeCandidatesScanned = 0;
    state.heightmapScans = 0;
    state.heightmapScanSteps = 0;
}

std::string generationMetrics::report() {
    const Counters& state = counters();
    const std::int64_t generated = state.chunks.load();
    if (generated == 0) {
        return "No chunks generated, nothing to report.";
    }
    const auto chunks = static_cast<double>(generated);
    std::vector<std::string> lines{"Generation metrics over " + std::to_string(generated) + " chunk(s), per chunk:"};
    for (std::size_t index = 0; index < kPhaseNames.size(); ++index) {
        const double millis = static_cast<double>(state.phaseNanos[index].load()) / 1'000'000.0 / chunks;
        lines.push_back("  " + padded(kPhaseNames[index], 14) + " " + format(millis) + " ms");
    }
    lines.push_back("  NormalNoise evaluations  " + std::to_string(state.normalNoiseEvaluations.load() / generated));
    lines.push_back("  Biome lookups            " + std::to_string(state.biomeLookups.load() / generated));
    lines.push_back("  Climate comparisons      " + std::to_string(state.biomeCandidatesScanned.load() / generated));
    lines.push_back("  Heightmap column scans   " + std::to_string(state.heightmapScans.load() / generated));
    lines.push_back("  Heightmap scan steps     " + std::to_string(state.heightmapScanSteps.load() / generated));
    std::string out;
    for (const std::string& line : lines) {
        if (!out.empty()) {
            out += "\n";
        }
        out += line;
    }
    return out;
}

} // namespace basalt::server::world
