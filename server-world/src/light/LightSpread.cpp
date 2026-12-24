#include "LightSpread.hpp"

#include <algorithm>
#include <cstdint>

namespace basalt::server::world::light {
namespace {

constexpr std::size_t kBlocksPerSection = 16 * 16 * 16;
constexpr std::size_t kInitialQueue = 1U << 16;

} // namespace

LightSpread::LightSpread(const LightWindow& window, std::int32_t bottomY, std::int32_t topY, std::int32_t outside)
    : window_(&window), bottomY_(bottomY), topY_(topY), outside_(outside) {
    const auto cells = static_cast<std::size_t>(LightWindow::kWidth) * LightWindow::kWidth *
                       static_cast<std::size_t>(topY - bottomY + 1);
    cells_.assign(cells, 0);
    queue_.reserve(kInitialQueue);
    window.fillOpacity(cells_, bottomY, topY, skyLight::cellTable());
    std::uint8_t* const data = cells_.data();
    std::uint8_t seen = 0;
    for (std::size_t at = 0; at < cells; ++at) {
        seen = static_cast<std::uint8_t>(seen | data[at]);
    }
    if ((seen & skyLight::kShaped) != 0) {
        shaped_.resize(cells);
        std::uint8_t* const shaped = shaped_.data();
        for (std::size_t at = 0; at < cells; ++at) {
            shaped[at] = (data[at] & skyLight::kShaped) != 0 ? 1 : 0;
        }
    }
    for (std::size_t at = 0; at < cells; ++at) {
        data[at] = static_cast<std::uint8_t>(data[at] << 4);
    }
}

bool LightSpread::faceOccluded(std::int32_t x, std::int32_t y, std::int32_t z, registry::BlockFace face) const {
    if (shaped_.empty()) {
        return false;
    }
    const std::int32_t toX = x + registry::stepX(face);
    const std::int32_t toY = y + registry::stepY(face);
    const std::int32_t toZ = z + registry::stepZ(face);
    if (shaped_[index(x, y, z)] == 0 && shaped_[index(toX, toY, toZ)] == 0) {
        return false;
    }
    return registry::blockShapes::lightFaceOccluded(stateAt(x, y, z), stateAt(toX, toY, toZ), face);
}

void LightSpread::push(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t level) {
    const std::size_t at = index(x, y, z);
    cells_[at] = static_cast<std::uint8_t>((cells_[at] & 0xF0) | level);
    queue_.push_back(static_cast<std::int32_t>(at));
}

void LightSpread::seed(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t level) {
    const std::size_t at = index(x, y, z);
    if (level <= lightAt(at)) {
        return;
    }
    cells_[at] = static_cast<std::uint8_t>((cells_[at] & 0xF0) | level);
    queue_.push_back(static_cast<std::int32_t>(at));
}

template <bool Shaped>
[[gnu::always_inline]] inline void LightSpread::spreadTo(std::size_t from, std::size_t target, std::int32_t fromLevel,
                                                         registry::BlockFace face) {
    const std::uint8_t cell = cells_[target];
    const std::int32_t next = fromLevel - std::max(1, cell >> 4);
    if (next <= (cell & 15)) {
        return;
    }
    if constexpr (Shaped) {
        constexpr std::size_t width = LightWindow::kWidth;
        if ((shaped_[from] | shaped_[target]) != 0 &&
            faceOccluded(static_cast<std::int32_t>(from % width),
                         bottomY_ + static_cast<std::int32_t>(from / (width * width)),
                         static_cast<std::int32_t>((from / width) % width), face)) {
            return;
        }
    }
    cells_[target] = static_cast<std::uint8_t>((cell & 0xF0) | next);
    queue_.push_back(static_cast<std::int32_t>(target));
}

template <bool Shaped>
void LightSpread::spread() {
    using registry::BlockFace;
    constexpr std::size_t width = LightWindow::kWidth;
    constexpr std::size_t layer = width * width;
    const std::size_t cells = cells_.size();
    while (queueHead_ < queue_.size()) {
        const auto at = static_cast<std::size_t>(queue_[queueHead_++]);
        const std::int32_t level = cells_[at] & 15;
        if (level <= 1) {
            continue;
        }
        const std::size_t x = at % width;
        const std::size_t z = (at / width) % width;
        if (x > 0) {
            spreadTo<Shaped>(at, at - 1, level, BlockFace::West);
        }
        if (x < width - 1) {
            spreadTo<Shaped>(at, at + 1, level, BlockFace::East);
        }
        if (z > 0) {
            spreadTo<Shaped>(at, at - width, level, BlockFace::North);
        }
        if (z < width - 1) {
            spreadTo<Shaped>(at, at + width, level, BlockFace::South);
        }
        if (at >= layer) {
            spreadTo<Shaped>(at, at - layer, level, BlockFace::Down);
        }
        if (at + layer < cells) {
            spreadTo<Shaped>(at, at + layer, level, BlockFace::Up);
        }
    }
}

std::vector<SectionLight> LightSpread::run() {
    if (shaped_.empty()) {
        spread<false>();
    } else {
        spread<true>();
    }
    return centreSections();
}

std::vector<SectionLight> LightSpread::centreSections() const {
    const Chunk& chunk = window_->centre();
    std::vector<SectionLight> sections;
    sections.reserve(chunk.sectionCount());
    for (std::size_t index = 0; index < chunk.sectionCount(); ++index) {
        SectionLight values(kBlocksPerSection, outside_);
        const std::int32_t sectionMinY = chunk.verticalBounds().minY() + static_cast<std::int32_t>(index) * 16;
        for (std::int32_t y = 0; y < 16; ++y) {
            const std::int32_t worldY = sectionMinY + y;
            if (worldY > topY_) {
                continue;
            }
            // Beyond the band below nothing is lit; the band's lowest floor is more than a light's reach above it.
            if (worldY < bottomY_) {
                std::fill_n(values.begin() + y * 256, 256, 0);
                continue;
            }
            for (std::int32_t z = 0; z < 16; ++z) {
                for (std::int32_t x = 0; x < 16; ++x) {
                    values[static_cast<std::size_t>((y * 16 + z) * 16 + x)] =
                        cells_[this->index(x + 16, worldY, z + 16)] & 15;
                }
            }
        }
        sections.push_back(std::move(values));
    }
    return sections;
}

} // namespace basalt::server::world::light
