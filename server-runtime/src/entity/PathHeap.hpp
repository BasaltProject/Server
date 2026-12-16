#pragma once

#include <basalt/server/runtime/entity/WalkNodeEvaluator.hpp>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace basalt::server::runtime::entity::walkNodes {

/// parity: `Node`, with the search's bookkeeping.
struct SearchNode {
    Position at{};
    std::int32_t heapIdx = -1;
    float g = 0.0F;
    float h = 0.0F;
    float f = 0.0F;
    SearchNode* cameFrom = nullptr;
    bool closed = false;
    float walkedDistance = 0.0F;
    float costMalus = 0.0F;
    pathTypes::PathType type = pathTypes::PathType::Blocked;

    [[nodiscard]] bool inOpenSet() const { return heapIdx >= 0; }
};

/// parity: `BinaryHeap`, whose tie-breaking decides between equally good paths.
class BinaryHeap {
public:
    void insert(SearchNode* node) {
        heap_.push_back(node);
        node->heapIdx = static_cast<std::int32_t>(heap_.size() - 1);
        upHeap(node->heapIdx);
    }

    [[nodiscard]] SearchNode* pop() {
        SearchNode* popped = heap_.front();
        heap_.front() = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) {
            downHeap(0);
        }
        popped->heapIdx = -1;
        return popped;
    }

    void changeCost(SearchNode* node, float cost) {
        const float old = node->f;
        node->f = cost;
        if (cost < old) {
            upHeap(node->heapIdx);
        } else {
            downHeap(node->heapIdx);
        }
    }

    [[nodiscard]] bool empty() const { return heap_.empty(); }

private:
    void place(std::int32_t index, SearchNode* node) {
        heap_[static_cast<std::size_t>(index)] = node;
        node->heapIdx = index;
    }

    void upHeap(std::int32_t index) {
        SearchNode* node = heap_[static_cast<std::size_t>(index)];
        const float cost = node->f;
        while (index > 0) {
            const std::int32_t parentIndex = (index - 1) >> 1;
            SearchNode* parent = heap_[static_cast<std::size_t>(parentIndex)];
            if (!(cost < parent->f)) {
                break;
            }
            place(index, parent);
            index = parentIndex;
        }
        place(index, node);
    }

    void downHeap(std::int32_t index) {
        SearchNode* node = heap_[static_cast<std::size_t>(index)];
        const float cost = node->f;
        const auto size = static_cast<std::int32_t>(heap_.size());
        while (true) {
            const std::int32_t leftIndex = 1 + (index << 1);
            const std::int32_t rightIndex = leftIndex + 1;
            if (leftIndex >= size) {
                break;
            }
            SearchNode* left = heap_[static_cast<std::size_t>(leftIndex)];
            const float leftCost = left->f;
            SearchNode* right = nullptr;
            float rightCost = std::numeric_limits<float>::infinity();
            if (rightIndex < size) {
                right = heap_[static_cast<std::size_t>(rightIndex)];
                rightCost = right->f;
            }
            if (leftCost < rightCost) {
                if (!(leftCost < cost)) {
                    break;
                }
                place(index, left);
                index = leftIndex;
            } else {
                if (right == nullptr || !(rightCost < cost)) {
                    break;
                }
                place(index, right);
                index = rightIndex;
            }
        }
        place(index, node);
    }

    std::vector<SearchNode*> heap_;
};

} // namespace basalt::server::runtime::entity::walkNodes
