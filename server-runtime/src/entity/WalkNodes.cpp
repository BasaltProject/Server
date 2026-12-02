#include "WalkNodes.hpp"

#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/runtime/entity/EntityCollision.hpp>

#include <algorithm>
#include <cmath>

namespace basalt::server::runtime::entity::pathFinder {

using pathTypes::PathType;

namespace {

/// parity: `Direction.Plane.HORIZONTAL`, whose order settles which of two equal ways is found.
constexpr std::array<WalkNodes::Position, 4> kHorizontal{{{0, 0, -1}, {1, 0, 0}, {0, 0, 1}, {-1, 0, 0}}};

constexpr double kUnits = registry::blockShapes::kUnits;
constexpr double kLeastJump = 1.125;
constexpr float kAmphibiousWalkableCost = 6.0F;
constexpr float kAmphibiousShoreCost = 4.0F;

[[nodiscard]] bool partial(PathType type) {
    return type == PathType::Fence || type == PathType::DoorWoodClosed || type == PathType::DoorIronClosed;
}

[[nodiscard]] WalkNodes::Position moved(const WalkNodes::Position& at, std::int32_t dx, std::int32_t dy,
                                        std::int32_t dz) {
    return {at[0] + dx, at[1] + dy, at[2] + dz};
}

} // namespace

WalkNodes::WalkNodes(world::WorldState& world, const RouteOptions& options)
    : world_(world), options_(options), maluses_(options.maluses),
      cellsWide_(static_cast<std::int32_t>(std::floor(options.width + 1.0))),
      cellsHigh_(static_cast<std::int32_t>(std::floor(options.height + 1.0))) {
    if (options.amphibious) {
        // parity: `AmphibiousNodeEvaluator.prepare`.
        maluses_[static_cast<std::size_t>(PathType::Water)] = 0.0F;
        maluses_[static_cast<std::size_t>(PathType::Walkable)] = kAmphibiousWalkableCost;
        maluses_[static_cast<std::size_t>(PathType::WaterBorder)] = kAmphibiousShoreCost;
    }
}

float WalkNodes::malusOf(PathType type) const { return pathTypes::malusOf(maluses_, type); }

PathType WalkNodes::blockType(const Position& at) const {
    if (options_.amphibious && pathTypes::fromState(world_, at[0], at[1], at[2]) == PathType::Water) {
        for (const Position& side :
             {Position{0, -1, 0}, Position{0, 1, 0}, kHorizontal[0], kHorizontal[1], kHorizontal[2], kHorizontal[3]}) {
            if (pathTypes::fromState(world_, at[0] + side[0], at[1] + side[1], at[2] + side[2]) == PathType::Blocked) {
                return PathType::WaterBorder;
            }
        }
        return PathType::Water;
    }
    return pathTypes::walking(world_, at[0], at[1], at[2], false);
}

/// parity: `getPathTypeOfMob` over every square the body would fill.
PathType WalkNodes::bodyType(const Position& at) {
    std::array<bool, pathTypes::kCount> found{};
    for (std::int32_t dx = 0; dx < cellsWide_; ++dx) {
        for (std::int32_t dy = 0; dy < cellsHigh_; ++dy) {
            for (std::int32_t dz = 0; dz < cellsWide_; ++dz) {
                PathType type = blockType(moved(at, dx, dy, dz));
                if (type == PathType::DoorWoodClosed && options_.openDoors) {
                    type = PathType::WalkableDoor;
                } else if (type == PathType::DoorOpen && !options_.passDoors) {
                    type = PathType::Blocked;
                }
                found[static_cast<std::size_t>(type)] = true;
            }
        }
    }
    if (std::ranges::count(found, true) == 1) {
        return static_cast<PathType>(std::ranges::find(found, true) - found.begin());
    }
    for (const PathType refused : {PathType::Fence, PathType::UnpassableRail}) {
        if (found[static_cast<std::size_t>(refused)]) {
            return refused;
        }
    }
    PathType worst = PathType::Blocked;
    float worstCost = malusOf(worst);
    for (std::size_t index = 0; index < found.size(); ++index) {
        if (!found[index]) {
            continue;
        }
        const auto type = static_cast<PathType>(index);
        const float cost = malusOf(type);
        if (cost < 0.0F) {
            return type;
        }
        if (cost >= worstCost) {
            worstCost = cost;
            worst = type;
        }
    }
    const PathType own = blockType(at);
    if (cellsWide_ > 1) {
        const bool capped = malusOf(own) < worstCost && malusOf(PathType::BigMobsCloseToDanger) < worstCost;
        return capped ? PathType::BigMobsCloseToDanger : worst;
    }
    return own == PathType::Open && worst != PathType::Open && worstCost == 0.0F ? PathType::Open : worst;
}

PathType WalkNodes::typeAt(const Position& at) {
    const auto [entry, fresh] = types_.try_emplace(pack(at), PathType::Blocked);
    if (fresh) {
        entry->second = bodyType(at);
    }
    return entry->second;
}

double WalkNodes::floorLevel(const Position& at) const {
    if ((options_.floats || options_.amphibious) &&
        pathTypes::fromState(world_, at[0], at[1], at[2]) == PathType::Water) {
        return at[1] + 0.5;
    }
    const std::optional<std::int32_t> below = world_.blockState(at[0], at[1] - 1, at[2]);
    double top = 0.0;
    if (below.has_value()) {
        const std::span<const std::int32_t> boxes = registry::blockShapes::collisionBoxes(*below);
        for (std::size_t index = 0; index + 5 < boxes.size(); index += 6) {
            top = std::max(top, boxes[index + 4] / kUnits);
        }
    }
    return at[1] - 1 + top;
}

bool WalkNodes::collides(double minX, double minY, double minZ, double maxX, double maxY, double maxZ) const {
    return entityCollision::collides(
        [this](std::int32_t x, std::int32_t y, std::int32_t z) { return world_.blockState(x, y, z); },
        Aabb{.minX = minX, .minY = minY, .minZ = minZ, .maxX = maxX, .maxY = maxY, .maxZ = maxZ});
}

/// parity: `getNodeAndUpdateCostToMax`, a node keeps the worst cost it was ever reached with.
WalkNodes::Node WalkNodes::node(const Position& at, float cost) {
    const auto [entry, fresh] = costs_.try_emplace(pack(at), cost);
    if (!fresh) {
        entry->second = std::max(entry->second, cost);
    }
    return Node{.at = at, .cost = entry->second};
}

std::optional<WalkNodes::Node> WalkNodes::jumpOn(const Position& at, std::int32_t jump, double height,
                                                 const Position& direction, PathType current) {
    const Position above = moved(at, 0, 1, 0);
    const std::optional<Node> found = accept(above, jump - 1, height, direction, current);
    if (!found.has_value() || options_.width >= 1.0) {
        return found;
    }
    const PathType type = typeAt(found->at);
    if (type != PathType::Open && type != PathType::Walkable) {
        return found;
    }
    // parity: `tryJumpOn`, room over the square jumped from.
    const double x = at[0] - direction[0] + 0.5;
    const double z = at[2] - direction[2] + 0.5;
    const double half = options_.width / 2.0;
    const Position from{static_cast<std::int32_t>(std::floor(x)), at[1] + 1, static_cast<std::int32_t>(std::floor(z))};
    if (collides(x - half, floorLevel(from) + 0.001, z - half, x + half,
                 options_.height + floorLevel(found->at) - 0.002, z + half)) {
        return std::nullopt;
    }
    return found;
}

std::optional<WalkNodes::Node> WalkNodes::accept(const Position& at, std::int32_t jump, double height,
                                                 const Position& direction, PathType current) {
    if (floorLevel(at) - height > std::max(kLeastJump, options_.stepHeight) ||
        !world_.blockState(at[0], at[1], at[2]).has_value()) {
        return std::nullopt;
    }
    const PathType type = typeAt(at);
    const float cost = malusOf(type);
    std::optional<Node> best;
    if (cost >= 0.0F) {
        best = node(at, cost);
    }
    if (partial(current) && best.has_value() && best->cost >= 0.0F && options_.at.has_value()) {
        const double half = options_.width / 2.0;
        const std::array<double, 3>& from = *options_.at;
        const double dx = at[0] - from[0] + half;
        const double dy = at[1] - from[1] + (options_.height / 2.0);
        const double dz = at[2] - from[2] + half;
        const double size = (options_.width * 2.0 + options_.height) / 3.0;
        const auto steps = static_cast<std::int32_t>(std::ceil(std::sqrt((dx * dx) + (dy * dy) + (dz * dz)) / size));
        for (std::int32_t step = 1; step <= steps; ++step) {
            const double share = static_cast<double>(step) / steps;
            const double x = from[0] + (dx * share);
            const double y = from[1] + (dy * share);
            const double z = from[2] + (dz * share);
            if (collides(x - half, y, z - half, x + half, y + options_.height, z + half)) {
                best.reset();
                break;
            }
        }
    }
    if (type == PathType::Walkable || (options_.amphibious && type == PathType::Water)) {
        return best;
    }
    if ((!best.has_value() || best->cost < 0.0F) && jump > 0 && type != PathType::Fence &&
        type != PathType::UnpassableRail && type != PathType::Trapdoor && type != PathType::PowderSnow) {
        return jumpOn(at, jump, height, direction, current);
    }
    if (!options_.amphibious && type == PathType::Water && !options_.floats) {
        for (Position below = moved(at, 0, -1, 0); typeAt(below) == PathType::Water; --below[1]) {
            best = node(below, malusOf(PathType::Water));
        }
        return best;
    }
    if (type == PathType::Open) {
        for (Position below = moved(at, 0, -1, 0); world_.blockState(below[0], below[1], below[2]).has_value();
             --below[1]) {
            if (at[1] - below[1] > options_.maxFall) {
                return Node{.at = below, .cost = -1.0F};
            }
            const PathType landing = typeAt(below);
            if (landing != PathType::Open) {
                const float landingCost = malusOf(landing);
                return landingCost >= 0.0F ? node(below, landingCost) : Node{.at = below, .cost = -1.0F};
            }
        }
        return Node{.at = at, .cost = -1.0F};
    }
    return best;
}

WalkNodes::Neighbours WalkNodes::neighbours(const Position& at, float cost) {
    Neighbours found;
    const PathType current = typeAt(at);
    const bool headroom = malusOf(typeAt(moved(at, 0, 1, 0))) >= 0.0F && current != PathType::StickyHoney;
    const std::int32_t jump = headroom ? static_cast<std::int32_t>(std::floor(std::max(1.0, options_.stepHeight))) : 0;
    const double height = floorLevel(at);
    const auto valid = [cost](const std::optional<Node>& next) {
        return next.has_value() && (next->cost >= 0.0F || cost < 0.0F);
    };
    std::array<std::optional<Node>, 4> sides;
    for (std::size_t index = 0; index < kHorizontal.size(); ++index) {
        const Position& way = kHorizontal[index];
        sides[index] = accept(moved(at, way[0], 0, way[2]), jump, height, way, current);
        if (valid(sides[index])) {
            found.items[found.count++] = *sides[index];
        }
    }
    for (std::size_t index = 0; index < kHorizontal.size(); ++index) {
        const std::size_t clockwise = (index + 1) % kHorizontal.size();
        const std::optional<Node>& one = sides[index];
        const std::optional<Node>& other = sides[clockwise];
        // parity: `isDiagonalValid`.
        if (!one.has_value() || !other.has_value() || one->at[1] > at[1] || other->at[1] > at[1]) {
            continue;
        }
        const PathType oneType = typeAt(one->at);
        const PathType otherType = typeAt(other->at);
        if (oneType == PathType::WalkableDoor || otherType == PathType::WalkableDoor ||
            (options_.width > 1.0 && (one->cost > 0.0F || other->cost > 0.0F))) {
            continue;
        }
        const bool posts = oneType == PathType::Fence && otherType == PathType::Fence && options_.width < 0.5;
        const auto passable = [&](const Node& side) { return side.at[1] < at[1] || side.cost >= 0.0F || posts; };
        if (!passable(*one) || !passable(*other)) {
            continue;
        }
        const Position& way = kHorizontal[index];
        const Position& turn = kHorizontal[clockwise];
        const std::optional<Node> corner =
            accept(moved(at, way[0] + turn[0], 0, way[2] + turn[2]), jump, height, way, current);
        if (corner.has_value() && corner->cost >= 0.0F && typeAt(corner->at) != PathType::WalkableDoor) {
            found.items[found.count++] = *corner;
        }
    }
    if (options_.amphibious) {
        const auto vertical = [&](const std::optional<Node>& next) {
            return valid(next) && typeAt(next->at) == PathType::Water;
        };
        const std::optional<Node> up = accept(moved(at, 0, 1, 0), std::max(0, jump - 1), height, {0, 1, 0}, current);
        if (vertical(up)) {
            found.items[found.count++] = *up;
        }
        const std::optional<Node> down = accept(moved(at, 0, -1, 0), jump, height, {0, -1, 0}, current);
        if (vertical(down) && current != PathType::Trapdoor) {
            found.items[found.count++] = *down;
        }
    }
    return found;
}

/// parity: `WalkNodeEvaluator.getStart`, a corner of the body when the middle square will not do.
WalkNodes::Position WalkNodes::start(const Position& asked) {
    const auto usable = [this](const Position& at) {
        const PathType type = typeAt(at);
        return type != PathType::Open && malusOf(type) >= 0.0F;
    };
    if (options_.amphibious || !options_.at.has_value() || usable(asked)) {
        return asked;
    }
    const double half = options_.width / 2.0;
    const std::array<double, 3>& from = *options_.at;
    for (const double x : {from[0] - half, from[0] + half}) {
        for (const double z : {from[2] - half, from[2] + half}) {
            const Position corner{static_cast<std::int32_t>(std::floor(x)), asked[1],
                                  static_cast<std::int32_t>(std::floor(z))};
            if (usable(corner)) {
                return corner;
            }
        }
    }
    return asked;
}

} // namespace basalt::server::runtime::entity::pathFinder
