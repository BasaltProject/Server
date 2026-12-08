#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

namespace basalt::server::world {

namespace generationMetrics {

enum class Phase : std::uint8_t {
    TerrainFill,
    SurfaceRules,
    Carvers,
    Structures,
    Decoration,
    SurfaceFreeze,
    BiomeFill,
    Neighbours,
    FinalDensity,
    ClimateSample,
    SurfaceLevelSample,
    VeinDensity,
};

inline constexpr std::size_t kPhaseCount = 12;

/// Density sampling that could move off the CPU; each is timed inside the phases above and never inside another.
inline constexpr std::array<Phase, 4> kDelegablePhases{Phase::FinalDensity, Phase::ClimateSample,
                                                       Phase::SurfaceLevelSample, Phase::VeinDensity};

[[nodiscard]] bool enabled() noexcept;
void setEnabled(bool value) noexcept;

void countChunk() noexcept;
void countNormalNoise() noexcept;

void countHeightmapScan(std::int32_t steps) noexcept;

void countBiomeLookup() noexcept;

void countClimateComparison() noexcept;

void addPhaseNanos(Phase phase, std::int64_t nanos) noexcept;

[[nodiscard]] std::int64_t phaseNanos(Phase phase) noexcept;
[[nodiscard]] std::string_view phaseName(Phase phase) noexcept;

template <typename Block>
decltype(auto) measure(Phase phase, Block&& block) {
    if (!enabled()) {
        return std::forward<Block>(block)();
    }
    const auto start = std::chrono::steady_clock::now();

    struct Recorder {
        Phase phase;
        std::chrono::steady_clock::time_point start;

        ~Recorder() {
            addPhaseNanos(
                phase,
                std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count());
        }
    } recorder{phase, start};

    return std::forward<Block>(block)();
}

void reset() noexcept;

[[nodiscard]] std::string report();

} // namespace generationMetrics

} // namespace basalt::server::world
