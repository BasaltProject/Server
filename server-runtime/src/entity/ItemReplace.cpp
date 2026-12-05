#include <basalt/server/registry/Items.hpp>
#include <basalt/server/runtime/entity/ItemReplace.hpp>

namespace basalt::server::runtime::entity::itemReplace {
namespace {

using mobEquipment::Slot;

[[nodiscard]] std::size_t enchantmentCount(const Stack& stack) {
    const wire::nbt::NbtCompound* enchantments = stack.components.getCompound("minecraft:enchantments");
    return enchantments == nullptr ? 0 : enchantments->size();
}

/// parity: `Mob.canReplaceEqualItem`.
[[nodiscard]] bool replacesEqual(const Stack& incoming, const Stack& current) {
    const std::size_t newCount = enchantmentCount(incoming);
    const std::size_t oldCount = enchantmentCount(current);
    if (newCount != oldCount) {
        return newCount > oldCount;
    }
    const std::int32_t newDamage = incoming.components.getInt("minecraft:damage");
    const std::int32_t oldDamage = current.components.getInt("minecraft:damage");
    if (newDamage != oldDamage) {
        return newDamage < oldDamage;
    }
    return incoming.components.contains("minecraft:custom_name") &&
           !current.components.contains("minecraft:custom_name");
}

[[nodiscard]] bool isArmour(Slot slot) {
    return slot == Slot::Head || slot == Slot::Chest || slot == Slot::Legs || slot == Slot::Feet;
}

} // namespace

bool canReplace(const Stack& incoming, const std::optional<Stack>& current, Slot slot, const Preferred& preferred) {
    if (!current.has_value()) {
        return true;
    }
    if (isArmour(slot)) {
        const registry::ArmourPiece* wanted = registry::itemArmour::of(incoming.item);
        const registry::ArmourPiece* held = registry::itemArmour::of(current->item);
        const float newDefense = wanted == nullptr ? 0.0F : wanted->armour;
        const float oldDefense = held == nullptr ? 0.0F : held->armour;
        if (newDefense != oldDefense) {
            return newDefense > oldDefense;
        }
        const float newToughness = wanted == nullptr ? 0.0F : wanted->toughness;
        const float oldToughness = held == nullptr ? 0.0F : held->toughness;
        return newToughness != oldToughness ? newToughness > oldToughness : replacesEqual(incoming, *current);
    }
    if (slot != Slot::MainHand) {
        return false;
    }
    if (preferred) {
        const bool newWanted = preferred(incoming);
        const bool oldWanted = preferred(*current);
        if (oldWanted && !newWanted) {
            return false;
        }
        if (!oldWanted && newWanted) {
            return true;
        }
    }
    const registry::WeaponStats* wanted = registry::itemWeapons::of(incoming.item);
    const registry::WeaponStats* held = registry::itemWeapons::of(current->item);
    const double newDamage = wanted == nullptr ? 0.0 : wanted->attackDamage;
    const double oldDamage = held == nullptr ? 0.0 : held->attackDamage;
    return newDamage != oldDamage ? newDamage > oldDamage : replacesEqual(incoming, *current);
}

} // namespace basalt::server::runtime::entity::itemReplace
