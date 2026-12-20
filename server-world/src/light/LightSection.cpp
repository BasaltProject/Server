#include <basalt/server/world/light/LightSection.hpp>

#include <algorithm>

namespace basalt::server::world::light {
namespace {

constexpr std::size_t kPackedBytes = 2048;

using Bytes = std::shared_ptr<std::vector<std::uint8_t>>;

[[nodiscard]] const Bytes& uniform(std::uint8_t value) {
    static const Bytes dark = std::make_shared<std::vector<std::uint8_t>>(kPackedBytes, std::uint8_t{0x00});
    static const Bytes bright = std::make_shared<std::vector<std::uint8_t>>(kPackedBytes, std::uint8_t{0xFF});
    return value == 0 ? dark : bright;
}

} // namespace

LightSection::LightSection(std::vector<std::uint8_t> bytes) {
    if (bytes.empty()) {
        return;
    }
    const std::uint8_t first = bytes.front();
    if (bytes.size() == kPackedBytes && (first == 0x00 || first == 0xFF) &&
        std::ranges::all_of(bytes, [first](std::uint8_t byte) { return byte == first; })) {
        bytes_ = uniform(first);
    } else {
        bytes_ = std::make_shared<std::vector<std::uint8_t>>(std::move(bytes));
    }
}

const std::vector<std::uint8_t>& LightSection::bytes() const noexcept {
    static const std::vector<std::uint8_t> none;
    return bytes_ == nullptr ? none : *bytes_;
}

std::vector<std::uint8_t>& LightSection::writable() {
    if (bytes_ == nullptr) {
        bytes_ = std::make_shared<std::vector<std::uint8_t>>();
    } else if (bytes_.use_count() > 1) {
        bytes_ = std::make_shared<std::vector<std::uint8_t>>(*bytes_);
    }
    return *bytes_;
}

} // namespace basalt::server::world::light
