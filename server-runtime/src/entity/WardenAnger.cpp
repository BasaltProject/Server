#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/WardenBrain.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace basalt::server::runtime::entity::wardenBrain {
namespace {

using wire::nbt::NbtCompound;
using wire::nbt::NbtList;
using wire::nbt::NbtTag;
using wire::nbt::NbtType;

[[nodiscard]] std::int32_t word32(std::uint64_t word) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(word));
}

} // namespace

void readAnger(ServerEntity& warden) {
    WardenState& state = stateOf(warden);
    if (state.angerRead) {
        return;
    }
    state.angerRead = true;
    if (!warden.sourceNbt.has_value()) {
        return;
    }
    const NbtCompound* anger = warden.sourceNbt->getCompound("anger");
    const NbtList* suspects = anger == nullptr ? nullptr : anger->getList("suspects");
    if (suspects == nullptr) {
        return;
    }
    for (const NbtTag& entry : suspects->elements()) {
        const NbtCompound* suspect = entry.get<NbtCompound>();
        if (suspect == nullptr) {
            continue;
        }
        const std::span<const std::int32_t> parts = suspect->getIntArray("uuid");
        const std::int32_t level = suspect->getInt("anger");
        if (parts.size() != 4 || level < 0) {
            continue;
        }
        const auto word = [parts](std::size_t at) {
            return static_cast<std::uint64_t>(static_cast<std::uint32_t>(parts[at]));
        };
        state.pendingAnger.emplace_back(wire::common::Uuid{(word(0) << 32) | word(1), (word(2) << 32) | word(3)},
                                        level);
    }
}

void writeAnger(const ServerEntity& warden, NbtCompound& tag) {
    std::vector<NbtTag> suspects;
    if (warden.warden != nullptr) {
        const auto put = [&suspects](const std::pair<wire::common::Uuid, std::int32_t>& each) {
            NbtCompound suspect;
            suspect.putIntArray("uuid", {word32(each.first.high() >> 32), word32(each.first.high()),
                                         word32(each.first.low() >> 32), word32(each.first.low())});
            suspect.putInt("anger", each.second);
            suspects.push_back(NbtTag::ofCompound(std::move(suspect)));
        };
        for (const auto& each : warden.warden->savedAnger) {
            put(each);
        }
        for (const auto& each : warden.warden->pendingAnger) {
            put(each);
        }
    }
    NbtCompound anger;
    anger.set("suspects", NbtTag::ofList(NbtList{NbtType::Compound, std::move(suspects)}));
    tag.set("anger", NbtTag::ofCompound(std::move(anger)));
}

} // namespace basalt::server::runtime::entity::wardenBrain
