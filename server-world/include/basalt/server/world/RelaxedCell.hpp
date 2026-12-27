#pragma once

#include <atomic>

namespace basalt::server::world {

/// A copyable value with one writer that other threads may read at any time; it orders nothing around it.
template <typename T>
class RelaxedCell {
public:
    RelaxedCell(T value = T{}) noexcept : value_(value) {}

    RelaxedCell(const RelaxedCell& other) noexcept : value_(static_cast<T>(other)) {}

    RelaxedCell& operator=(const RelaxedCell& other) noexcept { return *this = static_cast<T>(other); }

    RelaxedCell& operator=(T value) noexcept {
        value_.store(value, std::memory_order_relaxed);
        return *this;
    }

    operator T() const noexcept { return value_.load(std::memory_order_relaxed); }

    /// Not an atomic add: only the one writer may call it.
    void add(T delta) noexcept { *this = static_cast<T>(*this + delta); }

private:
    std::atomic<T> value_;
};

} // namespace basalt::server::world
