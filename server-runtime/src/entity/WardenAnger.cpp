#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/WardenBrain.hpp>

#include <cstdint>
#include <span>
#include <string>
#include <string_view>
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
    // parity: the `Brain` memories that outlive a restart, `dig_cooldown` and `sniff_cooldown`, by their ticks to live.
    if (const NbtCompound* brain = warden.sourceNbt->getCompound("Brain"); brain != nullptr) {
        if (const NbtCompound* memories = brain->getCompound("memories"); memories != nullptr) {
            const auto remaining = [memories](std::string_view key) -> std::int32_t {
                const NbtCompound* memory = memories->getCompound(key);
                return memory == nullptr ? 0 : static_cast<std::int32_t>(memory->getLong("ttl"));
            };
            state.digCooldown = remaining("minecraft:dig_cooldown");
            state.sniffCooldown = remaining("minecraft:sniff_cooldown");
        }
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
    if (warden.warden == nullptr) {
        return;
    }
    NbtCompound memories;
    if (const NbtCompound* old = tag.getCompound("Brain"); old != nullptr) {
        if (const NbtCompound* kept = old->getCompound("memories"); kept != nullptr) {
            memories = *kept;
        }
    }
    const auto expiring = [&memories](std::string_view key, std::int32_t ticks) {
        if (ticks <= 0) {
            static_cast<void>(memories.remove(std::string{key}));
            return;
        }
        NbtCompound memory;
        memory.set("value", NbtTag::ofCompound(NbtCompound{}));
        memory.putLong("ttl", ticks);
        memories.set(std::string{key}, NbtTag::ofCompound(std::move(memory)));
    };
    expiring("minecraft:dig_cooldown", warden.warden->digCooldown);
    expiring("minecraft:sniff_cooldown", warden.warden->sniffCooldown);
    if (warden.warden->sniffTicks > 0) {
        NbtCompound sniffing;
        sniffing.set("value", NbtTag::ofCompound(NbtCompound{}));
        memories.set("minecraft:is_sniffing", NbtTag::ofCompound(std::move(sniffing)));
    } else {
        static_cast<void>(memories.remove("minecraft:is_sniffing"));
    }
    NbtCompound brain;
    if (const NbtCompound* old = tag.getCompound("Brain"); old != nullptr) {
        brain = *old;
    }
    brain.set("memories", NbtTag::ofCompound(std::move(memories)));
    tag.set("Brain", NbtTag::ofCompound(std::move(brain)));
}

} // namespace basalt::server::runtime::entity::wardenBrain
