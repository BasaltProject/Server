#include <basalt/server/world/terrain/surface/ChunkBiomeEnvironment.hpp>

#include <algorithm>
#include <cstdint>

namespace basalt::server::world::terrain::surface {

ChunkBiomeEnvironment::ChunkBiomeEnvironment(const SurfaceRuleEnvironment& delegate,
                                             densityfunction::SamplerContext* context, const std::int32_t chunkX,
                                             const std::int32_t chunkZ, const ChunkHeight bounds)
    : delegate_(&delegate), context_(context), windowX_((chunkX * 4) - 4), windowY_((bounds.minY() >> 2) - 2),
      windowZ_((chunkZ * 4) - 4), windowHeight_((bounds.height() / 4) + 4),
      window_(static_cast<std::size_t>(kWindowQuarts) * kWindowQuarts * static_cast<std::size_t>(windowHeight_), 0) {
    if (const std::optional<std::int64_t> seed = delegate.biomeZoomSeed(); seed.has_value()) {
        zoomer_.emplace(*seed);
    }
}

const std::string& ChunkBiomeEnvironment::biomeAt(std::int32_t x, std::int32_t y, std::int32_t z) const {
    if (!zoomer_.has_value()) {
        return delegate_->biomeAt(x, y, z, context_);
    }
    // parity: the chunk's own biomes, so the block and every noise cell clamp to its height.
    const std::int32_t minQuartY = (windowY_ + 2);
    const std::int32_t maxQuartY = minQuartY + windowHeight_ - 5;
    if (const std::string* only = onlyBiomeAround(x, std::clamp(y, minQuartY * 4, maxQuartY * 4 + 3), z);
        only != nullptr) {
        return *only;
    }
    return zoomer_->biomeAtWith(
        x, std::clamp(y, minQuartY * 4, maxQuartY * 4 + 3), z,
        [this, minQuartY, maxQuartY](std::int32_t quartX, std::int32_t quartY,
                                     std::int32_t quartZ) -> const std::string& {
            return noiseBiomeAt(quartX, std::clamp(quartY, minQuartY, maxQuartY), quartZ, context_);
        },
        [this](std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ) {
            const std::int64_t key = (static_cast<std::int64_t>(quartX) & 0x1FFFFFLL) |
                                     ((static_cast<std::int64_t>(quartY) & 0xFFFFFLL) << 21) |
                                     ((static_cast<std::int64_t>(quartZ) & 0x1FFFFFLL) << 41);
            const std::uint64_t mixed = static_cast<std::uint64_t>(key) * 0x9E3779B97F4A7C15ULL;
            CornerSlot& slot = corners_[static_cast<std::size_t>(mixed >> 55)];
            if (slot.key != key) {
                slot.offsets = BiomeZoomer::offsetsAt(zoomer_->seed(), quartX, quartY, quartZ);
                slot.key = key;
            }
            return slot.offsets;
        });
}

const std::string* ChunkBiomeEnvironment::onlyBiomeAround(std::int32_t x, std::int32_t y, std::int32_t z) const {
    const std::int32_t minQuartY = windowY_ + 2;
    const std::int32_t maxQuartY = minQuartY + windowHeight_ - 5;
    const std::int32_t localX = ((x - 2) >> 2) - windowX_;
    const std::int32_t localZ = ((z - 2) >> 2) - windowZ_;
    if (localX < 0 || localZ < 0 || localX + 1 >= kWindowQuarts || localZ + 1 >= kWindowQuarts) {
        return nullptr;
    }
    const std::int32_t lower = std::clamp((y - 2) >> 2, minQuartY, maxQuartY) - windowY_;
    const std::int32_t upper = std::clamp(((y - 2) >> 2) + 1, minQuartY, maxQuartY) - windowY_;
    std::uint8_t common = 0;
    for (std::int32_t corner = 0; corner < 4; ++corner) {
        const std::int32_t column = (localX + (corner >> 1)) * kWindowQuarts + localZ + (corner & 1);
        const std::uint8_t* const slots = &window_[static_cast<std::size_t>(column * windowHeight_)];
        common = corner == 0 ? slots[lower] : common;
        if (common == 0 || slots[lower] != common || slots[upper] != common) {
            return nullptr;
        }
    }
    return names_[common - 1U];
}

const std::string& ChunkBiomeEnvironment::noiseBiomeAt(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ,
                                                       densityfunction::SamplerContext*) const {
    const auto localX = static_cast<std::uint32_t>(quartX - windowX_);
    const auto localY = static_cast<std::uint32_t>(quartY - windowY_);
    const auto localZ = static_cast<std::uint32_t>(quartZ - windowZ_);
    if (localX < kWindowQuarts && localZ < kWindowQuarts && localY < static_cast<std::uint32_t>(windowHeight_)) {
        std::uint8_t& slot =
            window_[(((localX * kWindowQuarts) + localZ) * static_cast<std::uint32_t>(windowHeight_)) + localY];
        if (slot != 0) {
            return *names_[slot - 1U];
        }
        const std::string& named = delegate_->noiseBiomeAt(quartX, quartY, quartZ, context_);
        remember(quartX, quartY, quartZ, named);
        return named;
    }
    const std::int64_t key = (static_cast<std::int64_t>(quartX) & 0x1FFFFFLL) |
                             ((static_cast<std::int64_t>(quartY) & 0xFFFFFLL) << 21) |
                             ((static_cast<std::int64_t>(quartZ) & 0x1FFFFFLL) << 41);
    const auto found = noiseBiomes_.find(key);
    if (found != noiseBiomes_.end()) {
        return *found->second;
    }
    const std::string& named = delegate_->noiseBiomeAt(quartX, quartY, quartZ, context_);
    noiseBiomes_.emplace(key, &named);
    return named;
}

void ChunkBiomeEnvironment::remember(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ,
                                     const std::string& name) const {
    const auto localX = static_cast<std::uint32_t>(quartX - windowX_);
    const auto localY = static_cast<std::uint32_t>(quartY - windowY_);
    const auto localZ = static_cast<std::uint32_t>(quartZ - windowZ_);
    if (localX >= kWindowQuarts || localZ >= kWindowQuarts || localY >= static_cast<std::uint32_t>(windowHeight_)) {
        return;
    }
    std::uint8_t& slot =
        window_[(((localX * kWindowQuarts) + localZ) * static_cast<std::uint32_t>(windowHeight_)) + localY];
    for (std::size_t at = 0; at < names_.size(); ++at) {
        if (names_[at] == &name) {
            slot = static_cast<std::uint8_t>(at + 1);
            return;
        }
    }
    if (names_.size() < 255) {
        names_.push_back(&name);
        slot = static_cast<std::uint8_t>(names_.size());
    }
}

SurfaceRuleEnvironment::NoiseLookup ChunkBiomeEnvironment::noiseBiomesIn(const climate::QuartBox& box,
                                                                         densityfunction::SamplerContext*) const {
    return [this, lookup = delegate_->noiseBiomesIn(box, context_)](std::int32_t x, std::int32_t y,
                                                                    std::int32_t z) -> const std::string& {
        const std::string& named = lookup(x, y, z);
        remember(x, y, z, named);
        return named;
    };
}

} // namespace basalt::server::world::terrain::surface
