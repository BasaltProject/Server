#include <basalt/server/runtime/world/DispenseBehaviors.hpp>
#include <basalt/server/runtime/world/EquipmentTables.hpp>
#include <basalt/server/runtime/world/MobBuckets.hpp>
#include <basalt/server/runtime/world/Shulkers.hpp>
#include <basalt/wire/common/json/Json.hpp>
#include <basalt/wire/nbt/JsonToNbt.hpp>

#include <algorithm>

namespace basalt::server::runtime::world {
namespace {

using wire::common::Identifier;
using wire::nbt::NbtCompound;
using wire::nbt::NbtTag;

constexpr std::array<std::pair<std::string_view, DispenseType>, 24> kTypes{{
    {"brush_armadillo", DispenseType::BrushArmadillo},
    {"charge_respawn_anchor", DispenseType::ChargeRespawnAnchor},
    {"convert_to_mud", DispenseType::ConvertToMud},
    {"drop_item", DispenseType::DropItem},
    {"empty_bucket", DispenseType::EmptyBucket},
    {"equip", DispenseType::Equip},
    {"equip_chest", DispenseType::EquipChest},
    {"equip_sulfur_cube", DispenseType::EquipSulfurCube},
    {"fill_bottle", DispenseType::FillBottle},
    {"fill_bucket", DispenseType::FillBucket},
    {"grow_plant", DispenseType::GrowPlant},
    {"ignite", DispenseType::Ignite},
    {"insert_into_container", DispenseType::InsertIntoContainer},
    {"place_armor_stand", DispenseType::PlaceArmorStand},
    {"place_block", DispenseType::PlaceBlock},
    {"place_boat", DispenseType::PlaceBoat},
    {"place_minecart", DispenseType::PlaceMinecart},
    {"shear", DispenseType::Shear},
    {"shoot_projectile", DispenseType::ShootProjectile},
    {"spawn_golem_from_carved_pumpkin", DispenseType::SpawnGolem},
    {"spawn_mob", DispenseType::SpawnMob},
    {"spawn_tnt", DispenseType::SpawnTnt},
    {"spawn_wither_from_wither_skeleton_skull", DispenseType::SpawnWither},
    {"transform_block", DispenseType::TransformBlock},
}};

[[nodiscard]] std::string_view unprefixed(std::string_view name) {
    return name.starts_with("minecraft:") ? name.substr(10) : name;
}

[[nodiscard]] std::optional<double> numberOf(const NbtTag* tag) {
    if (tag == nullptr) {
        return std::nullopt;
    }
    if (const auto* value = tag->get<double>(); value != nullptr) {
        return *value;
    }
    if (const auto* value = tag->get<float>(); value != nullptr) {
        return *value;
    }
    if (const auto* value = tag->get<std::int64_t>(); value != nullptr) {
        return static_cast<double>(*value);
    }
    if (const auto* value = tag->get<std::int32_t>(); value != nullptr) {
        return static_cast<double>(*value);
    }
    if (const auto* value = tag->get<std::int8_t>(); value != nullptr) {
        return static_cast<double>(*value);
    }
    return std::nullopt;
}

[[nodiscard]] DispenseSound soundOf(const NbtCompound& sound) {
    DispenseSound out;
    const std::string_view named = sound.getString("sound");
    out.name = std::string{unprefixed(named)};
    out.volume = static_cast<float>(numberOf(sound.find("volume")).value_or(1.0));
    if (const NbtCompound* pitch = sound.getCompound("pitch"); pitch != nullptr) {
        const bool uniform = pitch->find("min_inclusive") != nullptr;
        out.trapezoid = !uniform;
        out.pitchMin = static_cast<float>(numberOf(pitch->find(uniform ? "min_inclusive" : "min")).value_or(1.0));
        out.pitchMax = static_cast<float>(numberOf(pitch->find(uniform ? "max_exclusive" : "max")).value_or(1.0));
    } else {
        out.pitchMin = out.pitchMax = static_cast<float>(numberOf(sound.find("pitch")).value_or(1.0));
    }
    return out;
}

[[nodiscard]] std::optional<DispenseStep> stepOf(const NbtCompound& entry) {
    const std::string_view name = entry.getString("type");
    const auto found = std::ranges::find(kTypes, unprefixed(name), &std::pair<std::string_view, DispenseType>::first);
    if (found == kTypes.end()) {
        return std::nullopt;
    }
    DispenseStep step{.type = found->second};
    if (const NbtTag* offset = entry.find("offset"); offset != nullptr) {
        if (const auto* list = offset->get<wire::nbt::NbtList>(); list != nullptr && list->size() == 3) {
            for (std::size_t axis = 0; axis < 3; ++axis) {
                step.offset[axis] = numberOf(&(*list)[axis]).value_or(0.0);
            }
        }
    }
    step.scale = numberOf(entry.find("scale")).value_or(step.scale);
    step.power = static_cast<float>(numberOf(entry.find("power")).value_or(step.power));
    step.uncertainty = static_cast<float>(numberOf(entry.find("uncertainty")).value_or(step.uncertainty));
    if (const NbtCompound* sound = entry.getCompound("sound"); sound != nullptr) {
        step.sound = soundOf(*sound);
    }
    if (const auto transformer = Identifier::parse(entry.getString("transformer"));
        entry.find("transformer") != nullptr && transformer.has_value()) {
        step.transformer = *transformer;
    }
    return step;
}

/// parity: `DispenseBehaviors.bootstrap`.
[[nodiscard]] std::vector<DispenseStep> builtIn(std::string_view id) {
    using T = DispenseType;
    const auto steps = [](std::initializer_list<T> types) {
        std::vector<DispenseStep> out;
        for (const T type : types) {
            out.push_back(DispenseStep{.type = type});
        }
        return out;
    };
    const auto shot = [](double lift, double scale, float power, float uncertainty,
                         std::optional<DispenseSound> sound = std::nullopt) {
        return std::vector<DispenseStep>{DispenseStep{.type = T::ShootProjectile,
                                                      .offset = {0.0, lift, 0.0},
                                                      .scale = scale,
                                                      .power = power,
                                                      .uncertainty = uncertainty,
                                                      .sound = std::move(sound)}};
    };
    constexpr double kReach = static_cast<double>(0.7F);
    constexpr float kChargeSpread = 6.6666665F;
    if (id == "default_projectile") {
        return shot(0.1, kReach, 1.1F, 6.0F);
    }
    if (id == "thrown_potion") {
        return shot(0.1, kReach, 1.375F, 3.0F);
    }
    if (id == "fire_charge") {
        return shot(
            0.0, 1.0, 1.0F, kChargeSpread,
            DispenseSound{
                .name = "entity.blaze.shoot", .volume = 2.0F, .pitchMin = 0.8F, .pitchMax = 1.2F, .trapezoid = true});
    }
    if (id == "wind_charge") {
        return shot(0.0, 1.0, 1.0F, kChargeSpread,
                    DispenseSound{
                        .name = "entity.wind_charge.throw", .volume = 0.5F, .pitchMin = 0.33333334F, .pitchMax = 0.5F});
    }
    if (id == "firework_rocket") {
        return shot(0.0, 0.5000099999997474, 0.5F, 1.0F,
                    DispenseSound{.name = "entity.firework_rocket.shoot", .pitchMin = 1.2F, .pitchMax = 1.2F});
    }
    if (id == "honeycomb") {
        std::vector<DispenseStep> out = steps({T::TransformBlock, T::DropItem});
        out.front().transformer = Identifier::vanilla("honeycomb");
        return out;
    }
    if (id == "armor_stand") {
        return steps({T::PlaceArmorStand});
    }
    if (id == "boat") {
        return steps({T::PlaceBoat, T::DropItem});
    }
    if (id == "bone_meal") {
        return steps({T::GrowPlant});
    }
    if (id == "brush") {
        return steps({T::BrushArmadillo});
    }
    if (id == "carved_pumpkin") {
        return steps({T::SpawnGolem, T::EquipSulfurCube, T::Equip});
    }
    if (id == "chest") {
        return steps({T::EquipChest, T::DropItem});
    }
    if (id == "dropper") {
        return steps({T::InsertIntoContainer, T::DropItem});
    }
    if (id == "empty_bucket") {
        return steps({T::FillBucket, T::DropItem});
    }
    if (id == "equipment") {
        return steps({T::Equip, T::DropItem});
    }
    if (id == "filled_bucket") {
        return steps({T::EmptyBucket, T::DropItem});
    }
    if (id == "flint_and_steel") {
        return steps({T::Ignite});
    }
    if (id == "glass_bottle") {
        return steps({T::FillBottle, T::DropItem});
    }
    if (id == "glowstone") {
        return steps({T::ChargeRespawnAnchor, T::EquipSulfurCube, T::DropItem});
    }
    if (id == "minecart") {
        return steps({T::PlaceMinecart, T::DropItem});
    }
    if (id == "potion") {
        return steps({T::ConvertToMud, T::DropItem});
    }
    if (id == "shears") {
        return steps({T::Shear});
    }
    if (id == "shulker_box") {
        return steps({T::PlaceBlock});
    }
    if (id == "spawn_egg") {
        return steps({T::SpawnMob});
    }
    if (id == "tnt") {
        return steps({T::EquipSulfurCube, T::SpawnTnt});
    }
    if (id == "wither_skeleton_skull") {
        return steps({T::SpawnWither, T::Equip});
    }
    return id == "default" ? steps({T::EquipSulfurCube, T::DropItem}) : std::vector<DispenseStep>{};
}

} // namespace

std::vector<DispenseStep> RealDispenseBehaviors::parse(const NbtTag& list) {
    std::vector<DispenseStep> steps;
    if (const auto* entries = list.get<wire::nbt::NbtList>(); entries != nullptr) {
        for (std::size_t index = 0; index < entries->size(); ++index) {
            if (const auto* entry = (*entries)[index].get<NbtCompound>(); entry != nullptr) {
                if (std::optional<DispenseStep> step = stepOf(*entry); step.has_value()) {
                    steps.push_back(std::move(*step));
                }
            }
        }
    }
    return steps;
}

std::vector<DispenseStep> RealDispenseBehaviors::of(const Identifier& id) {
    const std::lock_guard<std::mutex> guard(mutex_);
    if (const auto cached = cache_.find(id); cached != cache_.end()) {
        return cached->second;
    }
    std::vector<DispenseStep> steps;
    const std::optional<std::string> text =
        readText_ ? readText_("data/" + id.namespaceName() + "/dispense_behavior/" + id.path() + ".json")
                  : std::nullopt;
    if (text.has_value()) {
        if (const auto json = wire::common::parseJson(*text); json.has_value()) {
            if (const auto tag = wire::nbt::jsonToNbt(*json); tag.has_value()) {
                steps = parse(*tag);
            }
        }
    } else if (id.namespaceName() == "minecraft") {
        steps = builtIn(id.path());
    }
    return cache_.emplace(id, std::move(steps)).first->second;
}

std::vector<DispenseStep> RealDispenseBehaviors::forStack(const server::world::loot::ItemStack& stack) {
    if (const NbtTag* own = stack.components.find("minecraft:dispense_behavior"); own != nullptr) {
        if (const auto* name = own->get<std::string>(); name != nullptr) {
            if (const auto id = Identifier::parse(*name); id.has_value()) {
                return of(*id);
            }
        }
        return parse(*own);
    }
    return of(defaultIdFor(stack));
}

Identifier RealDispenseBehaviors::defaultIdFor(const server::world::loot::ItemStack& stack) {
    const std::string_view path = stack.item.path();
    constexpr std::array<std::string_view, 15> kOwn{"armor_stand", "bone_meal",    "brush",           "carved_pumpkin",
                                                    "chest",       "fire_charge",  "glowstone",       "honeycomb",
                                                    "potion",      "shears",       "firework_rocket", "tnt",
                                                    "wind_charge", "glass_bottle", "flint_and_steel"};
    constexpr std::array<std::string_view, 8> kThrown{"arrow",    "tipped_arrow", "spectral_arrow", "egg",
                                                      "blue_egg", "brown_egg",    "snowball",       "ice_ball"};
    std::string_view id = "default";
    if (std::ranges::find(kOwn, path) != kOwn.end() || path == "wither_skeleton_skull") {
        id = path;
    } else if (std::ranges::find(kThrown, path) != kThrown.end()) {
        id = "default_projectile";
    } else if (path == "experience_bottle" || path == "splash_potion" || path == "lingering_potion") {
        id = "thrown_potion";
    } else if (path == "bucket") {
        id = "empty_bucket";
    } else if (path == "water_bucket" || path == "lava_bucket" || path == "powder_snow_bucket" ||
               mobBuckets::ofItem(stack.item) != nullptr) {
        id = "filled_bucket";
    } else if (path.ends_with("_boat") || path.ends_with("_raft")) {
        id = "boat";
    } else if (path.ends_with("minecart")) {
        id = "minecart";
    } else if (path.ends_with("_spawn_egg")) {
        id = "spawn_egg";
    } else if (shulkers::isShulkerBox(path)) {
        id = "shulker_box";
    } else if (equipmentTables::equippableSlot(stack).has_value()) {
        id = "equipment";
    }
    return Identifier::vanilla(std::string{id});
}

} // namespace basalt::server::runtime::world
