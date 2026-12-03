#include <basalt/server/runtime/entity/Goats.hpp>
#include <basalt/server/runtime/entity/Offspring.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace basalt::server::runtime::entity::offspring {
namespace {

struct Mix {
    std::int8_t first;
    std::int8_t second;
    std::int8_t result;
};

/// parity: `DyeColor.getMixedColor` over vanilla's two dye recipes, by dye id.
constexpr std::array<Mix, 9> kMixes{
    {{14, 4, 1}, {11, 13, 9}, {11, 14, 10}, {10, 6, 2}, {11, 0, 3}, {14, 0, 6}, {13, 0, 5}, {15, 0, 7}, {7, 0, 8}}};

[[nodiscard]] wire::nbt::NbtCompound& dataOf(ServerEntity& entity) {
    if (!entity.sourceNbt.has_value()) {
        entity.sourceNbt.emplace();
    }
    return *entity.sourceNbt;
}

[[nodiscard]] std::int8_t colour(const ServerEntity& entity, std::string_view key, std::int8_t fallback) {
    return entity.sourceNbt.has_value() ? entity.sourceNbt->getByte(key, fallback) : fallback;
}

[[nodiscard]] std::int8_t mixed(std::int8_t one, std::int8_t other, random::RandomSource& random) {
    const auto found = std::ranges::find_if(kMixes, [one, other](const Mix& mix) {
        return (mix.first == one && mix.second == other) || (mix.first == other && mix.second == one);
    });
    if (found != kMixes.end()) {
        return found->result;
    }
    return random.nextBoolean() ? one : other;
}

void copyString(ServerEntity& baby, const ServerEntity& from, std::string_view key) {
    if (from.sourceNbt.has_value()) {
        if (const std::string value{from.sourceNbt->getString(key)}; !value.empty()) {
            dataOf(baby).putString(key, value);
        }
    }
}

[[nodiscard]] std::int32_t number(const ServerEntity& entity, std::string_view key) {
    return entity.sourceNbt.has_value() ? entity.sourceNbt->getInt(key) : 0;
}

} // namespace

void inherit(ServerEntity& baby, const ServerEntity& parent, const ServerEntity& partner,
             random::RandomSource& random) {
    const std::string_view path = baby.type().path();
    const auto either = [&]() -> const ServerEntity& { return random.nextBoolean() ? parent : partner; };
    if (path == "sheep") {
        dataOf(baby).putByte("Color", mixed(colour(parent, "Color", 0), colour(partner, "Color", 0), random));
    } else if (path == "cow" || path == "pig" || path == "chicken") {
        copyString(baby, either(), "variant");
    } else if (path == "wolf" || path == "cat") {
        copyString(baby, either(), "variant");
        // parity: the young of a tamed one belongs to the same owner, with the two collars mixed.
        if (parent.owner.has_value()) {
            baby.owner = parent.owner;
            constexpr std::int8_t kRed = 14;
            dataOf(baby).putByte("CollarColor", mixed(colour(parent, "CollarColor", kRed),
                                                      colour(partner, "CollarColor", kRed), random));
        }
    } else if (path == "fox") {
        copyString(baby, either(), "Type");
    } else if (path == "mooshroom") {
        constexpr std::int32_t kFlipOdds = 1024;
        const auto kindOf = [](const ServerEntity& cow) {
            const std::string_view kind = cow.sourceNbt.has_value() ? cow.sourceNbt->getString("Type") : "";
            return std::string{kind.empty() ? "red" : kind};
        };
        const std::string own = kindOf(parent);
        if (own == kindOf(partner) && random.nextInt(kFlipOdds) == 0) {
            dataOf(baby).putString("Type", own == "brown" ? "red" : "brown");
        } else {
            dataOf(baby).putString("Type", kindOf(either()));
        }
    } else if (path == "rabbit") {
        dataOf(baby).putInt("RabbitType", number(either(), "RabbitType"));
    } else if (path == "axolotl") {
        constexpr std::int32_t kRareOdds = 1200;
        constexpr std::int32_t kBlue = 4;
        const std::int32_t variant = random.nextInt(kRareOdds) == 0 ? kBlue : number(either(), "Variant");
        dataOf(baby).putInt("Variant", variant);
        baby.persistent = true;
    } else if (path == "goat") {
        // parity: screaming after either parent or one time in fifty.
        constexpr double kScreamingChance = 0.02;
        const bool screaming = goats::isScreaming(either()) || random.nextDouble() < kScreamingChance;
        dataOf(baby).putBoolean("IsScreamingGoat", screaming);
    }
}

} // namespace basalt::server::runtime::entity::offspring
