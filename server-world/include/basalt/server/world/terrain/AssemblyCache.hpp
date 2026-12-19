#pragma once

#include <cstddef>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain {

/// Structure starts by candidate: each is assembled by one thread while the others wait, and the oldest leaves first.
template <typename Key, typename Value>
class AssemblyCache {
public:
    explicit AssemblyCache(std::size_t capacity) : capacity_(capacity) {}

    template <typename Make>
    [[nodiscard]] std::shared_ptr<const Value> get(const Key& key, const Make& make) {
        std::shared_ptr<Slot> slot;
        {
            const std::scoped_lock lock{mutex_};
            const auto [found, inserted] = slots_.try_emplace(key);
            if (inserted) {
                found->second = std::make_shared<Slot>();
                order_.push_back(key);
            }
            slot = found->second;
            while (slots_.size() > capacity_) {
                slots_.erase(order_.front());
                order_.pop_front();
            }
        }
        std::call_once(slot->once, [&] {
            std::shared_ptr<const Value> made = make();
            const std::scoped_lock lock{mutex_};
            slot->value = std::move(made);
        });
        return slot->value;
    }

    [[nodiscard]] std::vector<std::shared_ptr<const Value>> values() const {
        const std::scoped_lock lock{mutex_};
        std::vector<std::shared_ptr<const Value>> held;
        for (const auto& [key, slot] : slots_) {
            held.push_back(slot->value);
        }
        return held;
    }

private:
    struct Slot {
        std::once_flag once;
        std::shared_ptr<const Value> value;
    };

    std::size_t capacity_;
    mutable std::mutex mutex_;
    std::map<Key, std::shared_ptr<Slot>> slots_;
    std::deque<Key> order_;
};

} // namespace basalt::server::world::terrain
