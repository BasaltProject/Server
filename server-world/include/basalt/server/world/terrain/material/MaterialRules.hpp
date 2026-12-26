#pragma once

#include <basalt/server/random/PositionalRandomFactory.hpp>
#include <basalt/server/world/densityfunction/DensityFunction.hpp>
#include <basalt/server/world/densityfunction/DensityFunctionJson.hpp>
#include <basalt/server/world/densityfunction/DensityVolume.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <expected>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace basalt::server::world {
class Chunk;
}

namespace basalt::server::world::terrain {
struct NoiseColumn;
}

namespace basalt::server::world::densityfunction {
class RandomState;
class SamplerContext;
} // namespace basalt::server::world::densityfunction

namespace basalt::server::world::noise {
class Noise;
}

namespace basalt::server::world::terrain::material {

/// parity: `VerticalAnchor`.
struct VerticalAnchor {
    enum class Kind : std::uint8_t { Absolute, AboveBottom, BelowTop };
    Kind kind = Kind::Absolute;
    std::int32_t value = 0;

    [[nodiscard]] std::int32_t resolve(std::int32_t minGenY, std::int32_t genDepth) const noexcept {
        switch (kind) {
        case Kind::Absolute:
            return value;
        case Kind::AboveBottom:
            return minGenY + value;
        case Kind::BelowTop:
            break;
        }
        return minGenY + genDepth - 1 - value;
    }
};

class MaterialSystem;
class MaterialRuleContext;

using ConditionEvaluator = std::function<bool()>;
using RuleEvaluator = std::function<std::optional<std::int32_t>(std::int32_t x, std::int32_t y, std::int32_t z)>;

/// One step of rules laid out flat: the nesting becomes jumps, so trying a rule costs no call of its own.
struct RuleStep {
    enum class Kind : std::uint8_t { Test, Place, Run };
    Kind kind = Kind::Run;
    bool expected = true;
    std::int32_t state = 0;
    std::uint32_t otherwise = 0;
    ConditionEvaluator test{};
    RuleEvaluator run{};
};

/// parity: `MaterialCondition`.
class MaterialCondition {
public:
    virtual ~MaterialCondition() = default;
    [[nodiscard]] virtual ConditionEvaluator compile(MaterialRuleContext& context) const = 0;

    /// The condition this one inverts, if that is all it does.
    [[nodiscard]] virtual const MaterialCondition* inverted() const noexcept { return nullptr; }
};

/// parity: `MaterialRule`.
class MaterialRule {
public:
    virtual ~MaterialRule() = default;
    [[nodiscard]] virtual RuleEvaluator compile(MaterialRuleContext& context) const = 0;

    virtual void compileInto(MaterialRuleContext& context, std::vector<RuleStep>& out) const {
        out.push_back(RuleStep{.run = compile(context)});
    }
};

using BiomeGetter = std::function<const std::string&(std::int32_t x, std::int32_t y, std::int32_t z)>;

/// The lowest block down to which a column keeps the biome it has at `y`.
using BiomeReach = std::function<std::int32_t(std::int32_t x, std::int32_t y, std::int32_t z)>;

/// An answer going down a stretch of stone, and the lowest block it is still the answer for.
struct Verdict {
    static constexpr std::int32_t kWholeStretch = std::numeric_limits<std::int32_t>::min();

    bool holds = false;
    std::int32_t downTo = kWholeStretch;
};

/// parity: `MaterialRuleContext`, the per-chunk state the compiled rules read.
class MaterialRuleContext {
public:
    MaterialRuleContext(MaterialSystem& system, densityfunction::RandomState& state,
                        const densityfunction::DensityVolume& expectedVolume, densityfunction::SamplerContext& samplers,
                        BiomeGetter biomes, BiomeReach biomeReach, std::int32_t minGenY, std::int32_t genDepth);

    void updateXZ(std::int32_t x, std::int32_t z, std::int32_t gradientX, std::int32_t gradientZ);
    void updateY(std::int32_t stoneDepthAbove, std::int32_t stoneDepthBelow, std::int32_t waterHeight, std::int32_t y);

    /// Whether the rules, last run in this stretch, would answer the same here.
    [[nodiscard]] bool ruleHolds() const noexcept { return ruleStretch_ == stretch_ && blockY_ >= ruleDownTo_; }

    void beginRule() noexcept {
        ruleStretch_ = stretch_;
        ruleDownTo_ = Verdict::kWholeStretch;
    }

    /// Everything a rule reads that may change on the way down has to be told here.
    void narrow(std::int32_t downTo) noexcept { ruleDownTo_ = std::max(ruleDownTo_, downTo); }

    /// Changes whenever a block is not the one below another of the same run of stone.
    [[nodiscard]] std::int64_t stretch() const noexcept { return stretch_; }

    [[nodiscard]] double surfaceSecondary();
    [[nodiscard]] const std::string& biome();
    [[nodiscard]] std::int32_t biomeDownTo();
    [[nodiscard]] std::int32_t minSurfaceLevel();

    [[nodiscard]] std::function<double()> noiseSampler(const std::string& noiseId, bool is3d);

    [[nodiscard]] std::function<float()> densities(const densityfunction::Function& function);

    struct GatedDensities {
        std::function<float()> gate;
        std::function<float()> value;
    };

    /// parity: `getDensitiesInChunk`, with `value` filled on its first read and only where `gate` is positive.
    [[nodiscard]] GatedDensities gatedDensities(const densityfunction::Function& gate,
                                                const densityfunction::Function& value);

    [[nodiscard]] random::PositionalRandomFactory randomFactory(std::string_view name) const;

    [[nodiscard]] std::int32_t blockX() const noexcept { return blockX_; }

    [[nodiscard]] std::int32_t blockY() const noexcept { return blockY_; }

    [[nodiscard]] std::int32_t blockZ() const noexcept { return blockZ_; }

    [[nodiscard]] std::int32_t surfaceDepth() const noexcept { return surfaceDepth_; }

    [[nodiscard]] std::int32_t waterHeight() const noexcept { return waterHeight_; }

    [[nodiscard]] std::int32_t stoneDepthAbove() const noexcept { return stoneDepthAbove_; }

    [[nodiscard]] std::int32_t stoneDepthBelow() const noexcept { return stoneDepthBelow_; }

    [[nodiscard]] std::int32_t gradientX() const noexcept { return gradientX_; }

    [[nodiscard]] std::int32_t gradientZ() const noexcept { return gradientZ_; }

    [[nodiscard]] std::int32_t seaLevel() const noexcept;

    [[nodiscard]] std::int32_t resolve(const VerticalAnchor& anchor) const noexcept {
        return anchor.resolve(minGenY_, genDepth_);
    }

    [[nodiscard]] std::int32_t band(std::int32_t x, std::int32_t y, std::int32_t z) const;

    [[nodiscard]] std::int64_t updateXZStamp() const noexcept { return lastUpdateXZ_; }

    [[nodiscard]] std::int64_t updateYStamp() const noexcept { return lastUpdateY_; }

private:
    struct GatedValues;

    [[nodiscard]] float gateHere(const GatedValues& held);
    [[nodiscard]] float densityAt(const densityfunction::DensitySampler& sampler, const std::vector<float>& values);

    MaterialSystem* system_;
    densityfunction::RandomState* state_;
    densityfunction::DensityVolume expectedVolume_;
    densityfunction::SamplerContext* samplers_;
    BiomeGetter biomes_;
    BiomeReach biomeReach_;
    std::map<std::pair<std::string, bool>, std::function<double()>> noiseSamplers_;
    std::int32_t minGenY_;
    std::int32_t genDepth_;
    densityfunction::DensityVolume preliminaryVolume_;
    std::vector<float> preliminaryBuffer_;
    bool preliminaryFilled_ = false;
    std::int64_t lastUpdateXZ_ = -9223372036854775807LL;
    std::int64_t lastUpdateY_ = -9223372036854775807LL;
    std::int64_t stretch_ = 0;
    std::int64_t ruleStretch_ = -1;
    std::int32_t ruleDownTo_ = 0;
    std::int64_t biomeReachColumn_ = 0;
    std::int32_t biomeReachDownTo_ = 0;
    std::int32_t biomeReachFrom_ = 0;
    std::int64_t lastSecondaryUpdate_;
    std::int64_t lastMinSurfaceUpdate_;
    std::int32_t blockX_ = 0;
    std::int32_t blockY_ = 0;
    std::int32_t blockZ_ = 0;
    std::int32_t gradientX_ = 0;
    std::int32_t gradientZ_ = 0;
    std::int32_t surfaceDepth_ = 0;
    double surfaceSecondary_ = 0.0;
    std::int32_t minSurfaceLevel_ = 0;
    const std::string* biome_ = nullptr;
    std::int32_t waterHeight_ = 0;
    std::int32_t stoneDepthBelow_ = 0;
    std::int32_t stoneDepthAbove_ = 0;
};

/// parity: `MaterialSystem`.
class MaterialSystem {
public:
    MaterialSystem(densityfunction::RandomState& state, std::int32_t seaLevel,
                   densityfunction::Function chunkSurfaceLevel);

    using ColumnReader = std::function<std::int32_t(std::int32_t y)>;
    using ColumnWriter = std::function<void(std::int32_t y, std::int32_t state)>;

    /// parity: `SurfaceExtensions`.
    void extendErodedBadlands(NoiseColumn& column, std::int32_t blockX, std::int32_t blockZ) const;
    void extendFrozenOcean(std::int32_t minSurfaceLevel, const std::string& biome, std::int32_t blockX,
                           std::int32_t blockZ, std::int32_t height, const ColumnReader& block,
                           const ColumnWriter& place) const;

    [[nodiscard]] std::int32_t surfaceDepth(std::int32_t x, std::int32_t z) const;
    [[nodiscard]] double surfaceSecondary(std::int32_t x, std::int32_t z) const;
    [[nodiscard]] std::int32_t band(std::int32_t x, std::int32_t y, std::int32_t z) const;

    [[nodiscard]] std::int32_t seaLevel() const noexcept { return seaLevel_; }

    [[nodiscard]] const densityfunction::Function& chunkSurfaceLevel() const noexcept { return chunkSurfaceLevel_; }

    [[nodiscard]] densityfunction::RandomState& state() const noexcept { return *state_; }

private:
    densityfunction::RandomState* state_;
    std::int32_t seaLevel_;
    densityfunction::Function chunkSurfaceLevel_;
    std::array<std::int32_t, 192> clayBands_{};
    std::shared_ptr<const noise::Noise> clayBandsOffset_;
    std::shared_ptr<const noise::Noise> surface_;
    std::shared_ptr<const noise::Noise> surfaceSecondary_;
    std::shared_ptr<const noise::Noise> badlandsPillar_;
    std::shared_ptr<const noise::Noise> badlandsPillarRoof_;
    std::shared_ptr<const noise::Noise> badlandsSurface_;
    std::shared_ptr<const noise::Noise> icebergPillar_;
    std::shared_ptr<const noise::Noise> icebergPillarRoof_;
    std::shared_ptr<const noise::Noise> icebergSurface_;
};

class MaterialRuleLoader {
public:
    explicit MaterialRuleLoader(densityfunction::DensityFunctionLoader& functions);

    [[nodiscard]] std::expected<std::shared_ptr<const MaterialRule>, std::string>
    rule(const wire::common::JsonValue& json);

    [[nodiscard]] std::expected<std::shared_ptr<const MaterialCondition>, std::string>
    condition(const wire::common::JsonValue& json);

private:
    densityfunction::DensityFunctionLoader* functions_;
    std::map<std::string, std::shared_ptr<const MaterialRule>, std::less<>> rules_;
    std::map<std::string, std::shared_ptr<const MaterialCondition>, std::less<>> conditions_;
};

} // namespace basalt::server::world::terrain::material
