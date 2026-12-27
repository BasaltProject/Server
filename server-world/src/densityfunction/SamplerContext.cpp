#include "Nodes.hpp"

#include <basalt/server/world/densityfunction/SamplerContext.hpp>

#include <cmath>
#include <utility>

namespace basalt::server::world::densityfunction {
namespace {

/// parity: `BlockPos.asLong`, the key a cache cell remembers its last point by.
[[nodiscard]] std::int64_t packBlock(std::int32_t x, std::int32_t y, std::int32_t z) noexcept {
    const auto ux = static_cast<std::uint64_t>(static_cast<std::int64_t>(x)) & 0x3FFFFFFULL;
    const auto uy = static_cast<std::uint64_t>(static_cast<std::int64_t>(y)) & 0xFFFULL;
    const auto uz = static_cast<std::uint64_t>(static_cast<std::int64_t>(z)) & 0x3FFFFFFULL;
    return static_cast<std::int64_t>((ux << 38) | (uz << 12) | uy);
}

/// parity: `DfRewriteRule.SliceUniformAxes`.
class SliceUniformAxes final : public RewriteRule {
public:
    explicit SliceUniformAxes(std::int32_t parentAxes) : parentAxes_(parentAxes) {}

    [[nodiscard]] Function rewrite(const Function& function) const override {
        if (function->kind() == Kind::Constant) {
            return function;
        }
        const std::int32_t axes = function->domainAxes();
        if (axes == parentAxes_) {
            return function->rewriteChildren(function, *this);
        }
        Function rewritten = function->rewriteChildren(function, SliceUniformAxes{axes});
        return removeAxes(std::move(rewritten), parentAxes_ & ~axes);
    }

private:
    [[nodiscard]] static std::int32_t existingRemoved(const Function& function) {
        std::int32_t axes = 0;
        const DensityFunction* current = function.get();
        while (current->kind() == Kind::Slice) {
            const auto& slice = static_cast<const nodes::Slice&>(*current);
            axes |= axesFrom(slice.axis());
            current = slice.input().get();
        }
        return axes;
    }

    [[nodiscard]] static Function removeAxes(Function function, std::int32_t axes) {
        const std::int32_t filtered = axes & ~existingRemoved(function);
        if ((filtered & kAxisX) != 0) {
            function = functions::slice(Axis::X, 0, std::move(function));
        }
        if ((filtered & kAxisZ) != 0) {
            function = functions::slice(Axis::Z, 0, std::move(function));
        }
        if ((filtered & kAxisY) != 0) {
            function = functions::slice(Axis::Y, 0, std::move(function));
        }
        return function;
    }

    std::int32_t parentAxes_;
};

} // namespace

/// parity: the compiler's own rule: inline references and swap each cache for its prepared one.
class DensityCompiler::InlineRule final : public RewriteRule {
public:
    explicit InlineRule(DensityCompiler& compiler) : compiler_(&compiler) {}

    [[nodiscard]] Function rewrite(const Function& function) const override {
        const Function& inlined = inlineReference(function);
        if (inlined->kind() == Kind::Cache) {
            return compiler_->prepareCache(inlined);
        }
        return inlined->rewriteChildren(inlined, *this);
    }

private:
    DensityCompiler* compiler_;
};

ScopedBuffer::ScopedBuffer(SamplerContext& owner, std::int32_t size)
    : owner_(&owner), storage_(owner.take(size)), view_(std::span<float>{storage_}) {}

ScopedBuffer::~ScopedBuffer() {
    if (owner_ != nullptr) {
        owner_->give(std::move(storage_));
    }
}

ScopedBuffer::ScopedBuffer(ScopedBuffer&& other) noexcept
    : owner_(std::exchange(other.owner_, nullptr)), storage_(std::move(other.storage_)),
      view_(std::span<float>{storage_}) {}

ScopedSelection::ScopedSelection(SamplerContext& owner, const DensityVolume& volume) : owner_(&owner) {
    if (!owner.selectionPool_.empty()) {
        storage_ = std::move(owner.selectionPool_.back());
        owner.selectionPool_.pop_back();
    }
    storage_.assign(static_cast<std::size_t>(Selection::wordsFor(volume)), 0);
    view_ = Selection{storage_, volume.sizeY};
}

ScopedSelection::~ScopedSelection() {
    if (owner_ != nullptr && owner_->selectionPool_.size() < 64) {
        owner_->selectionPool_.push_back(std::move(storage_));
    }
}

ScopedSelection::ScopedSelection(ScopedSelection&& other) noexcept
    : owner_(std::exchange(other.owner_, nullptr)), storage_(std::move(other.storage_)), view_(other.view_) {}

SamplerContext::SamplerContext(Options options) : options_(std::move(options)) {}

std::vector<float> SamplerContext::take(std::int32_t size) {
    std::vector<float> storage;
    if (!pool_.empty()) {
        storage = std::move(pool_.back());
        pool_.pop_back();
    }
    storage.resize(static_cast<std::size_t>(size));
    return storage;
}

void SamplerContext::give(std::vector<float> storage) {
    if (pool_.size() < 64) {
        pool_.push_back(std::move(storage));
    }
}

SamplerContext::CacheCell& SamplerContext::cellOf(std::int32_t cacheId) {
    const auto id = static_cast<std::size_t>(cacheId);
    if (cells_.size() <= id) {
        cells_.resize(id + 1);
    }
    if (cells_[id] == nullptr) {
        cells_[id] = std::make_unique<CacheCell>();
    }
    return *cells_[id];
}

void SamplerContext::fill(CacheCell& cell, const DensitySampler& input, const Selection* wanted) {
    if (cell.complete) {
        return;
    }
    const DensityVolume volume = *cell.volume;
    const Selection filled{cell.filled, volume.sizeY};
    DensityBuffer view{std::span<float>{cell.buffer}};
    if (!filled.any()) {
        input.sampleVolume(*this, view, volume, wanted);
    } else {
        const ScopedSelection missing = select(volume);
        bool any = false;
        for (std::size_t i = 0; i < cell.filled.size(); ++i) {
            missing->words()[i] = (wanted == nullptr ? ~std::uint64_t{0} : wanted->words()[i]) & ~cell.filled[i];
            any = any || missing->words()[i] != 0;
        }
        if (!any) {
            return;
        }
        // The input may write anything where it was not asked to, so the points already held are kept apart.
        ScopedBuffer fresh = acquire(volume.size());
        input.sampleVolume(*this, fresh.buffer(), volume, &*missing);
        std::int32_t index = 0;
        for (std::int32_t column = 0; column < volume.sizeX * volume.sizeZ; ++column) {
            for (std::int32_t y = 0; y < volume.sizeY; ++y, ++index) {
                if (missing->test(column, y)) {
                    view.set(index, fresh.get(index));
                }
            }
        }
    }
    if (wanted == nullptr) {
        cell.complete = true;
        return;
    }
    for (std::size_t i = 0; i < cell.filled.size(); ++i) {
        cell.filled[i] |= wanted->words()[i];
    }
}

void SamplerContext::sampleVolumeCached(std::int32_t cacheId, const DensitySampler& input, DensityBuffer& output,
                                        const DensityVolume& volume, const Selection* wanted) {
    if (!options_.enableCaches) {
        input.sampleVolume(*this, output, volume, wanted);
        return;
    }
    CacheCell& cell = cellOf(cacheId);
    if (!cell.volume.has_value() || *cell.volume != volume) {
        cell.volume = volume;
        cell.buffer.resize(static_cast<std::size_t>(volume.size()));
        cell.filled.assign(static_cast<std::size_t>(Selection::wordsFor(volume)), 0);
        cell.complete = false;
    }
    fill(cell, input, wanted);
    std::ranges::copy(cell.buffer, output.values().begin());
}

float SamplerContext::sampleValueCached(std::int32_t cacheId, const DensitySampler& input, std::int32_t x,
                                        std::int32_t y, std::int32_t z) {
    if (!options_.enableCaches) {
        return input.sampleValue(*this, x, y, z);
    }
    CacheCell& cell = cellOf(cacheId);
    const std::int64_t key = packBlock(x, y, z);
    if (cell.hasValue && cell.valueKey == key && !std::isnan(cell.value)) {
        return cell.value;
    }
    if (cell.volume.has_value()) {
        const std::int32_t index = cell.volume->indexOfBlock(x, y, z);
        if (index != DensityVolume::kNoBlock) {
            const std::int32_t column = index / cell.volume->sizeY;
            const std::int32_t row = index % cell.volume->sizeY;
            if (!cell.complete && !Selection{cell.filled, cell.volume->sizeY}.test(column, row)) {
                // parity: vanilla would have the whole volume, whose noise rounds unlike a single point's.
                const ScopedSelection single = select(*cell.volume);
                single->set(column, row);
                fill(cell, input, &*single);
            }
            return cell.buffer[static_cast<std::size_t>(index)];
        }
    }
    const float value = input.sampleValue(*this, x, y, z);
    cell.valueKey = key;
    cell.value = value;
    cell.hasValue = true;
    return value;
}

DensityCompiler::DensityCompiler(std::unique_ptr<CompileContext> context) : context_(std::move(context)) {}

DensityCompiler::~DensityCompiler() = default;

Function DensityCompiler::optimize(const Function& function) {
    const InlineRule inlineRule{*this};
    const SliceUniformAxes slice{kAllAxes};
    return slice.rewrite(inlineRule.rewrite(function));
}

Function DensityCompiler::prepareCache(const Function& cache) {
    const Function& input = static_cast<const nodes::Cache&>(*cache).input();
    if (const auto found = preparedCaches_.find(input); found != preparedCaches_.end()) {
        return found->second;
    }
    const std::int32_t id = nextCacheId_++;
    const Function optimized = optimize(input);
    Sampler caching = nodes::makeCachingSampler(id, optimized->compile(*context_));
    Function prepared = std::make_shared<const nodes::PreparedCache>(id, optimized->range(), optimized->domainAxes(),
                                                                     std::move(caching));
    preparedCaches_.emplace(input, prepared);
    return prepared;
}

Sampler DensityCompiler::sampler(const Function& function) {
    const std::lock_guard<std::recursive_mutex> guard{mutex_};
    if (const auto found = samplers_.find(function); found != samplers_.end()) {
        return found->second;
    }
    Sampler compiled = optimize(function)->compile(*context_);
    samplers_.emplace(function, compiled);
    return compiled;
}

float sampleUncached(const DensitySampler& sampler, std::int32_t x, std::int32_t y, std::int32_t z) {
    SamplerContext context{SamplerContext::Options{}};
    return sampler.sampleValue(context, x, y, z);
}

} // namespace basalt::server::world::densityfunction
