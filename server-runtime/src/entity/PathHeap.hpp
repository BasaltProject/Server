#pragma once

#include <cstddef>
#include <vector>

namespace basalt::server::runtime::entity::pathFinder {

/// parity: `BinaryHeap`, whose own way of sifting decides which of two equal costs comes out first.
template <typename Node>
class PathHeap {
public:
    [[nodiscard]] bool empty() const noexcept { return held_.empty(); }

    void clear() noexcept { held_.clear(); }

    void insert(Node& node) {
        held_.push_back(&node);
        siftUp(held_.size() - 1);
    }

    [[nodiscard]] Node& pop() {
        Node& top = *held_.front();
        held_.front() = held_.back();
        held_.pop_back();
        if (!held_.empty()) {
            siftDown(0);
        }
        return top;
    }

    void changeCost(Node& node, float cost) {
        const bool lower = cost < node.f;
        node.f = cost;
        if (lower) {
            siftUp(node.slot);
        } else {
            siftDown(node.slot);
        }
    }

private:
    void place(std::size_t at, Node* node) {
        held_[at] = node;
        node->slot = at;
    }

    void siftUp(std::size_t at) {
        Node* const node = held_[at];
        while (at > 0) {
            const std::size_t parent = (at - 1) / 2;
            if (!(node->f < held_[parent]->f)) {
                break;
            }
            place(at, held_[parent]);
            at = parent;
        }
        place(at, node);
    }

    void siftDown(std::size_t at) {
        Node* const node = held_[at];
        while (true) {
            const std::size_t left = (2 * at) + 1;
            if (left >= held_.size()) {
                break;
            }
            const std::size_t right = left + 1;
            // parity: the right child is taken when the two cost the same.
            const std::size_t child = right >= held_.size() || held_[left]->f < held_[right]->f ? left : right;
            if (!(held_[child]->f < node->f)) {
                break;
            }
            place(at, held_[child]);
            at = child;
        }
        place(at, node);
    }

    std::vector<Node*> held_;
};

} // namespace basalt::server::runtime::entity::pathFinder
