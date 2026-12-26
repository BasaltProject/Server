#include "Nodes.hpp"

#include <basalt/server/world/noise/JavaMath.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <functional>
#include <numbers>
#include <optional>
#include <utility>
#include <vector>

namespace basalt::server::world::densityfunction::nodes {
namespace {

namespace jm = noise::javaMath;

constexpr std::size_t kMaxSamples = 4;
constexpr std::int32_t kMaxCellSize = 64;

[[nodiscard]] constexpr std::int32_t samplesBefore(UpscaleMode mode) noexcept {
    return mode == UpscaleMode::Cubic || mode == UpscaleMode::BSpline ? 1 : 0;
}

[[nodiscard]] constexpr std::int32_t samplesAfter(UpscaleMode mode) noexcept {
    switch (mode) {
    case UpscaleMode::Nearest:
        return 0;
    case UpscaleMode::Linear:
    case UpscaleMode::Cosine:
        return 1;
    default:
        return 2;
    }
}

[[nodiscard]] constexpr std::int32_t sampleCount(UpscaleMode mode) noexcept {
    return samplesBefore(mode) + 1 + samplesAfter(mode);
}

[[nodiscard]] constexpr bool exactOnVertex(UpscaleMode mode) noexcept { return mode != UpscaleMode::BSpline; }

/// parity: `Mth.cos`, read from the sine table.
[[nodiscard]] float tableCos(float angle) noexcept {
    constexpr double kScale = 10430.378350470453;
    const auto slot = static_cast<std::int64_t>(static_cast<double>(angle) * kScale + 16384.0) & 65535;
    return static_cast<float>(std::sin(static_cast<double>(slot) / kScale));
}

using Coefficients = std::array<float, kMaxSamples>;

[[nodiscard]] Coefficients coefficientsAt(UpscaleMode mode, float alpha) noexcept {
    const float square = alpha * alpha;
    const float cube = alpha * alpha * alpha;
    switch (mode) {
    case UpscaleMode::Nearest:
        return {1.0F};
    case UpscaleMode::Linear:
        return {1.0F - alpha, alpha};
    case UpscaleMode::Cosine: {
        const float eased = -(tableCos(std::numbers::pi_v<float> * alpha) - 1.0F) / 2.0F;
        return {1.0F - eased, eased};
    }
    case UpscaleMode::Cubic:
        return {-0.5F * cube + square - 0.5F * alpha, 1.5F * cube - 2.5F * square + 1.0F,
                -1.5F * cube + 2.0F * square + 0.5F * alpha, 0.5F * cube - 0.5F * square};
    default: {
        const float rest = 1.0F - alpha;
        return {rest * rest * rest / 6.0F, (3.0F * cube - 6.0F * square + 4.0F) / 6.0F,
                (-3.0F * cube + 3.0F * square + 3.0F * alpha + 1.0F) / 6.0F, cube / 6.0F};
    }
    }
}

[[nodiscard]] float apply(UpscaleMode mode, const Coefficients& c, const float* samples,
                          std::ptrdiff_t stride) noexcept {
    switch (sampleCount(mode)) {
    case 1:
        return samples[0];
    case 2:
        return c[0] * samples[0] + c[1] * samples[stride];
    default:
        return c[0] * samples[0] + c[1] * samples[stride] + c[2] * samples[2 * stride] + c[3] * samples[3 * stride];
    }
}

using Table = std::array<Coefficients, kMaxCellSize>;

void fillTable(Table& table, UpscaleMode mode, std::int32_t cellSize) noexcept {
    for (std::int32_t i = 0; i < cellSize; ++i) {
        table[static_cast<std::size_t>(i)] = coefficientsAt(mode, static_cast<float>(i) / static_cast<float>(cellSize));
    }
}

/// parity: `Upscaler.AxisPlan`.
struct AxisPlan {
    UpscaleMode mode;
    bool exact;
    std::int32_t cellSampleCount;
    std::int32_t cellSampleMinBlock;
    std::int32_t cellSampleStep;
    std::int32_t cellOutputCount;
    std::int32_t minCellOutput;
    std::int32_t cellSize;
};

/// parity: `UpscaleFunction.Axis.planUpsample`.
[[nodiscard]] std::optional<AxisPlan> plan(const UpscaleAxis& axis, std::int32_t min, std::int32_t size,
                                           std::int32_t step) noexcept {
    const std::int32_t cell = axis.cellSize;
    if (size == 1) {
        step = cell;
    }
    const std::int32_t max = min + (size - 1) * step;
    const bool minAligned = jm::floorMod(min, cell) == 0;
    if (step % cell == 0 && minAligned && exactOnVertex(axis.mode)) {
        return AxisPlan{UpscaleMode::Nearest, true, size, min, step, size, 0, 1};
    }
    if (cell % step != 0) {
        return std::nullopt;
    }
    const std::int32_t minCell = jm::floorDiv(min, cell);
    const std::int32_t maxCell = jm::floorDiv(max, cell);
    const std::int32_t minSample = minCell - samplesBefore(axis.mode);
    const bool maxOnVertex = exactOnVertex(axis.mode) && jm::floorMod(max, cell) == 0;
    const std::int32_t maxSample = maxCell + std::max(samplesAfter(axis.mode) - (maxOnVertex ? 1 : 0), 0);
    const std::int32_t relative = minCell * cell - min;
    std::int32_t minOutput = relative;
    std::int32_t outputSize = cell;
    if (step != 1 && size != 1) {
        if (relative % step != 0) {
            return std::nullopt;
        }
        minOutput = relative / step;
        outputSize = cell / step;
    }
    return AxisPlan{axis.mode, false,     maxSample - minSample + 1, minSample * cell, cell, maxCell - minCell + 1,
                    minOutput, outputSize};
}

using Float4 = float __attribute__((ext_vector_type(4)));

/// The linear branches of `apply`, four lanes at once and in the same operation order.
void interpolateX(const Coefficients& c, const float* samples, float* alongX) noexcept {
    Float4 low;
    Float4 high;
    std::memcpy(&low, samples, sizeof(low));
    std::memcpy(&high, samples + 4, sizeof(high));
    const Float4 result = c[0] * low + c[1] * high;
    std::memcpy(alongX, &result, sizeof(result));
}

void fillRamp(float* column, std::int32_t length, float base, float step, std::int32_t first) noexcept {
    std::int32_t i = 0;
    for (; i + 4 <= length; i += 4) {
        const std::int32_t at = first + i;
        const Float4 offset{static_cast<float>(at), static_cast<float>(at + 1), static_cast<float>(at + 2),
                            static_cast<float>(at + 3)};
        const Float4 result = base + step * offset;
        std::memcpy(column + i, &result, sizeof(result));
    }
    for (; i < length; ++i) {
        column[i] = base + step * static_cast<float>(first + i);
    }
}

/// Visits every cell that holds a wanted point, with its place along x, y and z.
template <typename Visit>
void forWantedCells(const AxisPlan& x, const AxisPlan& y, const AxisPlan& z, const DensityVolume& volume,
                    const Selection& wanted, Visit&& visit) {
    const auto first = [](const AxisPlan& axis, std::int32_t cell) {
        return std::max(axis.minCellOutput + cell * axis.cellSize, 0);
    };
    const auto end = [](const AxisPlan& axis, std::int32_t cell, std::int32_t size) {
        return std::min(axis.minCellOutput + (cell + 1) * axis.cellSize, size);
    };
    std::vector<std::uint64_t> merged(static_cast<std::size_t>(Selection::wordsFor(volume.sizeY)));
    for (std::int32_t cellZ = 0; cellZ < z.cellOutputCount; ++cellZ) {
        for (std::int32_t cellX = 0; cellX < x.cellOutputCount; ++cellX) {
            std::ranges::fill(merged, 0);
            for (std::int32_t outZ = first(z, cellZ); outZ < end(z, cellZ, volume.sizeZ); ++outZ) {
                for (std::int32_t outX = first(x, cellX); outX < end(x, cellX, volume.sizeX); ++outX) {
                    std::ranges::transform(merged, wanted.column(outX + outZ * volume.sizeX), merged.begin(),
                                           std::bit_or<>{});
                }
            }
            for (std::int32_t cellY = 0; cellY < y.cellOutputCount; ++cellY) {
                if (Selection::anyBetween(merged, first(y, cellY), end(y, cellY, volume.sizeY))) {
                    visit(cellX, cellY, cellZ);
                }
            }
        }
    }
}

/// parity: `PolymorphicUpscaler`.
template <bool kTrilinear>
void upscale(const AxisPlan& x, const AxisPlan& y, const AxisPlan& z, DensityBuffer& output,
             const DensityVolume& volume, const DensityBuffer& cells, const DensityVolume& cellVolume,
             const Selection* wantedCells) {
    const std::int32_t countX = sampleCount(x.mode);
    const std::int32_t countY = sampleCount(y.mode);
    const std::int32_t countZ = sampleCount(z.mode);
    const std::int32_t strideZ = countY;
    const std::int32_t strideX = countZ * countY;
    Table tableX;
    Table tableY;
    Table tableZ;
    fillTable(tableX, x.mode, x.cellSize);
    fillTable(tableY, y.mode, y.cellSize);
    fillTable(tableZ, z.mode, z.cellSize);
    const float inverseY = 1.0F / static_cast<float>(y.cellSize);
    const float inverseZ = 1.0F / static_cast<float>(z.cellSize);
    const bool linearZOverNearestY = z.mode == UpscaleMode::Linear && y.mode == UpscaleMode::Nearest;
    std::array<float, kMaxSamples * kMaxSamples * kMaxSamples> samples{};
    std::array<float, kMaxSamples * kMaxSamples> alongX{};
    std::array<float, kMaxSamples> alongZ{};
    float* const out = output.values().data();

    for (std::int32_t cellZ = 0; cellZ < z.cellOutputCount; ++cellZ) {
        const std::int32_t outZ = z.minCellOutput + cellZ * z.cellSize;
        const std::int32_t z0 = z.cellSize == 1 ? 0 : std::max(0, -outZ);
        const std::int32_t z1 = z.cellSize == 1 ? 0 : std::min(z.cellSize, volume.sizeZ - outZ) - 1;
        for (std::int32_t cellX = 0; cellX < x.cellOutputCount; ++cellX) {
            const std::int32_t outX = x.minCellOutput + cellX * x.cellSize;
            const std::int32_t x0 = x.cellSize == 1 ? 0 : std::max(0, -outX);
            const std::int32_t x1 = x.cellSize == 1 ? 0 : std::min(x.cellSize, volume.sizeX - outX) - 1;
            for (std::int32_t cellY = 0; cellY < y.cellOutputCount; ++cellY) {
                if (wantedCells != nullptr && !wantedCells->test(cellX + cellZ * x.cellOutputCount, cellY)) {
                    continue;
                }
                for (std::int32_t sx = 0; sx < countX; ++sx) {
                    const std::int32_t atX = std::min(cellX + sx, cellVolume.sizeX - 1);
                    for (std::int32_t sz = 0; sz < countZ; ++sz) {
                        const std::int32_t atZ = std::min(cellZ + sz, cellVolume.sizeZ - 1);
                        for (std::int32_t sy = 0; sy < countY; ++sy) {
                            const std::int32_t atY = std::min(cellY + sy, cellVolume.sizeY - 1);
                            samples[static_cast<std::size_t>(sx * strideX + sz * strideZ + sy)] =
                                cells.get(cellVolume.indexUnchecked(atX, atY, atZ));
                        }
                    }
                }
                const std::int32_t outY = y.minCellOutput + cellY * y.cellSize;
                const std::int32_t y0 = y.cellSize == 1 ? 0 : std::max(0, -outY);
                const std::int32_t y1 = y.cellSize == 1 ? 0 : std::min(y.cellSize, volume.sizeY - outY) - 1;
                for (std::int32_t inX = x0; inX <= x1; ++inX) {
                    if constexpr (kTrilinear) {
                        interpolateX(tableX[static_cast<std::size_t>(inX)], samples.data(), alongX.data());
                    } else {
                        for (std::int32_t i = 0; i < strideX; ++i) {
                            alongX[static_cast<std::size_t>(i)] =
                                apply(x.mode, tableX[static_cast<std::size_t>(inX)], samples.data() + i, strideX);
                        }
                    }
                    const float zStep = linearZOverNearestY ? (alongX[1] - alongX[0]) * inverseZ : 0.0F;
                    for (std::int32_t inZ = z0; inZ <= z1; ++inZ) {
                        if constexpr (kTrilinear) {
                            const Coefficients& c = tableZ[static_cast<std::size_t>(inZ)];
                            const float low = c[0] * alongX[0] + c[1] * alongX[2];
                            const float high = c[0] * alongX[1] + c[1] * alongX[3];
                            fillRamp(out + volume.indexUnchecked(outX + inX, outY + y0, outZ + inZ), y1 - y0 + 1, low,
                                     (high - low) * inverseY, y0);
                            continue;
                        }
                        if (linearZOverNearestY) {
                            alongZ[0] = alongX[0] + zStep * static_cast<float>(inZ);
                        } else {
                            for (std::int32_t i = 0; i < strideZ; ++i) {
                                alongZ[static_cast<std::size_t>(i)] =
                                    apply(z.mode, tableZ[static_cast<std::size_t>(inZ)], alongX.data() + i, strideZ);
                            }
                        }
                        float* const column = out + volume.indexUnchecked(outX + inX, outY + y0, outZ + inZ);
                        const std::int32_t length = y1 - y0 + 1;
                        if (y.mode == UpscaleMode::Nearest) {
                            std::fill_n(column, std::max(length, 0), alongZ[0]);
                        } else if (y.mode == UpscaleMode::Linear) {
                            const float base = alongZ[0];
                            fillRamp(column, length, base, (alongZ[1] - base) * inverseY, y0);
                        } else {
                            for (std::int32_t i = 0; i < length; ++i) {
                                column[i] = apply(y.mode, tableY[static_cast<std::size_t>(y0 + i)], alongZ.data(), 1);
                            }
                        }
                    }
                }
            }
        }
    }
}

/// parity: `UpscaleFunction.Sampler`.
class UpscaleSampler final : public DensitySampler {
public:
    UpscaleSampler(Sampler input, UpscaleAxis x, UpscaleAxis y, UpscaleAxis z)
        : input_(std::move(input)), x_(x), y_(y), z_(z) {}

    [[nodiscard]] float sampleValue(SamplerContext& context, std::int32_t x, std::int32_t y,
                                    std::int32_t z) const override {
        const std::int32_t inX = jm::floorMod(x, x_.cellSize);
        const std::int32_t inY = jm::floorMod(y, y_.cellSize);
        const std::int32_t inZ = jm::floorMod(z, z_.cellSize);
        if (inX == 0 && exactOnVertex(x_.mode) && inY == 0 && exactOnVertex(y_.mode) && inZ == 0 &&
            exactOnVertex(z_.mode)) {
            return input_->sampleValue(context, x, y, z);
        }
        const DensityVolume volume{sampleCount(x_.mode),
                                   sampleCount(y_.mode),
                                   sampleCount(z_.mode),
                                   x - inX - samplesBefore(x_.mode) * x_.cellSize,
                                   y - inY - samplesBefore(y_.mode) * y_.cellSize,
                                   z - inZ - samplesBefore(z_.mode) * z_.cellSize,
                                   x_.cellSize,
                                   y_.cellSize,
                                   z_.cellSize};
        ScopedBuffer buffer = context.acquire(volume.size());
        input_->sampleVolume(context, buffer.buffer(), volume);
        const Coefficients cx = coefficientsAt(x_.mode, static_cast<float>(inX) / static_cast<float>(x_.cellSize));
        const Coefficients cy = coefficientsAt(y_.mode, static_cast<float>(inY) / static_cast<float>(y_.cellSize));
        const Coefficients cz = coefficientsAt(z_.mode, static_cast<float>(inZ) / static_cast<float>(z_.cellSize));
        std::array<float, kMaxSamples * kMaxSamples> alongX{};
        std::array<float, kMaxSamples> alongZ{};
        std::array<float, kMaxSamples> line{};
        for (std::int32_t sz = 0; sz < volume.sizeZ; ++sz) {
            for (std::int32_t sy = 0; sy < volume.sizeY; ++sy) {
                for (std::int32_t sx = 0; sx < volume.sizeX; ++sx) {
                    line[static_cast<std::size_t>(sx)] = buffer.get(volume.indexUnchecked(sx, sy, sz));
                }
                alongX[static_cast<std::size_t>(sz * volume.sizeY + sy)] = apply(x_.mode, cx, line.data(), 1);
            }
        }
        for (std::int32_t sy = 0; sy < volume.sizeY; ++sy) {
            alongZ[static_cast<std::size_t>(sy)] = apply(z_.mode, cz, alongX.data() + sy, volume.sizeY);
        }
        return apply(y_.mode, cy, alongZ.data(), 1);
    }

    void sampleVolume(SamplerContext& context, DensityBuffer& output, const DensityVolume& volume,
                      const Selection* wanted) const override {
        const auto x = plan(x_, volume.minBlockX, volume.sizeX, volume.stepBlockX);
        const auto y = plan(y_, volume.minBlockY, volume.sizeY, volume.stepBlockY);
        const auto z = plan(z_, volume.minBlockZ, volume.sizeZ, volume.stepBlockZ);
        if (x && y && z) {
            planned(context, output, volume, *x, *y, *z, wanted);
            return;
        }
        const DensityVolume blocks{(volume.sizeX - 1) * volume.stepBlockX + 1,
                                   (volume.sizeY - 1) * volume.stepBlockY + 1,
                                   (volume.sizeZ - 1) * volume.stepBlockZ + 1,
                                   volume.minBlockX,
                                   volume.minBlockY,
                                   volume.minBlockZ,
                                   1,
                                   1,
                                   1};
        ScopedBuffer buffer = context.acquire(blocks.size());
        planned(context, buffer.buffer(), blocks, *plan(x_, blocks.minBlockX, blocks.sizeX, 1),
                *plan(y_, blocks.minBlockY, blocks.sizeY, 1), *plan(z_, blocks.minBlockZ, blocks.sizeZ, 1), nullptr);
        std::int32_t index = 0;
        for (std::int32_t bz = 0; bz < volume.sizeZ; ++bz) {
            for (std::int32_t bx = 0; bx < volume.sizeX; ++bx) {
                for (std::int32_t by = 0; by < volume.sizeY; ++by) {
                    output.set(index++, buffer.get(blocks.indexUnchecked(bx * volume.stepBlockX, by * volume.stepBlockY,
                                                                         bz * volume.stepBlockZ)));
                }
            }
        }
    }

private:
    void planned(SamplerContext& context, DensityBuffer& output, const DensityVolume& volume, const AxisPlan& x,
                 const AxisPlan& y, const AxisPlan& z, const Selection* wanted) const {
        if (x.exact && y.exact && z.exact) {
            input_->sampleVolume(context, output, volume, wanted);
            return;
        }
        const DensityVolume cells{x.cellSampleCount,    y.cellSampleCount,    z.cellSampleCount,
                                  x.cellSampleMinBlock, y.cellSampleMinBlock, z.cellSampleMinBlock,
                                  x.cellSampleStep,     y.cellSampleStep,     z.cellSampleStep};
        ScopedBuffer buffer = context.acquire(cells.size());
        if (wanted == nullptr) {
            input_->sampleVolume(context, buffer.buffer(), cells);
            interpolate(x, y, z, output, volume, buffer.buffer(), cells, nullptr);
            return;
        }
        const ScopedSelection wantedCells = context.select(
            DensityVolume{.sizeX = x.cellOutputCount, .sizeY = y.cellOutputCount, .sizeZ = z.cellOutputCount});
        const ScopedSelection corners = context.select(cells);
        const auto selectCorners = [&](std::int32_t cellX, std::int32_t cellY, std::int32_t cellZ) {
            wantedCells->set(cellX + cellZ * x.cellOutputCount, cellY);
            for (std::int32_t sz = 0; sz < sampleCount(z.mode); ++sz) {
                const std::int32_t atZ = std::min(cellZ + sz, cells.sizeZ - 1);
                for (std::int32_t sx = 0; sx < sampleCount(x.mode); ++sx) {
                    const std::int32_t column = std::min(cellX + sx, cells.sizeX - 1) + atZ * cells.sizeX;
                    for (std::int32_t sy = 0; sy < sampleCount(y.mode); ++sy) {
                        corners->set(column, std::min(cellY + sy, cells.sizeY - 1));
                    }
                }
            }
        };
        forWantedCells(x, y, z, volume, *wanted, selectCorners);
        input_->sampleVolume(context, buffer.buffer(), cells, &*corners);
        interpolate(x, y, z, output, volume, buffer.buffer(), cells, &*wantedCells);
    }

    static void interpolate(const AxisPlan& x, const AxisPlan& y, const AxisPlan& z, DensityBuffer& output,
                            const DensityVolume& volume, const DensityBuffer& samples, const DensityVolume& cells,
                            const Selection* wantedCells) {
        if (x.mode == UpscaleMode::Linear && y.mode == UpscaleMode::Linear && z.mode == UpscaleMode::Linear) {
            upscale<true>(x, y, z, output, volume, samples, cells, wantedCells);
        } else {
            upscale<false>(x, y, z, output, volume, samples, cells, wantedCells);
        }
    }

    Sampler input_;
    UpscaleAxis x_;
    UpscaleAxis y_;
    UpscaleAxis z_;
};

/// parity: `UpscaleFunction.NearestNeighborSampler`.
class NearestSampler final : public DensitySampler {
public:
    NearestSampler(Sampler input, std::int32_t x, std::int32_t y, std::int32_t z)
        : input_(std::move(input)), x_(x), y_(y), z_(z) {}

    [[nodiscard]] float sampleValue(SamplerContext& context, std::int32_t x, std::int32_t y,
                                    std::int32_t z) const override {
        return input_->sampleValue(context, jm::floorDiv(x, x_) * x_, jm::floorDiv(y, y_) * y_,
                                   jm::floorDiv(z, z_) * z_);
    }

    void sampleVolume(SamplerContext& context, DensityBuffer& output, const DensityVolume& volume,
                      const Selection* wanted) const override {
        const auto onGrid = [](std::int32_t min, std::int32_t size, std::int32_t step, std::int32_t cell) {
            return jm::floorMod(min, cell) == 0 && (size == 1 || step % cell == 0);
        };
        if (onGrid(volume.minBlockX, volume.sizeX, volume.stepBlockX, x_) &&
            onGrid(volume.minBlockY, volume.sizeY, volume.stepBlockY, y_) &&
            onGrid(volume.minBlockZ, volume.sizeZ, volume.stepBlockZ, z_)) {
            input_->sampleVolume(context, output, volume, wanted);
            return;
        }
        const std::int32_t minX = jm::floorDiv(volume.minBlockX, x_);
        const std::int32_t minY = jm::floorDiv(volume.minBlockY, y_);
        const std::int32_t minZ = jm::floorDiv(volume.minBlockZ, z_);
        const DensityVolume cells{jm::floorDiv(volume.maxBlockX(), x_) - minX + 1,
                                  jm::floorDiv(volume.maxBlockY(), y_) - minY + 1,
                                  jm::floorDiv(volume.maxBlockZ(), z_) - minZ + 1,
                                  minX * x_,
                                  minY * y_,
                                  minZ * z_,
                                  x_,
                                  y_,
                                  z_};
        ScopedBuffer buffer = context.acquire(cells.size());
        input_->sampleVolume(context, buffer.buffer(), cells);
        std::int32_t index = 0;
        for (std::int32_t z = 0; z < volume.sizeZ; ++z) {
            for (std::int32_t x = 0; x < volume.sizeX; ++x) {
                for (std::int32_t y = 0; y < volume.sizeY; ++y) {
                    output.set(index++, buffer.get(cells.indexUnchecked(jm::floorDiv(volume.blockX(x), x_) - minX,
                                                                        jm::floorDiv(volume.blockY(y), y_) - minY,
                                                                        jm::floorDiv(volume.blockZ(z), z_) - minZ)));
                }
            }
        }
    }

private:
    Sampler input_;
    std::int32_t x_;
    std::int32_t y_;
    std::int32_t z_;
};

/// parity: `DomainWarpFunction.ConstOffsetSampler`.
class ConstantWarpSampler final : public DensitySampler {
public:
    ConstantWarpSampler(Sampler input, std::int32_t x, std::int32_t y, std::int32_t z)
        : input_(std::move(input)), x_(x), y_(y), z_(z) {}

    [[nodiscard]] float sampleValue(SamplerContext& context, std::int32_t x, std::int32_t y,
                                    std::int32_t z) const override {
        return input_->sampleValue(context, x + x_, y + y_, z + z_);
    }

    void sampleVolume(SamplerContext& context, DensityBuffer& output, const DensityVolume& volume,
                      const Selection* wanted) const override {
        DensityVolume moved = volume;
        moved.minBlockX += x_;
        moved.minBlockY += y_;
        moved.minBlockZ += z_;
        input_->sampleVolume(context, output, moved, wanted);
    }

private:
    Sampler input_;
    std::int32_t x_;
    std::int32_t y_;
    std::int32_t z_;
};

/// parity: `DomainWarpFunction.Sampler` and, with no y offset, its `FlatXzSampler`.
class WarpSampler final : public DensitySampler {
public:
    WarpSampler(Sampler input, Sampler x, Sampler y, Sampler z)
        : input_(std::move(input)), x_(std::move(x)), y_(std::move(y)), z_(std::move(z)) {}

    [[nodiscard]] float sampleValue(SamplerContext& context, std::int32_t x, std::int32_t y,
                                    std::int32_t z) const override {
        const std::int32_t dx = jm::toInt(static_cast<double>(x_->sampleValue(context, x, y, z)));
        const std::int32_t dy = y_ ? jm::toInt(static_cast<double>(y_->sampleValue(context, x, y, z))) : 0;
        const std::int32_t dz = jm::toInt(static_cast<double>(z_->sampleValue(context, x, y, z)));
        return input_->sampleValue(context, x + dx, y_ ? y + dy : 0, z + dz);
    }

    void sampleVolume(SamplerContext& context, DensityBuffer& output, const DensityVolume& volume,
                      const Selection*) const override {
        std::vector<std::array<std::int32_t, 3>> at(static_cast<std::size_t>(volume.size()));
        std::array<std::int32_t, 3> low{INT32_MAX, y_ ? INT32_MAX : 0, INT32_MAX};
        std::array<std::int32_t, 3> high{INT32_MIN, y_ ? INT32_MIN : 0, INT32_MIN};
        for (std::size_t axis = 0; axis < 3; ++axis) {
            const Sampler& offset = axis == 0 ? x_ : (axis == 1 ? y_ : z_);
            if (!offset) {
                continue;
            }
            offset->sampleVolume(context, output, volume);
            std::int32_t index = 0;
            for (std::int32_t z = 0; z < volume.sizeZ; ++z) {
                for (std::int32_t x = 0; x < volume.sizeX; ++x) {
                    for (std::int32_t y = 0; y < volume.sizeY; ++y) {
                        const std::int32_t block =
                            axis == 0 ? volume.blockX(x) : (axis == 1 ? volume.blockY(y) : volume.blockZ(z));
                        const std::int32_t moved = block + jm::toInt(static_cast<double>(output.get(index)));
                        low[axis] = std::min(low[axis], moved);
                        high[axis] = std::max(high[axis], moved);
                        at[static_cast<std::size_t>(index++)][axis] = moved;
                    }
                }
            }
        }
        const std::int64_t count = (std::int64_t{high[0]} - low[0] + 1) * (std::int64_t{high[1]} - low[1] + 1) *
                                   (std::int64_t{high[2]} - low[2] + 1);
        if (count > INT32_MAX || count > std::int64_t{volume.size()} * 16) {
            for (std::size_t i = 0; i < at.size(); ++i) {
                output.set(static_cast<std::int32_t>(i), input_->sampleValue(context, at[i][0], at[i][1], at[i][2]));
            }
            return;
        }
        const DensityVolume source{
            high[0] - low[0] + 1, high[1] - low[1] + 1, high[2] - low[2] + 1, low[0], low[1], low[2], 1, 1, 1};
        ScopedBuffer buffer = context.acquire(source.size());
        input_->sampleVolume(context, buffer.buffer(), source);
        for (std::size_t i = 0; i < at.size(); ++i) {
            output.set(static_cast<std::int32_t>(i),
                       buffer.get(source.indexUnchecked(at[i][0] - low[0], at[i][1] - low[1], at[i][2] - low[2])));
        }
    }

private:
    Sampler input_;
    Sampler x_;
    Sampler y_;
    Sampler z_;
};

} // namespace

Interval Upscale::range() const {
    Interval range = input_->range();
    for (const UpscaleAxis* axis : {&z_, &x_, &y_}) {
        std::optional<Interval> all;
        for (std::int32_t i = 0; i < axis->cellSize; ++i) {
            const Coefficients c =
                coefficientsAt(axis->mode, static_cast<float>(i) / static_cast<float>(axis->cellSize));
            Interval sum = Interval::ofExact(0.0F);
            for (std::int32_t k = 0; k < sampleCount(axis->mode); ++k) {
                sum = Interval::add(sum, Interval::mul(Interval::ofExact(c[static_cast<std::size_t>(k)]), range));
            }
            all = all ? Interval::encapsulating({*all, sum}) : sum;
        }
        range = *all;
    }
    return range;
}

Sampler Upscale::compile(CompileContext& context) const {
    Sampler input = input_->compile(context);
    if (x_.mode == UpscaleMode::Nearest && y_.mode == UpscaleMode::Nearest && z_.mode == UpscaleMode::Nearest) {
        return std::make_shared<const NearestSampler>(std::move(input), x_.cellSize, y_.cellSize, z_.cellSize);
    }
    return std::make_shared<const UpscaleSampler>(std::move(input), x_, y_, z_);
}

Function Upscale::rewriteChildren(const Function& self, const RewriteRule& rule) const {
    bool changed = false;
    Function input = rewriteChild(input_, rule, changed);
    return changed ? std::make_shared<const Upscale>(input, x_, y_, z_) : self;
}

bool Upscale::equals(const DensityFunction& other) const {
    if (other.kind() != Kind::Upscale) {
        return false;
    }
    const auto& that = static_cast<const Upscale&>(other);
    return x_ == that.x_ && y_ == that.y_ && z_ == that.z_ && equal(input_, that.input_);
}

std::size_t Upscale::hash() const {
    std::size_t hash = mix(19, input_->hash());
    for (const UpscaleAxis* axis : {&x_, &y_, &z_}) {
        hash = mix(mix(hash, static_cast<std::size_t>(axis->mode)), static_cast<std::size_t>(axis->cellSize));
    }
    return hash;
}

Sampler DomainWarp::compile(CompileContext& context) const {
    Sampler input = input_->compile(context);
    const auto x = x_->constantValue();
    const auto y = y_->constantValue();
    const auto z = z_->constantValue();
    if (x && y && z) {
        return std::make_shared<const ConstantWarpSampler>(std::move(input), jm::toInt(static_cast<double>(*x)),
                                                           jm::toInt(static_cast<double>(*y)),
                                                           jm::toInt(static_cast<double>(*z)));
    }
    Sampler offsetX = x_->compile(context);
    Sampler offsetZ = z_->compile(context);
    Sampler offsetY = (input_->domainAxes() & kAxisY) == 0 ? Sampler{} : y_->compile(context);
    return std::make_shared<const WarpSampler>(std::move(input), std::move(offsetX), std::move(offsetY),
                                               std::move(offsetZ));
}

Function DomainWarp::rewriteChildren(const Function& self, const RewriteRule& rule) const {
    bool changed = false;
    Function input = rewriteChild(input_, rule, changed);
    Function x = rewriteChild(x_, rule, changed);
    Function y = rewriteChild(y_, rule, changed);
    Function z = rewriteChild(z_, rule, changed);
    return changed ? std::make_shared<const DomainWarp>(input, x, y, z) : self;
}

bool DomainWarp::equals(const DensityFunction& other) const {
    if (other.kind() != Kind::DomainWarp) {
        return false;
    }
    const auto& that = static_cast<const DomainWarp&>(other);
    return equal(input_, that.input_) && equal(x_, that.x_) && equal(y_, that.y_) && equal(z_, that.z_);
}

std::size_t DomainWarp::hash() const {
    return mix(mix(mix(mix(25, input_->hash()), x_->hash()), y_->hash()), z_->hash());
}

} // namespace basalt::server::world::densityfunction::nodes

namespace basalt::server::world::densityfunction::functions {

Function upscale(Function input, UpscaleAxis x, UpscaleAxis y, UpscaleAxis z) {
    return std::make_shared<const nodes::Upscale>(std::move(input), x, y, z);
}

Function domainWarp(Function input, Function offsetX, Function offsetY, Function offsetZ) {
    return std::make_shared<const nodes::DomainWarp>(std::move(input), std::move(offsetX), std::move(offsetY),
                                                     std::move(offsetZ));
}

} // namespace basalt::server::world::densityfunction::functions
