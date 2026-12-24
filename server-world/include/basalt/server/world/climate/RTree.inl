#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace basalt::server::world::climate {
namespace detail {

inline constexpr std::size_t kChildrenPerNode = 19;

/// The previous leaf each tree found, per thread.
///
/// Kept beside the trees rather than inside them because it is thread state, not tree state: two
/// generation workers descending the same tree must not seed each other's searches. Slots are handed
/// out when a tree is built, which happens while a biome source is constructed, before any worker
/// exists.
[[nodiscard]] const void* lastLeaf(std::size_t slot);
void setLastLeaf(std::size_t slot, const void* leaf);
[[nodiscard]] std::size_t nextTreeSlot();

} // namespace detail

namespace detail {

[[nodiscard]] inline std::int64_t boundsDistance(const std::array<Parameter, kDimensions>& space,
                                                 const std::array<std::int64_t, kDimensions>& target) {
    std::int64_t total = 0;
    for (std::size_t i = 0; i < kDimensions; ++i) {
        const std::int64_t gap = space[i].distance(target[i]);
        total += gap * gap;
    }
    return total;
}

[[nodiscard]] inline bool fitsNarrow(std::int64_t value) noexcept {
    return value > -kNarrowLimit && value < kNarrowLimit;
}

[[nodiscard]] inline std::int64_t boundsDistance(const NarrowBounds& space, const std::array<Int4, 2>& target) {
    using Long4 = std::uint64_t __attribute__((ext_vector_type(4)));
    Long4 sum{};
    for (std::size_t group = 0; group < 2; ++group) {
        const Int4 above = target[group] - space.max[group];
        const Int4 below = space.min[group] - target[group];
        const Int4 gap = __builtin_elementwise_max(__builtin_elementwise_max(above, below), Int4{});
        const Long4 wide = __builtin_convertvector(gap, Long4);
        sum += wide * wide;
    }
    return static_cast<std::int64_t>(sum[0] + sum[1] + sum[2] + sum[3]);
}

} // namespace detail

template <typename T>
std::int64_t RTree<T>::Node::distance(const std::array<std::int64_t, kDimensions>& target) const {
    return detail::boundsDistance(parameterSpace, target);
}

template <typename T>
RTree<T>::SubTree::SubTree(std::vector<std::unique_ptr<Node>> children)
    : Node([&children] {
          if (children.empty()) {
              throw std::invalid_argument{"a subtree needs at least one child"};
          }
          std::array<Parameter, kDimensions> bounds{};
          bool first = true;
          for (const std::unique_ptr<Node>& child : children) {
              for (std::size_t axis = 0; axis < kDimensions; ++axis) {
                  bounds[axis] = first ? child->parameterSpace[axis] : bounds[axis].span(child->parameterSpace[axis]);
              }
              first = false;
          }
          return bounds;
      }()),
      children(std::move(children)) {
    childSpaces.reserve(this->children.size());
    for (const std::unique_ptr<Node>& child : this->children) {
        childSpaces.push_back(child->parameterSpace);
    }
    narrowSpaces.reserve(childSpaces.size());
    for (const std::array<Parameter, kDimensions>& space : childSpaces) {
        NarrowBounds narrow{};
        for (std::size_t axis = 0; axis < kDimensions; ++axis) {
            if (!detail::fitsNarrow(space[axis].min) || !detail::fitsNarrow(space[axis].max)) {
                narrowSpaces.clear();
                return;
            }
            narrow.min[axis / 4][axis % 4] = static_cast<std::int32_t>(space[axis].min);
            narrow.max[axis / 4][axis % 4] = static_cast<std::int32_t>(space[axis].max);
        }
        narrowSpaces.push_back(narrow);
    }
}

template <typename T>
const typename RTree<T>::Leaf* RTree<T>::SubTree::search(const std::array<std::int64_t, kDimensions>& target,
                                                         const Leaf* candidate) const {
    // No candidate means no distance computed for one, which is vanilla's own null branch.
    std::int64_t minDistance =
        candidate == nullptr ? std::numeric_limits<std::int64_t>::max() : candidate->distance(target);
    const Leaf* closest = candidate;
    bool narrow = !narrowSpaces.empty();
    std::array<Int4, 2> lanes{};
    for (std::size_t axis = 0; axis < kDimensions; ++axis) {
        narrow = narrow && detail::fitsNarrow(target[axis]);
        lanes[axis / 4][axis % 4] = static_cast<std::int32_t>(target[axis]);
    }
    for (std::size_t i = 0; i < children.size(); ++i) {
        const std::int64_t childDistance =
            narrow ? detail::boundsDistance(narrowSpaces[i], lanes) : detail::boundsDistance(childSpaces[i], target);
        if (minDistance <= childDistance) {
            continue;
        }
        const std::unique_ptr<Node>& child = children[i];
        const Leaf* leaf = child->search(target, closest);
        const std::int64_t leafDistance =
            static_cast<const Node*>(leaf) == child.get() ? childDistance : leaf->distance(target);
        if (minDistance > leafDistance) {
            minDistance = leafDistance;
            closest = leaf;
        }
    }
    if (closest == nullptr) {
        throw std::logic_error{"a subtree with children returned no leaf"};
    }
    return closest;
}

template <typename T>
const T& RTree<T>::search(const std::array<std::int64_t, kDimensions>& target) const {
    const auto* previous = static_cast<const Leaf*>(detail::lastLeaf(slot_));
    const Leaf* leaf = root_->search(target, previous);
    detail::setLastLeaf(slot_, leaf);
    return leaf->value;
}

namespace detail {

/// Vanilla chains a comparator per axis, starting at one and wrapping around.
template <typename Node>
void sortNodes(std::vector<std::unique_ptr<Node>>& children, std::size_t dimension, bool absolute) {
    // Keys side by side: comparing through the node pointers dominated building the tree.
    std::vector<std::pair<std::array<std::int64_t, kDimensions>, std::unique_ptr<Node>>> keyed;
    keyed.reserve(children.size());
    for (std::unique_ptr<Node>& child : children) {
        std::array<std::int64_t, kDimensions> key{};
        for (std::size_t offset = 0; offset < kDimensions; ++offset) {
            const Parameter& parameter = child->parameterSpace[(dimension + offset) % kDimensions];
            const std::int64_t middle = (parameter.min + parameter.max) / 2;
            key[offset] = absolute ? std::abs(middle) : middle;
        }
        keyed.emplace_back(key, std::move(child));
    }
    std::ranges::stable_sort(keyed, {}, [](const auto& entry) -> const auto& { return entry.first; });
    for (std::size_t i = 0; i < children.size(); ++i) {
        children[i] = std::move(keyed[i].second);
    }
}

template <typename Node>
[[nodiscard]] std::int64_t totalMagnitude(const Node& node) {
    std::int64_t total = 0;
    for (std::size_t axis = 0; axis < kDimensions; ++axis) {
        total += std::abs((node.parameterSpace[axis].min + node.parameterSpace[axis].max) / 2);
    }
    return total;
}

[[nodiscard]] inline std::int64_t cost(const std::array<Parameter, kDimensions>& space) {
    std::int64_t result = 0;
    for (const Parameter& parameter : space) {
        result += std::abs(parameter.max - parameter.min);
    }
    return result;
}

[[nodiscard]] inline std::size_t powChildren(int exponent) {
    std::size_t result = 1;
    for (int i = 0; i < std::max(exponent, 0); ++i) {
        result *= kChildrenPerNode;
    }
    return result;
}

} // namespace detail

template <typename T>
std::unique_ptr<RTree<T>> RTree<T>::create(std::vector<std::pair<ParameterPoint, T>> values) {
    if (values.empty()) {
        throw std::invalid_argument{"a climate tree needs at least one value"};
    }

    std::vector<std::unique_ptr<Node>> leaves;
    leaves.reserve(values.size());
    for (auto& [point, value] : values) {
        leaves.push_back(std::make_unique<Leaf>(point, std::move(value)));
    }

    // Grouped into buckets of `19^floor(log19(n - 0.01))` (six before 26.3), matching vanilla's own sizing exactly, and
    // rebuilt from their own children so the tree keeps splitting until every node fits.
    const auto build = [](auto&& self, std::vector<std::unique_ptr<Node>> children) -> std::unique_ptr<Node> {
        if (children.size() == 1) {
            return std::move(children.front());
        }
        if (children.size() <= detail::kChildrenPerNode) {
            std::ranges::stable_sort(children, [](const std::unique_ptr<Node>& a, const std::unique_ptr<Node>& b) {
                return detail::totalMagnitude(*a) < detail::totalMagnitude(*b);
            });
            return std::make_unique<SubTree>(std::move(children));
        }

        const std::size_t expected =
            detail::powChildren(static_cast<int>(std::floor(std::log(static_cast<double>(children.size()) - 0.01) /
                                                            std::log(static_cast<double>(detail::kChildrenPerNode)))));
        std::int64_t minCost = std::numeric_limits<std::int64_t>::max();
        std::size_t minDimension = 0;
        // parity: `Climate.RTree.build` keeps the buckets it made while trying the winning axis rather than
        // sorting again afterwards. Sorting again starts from the order the last axis left behind, and nodes
        // whose centres tie on all seven axes then come out in a different order, which changes the tree and
        // so which of two equally distant biomes a lookup reaches first.
        std::vector<Node*> minOrder;
        for (std::size_t dimension = 0; dimension < kDimensions; ++dimension) {
            detail::sortNodes(children, dimension, false);
            std::int64_t totalCost = 0;
            for (std::size_t start = 0; start < children.size(); start += expected) {
                const std::size_t end = std::min(start + expected, children.size());
                std::array<Parameter, kDimensions> bounds{};
                for (std::size_t i = start; i < end; ++i) {
                    for (std::size_t axis = 0; axis < kDimensions; ++axis) {
                        bounds[axis] = i == start ? children[i]->parameterSpace[axis]
                                                  : bounds[axis].span(children[i]->parameterSpace[axis]);
                    }
                }
                totalCost += detail::cost(bounds);
            }
            if (minCost > totalCost) {
                minCost = totalCost;
                minDimension = dimension;
                minOrder.clear();
                minOrder.reserve(children.size());
                for (const std::unique_ptr<Node>& child : children) {
                    minOrder.push_back(child.get());
                }
            }
        }

        // Restore the winning axis's own order, then bucket along it and order the buckets by absolute centre.
        std::unordered_map<const Node*, std::size_t> position;
        position.reserve(minOrder.size());
        for (std::size_t i = 0; i < minOrder.size(); ++i) {
            position.emplace(minOrder[i], i);
        }
        std::ranges::sort(children, [&position](const std::unique_ptr<Node>& a, const std::unique_ptr<Node>& b) {
            return position.at(a.get()) < position.at(b.get());
        });
        std::vector<std::unique_ptr<Node>> buckets;
        for (std::size_t start = 0; start < children.size(); start += expected) {
            const std::size_t end = std::min(start + expected, children.size());
            std::vector<std::unique_ptr<Node>> bucket;
            for (std::size_t i = start; i < end; ++i) {
                bucket.push_back(std::move(children[i]));
            }
            buckets.push_back(std::make_unique<SubTree>(std::move(bucket)));
        }
        detail::sortNodes(buckets, minDimension, true);

        std::vector<std::unique_ptr<Node>> rebuilt;
        rebuilt.reserve(buckets.size());
        for (std::unique_ptr<Node>& bucket : buckets) {
            auto* subtree = static_cast<SubTree*>(bucket.get());
            rebuilt.push_back(self(self, std::move(subtree->children)));
        }
        return std::make_unique<SubTree>(std::move(rebuilt));
    };

    auto tree = std::unique_ptr<RTree<T>>{new RTree<T>{build(build, std::move(leaves))}};
    tree->slot_ = detail::nextTreeSlot();
    return tree;
}

} // namespace basalt::server::world::climate
