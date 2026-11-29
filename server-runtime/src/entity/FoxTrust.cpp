#include <basalt/server/runtime/entity/FoxTrust.hpp>
#include <basalt/wire/common/Uuid.hpp>
#include <basalt/wire/nbt/NbtTag.hpp>

#include <cstdint>
#include <utility>
#include <vector>

namespace basalt::server::runtime::entity::foxTrust {

namespace {

constexpr std::string_view kTrusted = "Trusted";

[[nodiscard]] std::vector<std::int32_t> words(const wire::common::Uuid& uuid) {
    const auto word = [](std::uint64_t half) { return static_cast<std::int32_t>(static_cast<std::uint32_t>(half)); };
    return {word(uuid.high() >> 32U), word(uuid.high()), word(uuid.low() >> 32U), word(uuid.low())};
}

} // namespace

bool trusts(const ServerEntity& fox, std::string_view uuid) {
    const wire::nbt::NbtList* held = fox.sourceNbt.has_value() ? fox.sourceNbt->getList(kTrusted) : nullptr;
    const std::optional<wire::common::Uuid> parsed = wire::common::Uuid::parse(uuid);
    if (held == nullptr || !parsed.has_value()) {
        return false;
    }
    const std::vector<std::int32_t> wanted = words(*parsed);
    for (std::size_t at = 0; at < held->size(); ++at) {
        const auto* entry = (*held)[at].get<std::vector<std::int32_t>>();
        if (entry != nullptr && *entry == wanted) {
            return true;
        }
    }
    return false;
}

void add(ServerEntity& fox, std::string_view uuid) {
    const std::optional<wire::common::Uuid> parsed = wire::common::Uuid::parse(uuid);
    if (!parsed.has_value()) {
        return;
    }
    if (!fox.sourceNbt.has_value()) {
        fox.sourceNbt = wire::nbt::NbtCompound{};
    }
    const wire::nbt::NbtList* held = fox.sourceNbt->getList(kTrusted);
    std::vector<wire::nbt::NbtTag> entries;
    if (held != nullptr && held->size() > 0) {
        entries.push_back((*held)[0]);
    }
    entries.push_back(wire::nbt::NbtTag::ofIntArray(words(*parsed)));
    fox.sourceNbt->set(std::string{kTrusted},
                       wire::nbt::NbtTag::ofList(wire::nbt::NbtList{wire::nbt::NbtType::IntArray, std::move(entries)}));
}

} // namespace basalt::server::runtime::entity::foxTrust
