#pragma once

#include <basalt/server/world/loot/LootContext.hpp>
#include <basalt/wire/common/Identifier.hpp>
#include <basalt/wire/nbt/NbtTag.hpp>

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::runtime::world {

/// parity: `DispenseBehaviorTypes`.
enum class DispenseType : std::uint8_t {
    BrushArmadillo,
    ChargeRespawnAnchor,
    ConvertToMud,
    DropItem,
    EmptyBucket,
    Equip,
    EquipChest,
    EquipSulfurCube,
    FillBottle,
    FillBucket,
    GrowPlant,
    Ignite,
    InsertIntoContainer,
    PlaceArmorStand,
    PlaceBlock,
    PlaceBoat,
    PlaceMinecart,
    Shear,
    ShootProjectile,
    SpawnGolem,
    SpawnMob,
    SpawnTnt,
    SpawnWither,
    TransformBlock,
};

struct DispenseSound {
    std::string name;
    float volume = 1.0F;
    float pitchMin = 1.0F;
    float pitchMax = 1.0F;
    bool trapezoid = false;
};

struct DispenseStep {
    DispenseType type = DispenseType::DropItem;
    std::array<double, 3> offset{};
    double scale = 0.5000099999997474;
    float power = 1.1F;
    float uncertainty = 6.0F;
    std::optional<DispenseSound> sound;
    std::optional<wire::common::Identifier> transformer;
};

class RealDispenseBehaviors {
public:
    using ReadText = std::function<std::optional<std::string>(std::string_view name)>;

    /// Unread, every id answers with the built-in vanilla list.
    explicit RealDispenseBehaviors(ReadText readText = {}) : readText_(std::move(readText)) {}

    [[nodiscard]] std::vector<DispenseStep> of(const wire::common::Identifier& id);

    /// parity: `DispenserBlock.getDispenseMethod`, the stack's own component first.
    [[nodiscard]] std::vector<DispenseStep> forStack(const server::world::loot::ItemStack& stack);

    [[nodiscard]] static wire::common::Identifier defaultIdFor(const server::world::loot::ItemStack& stack);

    [[nodiscard]] static std::vector<DispenseStep> parse(const wire::nbt::NbtTag& list);

private:
    ReadText readText_;
    std::mutex mutex_;
    std::map<wire::common::Identifier, std::vector<DispenseStep>> cache_;
};

} // namespace basalt::server::runtime::world
