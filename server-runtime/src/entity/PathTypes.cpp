#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/BlockSupport.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/PathTypes.hpp>

#include <initializer_list>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::runtime::entity::pathTypes {
namespace {

using namespace std::string_view_literals;

[[nodiscard]] bool endsWith(std::string_view path, std::string_view suffix) { return path.ends_with(suffix); }

[[nodiscard]] std::string property(std::int32_t stateId, std::string_view name) {
    const std::map<std::string, std::string> properties = registry::blockStateDefinitions::propertiesOf(stateId);
    const auto found = properties.find(std::string{name});
    return found == properties.end() ? std::string{} : found->second;
}

[[nodiscard]] bool isWall(std::string_view path) { return endsWith(path, "_wall"); }

[[nodiscard]] bool isFence(std::string_view path) { return endsWith(path, "_fence"); }

/// parity: `BlockBehaviour.isPathfindable(LAND)` and the blocks that answer it their own way.
[[nodiscard]] bool pathfindableOnLand(std::int32_t stateId, std::string_view path) {
    static constexpr std::array kNever{"anvil"sv,
                                       "chipped_anvil"sv,
                                       "damaged_anvil"sv,
                                       "azalea"sv,
                                       "flowering_azalea"sv,
                                       "bamboo"sv,
                                       "bell"sv,
                                       "campfire"sv,
                                       "soul_campfire"sv,
                                       "brewing_stand"sv,
                                       "chest"sv,
                                       "trapped_chest"sv,
                                       "cake"sv,
                                       "cactus"sv,
                                       "composter"sv,
                                       "chorus_plant"sv,
                                       "end_portal_frame"sv,
                                       "iron_bars"sv,
                                       "glass_pane"sv,
                                       "dragon_egg"sv,
                                       "dried_ghast"sv,
                                       "cocoa"sv,
                                       "farmland"sv,
                                       "conduit"sv,
                                       "flower_pot"sv,
                                       "hopper"sv,
                                       "enchanting_table"sv,
                                       "decorated_pot"sv,
                                       "ender_chest"sv,
                                       "grindstone"sv,
                                       "dirt_path"sv,
                                       "mud"sv,
                                       "heavy_core"sv,
                                       "sculk_sensor"sv,
                                       "calibrated_sculk_sensor"sv,
                                       "lectern"sv,
                                       "lantern"sv,
                                       "soul_lantern"sv,
                                       "sniffer_egg"sv,
                                       "respawn_anchor"sv,
                                       "sea_pickle"sv,
                                       "pointed_dripstone"sv,
                                       "sulfur_spike"sv,
                                       "end_rod"sv,
                                       "shelf_mushroom"sv,
                                       "stonecutter"sv,
                                       "soul_sand"sv,
                                       "cauldron"sv,
                                       "water_cauldron"sv,
                                       "lava_cauldron"sv,
                                       "powder_snow_cauldron"sv,
                                       "iron_chain"sv};
    for (const std::string_view never : kNever) {
        if (path == never) {
            return false;
        }
    }
    if (endsWith(path, "_bed") || endsWith(path, "_skull") || (endsWith(path, "_head") && path != "piston_head") ||
        endsWith(path, "_chest") || endsWith(path, "candle_cake") || endsWith(path, "_bars") ||
        endsWith(path, "_pane") || endsWith(path, "copper_golem_statue") || path.starts_with("potted_") ||
        endsWith(path, "_lantern") || endsWith(path, "_shelf") || endsWith(path, "lightning_rod") ||
        endsWith(path, "_chain") || endsWith(path, "_stairs") || endsWith(path, "_slab") ||
        endsWith(path, "_wall_hanging_sign") || isFence(path) || isWall(path)) {
        return false;
    }
    if (endsWith(path, "_door") || endsWith(path, "_trapdoor") || endsWith(path, "_fence_gate")) {
        return property(stateId, "open") == "true";
    }
    if (path == "water" || path == "powder_snow") {
        return true;
    }
    if (path == "lava") {
        return false;
    }
    if (path == "snow") {
        const std::string layers = property(stateId, "layers");
        return layers.empty() || layers[0] < '5';
    }
    return !registry::blockShapes::isFullCube(stateId);
}

[[nodiscard]] PathType classify(std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    if (block == nullptr) {
        return PathType::Blocked;
    }
    const std::string_view path = block->path();
    if (path == "air" || path == "cave_air" || path == "void_air") {
        return PathType::Open;
    }
    if (endsWith(path, "_trapdoor") || path == "lily_pad" || path == "big_dripleaf") {
        return PathType::Trapdoor;
    }
    if (path == "powder_snow") {
        return PathType::PowderSnow;
    }
    if (path == "cactus" || path == "sweet_berry_bush") {
        return PathType::Damaging;
    }
    if (path == "honey_block") {
        return PathType::StickyHoney;
    }
    if (path == "cocoa") {
        return PathType::Cocoa;
    }
    // parity: `BlockTags.SPELEOTHEMS`, the pointed dripstone and the sulfur spike.
    if (path == "wither_rose" || path == "pointed_dripstone" || path == "sulfur_spike") {
        return PathType::DamageCautious;
    }
    if (path == "lava") {
        return PathType::Lava;
    }
    // parity: `NodeEvaluator.isBurningBlock`.
    if (path == "fire" || path == "soul_fire" || path == "magma_block" || path == "lava_cauldron" ||
        ((path == "campfire" || path == "soul_campfire") && property(stateId, "lit") == "true")) {
        return PathType::Fire;
    }
    if (endsWith(path, "_door")) {
        if (property(stateId, "open") == "true") {
            return PathType::DoorOpen;
        }
        return path == "iron_door" ? PathType::DoorIronClosed : PathType::DoorWoodClosed;
    }
    if (path == "rail" || endsWith(path, "_rail")) {
        return PathType::Rail;
    }
    if (endsWith(path, "_leaves")) {
        return PathType::Leaves;
    }
    if (isFence(path) || isWall(path) || (endsWith(path, "_fence_gate") && property(stateId, "open") != "true")) {
        return PathType::Fence;
    }
    if (!pathfindableOnLand(stateId, path)) {
        return PathType::Blocked;
    }
    return registry::blockSupport::holdsWater(stateId) ? PathType::Water : PathType::Open;
}

/// Every state classified once: the search asks for the types around each square it looks at.
[[nodiscard]] PathType typeOf(std::int32_t stateId) {
    static const std::vector<PathType> kTypes = [] {
        std::vector<PathType> types;
        types.reserve(static_cast<std::size_t>(registry::blocks::stateCount()));
        for (std::int32_t state = 0; state < registry::blocks::stateCount(); ++state) {
            types.push_back(classify(state));
        }
        return types;
    }();
    const auto at = static_cast<std::size_t>(stateId);
    return at < kTypes.size() ? kTypes[at] : PathType::Blocked;
}

} // namespace

bool isPathfindableOnLand(std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    return block != nullptr && pathfindableOnLand(stateId, block->path());
}

const Maluses& defaults() {
    static const Maluses kDefaults{-1.0F, 0.0F,  0.0F, 0.0F,  0.0F, -1.0F, 0.0F, -1.0F, -1.0F,
                                   8.0F,  8.0F,  0.0F, -1.0F, 8.0F, 16.0F, 8.0F, -1.0F, 0.0F,
                                   -1.0F, -1.0F, 4.0F, -1.0F, 8.0F, 0.0F,  0.0F, 0.0F,  4.0F};
    return kDefaults;
}

namespace {

struct Cost {
    PathType type;
    float cost;
};

/// parity: every `setPathfindingMalus` a mob makes of itself, the ones of `Animal` and `AbstractVillager` first.
void ownCosts(std::string_view path, Maluses& maluses) {
    using enum PathType;
    const auto set = [&maluses](std::initializer_list<Cost> costs) {
        for (const Cost& entry : costs) {
            maluses[static_cast<std::size_t>(entry.type)] = entry.cost;
        }
    };
    static constexpr std::array<std::string_view, 33> kAnimals{
        "cow",          "mooshroom",  "pig",        "sheep",      "chicken",        "rabbit",
        "wolf",         "cat",        "ocelot",     "fox",        "panda",          "horse",
        "donkey",       "mule",       "llama",      "camel",      "goat",           "armadillo",
        "sniffer",      "bee",        "parrot",     "turtle",     "strider",        "hoglin",
        "frog",         "axolotl",    "nautilus",   "polar_bear", "skeleton_horse", "zombie_horse",
        "trader_llama", "camel_husk", "happy_ghast"};
    static constexpr std::array<std::string_view, 12> kSwimmers{
        "cod",     "salmon",     "tropical_fish", "pufferfish",     "tadpole",  "squid",
        "dolphin", "glow_squid", "guardian",      "elder_guardian", "nautilus", "zombie_nautilus"};
    if (std::ranges::contains(kAnimals, path) || path == "zombie_nautilus" || path == "villager" ||
        path == "wandering_trader" || path == "piglin" || path == "piglin_brute") {
        set({{FireInNeighbor, 16.0F}, {Fire, -1.0F}});
    }
    if (std::ranges::contains(kSwimmers, path) || path == "chicken" || path == "axolotl" || path == "drowned") {
        set({{Water, 0.0F}});
    }
    if (path == "parrot") {
        set({{FireInNeighbor, -1.0F}, {Fire, -1.0F}, {Cocoa, -1.0F}});
    } else if (path == "bee") {
        set({{Fire, -1.0F}, {Water, -1.0F}, {WaterBorder, 16.0F}, {Cocoa, -1.0F}, {Fence, -1.0F}});
    } else if (path == "turtle") {
        set({{Water, 0.0F}, {DoorIronClosed, -1.0F}, {DoorWoodClosed, -1.0F}, {DoorOpen, -1.0F}});
    } else if (path == "frog") {
        set({{Water, 4.0F}, {Trapdoor, -1.0F}});
    } else if (path == "fox") {
        set({{DamagingInNeighbor, 0.0F}, {Damaging, 0.0F}});
    } else if (path == "wolf" || path == "goat") {
        set({{PowderSnow, -1.0F}, {OnTopOfPowderSnow, -1.0F}});
    } else if (path == "sniffer") {
        set({{Water, -1.0F}, {OnTopOfPowderSnow, -1.0F}, {DamageCautious, -1.0F}});
    } else if (path == "strider") {
        set({{Water, -1.0F}, {Lava, 0.0F}, {FireInNeighbor, 0.0F}, {Fire, 0.0F}});
    } else if (path == "copper_golem") {
        set({{FireInNeighbor, 16.0F}, {DamagingInNeighbor, 16.0F}, {Fire, -1.0F}});
    } else if (path == "ravager") {
        set({{Leaves, 0.0F}});
    } else if (path == "blaze") {
        set({{Water, -1.0F}, {Lava, 8.0F}, {FireInNeighbor, 0.0F}, {Fire, 0.0F}});
    } else if (path == "enderman") {
        set({{Water, -1.0F}});
    } else if (path == "zombified_piglin" || path == "wither_skeleton") {
        set({{Lava, 8.0F}});
    } else if (path == "breeze") {
        set({{OnTopOfTrapdoor, -1.0F}, {Fire, -1.0F}});
    } else if (path == "creaking") {
        set({{Damaging, 8.0F}, {PowderSnow, 8.0F}, {Lava, 8.0F}, {Fire, 0.0F}, {FireInNeighbor, 0.0F}});
    } else if (path == "warden") {
        set({{UnpassableRail, 0.0F},
             {Damaging, 8.0F},
             {PowderSnow, 8.0F},
             {Lava, 8.0F},
             {Fire, 0.0F},
             {FireInNeighbor, 0.0F}});
    }
}

} // namespace

Maluses of(const wire::common::Identifier& type, bool soaked) {
    Maluses maluses = defaults();
    ownCosts(type.path(), maluses);
    // parity: `Sniffer.onPathfindingStart`.
    if (soaked && type.path() == "sniffer") {
        maluses[static_cast<std::size_t>(PathType::Water)] = 0.0F;
    }
    return maluses;
}

PathType fromState(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = world.blockState(x, y, z);
    // parity: a square not loaded reads as air in `PathNavigationRegion`, which is open.
    return state.has_value() ? typeOf(*state) : PathType::Open;
}

PathType checkNeighbours(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z,
                         PathType type) {
    for (std::int32_t dx = -1; dx <= 1; ++dx) {
        for (std::int32_t dy = -1; dy <= 1; ++dy) {
            for (std::int32_t dz = -1; dz <= 1; ++dz) {
                if (dx == 0 && dz == 0) {
                    continue;
                }
                const PathType near = fromState(world, x + dx, y + dy, z + dz);
                if (near == PathType::Damaging) {
                    return PathType::DamagingInNeighbor;
                }
                if (near == PathType::Fire || near == PathType::Lava) {
                    return PathType::FireInNeighbor;
                }
                if (near == PathType::Water) {
                    return PathType::WaterBorder;
                }
                if (near == PathType::DamageCautious) {
                    return PathType::DamageCautious;
                }
            }
        }
    }
    return type;
}

PathType walking(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, bool opensDoors) {
    const PathType here = fromState(world, x, y, z);
    if (here == PathType::DoorWoodClosed && opensDoors) {
        return PathType::WalkableDoor;
    }
    if (here != PathType::Open) {
        return here;
    }
    switch (fromState(world, x, y - 1, z)) {
    case PathType::Open:
    case PathType::Water:
    case PathType::Lava:
    case PathType::Walkable:
        return PathType::Open;
    case PathType::Trapdoor:
        return PathType::OnTopOfTrapdoor;
    case PathType::Fire:
        return PathType::Fire;
    case PathType::Damaging:
        return PathType::Damaging;
    case PathType::StickyHoney:
        return PathType::StickyHoney;
    case PathType::PowderSnow:
        return PathType::OnTopOfPowderSnow;
    case PathType::DamageCautious:
        return PathType::DamageCautious;
    default:
        return checkNeighbours(world, x, y, z, PathType::Walkable);
    }
}

PathType flying(const world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t minY,
                const std::optional<std::array<std::int32_t, 3>>& mobAt) {
    PathType type = fromState(world, x, y, z);
    if (type == PathType::Open && y >= minY + 1) {
        const PathType below = fromState(world, x, y - 1, z);
        if (below == PathType::Fire || below == PathType::Lava) {
            type = PathType::Fire;
        } else if (below == PathType::Damaging) {
            type = PathType::Damaging;
        } else if (below == PathType::Cocoa) {
            type = PathType::Cocoa;
        } else if (below == PathType::Fence) {
            if (!mobAt.has_value() || *mobAt != std::array<std::int32_t, 3>{x, y - 1, z}) {
                type = PathType::Fence;
            }
        } else {
            type = below != PathType::Walkable && below != PathType::Open && below != PathType::Water
                       ? PathType::Walkable
                       : PathType::Open;
        }
    }
    if (type == PathType::Walkable || type == PathType::Open) {
        type = checkNeighbours(world, x, y, z, type);
    }
    return type;
}

} // namespace basalt::server::runtime::entity::pathTypes
