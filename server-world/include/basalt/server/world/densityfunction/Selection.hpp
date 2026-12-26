#pragma once

#include <basalt/server/world/densityfunction/DensityVolume.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>

namespace basalt::server::world::densityfunction {

/// Which points of a volume somebody will read, a bit each; a sampler may leave the others with any value.
class Selection {
public:
    static constexpr std::int32_t kWordBits = 64;

    Selection() = default;

    Selection(std::span<std::uint64_t> words, std::int32_t sizeY) noexcept
        : words_(words), sizeY_(sizeY), wordsPerColumn_(wordsFor(sizeY)) {}

    [[nodiscard]] static constexpr std::int32_t wordsFor(std::int32_t sizeY) noexcept {
        return (sizeY + kWordBits - 1) / kWordBits;
    }

    [[nodiscard]] static constexpr std::int32_t wordsFor(const DensityVolume& volume) noexcept {
        return wordsFor(volume.sizeY) * volume.sizeX * volume.sizeZ;
    }

    [[nodiscard]] std::span<std::uint64_t> words() const noexcept { return words_; }

    [[nodiscard]] std::int32_t sizeY() const noexcept { return sizeY_; }

    [[nodiscard]] std::span<std::uint64_t> column(std::int32_t column) const noexcept {
        return words_.subspan(static_cast<std::size_t>(column) * static_cast<std::size_t>(wordsPerColumn_),
                              static_cast<std::size_t>(wordsPerColumn_));
    }

    [[nodiscard]] bool any() const noexcept {
        return std::ranges::any_of(words_, [](std::uint64_t word) { return word != 0; });
    }

    [[nodiscard]] bool anyIn(std::int32_t column) const noexcept {
        return std::ranges::any_of(this->column(column), [](std::uint64_t word) { return word != 0; });
    }

    [[nodiscard]] bool test(std::int32_t column, std::int32_t y) const noexcept {
        return ((this->column(column)[static_cast<std::size_t>(y / kWordBits)] >> (y % kWordBits)) & 1U) != 0;
    }

    void set(std::int32_t column, std::int32_t y) const noexcept {
        this->column(column)[static_cast<std::size_t>(y / kWordBits)] |= std::uint64_t{1} << (y % kWordBits);
    }

    /// The highest point of a column at `y` or under it, or -1.
    [[nodiscard]] std::int32_t highestUpTo(std::int32_t column, std::int32_t y) const noexcept {
        const std::span<const std::uint64_t> words = this->column(column);
        std::uint64_t mask = ~std::uint64_t{0} >> (kWordBits - 1 - y % kWordBits);
        for (std::int32_t word = y / kWordBits; word >= 0; --word, mask = ~std::uint64_t{0}) {
            if (const std::uint64_t bits = words[static_cast<std::size_t>(word)] & mask; bits != 0) {
                return word * kWordBits + kWordBits - 1 - std::countl_zero(bits);
            }
        }
        return -1;
    }

    [[nodiscard]] static bool anyBetween(std::span<const std::uint64_t> column, std::int32_t begin,
                                         std::int32_t end) noexcept {
        for (std::int32_t word = begin / kWordBits; word * kWordBits < end; ++word) {
            const std::int32_t first = std::max(begin - word * kWordBits, 0);
            const std::int32_t count = std::min(end - word * kWordBits, kWordBits) - first;
            const std::uint64_t mask =
                count == kWordBits ? ~std::uint64_t{0} : ((std::uint64_t{1} << count) - 1) << first;
            if ((column[static_cast<std::size_t>(word)] & mask) != 0) {
                return true;
            }
        }
        return false;
    }

    /// Selects what `within` has and `chosen(index)` accepts; tells whether anything was.
    template <typename Chosen>
    [[nodiscard]] bool assign(const Selection* within, Chosen&& chosen) const {
        std::uint64_t seen = 0;
        std::int32_t index = 0;
        for (std::size_t word = 0; word < words_.size();) {
            for (std::int32_t left = sizeY_; left > 0; left -= kWordBits, ++word) {
                const std::int32_t count = std::min(left, kWordBits);
                const std::uint64_t allowed = within == nullptr ? ~std::uint64_t{0} : within->words_[word];
                std::uint64_t bits = 0;
                if (allowed != 0) {
                    // A byte each first: the compiler compares those several at a time, and bits it does not.
                    std::array<std::uint8_t, kWordBits> lanes{};
                    for (std::int32_t i = 0; i < count; ++i) {
                        lanes[static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(chosen(index + i));
                    }
                    bits = packed(lanes) & allowed;
                }
                words_[word] = bits;
                seen |= bits;
                index += count;
            }
        }
        return seen != 0;
    }

    /// Selects what `within` has and `taken` does not; tells whether anything was left.
    [[nodiscard]] bool assignRest(const Selection* within, const Selection& taken) const noexcept {
        std::uint64_t seen = 0;
        for (std::size_t word = 0; word < words_.size();) {
            for (std::int32_t left = sizeY_; left > 0; left -= kWordBits, ++word) {
                const std::uint64_t column = left >= kWordBits ? ~std::uint64_t{0} : (std::uint64_t{1} << left) - 1;
                words_[word] = (within == nullptr ? column : within->words_[word]) & ~taken.words_[word];
                seen |= words_[word];
            }
        }
        return seen != 0;
    }

private:
    [[nodiscard]] static std::uint64_t packed(const std::array<std::uint8_t, kWordBits>& lanes) noexcept {
        std::uint64_t bits = 0;
        for (std::size_t group = 0; group < 8; ++group) {
            std::uint64_t bytes = 0;
            for (std::size_t i = 0; i < 8; ++i) {
                bytes |= static_cast<std::uint64_t>(lanes[group * 8 + i]) << (i * 8);
            }
            // Gathers the low bit of each byte in the top one.
            bits |= ((bytes * 0x0102040810204080ULL) >> 56U) << (group * 8);
        }
        return bits;
    }

    std::span<std::uint64_t> words_;
    std::int32_t sizeY_ = 0;
    std::int32_t wordsPerColumn_ = 0;
};

} // namespace basalt::server::world::densityfunction
