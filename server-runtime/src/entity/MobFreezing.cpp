#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/runtime/entity/MobFreezing.hpp>
#include <basalt/server/runtime/entity/MobStatusEffects.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>

#include <algorithm>
#include <string>

namespace basalt::server::runtime::entity::mobFreezing {
namespace {

constexpr std::int32_t kDecayPerTick = 2;
constexpr std::int32_t kDamageInterval = 40;
constexpr float kSlowdownPerFull = 0.05F;
constexpr std::string_view kModifier = "minecraft:powder_snow";

} // namespace

bool wearsImmune(const ServerEntity& mob) {
    using mobEquipment::Slot;
    for (const Slot slot : {Slot::Feet, Slot::Legs, Slot::Chest, Slot::Head, Slot::Body}) {
        const auto worn = mobEquipment::get(mob, slot);
        if (worn.has_value() && worn->item.path().starts_with("leather_")) {
            return true;
        }
    }
    return false;
}

bool canFreeze(const ServerEntity& mob) {
    return mob.fireTicks <= 0 && !mobStatusEffects::isInTypeTag(mob.type(), "immune_to_freezing") && !wearsImmune(mob);
}

float tick(ServerEntity& mob, bool inPowderSnow) {
    const bool affected = mob.effects.contains(wire::common::Identifier::vanilla("freezing"));
    if (!inPowderSnow && !affected && mob.ticksFrozen <= 0) {
        return 0.0F;
    }
    const bool freezes = canFreeze(mob);
    if (inPowderSnow && freezes) {
        mob.ticksFrozen = std::min(kTicksRequired, mob.ticksFrozen + 1);
    } else if (!freezes || !affected) {
        mob.ticksFrozen = std::max(0, mob.ticksFrozen - kDecayPerTick);
    }
    auto& modifiers = mob.attributeModifiers["minecraft:movement_speed"];
    if (mob.ticksFrozen > 0) {
        const float percent = static_cast<float>(std::min(mob.ticksFrozen, kTicksRequired)) / kTicksRequired;
        modifiers.insert_or_assign(std::string{kModifier},
                                   AttributeModifier{.id = std::string{kModifier},
                                                     .amount = static_cast<double>(-kSlowdownPerFull * percent),
                                                     .operation = AttributeOperation::AddValue});
    } else {
        modifiers.erase(std::string{kModifier});
    }
    if (mob.tickCount % kDamageInterval != 0 || mob.ticksFrozen < kTicksRequired || !freezes) {
        return 0.0F;
    }
    const float damage = affected ? 1.5F : 1.0F;
    return mobStatusEffects::isInTypeTag(mob.type(), "freeze_hurts_extra_types") ? damage * 5.0F : damage;
}

} // namespace basalt::server::runtime::entity::mobFreezing
