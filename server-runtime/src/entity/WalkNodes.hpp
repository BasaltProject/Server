#pragma once

#include <basalt/server/runtime/entity/PathFinder.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <unordered_map>

namespace basalt::server::runtime::entity::pathFinder {

/// parity: `WalkNodeEvaluator` and its `AmphibiousNodeEvaluator`.
class WalkNodes {
public:
    using Position = std::array<std::int32_t, 3>;

    struct Node {
        Position at{};
        float cost = 0.0F;
    };

    struct Neighbours {
        std::array<Node, 10> items;
        std::size_t count = 0;

        [[nodiscard]] const Node* begin() const { return items.data(); }

        [[nodiscard]] const Node* end() const { return items.data() + count; }
    };

    WalkNodes(world::WorldState& world, const RouteOptions& options);

    [[nodiscard]] static std::int64_t pack(const Position& at) {
        return ((static_cast<std::int64_t>(at[0]) & 0x3ffffff) << 38) |
               ((static_cast<std::int64_t>(at[2]) & 0x3ffffff) << 12) | (static_cast<std::int64_t>(at[1]) & 0xfff);
    }

    [[nodiscard]] Neighbours neighbours(const Position& at, float cost);

    [[nodiscard]] Position start(const Position& asked);

private:
    [[nodiscard]] pathTypes::PathType typeAt(const Position& at);
    [[nodiscard]] pathTypes::PathType blockType(const Position& at) const;
    [[nodiscard]] pathTypes::PathType bodyType(const Position& at);
    [[nodiscard]] float malusOf(pathTypes::PathType type) const;
    [[nodiscard]] double floorLevel(const Position& at) const;
    [[nodiscard]] Node node(const Position& at, float cost);
    [[nodiscard]] std::optional<Node> accept(const Position& at, std::int32_t jump, double height,
                                             const Position& direction, pathTypes::PathType current);
    [[nodiscard]] std::optional<Node> jumpOn(const Position& at, std::int32_t jump, double height,
                                             const Position& direction, pathTypes::PathType current);
    [[nodiscard]] bool collides(double minX, double minY, double minZ, double maxX, double maxY, double maxZ) const;

    world::WorldState& world_;
    const RouteOptions& options_;
    pathTypes::Maluses maluses_;
    std::int32_t cellsWide_;
    std::int32_t cellsHigh_;
    std::unordered_map<std::int64_t, pathTypes::PathType> types_;
    std::unordered_map<std::int64_t, float> costs_;
};

} // namespace basalt::server::runtime::entity::pathFinder
