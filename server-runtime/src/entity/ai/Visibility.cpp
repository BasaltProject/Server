#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/entity/ai/Visibility.hpp>

#include <algorithm>
#include <array>

namespace basalt::server::runtime::entity::ai {

double visibility(std::string_view looker, bool sneaking, bool invisible, std::int32_t armorPieces,
                  std::string_view headItem) {
    constexpr double kSneaking = 0.8;
    constexpr double kInvisible = 0.7;
    constexpr float kLeastCover = 0.1F;
    constexpr double kDisguised = 0.5;
    double share = sneaking ? kSneaking : 1.0;
    if (invisible) {
        share *= kInvisible * static_cast<double>(std::max(static_cast<float>(armorPieces) / 4.0F, kLeastCover));
    }
    // parity: the `mob_visibility` component the four heads come with.
    if ((headItem == "skeleton_skull" && looker == "skeleton") || (headItem == "zombie_head" && looker == "zombie") ||
        (headItem == "creeper_head" && looker == "creeper") ||
        (headItem == "piglin_head" && (looker == "piglin" || looker == "piglin_brute"))) {
        share *= kDisguised;
    }
    return share;
}

double visibility(const ServerEntity& looker, const PlayerView& player) {
    return visibility(looker.type().path(), player.sneaking, std::ranges::contains(player.effects, "invisibility"),
                      player.armorPieces, player.headItem);
}

double visibility(const ServerEntity& looker, const ServerEntity& target) {
    const bool invisible = target.effects.contains(wire::common::Identifier::vanilla("invisibility"));
    std::int32_t armorPieces = 0;
    for (const mobEquipment::Slot slot :
         {mobEquipment::Slot::Feet, mobEquipment::Slot::Legs, mobEquipment::Slot::Chest, mobEquipment::Slot::Head}) {
        armorPieces += invisible && mobEquipment::get(target, slot).has_value() ? 1 : 0;
    }
    const auto head = mobEquipment::get(target, mobEquipment::Slot::Head);
    return visibility(looker.type().path(), false, invisible, armorPieces,
                      head.has_value() ? head->item.path() : std::string_view{});
}

} // namespace basalt::server::runtime::entity::ai
