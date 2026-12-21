#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/world/light/Light.hpp>
#include <basalt/server/world/light/LightUpdate.hpp>

#include <algorithm>
#include <array>
#include <memory>
#include <unordered_map>

namespace basalt::server::world::light {
namespace {

using registry::BlockFace;

constexpr std::array<BlockFace, 6> kFaces{BlockFace::Down,  BlockFace::Up,   BlockFace::North,
                                          BlockFace::South, BlockFace::West, BlockFace::East};
constexpr std::size_t kSectionBytes = 2048;

/// One layer of light being patched; a chunk's arrays are copied the first time one of its cells is written.
class Layer {
public:
    struct Node {
        std::int32_t x;
        std::int32_t y;
        std::int32_t z;
        std::int32_t level;
    };

    Layer(const LightUpdate::Chunks& chunks, bool sky, std::vector<Chunk*>& unlit)
        : chunks_(&chunks), unlit_(&unlit), sky_(sky) {}

    void check(const LightChange& at) {
        const Column* column = columnAt(at.x, at.z);
        if (column == nullptr || !inside(*column, at.y)) {
            return;
        }
        if (sky_) {
            updateSources(at.x, at.z);
            // A source stays one; whatever it lights has to be asked again.
            if (get(at.x, at.y, at.z) == skyLight::kMax) {
                increases_.push_back({at.x, at.y, at.z, 0});
                return;
            }
        }
        const std::int32_t old = get(at.x, at.y, at.z);
        set(at.x, at.y, at.z, 0);
        // parity: `PULL_LIGHT_IN_ENTRY`, a cell that was dark still asks its neighbours.
        decreases_.push_back({at.x, at.y, at.z, std::max(old, 1)});
        if (!sky_) {
            emit(at.x, at.y, at.z);
        }
    }

    void run() {
        for (std::size_t head = 0; head < decreases_.size(); ++head) {
            decrease(decreases_[head]);
        }
        for (std::size_t head = 0; head < increases_.size(); ++head) {
            increase(increases_[head]);
        }
        store();
    }

private:
    struct Column {
        Chunk* chunk = nullptr;
        Chunk::SharedLight held;
        std::shared_ptr<Chunk::PackedLight> written;
    };

    Column* columnAt(std::int32_t x, std::int32_t z) {
        const std::int32_t chunkX = x >> 4;
        const std::int32_t chunkZ = z >> 4;
        const auto key =
            (static_cast<std::uint64_t>(static_cast<std::uint32_t>(chunkX)) << 32) | static_cast<std::uint32_t>(chunkZ);
        if (last_ != nullptr && key == lastKey_) {
            return last_->held == nullptr ? nullptr : last_;
        }
        auto [found, added] = columns_.try_emplace(key);
        last_ = &found->second;
        lastKey_ = key;
        if (added) {
            found->second.chunk = (*chunks_)(chunkX, chunkZ);
            if (found->second.chunk != nullptr) {
                found->second.held =
                    sky_ ? found->second.chunk->cachedSkyLight() : found->second.chunk->cachedBlockLight();
                if (found->second.held == nullptr && std::ranges::find(*unlit_, found->second.chunk) == unlit_->end()) {
                    unlit_->push_back(found->second.chunk);
                }
            }
        }
        return found->second.held == nullptr ? nullptr : &found->second;
    }

    [[nodiscard]] static bool inside(const Column& column, std::int32_t y) {
        return y >= column.chunk->verticalBounds().minY() && y <= column.chunk->verticalBounds().maxY();
    }

    [[nodiscard]] static std::size_t sectionOf(const Column& column, std::int32_t y) {
        return static_cast<std::size_t>((y - column.chunk->verticalBounds().minY()) >> 4);
    }

    [[nodiscard]] static std::size_t cellOf(std::int32_t x, std::int32_t y, std::int32_t z) {
        return static_cast<std::size_t>(((y & 15) << 8) | ((z & 15) << 4) | (x & 15));
    }

    [[nodiscard]] std::int32_t get(std::int32_t x, std::int32_t y, std::int32_t z) {
        const Column* column = columnAt(x, z);
        if (column == nullptr || !inside(*column, y)) {
            return 0;
        }
        const Chunk::PackedLight& light = column->written ? *column->written : *column->held;
        const std::size_t section = sectionOf(*column, y);
        if (section >= light.size() || light[section].empty()) {
            return 0;
        }
        const std::size_t cell = cellOf(x, y, z);
        return (light[section][cell / 2] >> ((cell & 1) * 4)) & 15;
    }

    void set(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t level) {
        Column& column = *columnAt(x, z);
        if (!column.written) {
            column.written = std::make_shared<Chunk::PackedLight>(*column.held);
            column.written->resize(column.chunk->sectionCount());
        }
        std::vector<std::uint8_t>& bytes = (*column.written)[sectionOf(column, y)].writable();
        if (bytes.empty()) {
            bytes.assign(kSectionBytes, 0);
        }
        const std::size_t cell = cellOf(x, y, z);
        const auto shift = static_cast<std::int32_t>((cell & 1) * 4);
        bytes[cell / 2] = static_cast<std::uint8_t>((bytes[cell / 2] & ~(15 << shift)) | (level << shift));
    }

    [[nodiscard]] std::int32_t stateAt(std::int32_t x, std::int32_t y, std::int32_t z) {
        return columnAt(x, z)->chunk->blockStateId(x & 15, y, z & 15);
    }

    [[nodiscard]] static bool occluded(std::int32_t from, std::int32_t to, BlockFace face) {
        return (registry::blockShapes::occludesLightByShape(from) || registry::blockShapes::occludesLightByShape(to)) &&
               registry::blockShapes::lightFaceOccluded(from, to, face);
    }

    /// parity: `SkyLightEngine.updateSourcesInColumn`; only sources hold the full level.
    void updateSources(std::int32_t x, std::int32_t z) {
        Chunk& chunk = *columnAt(x, z)->chunk;
        const std::int32_t minY = chunk.verticalBounds().minY();
        const std::int32_t maxY = chunk.verticalBounds().maxY();
        std::int32_t floor = maxY + 1;
        std::int32_t above = -1;
        while (floor > minY) {
            const std::int32_t state = stateAt(x, floor - 1, z);
            if (skyLight::opacity(state) > 0 || (above >= 0 && occluded(above, state, BlockFace::Down))) {
                break;
            }
            above = state;
            --floor;
        }
        for (std::int32_t y = floor - 1; y >= minY && get(x, y, z) == skyLight::kMax; --y) {
            set(x, y, z, 0);
            decreases_.push_back({x, y, z, skyLight::kMax});
        }
        for (std::int32_t y = floor; y <= maxY && get(x, y, z) != skyLight::kMax; ++y) {
            set(x, y, z, skyLight::kMax);
            increases_.push_back({x, y, z, 0});
        }
    }

    void emit(std::int32_t x, std::int32_t y, std::int32_t z) {
        const std::int32_t level = blockLight::emission(stateAt(x, y, z));
        if (level > get(x, y, z)) {
            set(x, y, z, level);
            increases_.push_back({x, y, z, 0});
        }
    }

    void decrease(const Node from) {
        for (const BlockFace face : kFaces) {
            const std::int32_t x = from.x + registry::stepX(face);
            const std::int32_t y = from.y + registry::stepY(face);
            const std::int32_t z = from.z + registry::stepZ(face);
            const std::int32_t level = get(x, y, z);
            if (level == 0) {
                continue;
            }
            if (level > from.level - 1) {
                increases_.push_back({x, y, z, 0});
                continue;
            }
            set(x, y, z, 0);
            decreases_.push_back({x, y, z, level});
            if (!sky_) {
                emit(x, y, z);
            }
        }
    }

    void increase(const Node from) {
        const std::int32_t level = get(from.x, from.y, from.z);
        if (level <= 1) {
            return;
        }
        const std::int32_t state = stateAt(from.x, from.y, from.z);
        for (const BlockFace face : kFaces) {
            const std::int32_t x = from.x + registry::stepX(face);
            const std::int32_t y = from.y + registry::stepY(face);
            const std::int32_t z = from.z + registry::stepZ(face);
            const Column* column = columnAt(x, z);
            if (column == nullptr || !inside(*column, y) || get(x, y, z) >= level - 1) {
                continue;
            }
            const std::int32_t to = stateAt(x, y, z);
            const std::int32_t next = level - std::max(1, skyLight::opacity(to));
            if (next <= get(x, y, z) || occluded(state, to, face)) {
                continue;
            }
            set(x, y, z, next);
            increases_.push_back({x, y, z, 0});
        }
    }

    void store() {
        for (auto& [key, column] : columns_) {
            if (column.written) {
                column.chunk->replaceLight(sky_, column.held, std::move(column.written));
            }
        }
    }

    const LightUpdate::Chunks* chunks_;
    std::vector<Chunk*>* unlit_;
    Column* last_ = nullptr;
    std::uint64_t lastKey_ = 0;
    bool sky_;
    std::unordered_map<std::uint64_t, Column> columns_;
    std::vector<Node> decreases_;
    std::vector<Node> increases_;
};

} // namespace

std::vector<Chunk*> LightUpdate::apply(const Chunks& chunks, std::span<const LightChange> changes,
                                       const bool hasSkylight) {
    std::vector<Chunk*> unlit;
    for (const bool sky : {false, true}) {
        if (sky && !hasSkylight) {
            continue;
        }
        Layer layer{chunks, sky, unlit};
        for (const LightChange& change : changes) {
            layer.check(change);
        }
        layer.run();
    }
    return unlit;
}

} // namespace basalt::server::world::light
