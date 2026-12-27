#pragma once

#include <basalt/server/world/densityfunction/DensityFunction.hpp>
#include <basalt/server/world/densityfunction/DensityVolume.hpp>
#include <basalt/server/world/densityfunction/Selection.hpp>

#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <vector>

namespace basalt::server::world::blending {
class Blender;
}

namespace basalt::server::world::densityfunction {

class SamplerContext;

class ScopedBuffer {
public:
    ScopedBuffer(SamplerContext& owner, std::int32_t size);
    ~ScopedBuffer();
    ScopedBuffer(const ScopedBuffer&) = delete;
    ScopedBuffer& operator=(const ScopedBuffer&) = delete;
    ScopedBuffer(ScopedBuffer&& other) noexcept;
    ScopedBuffer& operator=(ScopedBuffer&&) = delete;

    [[nodiscard]] DensityBuffer& buffer() noexcept { return view_; }

    [[nodiscard]] float get(std::int32_t index) const noexcept { return view_.get(index); }

private:
    SamplerContext* owner_;
    std::vector<float> storage_;
    DensityBuffer view_;
};

class ScopedSelection {
public:
    ScopedSelection(SamplerContext& owner, const DensityVolume& volume);
    ~ScopedSelection();
    ScopedSelection(const ScopedSelection&) = delete;
    ScopedSelection& operator=(const ScopedSelection&) = delete;
    ScopedSelection(ScopedSelection&& other) noexcept;
    ScopedSelection& operator=(ScopedSelection&&) = delete;

    [[nodiscard]] const Selection& operator*() const noexcept { return view_; }

    [[nodiscard]] const Selection* operator->() const noexcept { return &view_; }

private:
    SamplerContext* owner_;
    std::vector<std::uint64_t> storage_;
    Selection view_;
};

/// parity: `SamplerContext`.
class SamplerContext {
public:
    struct Options {
        bool enableCaches = false;
        Sampler beardifier;
        const blending::Blender* blender = nullptr;
    };

    explicit SamplerContext(Options options);

    [[nodiscard]] ScopedBuffer acquire(std::int32_t size) { return ScopedBuffer{*this, size}; }

    /// Starts with nothing selected.
    [[nodiscard]] ScopedSelection select(const DensityVolume& volume) { return ScopedSelection{*this, volume}; }

    [[nodiscard]] const DensitySampler* beardifier() const noexcept { return options_.beardifier.get(); }

    /// parity: `Blender.CONTEXT_KEY`; null when the chunk has no old neighbours.
    [[nodiscard]] const blending::Blender* blender() const noexcept { return options_.blender; }

    /// parity: `SamplerContext.sampleVolumeCached`.
    void sampleVolumeCached(std::int32_t cacheId, const DensitySampler& input, DensityBuffer& output,
                            const DensityVolume& volume, const Selection* wanted);

    /// parity: `SamplerContext.sampleValueCached`.
    [[nodiscard]] float sampleValueCached(std::int32_t cacheId, const DensitySampler& input, std::int32_t x,
                                          std::int32_t y, std::int32_t z);

private:
    friend class ScopedBuffer;
    friend class ScopedSelection;

    struct CacheCell {
        std::optional<DensityVolume> volume;
        std::vector<float> buffer;
        /// The points of `buffer` that hold their value; `complete` once they all do.
        std::vector<std::uint64_t> filled;
        bool complete = false;
        std::int64_t valueKey = 0;
        float value = 0.0F;
        bool hasValue = false;
    };

    [[nodiscard]] std::vector<float> take(std::int32_t size);
    void give(std::vector<float> storage);
    [[nodiscard]] CacheCell& cellOf(std::int32_t cacheId);
    void fill(CacheCell& cell, const DensitySampler& input, const Selection* wanted);

    Options options_;
    std::vector<std::unique_ptr<CacheCell>> cells_;
    std::vector<std::vector<float>> pool_;
    std::vector<std::vector<std::uint64_t>> selectionPool_;
};

/// parity: `DensityFunctionCompiler`.
class DensityCompiler {
public:
    explicit DensityCompiler(std::unique_ptr<CompileContext> context);
    ~DensityCompiler();
    DensityCompiler(const DensityCompiler&) = delete;
    DensityCompiler& operator=(const DensityCompiler&) = delete;
    DensityCompiler(DensityCompiler&&) = delete;
    DensityCompiler& operator=(DensityCompiler&&) = delete;

    [[nodiscard]] Sampler sampler(const Function& function);

    [[nodiscard]] CompileContext& context() noexcept { return *context_; }

    [[nodiscard]] Function optimize(const Function& function);

private:
    struct Hash {
        std::size_t operator()(const Function& function) const { return function->hash(); }
    };

    struct Equal {
        bool operator()(const Function& left, const Function& right) const { return equal(left, right); }
    };

    [[nodiscard]] Function prepareCache(const Function& cache);

    class InlineRule;

    std::unique_ptr<CompileContext> context_;
    std::recursive_mutex mutex_;
    std::unordered_map<Function, Sampler, Hash, Equal> samplers_;
    std::unordered_map<Function, Function, Hash, Equal> preparedCaches_;
    std::int32_t nextCacheId_ = 0;
};

[[nodiscard]] float sampleUncached(const DensitySampler& sampler, std::int32_t x, std::int32_t y, std::int32_t z);

} // namespace basalt::server::world::densityfunction
