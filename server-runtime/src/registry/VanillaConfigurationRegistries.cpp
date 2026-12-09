#include <basalt/server/runtime/registry/VanillaBiomes.hpp>
#include <basalt/server/runtime/registry/VanillaConfigurationRegistries.hpp>
#include <basalt/server/runtime/registry/VanillaDimensionTypes.hpp>
#include <basalt/server/runtime/registry/VanillaRegistryData.hpp>

#include <functional>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace basalt::server::runtime::registry::vanillaConfigurationRegistries {
namespace {

using wire::nbt::NbtCompound;
using wire::nbt::NbtTag;
using wire::protocol::configuration::RegistryDataPacket;
using wire::protocol::configuration::RegistryEntry;

[[nodiscard]] RegistryEntry entryOf(std::string_view path, NbtCompound value) {
    return RegistryEntry{.key = "minecraft:" + std::string{path}, .value = NbtTag::ofCompound(std::move(value))};
}

[[nodiscard]] RegistryDataPacket variants(std::string registryId, const std::vector<std::string>& paths,
                                          const std::function<NbtCompound(std::string_view)>& value) {
    RegistryDataPacket packet{.registryId = std::move(registryId), .entries = {}};
    for (const std::string& path : paths) {
        packet.entries.push_back(entryOf(path, value(path)));
    }
    return packet;
}

[[nodiscard]] RegistryDataPacket built(std::string registryId, const std::vector<vanillaRegistryData::Entry>& entries) {
    RegistryDataPacket packet{.registryId = std::move(registryId), .entries = {}};
    for (const auto& [path, value] : entries) {
        packet.entries.push_back(entryOf(path, value));
    }
    return packet;
}

/// parity: `RegistrySynchronization.packRegistry`, entries the client reads from its own vanilla pack.
[[nodiscard]] RegistryDataPacket known(std::string registryId, std::initializer_list<std::string_view> paths) {
    RegistryDataPacket packet{.registryId = std::move(registryId), .entries = {}};
    for (const std::string_view path : paths) {
        packet.entries.push_back(RegistryEntry{.key = "minecraft:" + std::string{path}, .value = std::nullopt});
    }
    return packet;
}

} // namespace

std::vector<RegistryDataPacket> packets() {
    std::vector<RegistryDataPacket> all;

    all.push_back(built("minecraft:world_clock", vanillaDimensionTypes::worldClocks()));
    all.push_back(built("minecraft:dimension_type", vanillaDimensionTypes::dimensionTypes()));

    RegistryDataPacket biomes{.registryId = "minecraft:worldgen/biome", .entries = {}};
    for (const vanillaBiomes::Entry& entry : vanillaBiomes::all()) {
        biomes.entries.push_back(entryOf(entry.path, vanillaBiomes::toNbt(entry)));
    }
    all.push_back(std::move(biomes));
    // parity: `SYNCHRONIZED_REGISTRIES`.
    all.push_back(
        known("minecraft:chat_type", {"chat", "emote_command", "msg_command_incoming", "msg_command_outgoing",
                                      "say_command", "team_msg_command_incoming", "team_msg_command_outgoing"}));

    all.push_back(variants("minecraft:banner_pattern", vanillaRegistryData::bannerPatterns(),
                           vanillaRegistryData::bannerPattern));
    all.push_back(
        variants("minecraft:wolf_variant", vanillaRegistryData::wolfVariants(), vanillaRegistryData::wolfVariant));
    all.push_back(variants("minecraft:wolf_sound_variant", vanillaRegistryData::wolfSoundVariants(),
                           vanillaRegistryData::wolfSoundVariant));
    all.push_back(
        variants("minecraft:pig_variant", vanillaRegistryData::pigVariants(), vanillaRegistryData::pigVariant));
    all.push_back(variants("minecraft:pig_sound_variant", vanillaRegistryData::pigSoundVariants(),
                           vanillaRegistryData::pigSoundVariant));
    all.push_back(
        variants("minecraft:frog_variant", vanillaRegistryData::frogVariants(), vanillaRegistryData::frogVariant));
    all.push_back(
        variants("minecraft:cat_variant", vanillaRegistryData::catVariants(), vanillaRegistryData::catVariant));
    all.push_back(variants("minecraft:cat_sound_variant", vanillaRegistryData::catSoundVariants(),
                           vanillaRegistryData::catSoundVariant));
    all.push_back(variants("minecraft:cow_sound_variant", vanillaRegistryData::cowSoundVariants(),
                           vanillaRegistryData::cowSoundVariant));
    all.push_back(
        variants("minecraft:cow_variant", vanillaRegistryData::cowVariants(), vanillaRegistryData::cowVariant));
    all.push_back(variants("minecraft:chicken_sound_variant", vanillaRegistryData::chickenSoundVariants(),
                           vanillaRegistryData::chickenSoundVariant));
    all.push_back(variants("minecraft:chicken_variant", vanillaRegistryData::chickenVariants(),
                           vanillaRegistryData::chickenVariant));
    all.push_back(variants("minecraft:zombie_nautilus_variant", vanillaRegistryData::zombieNautilusVariants(),
                           vanillaRegistryData::zombieNautilusVariant));

    RegistryDataPacket paintings{.registryId = "minecraft:painting_variant", .entries = {}};
    for (const vanillaRegistryData::Painting& painting : vanillaRegistryData::paintingVariants()) {
        paintings.entries.push_back(entryOf(painting.id, vanillaRegistryData::paintingVariant(painting)));
    }
    all.push_back(std::move(paintings));

    RegistryDataPacket trims{.registryId = "minecraft:trim_material", .entries = {}};
    for (const auto& [id, color] : vanillaRegistryData::trimMaterials()) {
        trims.entries.push_back(entryOf(id, vanillaRegistryData::trimMaterial(id, color)));
    }
    all.push_back(std::move(trims));

    all.push_back(built("minecraft:damage_type", vanillaRegistryData::damageTypes()));
    all.push_back(built("minecraft:jukebox_song", vanillaRegistryData::jukeboxSongs()));
    all.push_back(built("minecraft:instrument", vanillaRegistryData::instruments()));
    all.push_back(known("minecraft:decorated_pot_pattern",
                        {"angler", "archer", "arms_up", "blade", "brewer",     "burn",  "danger", "explorer",
                         "flow",   "friend", "guster",  "heart", "heartbreak", "howl",  "miner",  "mourner",
                         "plenty", "prize",  "scrape",  "sheaf", "shelter",    "skull", "snort"}));
    all.push_back(known("minecraft:block_transformer", {"axe", "honeycomb", "hoe", "shovel"}));
    all.push_back(known("minecraft:trim_pattern",
                        {"bolt", "coast", "dune", "eye", "flow", "host", "raiser", "rib", "sentry", "shaper", "silence",
                         "snout", "spire", "tide", "vex", "ward", "wayfinder", "wild"}));
    all.push_back(known("minecraft:sulfur_cube_archetype",
                        {"bouncy", "cold", "explosive", "fast_flat", "fast_sliding", "high_resistance", "hot", "light",
                         "regular", "slow_bouncy", "slow_flat", "slow_sliding", "sticky"}));
    all.push_back(known("minecraft:test_environment", {"default"}));
    all.push_back(known("minecraft:test_instance", {"always_pass"}));
    all.push_back(known("minecraft:block_sound_set", {"amethyst_block",
                                                      "amethyst_cluster",
                                                      "ancient_debris",
                                                      "anvil",
                                                      "azalea",
                                                      "azalea_leaves",
                                                      "bamboo",
                                                      "bamboo_sapling",
                                                      "bamboo_wood",
                                                      "bamboo_wood_hanging_sign",
                                                      "basalt",
                                                      "big_dripleaf",
                                                      "blue_ice",
                                                      "bone_block",
                                                      "brittle_ice",
                                                      "cactus_flower",
                                                      "calcite",
                                                      "candle",
                                                      "cave_vines",
                                                      "chain",
                                                      "cherry_leaves",
                                                      "cherry_sapling",
                                                      "cherry_wood",
                                                      "cherry_wood_hanging_sign",
                                                      "chiseled_bookshelf",
                                                      "chiseled_soulshale",
                                                      "cinnabar",
                                                      "cobweb",
                                                      "copper",
                                                      "copper_bulb",
                                                      "copper_golem_statue",
                                                      "copper_grate",
                                                      "coral_block",
                                                      "creaking_heart",
                                                      "crop",
                                                      "decorated_pot",
                                                      "decorated_pot_cracked",
                                                      "deepslate",
                                                      "deepslate_bricks",
                                                      "deepslate_tiles",
                                                      "dried_ghast",
                                                      "dripstone_block",
                                                      "fire",
                                                      "flowering_azalea",
                                                      "froglight",
                                                      "frogspawn",
                                                      "frosted_ice",
                                                      "fungus",
                                                      "gilded_blackstone",
                                                      "glass",
                                                      "glow_lichen",
                                                      "grass",
                                                      "gravel",
                                                      "hanging_roots",
                                                      "hanging_sign",
                                                      "hard_crop",
                                                      "heavy_core",
                                                      "honey_block",
                                                      "ice",
                                                      "ice_crystal",
                                                      "icicle",
                                                      "iron",
                                                      "ladder",
                                                      "lantern",
                                                      "large_amethyst_bud",
                                                      "leaf_litter",
                                                      "lily_pad",
                                                      "lodestone",
                                                      "mangrove_roots",
                                                      "medium_amethyst_bud",
                                                      "metal",
                                                      "moss",
                                                      "moss_carpet",
                                                      "mud",
                                                      "mud_bricks",
                                                      "muddy_mangrove_roots",
                                                      "nether_bricks",
                                                      "nether_gold_ore",
                                                      "nether_ore",
                                                      "nether_sprouts",
                                                      "nether_wart",
                                                      "nether_wood",
                                                      "nether_wood_hanging_sign",
                                                      "netherite_block",
                                                      "netherrack",
                                                      "nylium",
                                                      "packed_ice",
                                                      "packed_mud",
                                                      "pink_petals",
                                                      "pointed_dripstone",
                                                      "polished_deepslate",
                                                      "polished_tuff",
                                                      "poplar_leaves",
                                                      "potent_sulfur",
                                                      "powder_snow",
                                                      "red_shrub",
                                                      "resin",
                                                      "resin_bricks",
                                                      "rooted_dirt",
                                                      "roots",
                                                      "sand",
                                                      "scaffolding",
                                                      "sculk",
                                                      "sculk_catalyst",
                                                      "sculk_sensor",
                                                      "sculk_shrieker",
                                                      "sculk_vein",
                                                      "shelf",
                                                      "shelf_mushroom",
                                                      "shroomlight",
                                                      "slime_block",
                                                      "small_amethyst_bud",
                                                      "small_dripleaf",
                                                      "snow",
                                                      "soul_sand",
                                                      "soul_soil",
                                                      "spawner",
                                                      "sponge",
                                                      "spore_blossom",
                                                      "stem",
                                                      "stone",
                                                      "straw_bed",
                                                      "sulfur",
                                                      "sulfur_spike",
                                                      "suspicious_gravel",
                                                      "suspicious_sand",
                                                      "sweet_berry_bush",
                                                      "trial_spawner",
                                                      "tuff",
                                                      "tuff_bricks",
                                                      "vault",
                                                      "vine",
                                                      "wart_block",
                                                      "weeping_vines",
                                                      "wet_grass",
                                                      "wet_sponge",
                                                      "wood",
                                                      "wool"}));
    all.push_back(known("minecraft:dispense_behavior", {"armor_stand",
                                                        "boat",
                                                        "bone_meal",
                                                        "brush",
                                                        "carved_pumpkin",
                                                        "chest",
                                                        "default",
                                                        "default_projectile",
                                                        "dropper",
                                                        "empty_bucket",
                                                        "equipment",
                                                        "filled_bucket",
                                                        "fire_charge",
                                                        "firework_rocket",
                                                        "flint_and_steel",
                                                        "glass_bottle",
                                                        "glowstone",
                                                        "honeycomb",
                                                        "minecart",
                                                        "potion",
                                                        "shears",
                                                        "shulker_box",
                                                        "spawn_egg",
                                                        "thrown_potion",
                                                        "tnt",
                                                        "wind_charge",
                                                        "wither_skeleton_skull"}));

    all.push_back(known("minecraft:worldgen/block_state_provider",
                        {"cave_vines_body", "cave_vines_head", "flower_flower_forest", "flower_meadow", "flower_plain",
                         "mangrove_propagule", "podzol_beneath_tree", "soil_beneath_tree"}));
    return all;
}

} // namespace basalt::server::runtime::registry::vanillaConfigurationRegistries
