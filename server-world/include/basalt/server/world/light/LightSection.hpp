#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace basalt::server::world::light {

/// A section's packed nibbles, copied on write; uniformly dark or bright sections all share one block.
class LightSection {
public:
    LightSection() = default;
    LightSection(std::vector<std::uint8_t> bytes);

    [[nodiscard]] const std::vector<std::uint8_t>& bytes() const noexcept;

    operator const std::vector<std::uint8_t>&() const noexcept { return bytes(); }

    [[nodiscard]] bool empty() const noexcept { return bytes().empty(); }

    [[nodiscard]] std::size_t size() const noexcept { return bytes().size(); }

    [[nodiscard]] std::uint8_t operator[](std::size_t index) const noexcept { return bytes()[index]; }

    /// Bytes only this object holds, so writing them changes no other chunk.
    [[nodiscard]] std::vector<std::uint8_t>& writable();

    friend bool operator==(const LightSection& left, const LightSection& right) noexcept {
        return left.bytes() == right.bytes();
    }

private:
    std::shared_ptr<std::vector<std::uint8_t>> bytes_;
};

} // namespace basalt::server::world::light
