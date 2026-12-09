
#include <basalt/server/registry/VanillaTables.hpp>

#include <array>
#include <cstdint>
#include <initializer_list>
#include <string>

namespace basalt::server::registry {
namespace {

std::string join(std::initializer_list<std::string_view> parts) {
    std::size_t size = 0;
    for (const std::string_view part : parts) {
        size += part.size();
    }
    std::string out;
    out.reserve(size);
    for (const std::string_view part : parts) {
        out.append(part);
    }
    return out;
}

constexpr std::array<std::pair<std::int32_t, std::string_view>, 1686> kItemIdsTable = {{
    {0, "air"},
    {1, "stone"},
    {2, "granite"},
    {3, "polished_granite"},
    {4, "diorite"},
    {5, "polished_diorite"},
    {6, "andesite"},
    {7, "polished_andesite"},
    {8, "deepslate"},
    {9, "cobbled_deepslate"},
    {10, "polished_deepslate"},
    {11, "calcite"},
    {12, "calcite_pillar"},
    {13, "calcite_slab"},
    {14, "calcite_stairs"},
    {15, "calcite_wall"},
    {16, "polished_calcite"},
    {17, "polished_calcite_slab"},
    {18, "polished_calcite_stairs"},
    {19, "polished_calcite_wall"},
    {20, "polished_calcite_bricks"},
    {21, "polished_calcite_brick_slab"},
    {22, "polished_calcite_brick_stairs"},
    {23, "polished_calcite_brick_wall"},
    {24, "tuff"},
    {25, "tuff_slab"},
    {26, "tuff_stairs"},
    {27, "tuff_wall"},
    {28, "chiseled_tuff"},
    {29, "polished_tuff"},
    {30, "polished_tuff_slab"},
    {31, "polished_tuff_stairs"},
    {32, "polished_tuff_wall"},
    {33, "tuff_bricks"},
    {34, "tuff_brick_slab"},
    {35, "tuff_brick_stairs"},
    {36, "tuff_brick_wall"},
    {37, "chiseled_tuff_bricks"},
    {38, "sulfur"},
    {39, "potent_sulfur"},
    {40, "sulfur_slab"},
    {41, "sulfur_stairs"},
    {42, "sulfur_wall"},
    {43, "polished_sulfur"},
    {44, "polished_sulfur_slab"},
    {45, "polished_sulfur_stairs"},
    {46, "polished_sulfur_wall"},
    {47, "sulfur_bricks"},
    {48, "sulfur_brick_slab"},
    {49, "sulfur_brick_stairs"},
    {50, "sulfur_brick_wall"},
    {51, "chiseled_sulfur"},
    {52, "cinnabar"},
    {53, "cinnabar_slab"},
    {54, "cinnabar_stairs"},
    {55, "cinnabar_wall"},
    {56, "polished_cinnabar"},
    {57, "polished_cinnabar_slab"},
    {58, "polished_cinnabar_stairs"},
    {59, "polished_cinnabar_wall"},
    {60, "cinnabar_bricks"},
    {61, "cinnabar_brick_slab"},
    {62, "cinnabar_brick_stairs"},
    {63, "cinnabar_brick_wall"},
    {64, "chiseled_cinnabar"},
    {65, "dripstone_block"},
    {66, "grass_block"},
    {67, "dirt"},
    {68, "coarse_dirt"},
    {69, "podzol"},
    {70, "rooted_dirt"},
    {71, "mud"},
    {72, "crimson_nylium"},
    {73, "warped_nylium"},
    {74, "cobblestone"},
    {75, "oak_planks"},
    {76, "spruce_planks"},
    {77, "birch_planks"},
    {78, "jungle_planks"},
    {79, "acacia_planks"},
    {80, "cherry_planks"},
    {81, "dark_oak_planks"},
    {82, "pale_oak_planks"},
    {83, "mangrove_planks"},
    {84, "poplar_planks"},
    {85, "bamboo_planks"},
    {86, "crimson_planks"},
    {87, "warped_planks"},
    {88, "bamboo_mosaic"},
    {89, "oak_sapling"},
    {90, "spruce_sapling"},
    {91, "birch_sapling"},
    {92, "jungle_sapling"},
    {93, "acacia_sapling"},
    {94, "cherry_sapling"},
    {95, "dark_oak_sapling"},
    {96, "pale_oak_sapling"},
    {97, "mangrove_propagule"},
    {98, "poplar_sapling"},
    {99, "bedrock"},
    {100, "sand"},
    {101, "suspicious_sand"},
    {102, "suspicious_gravel"},
    {103, "red_sand"},
    {104, "gravel"},
    {105, "coal_ore"},
    {106, "deepslate_coal_ore"},
    {107, "iron_ore"},
    {108, "deepslate_iron_ore"},
    {109, "copper_ore"},
    {110, "deepslate_copper_ore"},
    {111, "gold_ore"},
    {112, "deepslate_gold_ore"},
    {113, "redstone_ore"},
    {114, "deepslate_redstone_ore"},
    {115, "emerald_ore"},
    {116, "deepslate_emerald_ore"},
    {117, "lapis_ore"},
    {118, "deepslate_lapis_ore"},
    {119, "diamond_ore"},
    {120, "deepslate_diamond_ore"},
    {121, "nether_gold_ore"},
    {122, "nether_quartz_ore"},
    {123, "ancient_debris"},
    {124, "coal_block"},
    {125, "raw_iron_block"},
    {126, "raw_copper_block"},
    {127, "raw_gold_block"},
    {128, "heavy_core"},
    {129, "amethyst_block"},
    {130, "budding_amethyst"},
    {131, "iron_block"},
    {132, "copper_block"},
    {133, "exposed_copper"},
    {134, "weathered_copper"},
    {135, "oxidized_copper"},
    {136, "waxed_copper_block"},
    {137, "waxed_exposed_copper"},
    {138, "waxed_weathered_copper"},
    {139, "waxed_oxidized_copper"},
    {140, "gold_block"},
    {141, "diamond_block"},
    {142, "netherite_block"},
    {143, "chiseled_copper"},
    {144, "exposed_chiseled_copper"},
    {145, "weathered_chiseled_copper"},
    {146, "oxidized_chiseled_copper"},
    {147, "waxed_chiseled_copper"},
    {148, "waxed_exposed_chiseled_copper"},
    {149, "waxed_weathered_chiseled_copper"},
    {150, "waxed_oxidized_chiseled_copper"},
    {151, "cut_copper"},
    {152, "exposed_cut_copper"},
    {153, "weathered_cut_copper"},
    {154, "oxidized_cut_copper"},
    {155, "waxed_cut_copper"},
    {156, "waxed_exposed_cut_copper"},
    {157, "waxed_weathered_cut_copper"},
    {158, "waxed_oxidized_cut_copper"},
    {159, "cut_copper_stairs"},
    {160, "exposed_cut_copper_stairs"},
    {161, "weathered_cut_copper_stairs"},
    {162, "oxidized_cut_copper_stairs"},
    {163, "waxed_cut_copper_stairs"},
    {164, "waxed_exposed_cut_copper_stairs"},
    {165, "waxed_weathered_cut_copper_stairs"},
    {166, "waxed_oxidized_cut_copper_stairs"},
    {167, "cut_copper_slab"},
    {168, "exposed_cut_copper_slab"},
    {169, "weathered_cut_copper_slab"},
    {170, "oxidized_cut_copper_slab"},
    {171, "waxed_cut_copper_slab"},
    {172, "waxed_exposed_cut_copper_slab"},
    {173, "waxed_weathered_cut_copper_slab"},
    {174, "waxed_oxidized_cut_copper_slab"},
    {175, "oak_log"},
    {176, "spruce_log"},
    {177, "birch_log"},
    {178, "jungle_log"},
    {179, "acacia_log"},
    {180, "cherry_log"},
    {181, "pale_oak_log"},
    {182, "dark_oak_log"},
    {183, "mangrove_log"},
    {184, "poplar_log"},
    {185, "mangrove_roots"},
    {186, "muddy_mangrove_roots"},
    {187, "crimson_stem"},
    {188, "warped_stem"},
    {189, "bamboo_block"},
    {190, "stripped_oak_log"},
    {191, "stripped_spruce_log"},
    {192, "stripped_birch_log"},
    {193, "stripped_jungle_log"},
    {194, "stripped_acacia_log"},
    {195, "stripped_cherry_log"},
    {196, "stripped_dark_oak_log"},
    {197, "stripped_pale_oak_log"},
    {198, "stripped_mangrove_log"},
    {199, "stripped_poplar_log"},
    {200, "stripped_crimson_stem"},
    {201, "stripped_warped_stem"},
    {202, "stripped_oak_wood"},
    {203, "stripped_spruce_wood"},
    {204, "stripped_birch_wood"},
    {205, "stripped_jungle_wood"},
    {206, "stripped_acacia_wood"},
    {207, "stripped_cherry_wood"},
    {208, "stripped_dark_oak_wood"},
    {209, "stripped_pale_oak_wood"},
    {210, "stripped_mangrove_wood"},
    {211, "stripped_poplar_wood"},
    {212, "stripped_crimson_hyphae"},
    {213, "stripped_warped_hyphae"},
    {214, "stripped_bamboo_block"},
    {215, "oak_wood"},
    {216, "spruce_wood"},
    {217, "birch_wood"},
    {218, "jungle_wood"},
    {219, "acacia_wood"},
    {220, "cherry_wood"},
    {221, "pale_oak_wood"},
    {222, "dark_oak_wood"},
    {223, "mangrove_wood"},
    {224, "poplar_wood"},
    {225, "crimson_hyphae"},
    {226, "warped_hyphae"},
    {227, "oak_leaves"},
    {228, "spruce_leaves"},
    {229, "birch_leaves"},
    {230, "jungle_leaves"},
    {231, "acacia_leaves"},
    {232, "cherry_leaves"},
    {233, "dark_oak_leaves"},
    {234, "pale_oak_leaves"},
    {235, "mangrove_leaves"},
    {236, "red_poplar_leaves"},
    {237, "orange_poplar_leaves"},
    {238, "yellow_poplar_leaves"},
    {239, "azalea_leaves"},
    {240, "flowering_azalea_leaves"},
    {241, "sponge"},
    {242, "wet_sponge"},
    {243, "glass"},
    {244, "tinted_glass"},
    {245, "lapis_block"},
    {246, "sandstone"},
    {247, "chiseled_sandstone"},
    {248, "cut_sandstone"},
    {249, "cobweb"},
    {250, "short_grass"},
    {251, "fern"},
    {252, "bush"},
    {253, "red_shrub"},
    {254, "azalea"},
    {255, "flowering_azalea"},
    {256, "dead_bush"},
    {257, "firefly_bush"},
    {258, "short_dry_grass"},
    {259, "tall_dry_grass"},
    {260, "seagrass"},
    {261, "sea_pickle"},
    {262, "white_wool"},
    {263, "orange_wool"},
    {264, "magenta_wool"},
    {265, "light_blue_wool"},
    {266, "yellow_wool"},
    {267, "lime_wool"},
    {268, "pink_wool"},
    {269, "gray_wool"},
    {270, "light_gray_wool"},
    {271, "cyan_wool"},
    {272, "purple_wool"},
    {273, "blue_wool"},
    {274, "brown_wool"},
    {275, "green_wool"},
    {276, "red_wool"},
    {277, "black_wool"},
    {278, "white_wool_stairs"},
    {279, "orange_wool_stairs"},
    {280, "magenta_wool_stairs"},
    {281, "light_blue_wool_stairs"},
    {282, "yellow_wool_stairs"},
    {283, "lime_wool_stairs"},
    {284, "pink_wool_stairs"},
    {285, "gray_wool_stairs"},
    {286, "light_gray_wool_stairs"},
    {287, "cyan_wool_stairs"},
    {288, "purple_wool_stairs"},
    {289, "blue_wool_stairs"},
    {290, "brown_wool_stairs"},
    {291, "green_wool_stairs"},
    {292, "red_wool_stairs"},
    {293, "black_wool_stairs"},
    {294, "white_wool_slab"},
    {295, "orange_wool_slab"},
    {296, "magenta_wool_slab"},
    {297, "light_blue_wool_slab"},
    {298, "yellow_wool_slab"},
    {299, "lime_wool_slab"},
    {300, "pink_wool_slab"},
    {301, "gray_wool_slab"},
    {302, "light_gray_wool_slab"},
    {303, "cyan_wool_slab"},
    {304, "purple_wool_slab"},
    {305, "blue_wool_slab"},
    {306, "brown_wool_slab"},
    {307, "green_wool_slab"},
    {308, "red_wool_slab"},
    {309, "black_wool_slab"},
    {310, "dandelion"},
    {311, "golden_dandelion"},
    {312, "open_eyeblossom"},
    {313, "closed_eyeblossom"},
    {314, "poppy"},
    {315, "blue_orchid"},
    {316, "allium"},
    {317, "azure_bluet"},
    {318, "red_tulip"},
    {319, "orange_tulip"},
    {320, "white_tulip"},
    {321, "pink_tulip"},
    {322, "oxeye_daisy"},
    {323, "cornflower"},
    {324, "lily_of_the_valley"},
    {325, "wither_rose"},
    {326, "torchflower"},
    {327, "pitcher_plant"},
    {328, "spore_blossom"},
    {329, "brown_mushroom"},
    {330, "red_mushroom"},
    {331, "shelf_mushroom"},
    {332, "crimson_fungus"},
    {333, "warped_fungus"},
    {334, "crimson_roots"},
    {335, "warped_roots"},
    {336, "nether_sprouts"},
    {337, "weeping_vines"},
    {338, "twisting_vines"},
    {339, "sugar_cane"},
    {340, "kelp"},
    {341, "pink_petals"},
    {342, "wildflowers"},
    {343, "leaf_litter"},
    {344, "moss_carpet"},
    {345, "moss_block"},
    {346, "pale_moss_carpet"},
    {347, "pale_hanging_moss"},
    {348, "pale_moss_block"},
    {349, "hanging_roots"},
    {350, "big_dripleaf"},
    {351, "small_dripleaf"},
    {352, "bamboo"},
    {353, "oak_slab"},
    {354, "spruce_slab"},
    {355, "birch_slab"},
    {356, "jungle_slab"},
    {357, "acacia_slab"},
    {358, "cherry_slab"},
    {359, "dark_oak_slab"},
    {360, "pale_oak_slab"},
    {361, "mangrove_slab"},
    {362, "poplar_slab"},
    {363, "bamboo_slab"},
    {364, "bamboo_mosaic_slab"},
    {365, "crimson_slab"},
    {366, "warped_slab"},
    {367, "stone_slab"},
    {368, "smooth_stone_slab"},
    {369, "sandstone_slab"},
    {370, "cut_sandstone_slab"},
    {371, "petrified_oak_slab"},
    {372, "cobblestone_slab"},
    {373, "brick_slab"},
    {374, "stone_brick_slab"},
    {375, "mud_brick_slab"},
    {376, "nether_brick_slab"},
    {377, "quartz_slab"},
    {378, "red_sandstone_slab"},
    {379, "cut_red_sandstone_slab"},
    {380, "purpur_slab"},
    {381, "prismarine_slab"},
    {382, "prismarine_brick_slab"},
    {383, "dark_prismarine_slab"},
    {384, "smooth_quartz"},
    {385, "smooth_red_sandstone"},
    {386, "smooth_sandstone"},
    {387, "smooth_stone"},
    {388, "bricks"},
    {389, "acacia_shelf"},
    {390, "bamboo_shelf"},
    {391, "birch_shelf"},
    {392, "cherry_shelf"},
    {393, "crimson_shelf"},
    {394, "dark_oak_shelf"},
    {395, "jungle_shelf"},
    {396, "mangrove_shelf"},
    {397, "poplar_shelf"},
    {398, "oak_shelf"},
    {399, "pale_oak_shelf"},
    {400, "spruce_shelf"},
    {401, "warped_shelf"},
    {402, "bookshelf"},
    {403, "chiseled_bookshelf"},
    {404, "decorated_pot"},
    {405, "mossy_cobblestone"},
    {406, "obsidian"},
    {407, "torch"},
    {408, "end_rod"},
    {409, "chorus_plant"},
    {410, "chorus_flower"},
    {411, "purpur_block"},
    {412, "purpur_pillar"},
    {413, "purpur_stairs"},
    {414, "spawner"},
    {415, "creaking_heart"},
    {416, "chest"},
    {417, "crafting_table"},
    {418, "farmland"},
    {419, "furnace"},
    {420, "ladder"},
    {421, "cobblestone_stairs"},
    {422, "snow"},
    {423, "ice"},
    {424, "snow_block"},
    {425, "snow_bricks"},
    {426, "snow_brick_stairs"},
    {427, "snow_brick_slab"},
    {428, "snow_brick_wall"},
    {429, "cactus"},
    {430, "cactus_flower"},
    {431, "clay"},
    {432, "jukebox"},
    {433, "oak_fence"},
    {434, "spruce_fence"},
    {435, "birch_fence"},
    {436, "jungle_fence"},
    {437, "acacia_fence"},
    {438, "cherry_fence"},
    {439, "dark_oak_fence"},
    {440, "pale_oak_fence"},
    {441, "mangrove_fence"},
    {442, "poplar_fence"},
    {443, "bamboo_fence"},
    {444, "crimson_fence"},
    {445, "warped_fence"},
    {446, "pumpkin"},
    {447, "carved_pumpkin"},
    {448, "jack_o_lantern"},
    {449, "netherrack"},
    {450, "soul_sand"},
    {451, "soul_soil"},
    {452, "basalt"},
    {453, "polished_basalt"},
    {454, "smooth_basalt"},
    {455, "soul_torch"},
    {456, "copper_torch"},
    {457, "glowstone"},
    {458, "infested_stone"},
    {459, "infested_cobblestone"},
    {460, "infested_stone_bricks"},
    {461, "infested_mossy_stone_bricks"},
    {462, "infested_cracked_stone_bricks"},
    {463, "infested_chiseled_stone_bricks"},
    {464, "infested_deepslate"},
    {465, "stone_bricks"},
    {466, "mossy_stone_bricks"},
    {467, "cracked_stone_bricks"},
    {468, "chiseled_stone_bricks"},
    {469, "packed_mud"},
    {470, "mud_bricks"},
    {471, "deepslate_bricks"},
    {472, "cracked_deepslate_bricks"},
    {473, "deepslate_tiles"},
    {474, "cracked_deepslate_tiles"},
    {475, "chiseled_deepslate"},
    {476, "reinforced_deepslate"},
    {477, "brown_mushroom_block"},
    {478, "red_mushroom_block"},
    {479, "mushroom_stem"},
    {480, "iron_bars"},
    {481, "copper_bars"},
    {482, "exposed_copper_bars"},
    {483, "weathered_copper_bars"},
    {484, "oxidized_copper_bars"},
    {485, "waxed_copper_bars"},
    {486, "waxed_exposed_copper_bars"},
    {487, "waxed_weathered_copper_bars"},
    {488, "waxed_oxidized_copper_bars"},
    {489, "iron_chain"},
    {490, "copper_chain"},
    {491, "exposed_copper_chain"},
    {492, "weathered_copper_chain"},
    {493, "oxidized_copper_chain"},
    {494, "waxed_copper_chain"},
    {495, "waxed_exposed_copper_chain"},
    {496, "waxed_weathered_copper_chain"},
    {497, "waxed_oxidized_copper_chain"},
    {498, "glass_pane"},
    {499, "melon"},
    {500, "vine"},
    {501, "glow_lichen"},
    {502, "resin_clump"},
    {503, "resin_block"},
    {504, "resin_bricks"},
    {505, "resin_brick_stairs"},
    {506, "resin_brick_slab"},
    {507, "resin_brick_wall"},
    {508, "chiseled_resin_bricks"},
    {509, "brick_stairs"},
    {510, "stone_brick_stairs"},
    {511, "mud_brick_stairs"},
    {512, "mycelium"},
    {513, "lily_pad"},
    {514, "nether_bricks"},
    {515, "cracked_nether_bricks"},
    {516, "chiseled_nether_bricks"},
    {517, "nether_brick_fence"},
    {518, "nether_brick_stairs"},
    {519, "sculk"},
    {520, "sculk_vein"},
    {521, "sculk_catalyst"},
    {522, "sculk_shrieker"},
    {523, "chiseled_soulshale"},
    {524, "enchanting_table"},
    {525, "end_portal_frame"},
    {526, "end_stone"},
    {527, "end_stone_bricks"},
    {528, "dragon_egg"},
    {529, "sandstone_stairs"},
    {530, "ender_chest"},
    {531, "emerald_block"},
    {532, "oak_stairs"},
    {533, "spruce_stairs"},
    {534, "birch_stairs"},
    {535, "jungle_stairs"},
    {536, "acacia_stairs"},
    {537, "cherry_stairs"},
    {538, "dark_oak_stairs"},
    {539, "pale_oak_stairs"},
    {540, "mangrove_stairs"},
    {541, "poplar_stairs"},
    {542, "bamboo_stairs"},
    {543, "bamboo_mosaic_stairs"},
    {544, "crimson_stairs"},
    {545, "warped_stairs"},
    {546, "command_block"},
    {547, "beacon"},
    {548, "cobblestone_wall"},
    {549, "mossy_cobblestone_wall"},
    {550, "brick_wall"},
    {551, "prismarine_wall"},
    {552, "red_sandstone_wall"},
    {553, "mossy_stone_brick_wall"},
    {554, "granite_wall"},
    {555, "stone_brick_wall"},
    {556, "mud_brick_wall"},
    {557, "nether_brick_wall"},
    {558, "andesite_wall"},
    {559, "red_nether_brick_wall"},
    {560, "sandstone_wall"},
    {561, "end_stone_brick_wall"},
    {562, "diorite_wall"},
    {563, "blackstone_wall"},
    {564, "polished_blackstone_wall"},
    {565, "polished_blackstone_brick_wall"},
    {566, "cobbled_deepslate_wall"},
    {567, "polished_deepslate_wall"},
    {568, "deepslate_brick_wall"},
    {569, "deepslate_tile_wall"},
    {570, "anvil"},
    {571, "chipped_anvil"},
    {572, "damaged_anvil"},
    {573, "chiseled_quartz_block"},
    {574, "quartz_block"},
    {575, "quartz_bricks"},
    {576, "quartz_pillar"},
    {577, "quartz_stairs"},
    {578, "white_terracotta"},
    {579, "orange_terracotta"},
    {580, "magenta_terracotta"},
    {581, "light_blue_terracotta"},
    {582, "yellow_terracotta"},
    {583, "lime_terracotta"},
    {584, "pink_terracotta"},
    {585, "gray_terracotta"},
    {586, "light_gray_terracotta"},
    {587, "cyan_terracotta"},
    {588, "purple_terracotta"},
    {589, "blue_terracotta"},
    {590, "brown_terracotta"},
    {591, "green_terracotta"},
    {592, "red_terracotta"},
    {593, "black_terracotta"},
    {594, "barrier"},
    {595, "light"},
    {596, "hay_block"},
    {597, "white_carpet"},
    {598, "orange_carpet"},
    {599, "magenta_carpet"},
    {600, "light_blue_carpet"},
    {601, "yellow_carpet"},
    {602, "lime_carpet"},
    {603, "pink_carpet"},
    {604, "gray_carpet"},
    {605, "light_gray_carpet"},
    {606, "cyan_carpet"},
    {607, "purple_carpet"},
    {608, "blue_carpet"},
    {609, "brown_carpet"},
    {610, "green_carpet"},
    {611, "red_carpet"},
    {612, "black_carpet"},
    {613, "terracotta"},
    {614, "packed_ice"},
    {615, "packed_ice_bricks"},
    {616, "packed_ice_brick_slab"},
    {617, "packed_ice_brick_stairs"},
    {618, "packed_ice_brick_wall"},
    {619, "chiseled_packed_ice"},
    {620, "dirt_path"},
    {621, "sunflower"},
    {622, "lilac"},
    {623, "rose_bush"},
    {624, "peony"},
    {625, "tall_grass"},
    {626, "large_fern"},
    {627, "white_stained_glass"},
    {628, "orange_stained_glass"},
    {629, "magenta_stained_glass"},
    {630, "light_blue_stained_glass"},
    {631, "yellow_stained_glass"},
    {632, "lime_stained_glass"},
    {633, "pink_stained_glass"},
    {634, "gray_stained_glass"},
    {635, "light_gray_stained_glass"},
    {636, "cyan_stained_glass"},
    {637, "purple_stained_glass"},
    {638, "blue_stained_glass"},
    {639, "brown_stained_glass"},
    {640, "green_stained_glass"},
    {641, "red_stained_glass"},
    {642, "black_stained_glass"},
    {643, "white_stained_glass_pane"},
    {644, "orange_stained_glass_pane"},
    {645, "magenta_stained_glass_pane"},
    {646, "light_blue_stained_glass_pane"},
    {647, "yellow_stained_glass_pane"},
    {648, "lime_stained_glass_pane"},
    {649, "pink_stained_glass_pane"},
    {650, "gray_stained_glass_pane"},
    {651, "light_gray_stained_glass_pane"},
    {652, "cyan_stained_glass_pane"},
    {653, "purple_stained_glass_pane"},
    {654, "blue_stained_glass_pane"},
    {655, "brown_stained_glass_pane"},
    {656, "green_stained_glass_pane"},
    {657, "red_stained_glass_pane"},
    {658, "black_stained_glass_pane"},
    {659, "prismarine"},
    {660, "prismarine_bricks"},
    {661, "dark_prismarine"},
    {662, "prismarine_stairs"},
    {663, "prismarine_brick_stairs"},
    {664, "dark_prismarine_stairs"},
    {665, "sea_lantern"},
    {666, "red_sandstone"},
    {667, "chiseled_red_sandstone"},
    {668, "cut_red_sandstone"},
    {669, "red_sandstone_stairs"},
    {670, "repeating_command_block"},
    {671, "chain_command_block"},
    {672, "magma_block"},
    {673, "nether_wart_block"},
    {674, "warped_wart_block"},
    {675, "red_nether_bricks"},
    {676, "bone_block"},
    {677, "structure_void"},
    {678, "shulker_box"},
    {679, "white_shulker_box"},
    {680, "orange_shulker_box"},
    {681, "magenta_shulker_box"},
    {682, "light_blue_shulker_box"},
    {683, "yellow_shulker_box"},
    {684, "lime_shulker_box"},
    {685, "pink_shulker_box"},
    {686, "gray_shulker_box"},
    {687, "light_gray_shulker_box"},
    {688, "cyan_shulker_box"},
    {689, "purple_shulker_box"},
    {690, "blue_shulker_box"},
    {691, "brown_shulker_box"},
    {692, "green_shulker_box"},
    {693, "red_shulker_box"},
    {694, "black_shulker_box"},
    {695, "white_glazed_terracotta"},
    {696, "orange_glazed_terracotta"},
    {697, "magenta_glazed_terracotta"},
    {698, "light_blue_glazed_terracotta"},
    {699, "yellow_glazed_terracotta"},
    {700, "lime_glazed_terracotta"},
    {701, "pink_glazed_terracotta"},
    {702, "gray_glazed_terracotta"},
    {703, "light_gray_glazed_terracotta"},
    {704, "cyan_glazed_terracotta"},
    {705, "purple_glazed_terracotta"},
    {706, "blue_glazed_terracotta"},
    {707, "brown_glazed_terracotta"},
    {708, "green_glazed_terracotta"},
    {709, "red_glazed_terracotta"},
    {710, "black_glazed_terracotta"},
    {711, "white_concrete"},
    {712, "orange_concrete"},
    {713, "magenta_concrete"},
    {714, "light_blue_concrete"},
    {715, "yellow_concrete"},
    {716, "lime_concrete"},
    {717, "pink_concrete"},
    {718, "gray_concrete"},
    {719, "light_gray_concrete"},
    {720, "cyan_concrete"},
    {721, "purple_concrete"},
    {722, "blue_concrete"},
    {723, "brown_concrete"},
    {724, "green_concrete"},
    {725, "red_concrete"},
    {726, "black_concrete"},
    {727, "white_concrete_stairs"},
    {728, "orange_concrete_stairs"},
    {729, "magenta_concrete_stairs"},
    {730, "light_blue_concrete_stairs"},
    {731, "yellow_concrete_stairs"},
    {732, "lime_concrete_stairs"},
    {733, "pink_concrete_stairs"},
    {734, "gray_concrete_stairs"},
    {735, "light_gray_concrete_stairs"},
    {736, "cyan_concrete_stairs"},
    {737, "purple_concrete_stairs"},
    {738, "blue_concrete_stairs"},
    {739, "brown_concrete_stairs"},
    {740, "green_concrete_stairs"},
    {741, "red_concrete_stairs"},
    {742, "black_concrete_stairs"},
    {743, "white_concrete_slab"},
    {744, "orange_concrete_slab"},
    {745, "magenta_concrete_slab"},
    {746, "light_blue_concrete_slab"},
    {747, "yellow_concrete_slab"},
    {748, "lime_concrete_slab"},
    {749, "pink_concrete_slab"},
    {750, "gray_concrete_slab"},
    {751, "light_gray_concrete_slab"},
    {752, "cyan_concrete_slab"},
    {753, "purple_concrete_slab"},
    {754, "blue_concrete_slab"},
    {755, "brown_concrete_slab"},
    {756, "green_concrete_slab"},
    {757, "red_concrete_slab"},
    {758, "black_concrete_slab"},
    {759, "white_concrete_powder"},
    {760, "orange_concrete_powder"},
    {761, "magenta_concrete_powder"},
    {762, "light_blue_concrete_powder"},
    {763, "yellow_concrete_powder"},
    {764, "lime_concrete_powder"},
    {765, "pink_concrete_powder"},
    {766, "gray_concrete_powder"},
    {767, "light_gray_concrete_powder"},
    {768, "cyan_concrete_powder"},
    {769, "purple_concrete_powder"},
    {770, "blue_concrete_powder"},
    {771, "brown_concrete_powder"},
    {772, "green_concrete_powder"},
    {773, "red_concrete_powder"},
    {774, "black_concrete_powder"},
    {775, "turtle_egg"},
    {776, "sniffer_egg"},
    {777, "dried_ghast"},
    {778, "dead_tube_coral_block"},
    {779, "dead_brain_coral_block"},
    {780, "dead_bubble_coral_block"},
    {781, "dead_fire_coral_block"},
    {782, "dead_horn_coral_block"},
    {783, "tube_coral_block"},
    {784, "brain_coral_block"},
    {785, "bubble_coral_block"},
    {786, "fire_coral_block"},
    {787, "horn_coral_block"},
    {788, "tube_coral"},
    {789, "brain_coral"},
    {790, "bubble_coral"},
    {791, "fire_coral"},
    {792, "horn_coral"},
    {793, "dead_brain_coral"},
    {794, "dead_bubble_coral"},
    {795, "dead_fire_coral"},
    {796, "dead_horn_coral"},
    {797, "dead_tube_coral"},
    {798, "tube_coral_fan"},
    {799, "brain_coral_fan"},
    {800, "bubble_coral_fan"},
    {801, "fire_coral_fan"},
    {802, "horn_coral_fan"},
    {803, "dead_tube_coral_fan"},
    {804, "dead_brain_coral_fan"},
    {805, "dead_bubble_coral_fan"},
    {806, "dead_fire_coral_fan"},
    {807, "dead_horn_coral_fan"},
    {808, "blue_ice"},
    {809, "brittle_ice"},
    {810, "conduit"},
    {811, "polished_granite_stairs"},
    {812, "smooth_red_sandstone_stairs"},
    {813, "mossy_stone_brick_stairs"},
    {814, "polished_diorite_stairs"},
    {815, "mossy_cobblestone_stairs"},
    {816, "end_stone_brick_stairs"},
    {817, "stone_stairs"},
    {818, "smooth_sandstone_stairs"},
    {819, "smooth_quartz_stairs"},
    {820, "granite_stairs"},
    {821, "andesite_stairs"},
    {822, "red_nether_brick_stairs"},
    {823, "polished_andesite_stairs"},
    {824, "diorite_stairs"},
    {825, "cobbled_deepslate_stairs"},
    {826, "polished_deepslate_stairs"},
    {827, "deepslate_brick_stairs"},
    {828, "deepslate_tile_stairs"},
    {829, "polished_granite_slab"},
    {830, "smooth_red_sandstone_slab"},
    {831, "mossy_stone_brick_slab"},
    {832, "polished_diorite_slab"},
    {833, "mossy_cobblestone_slab"},
    {834, "end_stone_brick_slab"},
    {835, "smooth_sandstone_slab"},
    {836, "smooth_quartz_slab"},
    {837, "granite_slab"},
    {838, "andesite_slab"},
    {839, "red_nether_brick_slab"},
    {840, "polished_andesite_slab"},
    {841, "diorite_slab"},
    {842, "cobbled_deepslate_slab"},
    {843, "polished_deepslate_slab"},
    {844, "deepslate_brick_slab"},
    {845, "deepslate_tile_slab"},
    {846, "scaffolding"},
    {847, "redstone"},
    {848, "redstone_torch"},
    {849, "redstone_block"},
    {850, "repeater"},
    {851, "comparator"},
    {852, "piston"},
    {853, "sticky_piston"},
    {854, "slime_block"},
    {855, "honey_block"},
    {856, "observer"},
    {857, "hopper"},
    {858, "dispenser"},
    {859, "dropper"},
    {860, "lectern"},
    {861, "target"},
    {862, "lever"},
    {863, "lightning_rod"},
    {864, "exposed_lightning_rod"},
    {865, "weathered_lightning_rod"},
    {866, "oxidized_lightning_rod"},
    {867, "waxed_lightning_rod"},
    {868, "waxed_exposed_lightning_rod"},
    {869, "waxed_weathered_lightning_rod"},
    {870, "waxed_oxidized_lightning_rod"},
    {871, "daylight_detector"},
    {872, "sculk_sensor"},
    {873, "calibrated_sculk_sensor"},
    {874, "tripwire_hook"},
    {875, "trapped_chest"},
    {876, "tnt"},
    {877, "redstone_lamp"},
    {878, "note_block"},
    {879, "stone_button"},
    {880, "polished_blackstone_button"},
    {881, "oak_button"},
    {882, "spruce_button"},
    {883, "birch_button"},
    {884, "jungle_button"},
    {885, "acacia_button"},
    {886, "cherry_button"},
    {887, "dark_oak_button"},
    {888, "pale_oak_button"},
    {889, "mangrove_button"},
    {890, "poplar_button"},
    {891, "bamboo_button"},
    {892, "crimson_button"},
    {893, "warped_button"},
    {894, "stone_pressure_plate"},
    {895, "polished_blackstone_pressure_plate"},
    {896, "light_weighted_pressure_plate"},
    {897, "heavy_weighted_pressure_plate"},
    {898, "oak_pressure_plate"},
    {899, "spruce_pressure_plate"},
    {900, "birch_pressure_plate"},
    {901, "jungle_pressure_plate"},
    {902, "acacia_pressure_plate"},
    {903, "cherry_pressure_plate"},
    {904, "dark_oak_pressure_plate"},
    {905, "pale_oak_pressure_plate"},
    {906, "mangrove_pressure_plate"},
    {907, "poplar_pressure_plate"},
    {908, "bamboo_pressure_plate"},
    {909, "crimson_pressure_plate"},
    {910, "warped_pressure_plate"},
    {911, "iron_door"},
    {912, "oak_door"},
    {913, "spruce_door"},
    {914, "birch_door"},
    {915, "jungle_door"},
    {916, "acacia_door"},
    {917, "cherry_door"},
    {918, "dark_oak_door"},
    {919, "pale_oak_door"},
    {920, "mangrove_door"},
    {921, "poplar_door"},
    {922, "bamboo_door"},
    {923, "crimson_door"},
    {924, "warped_door"},
    {925, "copper_door"},
    {926, "exposed_copper_door"},
    {927, "weathered_copper_door"},
    {928, "oxidized_copper_door"},
    {929, "waxed_copper_door"},
    {930, "waxed_exposed_copper_door"},
    {931, "waxed_weathered_copper_door"},
    {932, "waxed_oxidized_copper_door"},
    {933, "iron_trapdoor"},
    {934, "oak_trapdoor"},
    {935, "spruce_trapdoor"},
    {936, "birch_trapdoor"},
    {937, "jungle_trapdoor"},
    {938, "acacia_trapdoor"},
    {939, "cherry_trapdoor"},
    {940, "dark_oak_trapdoor"},
    {941, "pale_oak_trapdoor"},
    {942, "mangrove_trapdoor"},
    {943, "poplar_trapdoor"},
    {944, "bamboo_trapdoor"},
    {945, "crimson_trapdoor"},
    {946, "warped_trapdoor"},
    {947, "copper_trapdoor"},
    {948, "exposed_copper_trapdoor"},
    {949, "weathered_copper_trapdoor"},
    {950, "oxidized_copper_trapdoor"},
    {951, "waxed_copper_trapdoor"},
    {952, "waxed_exposed_copper_trapdoor"},
    {953, "waxed_weathered_copper_trapdoor"},
    {954, "waxed_oxidized_copper_trapdoor"},
    {955, "oak_fence_gate"},
    {956, "spruce_fence_gate"},
    {957, "birch_fence_gate"},
    {958, "jungle_fence_gate"},
    {959, "acacia_fence_gate"},
    {960, "cherry_fence_gate"},
    {961, "dark_oak_fence_gate"},
    {962, "pale_oak_fence_gate"},
    {963, "mangrove_fence_gate"},
    {964, "poplar_fence_gate"},
    {965, "bamboo_fence_gate"},
    {966, "crimson_fence_gate"},
    {967, "warped_fence_gate"},
    {968, "powered_rail"},
    {969, "detector_rail"},
    {970, "rail"},
    {971, "activator_rail"},
    {972, "saddle"},
    {973, "white_harness"},
    {974, "orange_harness"},
    {975, "magenta_harness"},
    {976, "light_blue_harness"},
    {977, "yellow_harness"},
    {978, "lime_harness"},
    {979, "pink_harness"},
    {980, "gray_harness"},
    {981, "light_gray_harness"},
    {982, "cyan_harness"},
    {983, "purple_harness"},
    {984, "blue_harness"},
    {985, "brown_harness"},
    {986, "green_harness"},
    {987, "red_harness"},
    {988, "black_harness"},
    {989, "minecart"},
    {990, "chest_minecart"},
    {991, "furnace_minecart"},
    {992, "tnt_minecart"},
    {993, "hopper_minecart"},
    {994, "carrot_on_a_stick"},
    {995, "warped_fungus_on_a_stick"},
    {996, "phantom_membrane"},
    {997, "elytra"},
    {998, "oak_boat"},
    {999, "oak_chest_boat"},
    {1000, "spruce_boat"},
    {1001, "spruce_chest_boat"},
    {1002, "birch_boat"},
    {1003, "birch_chest_boat"},
    {1004, "jungle_boat"},
    {1005, "jungle_chest_boat"},
    {1006, "acacia_boat"},
    {1007, "acacia_chest_boat"},
    {1008, "cherry_boat"},
    {1009, "cherry_chest_boat"},
    {1010, "dark_oak_boat"},
    {1011, "dark_oak_chest_boat"},
    {1012, "pale_oak_boat"},
    {1013, "pale_oak_chest_boat"},
    {1014, "mangrove_boat"},
    {1015, "mangrove_chest_boat"},
    {1016, "poplar_boat"},
    {1017, "poplar_chest_boat"},
    {1018, "bamboo_raft"},
    {1019, "bamboo_chest_raft"},
    {1020, "structure_block"},
    {1021, "jigsaw"},
    {1022, "test_block"},
    {1023, "test_instance_block"},
    {1024, "turtle_helmet"},
    {1025, "turtle_scute"},
    {1026, "armadillo_scute"},
    {1027, "wolf_armor"},
    {1028, "flint_and_steel"},
    {1029, "bowl"},
    {1030, "apple"},
    {1031, "bow"},
    {1032, "arrow"},
    {1033, "coal"},
    {1034, "charcoal"},
    {1035, "diamond"},
    {1036, "emerald"},
    {1037, "lapis_lazuli"},
    {1038, "quartz"},
    {1039, "amethyst_shard"},
    {1040, "raw_iron"},
    {1041, "iron_ingot"},
    {1042, "raw_copper"},
    {1043, "copper_ingot"},
    {1044, "raw_gold"},
    {1045, "gold_ingot"},
    {1046, "netherite_ingot"},
    {1047, "netherite_scrap"},
    {1048, "wooden_sword"},
    {1049, "wooden_shovel"},
    {1050, "wooden_pickaxe"},
    {1051, "wooden_axe"},
    {1052, "wooden_hoe"},
    {1053, "copper_sword"},
    {1054, "copper_shovel"},
    {1055, "copper_pickaxe"},
    {1056, "copper_axe"},
    {1057, "copper_hoe"},
    {1058, "stone_sword"},
    {1059, "stone_shovel"},
    {1060, "stone_pickaxe"},
    {1061, "stone_axe"},
    {1062, "stone_hoe"},
    {1063, "golden_sword"},
    {1064, "golden_shovel"},
    {1065, "golden_pickaxe"},
    {1066, "golden_axe"},
    {1067, "golden_hoe"},
    {1068, "iron_sword"},
    {1069, "iron_shovel"},
    {1070, "iron_pickaxe"},
    {1071, "iron_axe"},
    {1072, "iron_hoe"},
    {1073, "diamond_sword"},
    {1074, "diamond_shovel"},
    {1075, "diamond_pickaxe"},
    {1076, "diamond_axe"},
    {1077, "diamond_hoe"},
    {1078, "netherite_sword"},
    {1079, "netherite_shovel"},
    {1080, "netherite_pickaxe"},
    {1081, "netherite_axe"},
    {1082, "netherite_hoe"},
    {1083, "stick"},
    {1084, "mushroom_stew"},
    {1085, "string"},
    {1086, "feather"},
    {1087, "gunpowder"},
    {1088, "wheat_seeds"},
    {1089, "wheat"},
    {1090, "bread"},
    {1091, "leather_helmet"},
    {1092, "leather_chestplate"},
    {1093, "leather_leggings"},
    {1094, "leather_boots"},
    {1095, "copper_helmet"},
    {1096, "copper_chestplate"},
    {1097, "copper_leggings"},
    {1098, "copper_boots"},
    {1099, "chainmail_helmet"},
    {1100, "chainmail_chestplate"},
    {1101, "chainmail_leggings"},
    {1102, "chainmail_boots"},
    {1103, "iron_helmet"},
    {1104, "iron_chestplate"},
    {1105, "iron_leggings"},
    {1106, "iron_boots"},
    {1107, "diamond_helmet"},
    {1108, "diamond_chestplate"},
    {1109, "diamond_leggings"},
    {1110, "diamond_boots"},
    {1111, "golden_helmet"},
    {1112, "golden_chestplate"},
    {1113, "golden_leggings"},
    {1114, "golden_boots"},
    {1115, "netherite_helmet"},
    {1116, "netherite_chestplate"},
    {1117, "netherite_leggings"},
    {1118, "netherite_boots"},
    {1119, "flint"},
    {1120, "porkchop"},
    {1121, "cooked_porkchop"},
    {1122, "painting"},
    {1123, "golden_apple"},
    {1124, "enchanted_golden_apple"},
    {1125, "oak_sign"},
    {1126, "spruce_sign"},
    {1127, "birch_sign"},
    {1128, "jungle_sign"},
    {1129, "acacia_sign"},
    {1130, "cherry_sign"},
    {1131, "dark_oak_sign"},
    {1132, "pale_oak_sign"},
    {1133, "mangrove_sign"},
    {1134, "poplar_sign"},
    {1135, "bamboo_sign"},
    {1136, "crimson_sign"},
    {1137, "warped_sign"},
    {1138, "oak_hanging_sign"},
    {1139, "spruce_hanging_sign"},
    {1140, "birch_hanging_sign"},
    {1141, "jungle_hanging_sign"},
    {1142, "acacia_hanging_sign"},
    {1143, "cherry_hanging_sign"},
    {1144, "dark_oak_hanging_sign"},
    {1145, "pale_oak_hanging_sign"},
    {1146, "mangrove_hanging_sign"},
    {1147, "poplar_hanging_sign"},
    {1148, "bamboo_hanging_sign"},
    {1149, "crimson_hanging_sign"},
    {1150, "warped_hanging_sign"},
    {1151, "bucket"},
    {1152, "water_bucket"},
    {1153, "lava_bucket"},
    {1154, "powder_snow_bucket"},
    {1155, "snowball"},
    {1156, "ice_ball"},
    {1157, "leather"},
    {1158, "milk_bucket"},
    {1159, "pufferfish_bucket"},
    {1160, "salmon_bucket"},
    {1161, "cod_bucket"},
    {1162, "tropical_fish_bucket"},
    {1163, "axolotl_bucket"},
    {1164, "sulfur_cube_bucket"},
    {1165, "tadpole_bucket"},
    {1166, "brick"},
    {1167, "clay_ball"},
    {1168, "dried_kelp_block"},
    {1169, "paper"},
    {1170, "book"},
    {1171, "slime_ball"},
    {1172, "egg"},
    {1173, "blue_egg"},
    {1174, "brown_egg"},
    {1175, "compass"},
    {1176, "recovery_compass"},
    {1177, "bundle"},
    {1178, "white_bundle"},
    {1179, "orange_bundle"},
    {1180, "magenta_bundle"},
    {1181, "light_blue_bundle"},
    {1182, "yellow_bundle"},
    {1183, "lime_bundle"},
    {1184, "pink_bundle"},
    {1185, "gray_bundle"},
    {1186, "light_gray_bundle"},
    {1187, "cyan_bundle"},
    {1188, "purple_bundle"},
    {1189, "blue_bundle"},
    {1190, "brown_bundle"},
    {1191, "green_bundle"},
    {1192, "red_bundle"},
    {1193, "black_bundle"},
    {1194, "white_cushion"},
    {1195, "orange_cushion"},
    {1196, "magenta_cushion"},
    {1197, "light_blue_cushion"},
    {1198, "yellow_cushion"},
    {1199, "lime_cushion"},
    {1200, "pink_cushion"},
    {1201, "gray_cushion"},
    {1202, "light_gray_cushion"},
    {1203, "cyan_cushion"},
    {1204, "purple_cushion"},
    {1205, "blue_cushion"},
    {1206, "brown_cushion"},
    {1207, "green_cushion"},
    {1208, "red_cushion"},
    {1209, "black_cushion"},
    {1210, "fishing_rod"},
    {1211, "clock"},
    {1212, "spyglass"},
    {1213, "glowstone_dust"},
    {1214, "cod"},
    {1215, "salmon"},
    {1216, "tropical_fish"},
    {1217, "pufferfish"},
    {1218, "cooked_cod"},
    {1219, "cooked_salmon"},
    {1220, "ink_sac"},
    {1221, "glow_ink_sac"},
    {1222, "cocoa_beans"},
    {1223, "white_dye"},
    {1224, "orange_dye"},
    {1225, "magenta_dye"},
    {1226, "light_blue_dye"},
    {1227, "yellow_dye"},
    {1228, "lime_dye"},
    {1229, "pink_dye"},
    {1230, "gray_dye"},
    {1231, "light_gray_dye"},
    {1232, "cyan_dye"},
    {1233, "purple_dye"},
    {1234, "blue_dye"},
    {1235, "brown_dye"},
    {1236, "green_dye"},
    {1237, "red_dye"},
    {1238, "black_dye"},
    {1239, "bone_meal"},
    {1240, "bone"},
    {1241, "sugar"},
    {1242, "cake"},
    {1243, "white_bed"},
    {1244, "orange_bed"},
    {1245, "magenta_bed"},
    {1246, "light_blue_bed"},
    {1247, "yellow_bed"},
    {1248, "lime_bed"},
    {1249, "pink_bed"},
    {1250, "gray_bed"},
    {1251, "light_gray_bed"},
    {1252, "cyan_bed"},
    {1253, "purple_bed"},
    {1254, "blue_bed"},
    {1255, "brown_bed"},
    {1256, "green_bed"},
    {1257, "red_bed"},
    {1258, "black_bed"},
    {1259, "straw_bed"},
    {1260, "cookie"},
    {1261, "crafter"},
    {1262, "filled_map"},
    {1263, "ocean_monument_map"},
    {1264, "woodland_mansion_map"},
    {1265, "buried_trial_chambers_map"},
    {1266, "jungle_pyramid_map"},
    {1267, "swamp_hut_map"},
    {1268, "desert_village_map"},
    {1269, "plains_village_map"},
    {1270, "savanna_village_map"},
    {1271, "snowy_village_map"},
    {1272, "taiga_village_map"},
    {1273, "buried_treasure_map"},
    {1274, "buried_ancient_city_map"},
    {1275, "buried_mineshaft_map"},
    {1276, "desert_pyramid_map"},
    {1277, "abandoned_camp_map"},
    {1278, "warm_ocean_ruins_map"},
    {1279, "shears"},
    {1280, "melon_slice"},
    {1281, "dried_kelp"},
    {1282, "pumpkin_seeds"},
    {1283, "melon_seeds"},
    {1284, "beef"},
    {1285, "cooked_beef"},
    {1286, "chicken"},
    {1287, "cooked_chicken"},
    {1288, "rotten_flesh"},
    {1289, "ender_pearl"},
    {1290, "blaze_rod"},
    {1291, "ghast_tear"},
    {1292, "gold_nugget"},
    {1293, "nether_wart"},
    {1294, "glass_bottle"},
    {1295, "potion"},
    {1296, "spider_eye"},
    {1297, "fermented_spider_eye"},
    {1298, "blaze_powder"},
    {1299, "magma_cream"},
    {1300, "brewing_stand"},
    {1301, "cauldron"},
    {1302, "ender_eye"},
    {1303, "glistering_melon_slice"},
    {1304, "chicken_spawn_egg"},
    {1305, "cow_spawn_egg"},
    {1306, "pig_spawn_egg"},
    {1307, "sheep_spawn_egg"},
    {1308, "camel_spawn_egg"},
    {1309, "donkey_spawn_egg"},
    {1310, "horse_spawn_egg"},
    {1311, "mule_spawn_egg"},
    {1312, "cat_spawn_egg"},
    {1313, "parrot_spawn_egg"},
    {1314, "wolf_spawn_egg"},
    {1315, "armadillo_spawn_egg"},
    {1316, "bat_spawn_egg"},
    {1317, "bee_spawn_egg"},
    {1318, "fox_spawn_egg"},
    {1319, "goat_spawn_egg"},
    {1320, "llama_spawn_egg"},
    {1321, "ocelot_spawn_egg"},
    {1322, "panda_spawn_egg"},
    {1323, "polar_bear_spawn_egg"},
    {1324, "rabbit_spawn_egg"},
    {1325, "axolotl_spawn_egg"},
    {1326, "cod_spawn_egg"},
    {1327, "dolphin_spawn_egg"},
    {1328, "frog_spawn_egg"},
    {1329, "glow_squid_spawn_egg"},
    {1330, "nautilus_spawn_egg"},
    {1331, "pufferfish_spawn_egg"},
    {1332, "salmon_spawn_egg"},
    {1333, "squid_spawn_egg"},
    {1334, "tadpole_spawn_egg"},
    {1335, "tropical_fish_spawn_egg"},
    {1336, "turtle_spawn_egg"},
    {1337, "allay_spawn_egg"},
    {1338, "mooshroom_spawn_egg"},
    {1339, "sniffer_spawn_egg"},
    {1340, "sulfur_cube_spawn_egg"},
    {1341, "copper_golem_spawn_egg"},
    {1342, "iron_golem_spawn_egg"},
    {1343, "snow_golem_spawn_egg"},
    {1344, "trader_llama_spawn_egg"},
    {1345, "villager_spawn_egg"},
    {1346, "wandering_trader_spawn_egg"},
    {1347, "bogged_spawn_egg"},
    {1348, "camel_husk_spawn_egg"},
    {1349, "drowned_spawn_egg"},
    {1350, "frostbite_spawn_egg"},
    {1351, "husk_spawn_egg"},
    {1352, "parched_spawn_egg"},
    {1353, "skeleton_spawn_egg"},
    {1354, "skeleton_horse_spawn_egg"},
    {1355, "stray_spawn_egg"},
    {1356, "wither_spawn_egg"},
    {1357, "wither_skeleton_spawn_egg"},
    {1358, "zombie_spawn_egg"},
    {1359, "zombie_horse_spawn_egg"},
    {1360, "zombie_nautilus_spawn_egg"},
    {1361, "zombie_villager_spawn_egg"},
    {1362, "cave_spider_spawn_egg"},
    {1363, "spider_spawn_egg"},
    {1364, "breeze_spawn_egg"},
    {1365, "creaking_spawn_egg"},
    {1366, "creeper_spawn_egg"},
    {1367, "elder_guardian_spawn_egg"},
    {1368, "guardian_spawn_egg"},
    {1369, "phantom_spawn_egg"},
    {1370, "silverfish_spawn_egg"},
    {1371, "slime_spawn_egg"},
    {1372, "warden_spawn_egg"},
    {1373, "witch_spawn_egg"},
    {1374, "evoker_spawn_egg"},
    {1375, "pillager_spawn_egg"},
    {1376, "ravager_spawn_egg"},
    {1377, "vindicator_spawn_egg"},
    {1378, "vex_spawn_egg"},
    {1379, "blaze_spawn_egg"},
    {1380, "ghast_spawn_egg"},
    {1381, "happy_ghast_spawn_egg"},
    {1382, "hoglin_spawn_egg"},
    {1383, "magma_cube_spawn_egg"},
    {1384, "piglin_spawn_egg"},
    {1385, "piglin_brute_spawn_egg"},
    {1386, "strider_spawn_egg"},
    {1387, "zoglin_spawn_egg"},
    {1388, "zombified_piglin_spawn_egg"},
    {1389, "ender_dragon_spawn_egg"},
    {1390, "enderman_spawn_egg"},
    {1391, "endermite_spawn_egg"},
    {1392, "shulker_spawn_egg"},
    {1393, "experience_bottle"},
    {1394, "fire_charge"},
    {1395, "wind_charge"},
    {1396, "writable_book"},
    {1397, "written_book"},
    {1398, "breeze_rod"},
    {1399, "mace"},
    {1400, "item_frame"},
    {1401, "glow_item_frame"},
    {1402, "flower_pot"},
    {1403, "carrot"},
    {1404, "potato"},
    {1405, "baked_potato"},
    {1406, "poisonous_potato"},
    {1407, "map"},
    {1408, "golden_carrot"},
    {1409, "skeleton_skull"},
    {1410, "wither_skeleton_skull"},
    {1411, "player_head"},
    {1412, "zombie_head"},
    {1413, "creeper_head"},
    {1414, "dragon_head"},
    {1415, "piglin_head"},
    {1416, "nether_star"},
    {1417, "pumpkin_pie"},
    {1418, "firework_rocket"},
    {1419, "firework_star"},
    {1420, "enchanted_book"},
    {1421, "nether_brick"},
    {1422, "resin_brick"},
    {1423, "prismarine_shard"},
    {1424, "prismarine_crystals"},
    {1425, "rabbit"},
    {1426, "cooked_rabbit"},
    {1427, "rabbit_stew"},
    {1428, "rabbit_foot"},
    {1429, "rabbit_hide"},
    {1430, "armor_stand"},
    {1431, "copper_horse_armor"},
    {1432, "iron_horse_armor"},
    {1433, "golden_horse_armor"},
    {1434, "diamond_horse_armor"},
    {1435, "netherite_horse_armor"},
    {1436, "leather_horse_armor"},
    {1437, "lead"},
    {1438, "name_tag"},
    {1439, "command_block_minecart"},
    {1440, "mutton"},
    {1441, "cooked_mutton"},
    {1442, "white_banner"},
    {1443, "orange_banner"},
    {1444, "magenta_banner"},
    {1445, "light_blue_banner"},
    {1446, "yellow_banner"},
    {1447, "lime_banner"},
    {1448, "pink_banner"},
    {1449, "gray_banner"},
    {1450, "light_gray_banner"},
    {1451, "cyan_banner"},
    {1452, "purple_banner"},
    {1453, "blue_banner"},
    {1454, "brown_banner"},
    {1455, "green_banner"},
    {1456, "red_banner"},
    {1457, "black_banner"},
    {1458, "end_crystal"},
    {1459, "chorus_fruit"},
    {1460, "popped_chorus_fruit"},
    {1461, "torchflower_seeds"},
    {1462, "pitcher_pod"},
    {1463, "beetroot"},
    {1464, "beetroot_seeds"},
    {1465, "beetroot_soup"},
    {1466, "dragon_breath"},
    {1467, "splash_potion"},
    {1468, "spectral_arrow"},
    {1469, "tipped_arrow"},
    {1470, "lingering_potion"},
    {1471, "shield"},
    {1472, "wooden_spear"},
    {1473, "stone_spear"},
    {1474, "copper_spear"},
    {1475, "iron_spear"},
    {1476, "golden_spear"},
    {1477, "diamond_spear"},
    {1478, "netherite_spear"},
    {1479, "totem_of_undying"},
    {1480, "shulker_shell"},
    {1481, "iron_nugget"},
    {1482, "copper_nugget"},
    {1483, "knowledge_book"},
    {1484, "debug_stick"},
    {1485, "music_disc_13"},
    {1486, "music_disc_cat"},
    {1487, "music_disc_blocks"},
    {1488, "music_disc_bounce"},
    {1489, "music_disc_chirp"},
    {1490, "music_disc_creator"},
    {1491, "music_disc_creator_music_box"},
    {1492, "music_disc_far"},
    {1493, "music_disc_flurry"},
    {1494, "music_disc_lava_chicken"},
    {1495, "music_disc_mall"},
    {1496, "music_disc_mellohi"},
    {1497, "music_disc_stal"},
    {1498, "music_disc_strad"},
    {1499, "music_disc_ward"},
    {1500, "music_disc_11"},
    {1501, "music_disc_wait"},
    {1502, "music_disc_otherside"},
    {1503, "music_disc_relic"},
    {1504, "music_disc_5"},
    {1505, "music_disc_pigstep"},
    {1506, "music_disc_precipice"},
    {1507, "music_disc_tears"},
    {1508, "disc_fragment_5"},
    {1509, "trident"},
    {1510, "nautilus_shell"},
    {1511, "iron_nautilus_armor"},
    {1512, "golden_nautilus_armor"},
    {1513, "diamond_nautilus_armor"},
    {1514, "netherite_nautilus_armor"},
    {1515, "copper_nautilus_armor"},
    {1516, "heart_of_the_sea"},
    {1517, "crossbow"},
    {1518, "suspicious_stew"},
    {1519, "loom"},
    {1520, "flower_banner_pattern"},
    {1521, "creeper_banner_pattern"},
    {1522, "skull_banner_pattern"},
    {1523, "mojang_banner_pattern"},
    {1524, "globe_banner_pattern"},
    {1525, "piglin_banner_pattern"},
    {1526, "flow_banner_pattern"},
    {1527, "guster_banner_pattern"},
    {1528, "field_masoned_banner_pattern"},
    {1529, "bordure_indented_banner_pattern"},
    {1530, "goat_horn"},
    {1531, "composter"},
    {1532, "barrel"},
    {1533, "smoker"},
    {1534, "blast_furnace"},
    {1535, "cartography_table"},
    {1536, "fletching_table"},
    {1537, "grindstone"},
    {1538, "smithing_table"},
    {1539, "stonecutter"},
    {1540, "bell"},
    {1541, "lantern"},
    {1542, "soul_lantern"},
    {1543, "copper_lantern"},
    {1544, "exposed_copper_lantern"},
    {1545, "weathered_copper_lantern"},
    {1546, "oxidized_copper_lantern"},
    {1547, "waxed_copper_lantern"},
    {1548, "waxed_exposed_copper_lantern"},
    {1549, "waxed_weathered_copper_lantern"},
    {1550, "waxed_oxidized_copper_lantern"},
    {1551, "sweet_berries"},
    {1552, "glow_berries"},
    {1553, "campfire"},
    {1554, "soul_campfire"},
    {1555, "shroomlight"},
    {1556, "honeycomb"},
    {1557, "bee_nest"},
    {1558, "beehive"},
    {1559, "honey_bottle"},
    {1560, "honeycomb_block"},
    {1561, "lodestone"},
    {1562, "crying_obsidian"},
    {1563, "blackstone"},
    {1564, "blackstone_slab"},
    {1565, "blackstone_stairs"},
    {1566, "gilded_blackstone"},
    {1567, "polished_blackstone"},
    {1568, "polished_blackstone_slab"},
    {1569, "polished_blackstone_stairs"},
    {1570, "chiseled_polished_blackstone"},
    {1571, "polished_blackstone_bricks"},
    {1572, "polished_blackstone_brick_slab"},
    {1573, "polished_blackstone_brick_stairs"},
    {1574, "cracked_polished_blackstone_bricks"},
    {1575, "respawn_anchor"},
    {1576, "candle"},
    {1577, "white_candle"},
    {1578, "orange_candle"},
    {1579, "magenta_candle"},
    {1580, "light_blue_candle"},
    {1581, "yellow_candle"},
    {1582, "lime_candle"},
    {1583, "pink_candle"},
    {1584, "gray_candle"},
    {1585, "light_gray_candle"},
    {1586, "cyan_candle"},
    {1587, "purple_candle"},
    {1588, "blue_candle"},
    {1589, "brown_candle"},
    {1590, "green_candle"},
    {1591, "red_candle"},
    {1592, "black_candle"},
    {1593, "small_amethyst_bud"},
    {1594, "medium_amethyst_bud"},
    {1595, "large_amethyst_bud"},
    {1596, "amethyst_cluster"},
    {1597, "ice_crystal"},
    {1598, "icicle"},
    {1599, "pointed_dripstone"},
    {1600, "sulfur_spike"},
    {1601, "ochre_froglight"},
    {1602, "verdant_froglight"},
    {1603, "pearlescent_froglight"},
    {1604, "frogspawn"},
    {1605, "echo_shard"},
    {1606, "brush"},
    {1607, "netherite_upgrade_smithing_template"},
    {1608, "sentry_armor_trim_smithing_template"},
    {1609, "dune_armor_trim_smithing_template"},
    {1610, "coast_armor_trim_smithing_template"},
    {1611, "wild_armor_trim_smithing_template"},
    {1612, "ward_armor_trim_smithing_template"},
    {1613, "eye_armor_trim_smithing_template"},
    {1614, "vex_armor_trim_smithing_template"},
    {1615, "tide_armor_trim_smithing_template"},
    {1616, "snout_armor_trim_smithing_template"},
    {1617, "rib_armor_trim_smithing_template"},
    {1618, "spire_armor_trim_smithing_template"},
    {1619, "wayfinder_armor_trim_smithing_template"},
    {1620, "shaper_armor_trim_smithing_template"},
    {1621, "silence_armor_trim_smithing_template"},
    {1622, "raiser_armor_trim_smithing_template"},
    {1623, "host_armor_trim_smithing_template"},
    {1624, "flow_armor_trim_smithing_template"},
    {1625, "bolt_armor_trim_smithing_template"},
    {1626, "angler_pottery_sherd"},
    {1627, "archer_pottery_sherd"},
    {1628, "arms_up_pottery_sherd"},
    {1629, "blade_pottery_sherd"},
    {1630, "brewer_pottery_sherd"},
    {1631, "burn_pottery_sherd"},
    {1632, "danger_pottery_sherd"},
    {1633, "explorer_pottery_sherd"},
    {1634, "flow_pottery_sherd"},
    {1635, "friend_pottery_sherd"},
    {1636, "guster_pottery_sherd"},
    {1637, "heart_pottery_sherd"},
    {1638, "heartbreak_pottery_sherd"},
    {1639, "howl_pottery_sherd"},
    {1640, "miner_pottery_sherd"},
    {1641, "mourner_pottery_sherd"},
    {1642, "plenty_pottery_sherd"},
    {1643, "prize_pottery_sherd"},
    {1644, "scrape_pottery_sherd"},
    {1645, "sheaf_pottery_sherd"},
    {1646, "shelter_pottery_sherd"},
    {1647, "skull_pottery_sherd"},
    {1648, "snort_pottery_sherd"},
    {1649, "copper_grate"},
    {1650, "exposed_copper_grate"},
    {1651, "weathered_copper_grate"},
    {1652, "oxidized_copper_grate"},
    {1653, "waxed_copper_grate"},
    {1654, "waxed_exposed_copper_grate"},
    {1655, "waxed_weathered_copper_grate"},
    {1656, "waxed_oxidized_copper_grate"},
    {1657, "copper_bulb"},
    {1658, "exposed_copper_bulb"},
    {1659, "weathered_copper_bulb"},
    {1660, "oxidized_copper_bulb"},
    {1661, "waxed_copper_bulb"},
    {1662, "waxed_exposed_copper_bulb"},
    {1663, "waxed_weathered_copper_bulb"},
    {1664, "waxed_oxidized_copper_bulb"},
    {1665, "copper_chest"},
    {1666, "exposed_copper_chest"},
    {1667, "weathered_copper_chest"},
    {1668, "oxidized_copper_chest"},
    {1669, "waxed_copper_chest"},
    {1670, "waxed_exposed_copper_chest"},
    {1671, "waxed_weathered_copper_chest"},
    {1672, "waxed_oxidized_copper_chest"},
    {1673, "copper_golem_statue"},
    {1674, "exposed_copper_golem_statue"},
    {1675, "weathered_copper_golem_statue"},
    {1676, "oxidized_copper_golem_statue"},
    {1677, "waxed_copper_golem_statue"},
    {1678, "waxed_exposed_copper_golem_statue"},
    {1679, "waxed_weathered_copper_golem_statue"},
    {1680, "waxed_oxidized_copper_golem_statue"},
    {1681, "trial_spawner"},
    {1682, "trial_key"},
    {1683, "ominous_trial_key"},
    {1684, "vault"},
    {1685, "ominous_bottle"},
}};

constexpr std::array<std::pair<std::int32_t, std::string_view>, 163> kEntityTypeIdsTable = {{
    {0, "acacia_boat"},
    {1, "acacia_chest_boat"},
    {2, "allay"},
    {3, "area_effect_cloud"},
    {4, "armadillo"},
    {5, "armor_stand"},
    {6, "arrow"},
    {7, "axolotl"},
    {8, "bamboo_chest_raft"},
    {9, "bamboo_raft"},
    {10, "bat"},
    {11, "bee"},
    {12, "birch_boat"},
    {13, "birch_chest_boat"},
    {14, "blaze"},
    {15, "block_display"},
    {16, "bogged"},
    {17, "breeze"},
    {18, "breeze_wind_charge"},
    {19, "camel"},
    {20, "camel_husk"},
    {21, "cat"},
    {22, "cave_spider"},
    {23, "cherry_boat"},
    {24, "cherry_chest_boat"},
    {25, "chest_minecart"},
    {26, "chicken"},
    {27, "cod"},
    {28, "copper_golem"},
    {29, "command_block_minecart"},
    {30, "cow"},
    {31, "creaking"},
    {32, "creeper"},
    {33, "cushion"},
    {34, "dark_oak_boat"},
    {35, "dark_oak_chest_boat"},
    {36, "dolphin"},
    {37, "donkey"},
    {38, "dragon_fireball"},
    {39, "drowned"},
    {40, "egg"},
    {41, "elder_guardian"},
    {42, "enderman"},
    {43, "endermite"},
    {44, "ender_dragon"},
    {45, "ender_pearl"},
    {46, "end_crystal"},
    {47, "evoker"},
    {48, "evoker_fangs"},
    {49, "experience_bottle"},
    {50, "experience_orb"},
    {51, "eye_of_ender"},
    {52, "falling_block"},
    {53, "fireball"},
    {54, "firework_rocket"},
    {55, "fox"},
    {56, "frog"},
    {57, "frostbite"},
    {58, "furnace_minecart"},
    {59, "ghast"},
    {60, "happy_ghast"},
    {61, "giant"},
    {62, "glow_item_frame"},
    {63, "glow_squid"},
    {64, "goat"},
    {65, "guardian"},
    {66, "hoglin"},
    {67, "hopper_minecart"},
    {68, "horse"},
    {69, "husk"},
    {70, "ice_ball"},
    {71, "illusioner"},
    {72, "interaction"},
    {73, "iron_golem"},
    {74, "item"},
    {75, "item_display"},
    {76, "item_frame"},
    {77, "jungle_boat"},
    {78, "jungle_chest_boat"},
    {79, "leash_knot"},
    {80, "lightning_bolt"},
    {81, "llama"},
    {82, "llama_spit"},
    {83, "magma_cube"},
    {84, "mangrove_boat"},
    {85, "mangrove_chest_boat"},
    {86, "mannequin"},
    {87, "marker"},
    {88, "minecart"},
    {89, "mooshroom"},
    {90, "mule"},
    {91, "nautilus"},
    {92, "oak_boat"},
    {93, "oak_chest_boat"},
    {94, "ocelot"},
    {95, "ominous_item_spawner"},
    {96, "painting"},
    {97, "pale_oak_boat"},
    {98, "pale_oak_chest_boat"},
    {99, "panda"},
    {100, "parched"},
    {101, "parrot"},
    {102, "phantom"},
    {103, "pig"},
    {104, "piglin"},
    {105, "piglin_brute"},
    {106, "pillager"},
    {107, "polar_bear"},
    {108, "poplar_boat"},
    {109, "poplar_chest_boat"},
    {110, "splash_potion"},
    {111, "lingering_potion"},
    {112, "pufferfish"},
    {113, "rabbit"},
    {114, "ravager"},
    {115, "salmon"},
    {116, "sheep"},
    {117, "shulker"},
    {118, "shulker_bullet"},
    {119, "silverfish"},
    {120, "skeleton"},
    {121, "skeleton_horse"},
    {122, "slime"},
    {123, "small_fireball"},
    {124, "sniffer"},
    {125, "snowball"},
    {126, "snow_golem"},
    {127, "spawner_minecart"},
    {128, "spectral_arrow"},
    {129, "spider"},
    {130, "spruce_boat"},
    {131, "spruce_chest_boat"},
    {132, "squid"},
    {133, "stray"},
    {134, "strider"},
    {135, "sulfur_cube"},
    {136, "tadpole"},
    {137, "text_display"},
    {138, "tnt"},
    {139, "tnt_minecart"},
    {140, "trader_llama"},
    {141, "trident"},
    {142, "tropical_fish"},
    {143, "turtle"},
    {144, "vex"},
    {145, "villager"},
    {146, "vindicator"},
    {147, "wandering_trader"},
    {148, "warden"},
    {149, "wind_charge"},
    {150, "witch"},
    {151, "wither"},
    {152, "wither_skeleton"},
    {153, "wither_skull"},
    {154, "wolf"},
    {155, "zoglin"},
    {156, "zombie"},
    {157, "zombie_horse"},
    {158, "zombie_nautilus"},
    {159, "zombie_villager"},
    {160, "zombified_piglin"},
    {161, "player"},
    {162, "fishing_bobber"},
}};

constexpr std::array<std::pair<std::int32_t, std::string_view>, 128> kParticleTypeIdsTable = {{
    {0, "angry_villager"},
    {1, "block"},
    {2, "block_marker"},
    {3, "bubble"},
    {4, "sulfur_bubbles"},
    {5, "noxious_gas"},
    {6, "noxious_gas_cloud"},
    {7, "geyser"},
    {8, "geyser_base"},
    {9, "geyser_poof"},
    {10, "geyser_plume"},
    {11, "cloud"},
    {12, "copper_fire_flame"},
    {13, "crit"},
    {14, "damage_indicator"},
    {15, "dragon_breath"},
    {16, "dripping_lava"},
    {17, "falling_lava"},
    {18, "landing_lava"},
    {19, "dripping_water"},
    {20, "falling_water"},
    {21, "dust"},
    {22, "dust_color_transition"},
    {23, "effect"},
    {24, "elder_guardian"},
    {25, "enchanted_hit"},
    {26, "enchant"},
    {27, "end_rod"},
    {28, "entity_effect"},
    {29, "explosion_emitter"},
    {30, "explosion"},
    {31, "freezing"},
    {32, "gust"},
    {33, "small_gust"},
    {34, "gust_emitter_large"},
    {35, "gust_emitter_small"},
    {36, "sonic_boom"},
    {37, "falling_dust"},
    {38, "firework"},
    {39, "fishing"},
    {40, "flame"},
    {41, "infested"},
    {42, "cherry_leaves"},
    {43, "pale_oak_leaves"},
    {44, "red_poplar_leaves"},
    {45, "orange_poplar_leaves"},
    {46, "yellow_poplar_leaves"},
    {47, "tinted_leaves"},
    {48, "sculk_soul"},
    {49, "sculk_charge"},
    {50, "sculk_charge_pop"},
    {51, "soul_fire_flame"},
    {52, "soul"},
    {53, "flash"},
    {54, "happy_villager"},
    {55, "composter"},
    {56, "heart"},
    {57, "instant_effect"},
    {58, "item"},
    {59, "vibration"},
    {60, "trail"},
    {61, "pause_mob_growth"},
    {62, "reset_mob_growth"},
    {63, "item_slime"},
    {64, "item_cobweb"},
    {65, "large_smoke"},
    {66, "lava"},
    {67, "mycelium"},
    {68, "note"},
    {69, "poof"},
    {70, "portal"},
    {71, "rain"},
    {72, "smoke"},
    {73, "white_smoke"},
    {74, "sneeze"},
    {75, "spit"},
    {76, "squid_ink"},
    {77, "sweep_attack"},
    {78, "totem_of_undying"},
    {79, "underwater"},
    {80, "splash"},
    {81, "witch"},
    {82, "bubble_pop"},
    {83, "current_down"},
    {84, "bubble_column_up"},
    {85, "nautilus"},
    {86, "dolphin"},
    {87, "campfire_cosy_smoke"},
    {88, "campfire_signal_smoke"},
    {89, "dripping_honey"},
    {90, "falling_honey"},
    {91, "landing_honey"},
    {92, "falling_nectar"},
    {93, "falling_spore_blossom"},
    {94, "ash"},
    {95, "crimson_spore"},
    {96, "warped_spore"},
    {97, "spore_blossom_air"},
    {98, "dripping_obsidian_tear"},
    {99, "falling_obsidian_tear"},
    {100, "landing_obsidian_tear"},
    {101, "reverse_portal"},
    {102, "white_ash"},
    {103, "small_flame"},
    {104, "snowflake"},
    {105, "dripping_dripstone_lava"},
    {106, "falling_dripstone_lava"},
    {107, "dripping_dripstone_water"},
    {108, "falling_dripstone_water"},
    {109, "glow_squid_ink"},
    {110, "glow"},
    {111, "wax_on"},
    {112, "wax_off"},
    {113, "electric_spark"},
    {114, "scrape"},
    {115, "shriek"},
    {116, "egg_crack"},
    {117, "dust_plume"},
    {118, "trial_spawner_detection"},
    {119, "trial_spawner_detection_ominous"},
    {120, "vault_connection"},
    {121, "dust_pillar"},
    {122, "ominous_spawning"},
    {123, "raid_omen"},
    {124, "trial_omen"},
    {125, "block_crumble"},
    {126, "firefly"},
    {127, "sulfur_cube_goo"},
}};

constexpr std::array<std::pair<std::int32_t, std::string_view>, 123> kDataComponentIdsTable = {{
    {0, "custom_data"},
    {1, "max_stack_size"},
    {2, "max_damage"},
    {3, "damage"},
    {4, "unbreakable"},
    {5, "use_effects"},
    {6, "custom_name"},
    {7, "minimum_attack_charge"},
    {8, "damage_type"},
    {9, "item_name"},
    {10, "item_model"},
    {11, "lore"},
    {12, "rarity"},
    {13, "enchantments"},
    {14, "can_place_on"},
    {15, "can_break"},
    {16, "attribute_modifiers"},
    {17, "custom_model_data"},
    {18, "tooltip_display"},
    {19, "repair_cost"},
    {20, "creative_slot_lock"},
    {21, "enchantment_glint_override"},
    {22, "intangible_projectile"},
    {23, "food"},
    {24, "consumable"},
    {25, "use_remainder"},
    {26, "use_cooldown"},
    {27, "damage_resistant"},
    {28, "tool"},
    {29, "weapon"},
    {30, "attack_range"},
    {31, "enchantable"},
    {32, "equippable"},
    {33, "repairable"},
    {34, "glider"},
    {35, "tooltip_style"},
    {36, "death_protection"},
    {37, "blocks_attacks"},
    {38, "piercing_weapon"},
    {39, "kinetic_weapon"},
    {40, "attack_animation"},
    {41, "interact_animation"},
    {42, "additional_trade_cost"},
    {43, "block_transformer"},
    {44, "villager_food"},
    {45, "dispense_behavior"},
    {46, "stored_enchantments"},
    {47, "dye"},
    {48, "dyed_color"},
    {49, "map_id"},
    {50, "map_decorations"},
    {51, "map_post_processing"},
    {52, "charged_projectiles"},
    {53, "bundle_contents"},
    {54, "potion_contents"},
    {55, "potion_duration_scale"},
    {56, "suspicious_stew_effects"},
    {57, "writable_book_content"},
    {58, "written_book_content"},
    {59, "trim"},
    {60, "debug_stick_state"},
    {61, "entity_data"},
    {62, "bucket_entity_data"},
    {63, "block_entity_data"},
    {64, "instrument"},
    {65, "provides_trim_material"},
    {66, "ominous_bottle_amplifier"},
    {67, "jukebox_playable"},
    {68, "provides_banner_patterns"},
    {69, "recipes"},
    {70, "lodestone_tracker"},
    {71, "firework_explosion"},
    {72, "fireworks"},
    {73, "profile"},
    {74, "note_block_sound"},
    {75, "banner_patterns"},
    {76, "base_color"},
    {77, "pot_decorations"},
    {78, "container"},
    {79, "block_state"},
    {80, "bees"},
    {81, "sulfur_cube_content"},
    {82, "lock"},
    {83, "container_loot"},
    {84, "break_sound"},
    {85, "compostable"},
    {86, "cooking_fuel"},
    {87, "brewing_fuel"},
    {88, "mob_visibility"},
    {89, "villager/variant"},
    {90, "wolf/variant"},
    {91, "wolf/sound_variant"},
    {92, "wolf/collar"},
    {93, "fox/variant"},
    {94, "salmon/size"},
    {95, "parrot/variant"},
    {96, "tropical_fish/pattern"},
    {97, "tropical_fish/base_color"},
    {98, "tropical_fish/pattern_color"},
    {99, "mooshroom/variant"},
    {100, "rabbit/variant"},
    {101, "pig/variant"},
    {102, "pig/sound_variant"},
    {103, "cow/variant"},
    {104, "cow/sound_variant"},
    {105, "chicken/variant"},
    {106, "chicken/sound_variant"},
    {107, "zombie_nautilus/variant"},
    {108, "frog/variant"},
    {109, "horse/variant"},
    {110, "painting/variant"},
    {111, "llama/variant"},
    {112, "axolotl/variant"},
    {113, "cat/variant"},
    {114, "cat/sound_variant"},
    {115, "cat/collar"},
    {116, "sheep/color"},
    {117, "shulker/color"},
    {118, "provides_pottery_pattern"},
    {119, "sign_text_front"},
    {120, "sign_text_back"},
    {121, "waxed"},
    {122, "cushion/color"},
}};

constexpr std::array<std::string_view, 49> kBlockEntityTypeNamesTable = {{
    "furnace",
    "chest",
    "trapped_chest",
    "ender_chest",
    "jukebox",
    "dispenser",
    "dropper",
    "sign",
    "hanging_sign",
    "mob_spawner",
    "creaking_heart",
    "piston",
    "brewing_stand",
    "enchanting_table",
    "end_portal",
    "beacon",
    "skull",
    "daylight_detector",
    "hopper",
    "comparator",
    "banner",
    "structure_block",
    "end_gateway",
    "command_block",
    "shulker_box",
    "conduit",
    "barrel",
    "smoker",
    "blast_furnace",
    "lectern",
    "bell",
    "jigsaw",
    "campfire",
    "beehive",
    "sculk_sensor",
    "calibrated_sculk_sensor",
    "sculk_catalyst",
    "sculk_shrieker",
    "chiseled_bookshelf",
    "shelf",
    "brushable_block",
    "decorated_pot",
    "crafter",
    "trial_spawner",
    "vault",
    "test_block",
    "test_instance_block",
    "copper_golem_statue",
    "potent_sulfur",
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 191> kBlockEntityOwnersTable = {{
    {"acacia_hanging_sign", "hanging_sign"},
    {"acacia_shelf", "shelf"},
    {"acacia_sign", "sign"},
    {"acacia_wall_hanging_sign", "hanging_sign"},
    {"acacia_wall_sign", "sign"},
    {"bamboo_hanging_sign", "hanging_sign"},
    {"bamboo_shelf", "shelf"},
    {"bamboo_sign", "sign"},
    {"bamboo_wall_hanging_sign", "hanging_sign"},
    {"bamboo_wall_sign", "sign"},
    {"barrel", "barrel"},
    {"beacon", "beacon"},
    {"bee_nest", "beehive"},
    {"beehive", "beehive"},
    {"bell", "bell"},
    {"birch_hanging_sign", "hanging_sign"},
    {"birch_shelf", "shelf"},
    {"birch_sign", "sign"},
    {"birch_wall_hanging_sign", "hanging_sign"},
    {"birch_wall_sign", "sign"},
    {"black_banner", "banner"},
    {"black_shulker_box", "shulker_box"},
    {"black_wall_banner", "banner"},
    {"blast_furnace", "blast_furnace"},
    {"blue_banner", "banner"},
    {"blue_shulker_box", "shulker_box"},
    {"blue_wall_banner", "banner"},
    {"brewing_stand", "brewing_stand"},
    {"brown_banner", "banner"},
    {"brown_shulker_box", "shulker_box"},
    {"brown_wall_banner", "banner"},
    {"calibrated_sculk_sensor", "calibrated_sculk_sensor"},
    {"campfire", "campfire"},
    {"chain_command_block", "command_block"},
    {"cherry_hanging_sign", "hanging_sign"},
    {"cherry_shelf", "shelf"},
    {"cherry_sign", "sign"},
    {"cherry_wall_hanging_sign", "hanging_sign"},
    {"cherry_wall_sign", "sign"},
    {"chest", "chest"},
    {"chiseled_bookshelf", "chiseled_bookshelf"},
    {"command_block", "command_block"},
    {"comparator", "comparator"},
    {"conduit", "conduit"},
    {"copper_chest", "chest"},
    {"copper_golem_statue", "copper_golem_statue"},
    {"crafter", "crafter"},
    {"creaking_heart", "creaking_heart"},
    {"creeper_head", "skull"},
    {"creeper_wall_head", "skull"},
    {"crimson_hanging_sign", "hanging_sign"},
    {"crimson_shelf", "shelf"},
    {"crimson_sign", "sign"},
    {"crimson_wall_hanging_sign", "hanging_sign"},
    {"crimson_wall_sign", "sign"},
    {"cyan_banner", "banner"},
    {"cyan_shulker_box", "shulker_box"},
    {"cyan_wall_banner", "banner"},
    {"dark_oak_hanging_sign", "hanging_sign"},
    {"dark_oak_shelf", "shelf"},
    {"dark_oak_sign", "sign"},
    {"dark_oak_wall_hanging_sign", "hanging_sign"},
    {"dark_oak_wall_sign", "sign"},
    {"daylight_detector", "daylight_detector"},
    {"decorated_pot", "decorated_pot"},
    {"dispenser", "dispenser"},
    {"dragon_head", "skull"},
    {"dragon_wall_head", "skull"},
    {"dropper", "dropper"},
    {"enchanting_table", "enchanting_table"},
    {"end_gateway", "end_gateway"},
    {"end_portal", "end_portal"},
    {"ender_chest", "ender_chest"},
    {"exposed_copper_chest", "chest"},
    {"exposed_copper_golem_statue", "copper_golem_statue"},
    {"furnace", "furnace"},
    {"gray_banner", "banner"},
    {"gray_shulker_box", "shulker_box"},
    {"gray_wall_banner", "banner"},
    {"green_banner", "banner"},
    {"green_shulker_box", "shulker_box"},
    {"green_wall_banner", "banner"},
    {"hopper", "hopper"},
    {"jigsaw", "jigsaw"},
    {"jukebox", "jukebox"},
    {"jungle_hanging_sign", "hanging_sign"},
    {"jungle_shelf", "shelf"},
    {"jungle_sign", "sign"},
    {"jungle_wall_hanging_sign", "hanging_sign"},
    {"jungle_wall_sign", "sign"},
    {"lectern", "lectern"},
    {"light_blue_banner", "banner"},
    {"light_blue_shulker_box", "shulker_box"},
    {"light_blue_wall_banner", "banner"},
    {"light_gray_banner", "banner"},
    {"light_gray_shulker_box", "shulker_box"},
    {"light_gray_wall_banner", "banner"},
    {"lime_banner", "banner"},
    {"lime_shulker_box", "shulker_box"},
    {"lime_wall_banner", "banner"},
    {"magenta_banner", "banner"},
    {"magenta_shulker_box", "shulker_box"},
    {"magenta_wall_banner", "banner"},
    {"mangrove_hanging_sign", "hanging_sign"},
    {"mangrove_shelf", "shelf"},
    {"mangrove_sign", "sign"},
    {"mangrove_wall_hanging_sign", "hanging_sign"},
    {"mangrove_wall_sign", "sign"},
    {"moving_piston", "piston"},
    {"oak_hanging_sign", "hanging_sign"},
    {"oak_shelf", "shelf"},
    {"oak_sign", "sign"},
    {"oak_wall_hanging_sign", "hanging_sign"},
    {"oak_wall_sign", "sign"},
    {"orange_banner", "banner"},
    {"orange_shulker_box", "shulker_box"},
    {"orange_wall_banner", "banner"},
    {"oxidized_copper_chest", "chest"},
    {"oxidized_copper_golem_statue", "copper_golem_statue"},
    {"pale_oak_hanging_sign", "hanging_sign"},
    {"pale_oak_shelf", "shelf"},
    {"pale_oak_sign", "sign"},
    {"pale_oak_wall_hanging_sign", "hanging_sign"},
    {"pale_oak_wall_sign", "sign"},
    {"piglin_head", "skull"},
    {"piglin_wall_head", "skull"},
    {"pink_banner", "banner"},
    {"pink_shulker_box", "shulker_box"},
    {"pink_wall_banner", "banner"},
    {"player_head", "skull"},
    {"player_wall_head", "skull"},
    {"poplar_hanging_sign", "hanging_sign"},
    {"poplar_shelf", "shelf"},
    {"poplar_sign", "sign"},
    {"poplar_wall_hanging_sign", "hanging_sign"},
    {"poplar_wall_sign", "sign"},
    {"potent_sulfur", "potent_sulfur"},
    {"purple_banner", "banner"},
    {"purple_shulker_box", "shulker_box"},
    {"purple_wall_banner", "banner"},
    {"red_banner", "banner"},
    {"red_shulker_box", "shulker_box"},
    {"red_wall_banner", "banner"},
    {"repeating_command_block", "command_block"},
    {"sculk_catalyst", "sculk_catalyst"},
    {"sculk_sensor", "sculk_sensor"},
    {"sculk_shrieker", "sculk_shrieker"},
    {"shulker_box", "shulker_box"},
    {"skeleton_skull", "skull"},
    {"skeleton_wall_skull", "skull"},
    {"smoker", "smoker"},
    {"soul_campfire", "campfire"},
    {"spawner", "mob_spawner"},
    {"spruce_hanging_sign", "hanging_sign"},
    {"spruce_shelf", "shelf"},
    {"spruce_sign", "sign"},
    {"spruce_wall_hanging_sign", "hanging_sign"},
    {"spruce_wall_sign", "sign"},
    {"structure_block", "structure_block"},
    {"suspicious_gravel", "brushable_block"},
    {"suspicious_sand", "brushable_block"},
    {"test_block", "test_block"},
    {"test_instance_block", "test_instance_block"},
    {"trapped_chest", "trapped_chest"},
    {"trial_spawner", "trial_spawner"},
    {"vault", "vault"},
    {"warped_hanging_sign", "hanging_sign"},
    {"warped_shelf", "shelf"},
    {"warped_sign", "sign"},
    {"warped_wall_hanging_sign", "hanging_sign"},
    {"warped_wall_sign", "sign"},
    {"waxed_copper_chest", "chest"},
    {"waxed_copper_golem_statue", "copper_golem_statue"},
    {"waxed_exposed_copper_chest", "chest"},
    {"waxed_exposed_copper_golem_statue", "copper_golem_statue"},
    {"waxed_oxidized_copper_chest", "chest"},
    {"waxed_oxidized_copper_golem_statue", "copper_golem_statue"},
    {"waxed_weathered_copper_chest", "chest"},
    {"waxed_weathered_copper_golem_statue", "copper_golem_statue"},
    {"weathered_copper_chest", "chest"},
    {"weathered_copper_golem_statue", "copper_golem_statue"},
    {"white_banner", "banner"},
    {"white_shulker_box", "shulker_box"},
    {"white_wall_banner", "banner"},
    {"wither_skeleton_skull", "skull"},
    {"wither_skeleton_wall_skull", "skull"},
    {"yellow_banner", "banner"},
    {"yellow_shulker_box", "shulker_box"},
    {"yellow_wall_banner", "banner"},
    {"zombie_head", "skull"},
    {"zombie_wall_head", "skull"},
}};

constexpr std::array<std::string_view, 561> kBlockShapes = {{
    "0|0|1|0|0|000000|000000|000000|000000||",
    "15|1|0|1|1|111111|111111|111111|111111|0,0,0,32,32,32|",
    "0|0|0|0|0|000000|000000|000000|000000||",
    "1|0|0|0|0|000000|000000|000000|000000||",
    "1|0|1|0|0|000000|000000|000000|000000||",
    "1|1|0|1|0|111111|111111|111111|000000|0,0,0,32,32,32|",
    "1|1|0|1|0|000000|000000|000000|000000|0,0,0,32,32,32|",
    "0|1|0|1|0|111111|111111|111111|000000|0,0,0,32,32,32|",
    "0|1|0|1|0|000000|000000|000000|000000|0,0,0,6,18,6;26,0,0,32,18,6;0,6,6,32,18,32;6,6,0,26,18,6|",
    "0|1|0|1|0|000000|000000|000000|000000|0,0,26,6,18,32;26,0,26,32,18,32;0,6,0,32,18,26;6,6,26,26,18,32|",
    "0|1|0|1|0|000000|000000|000000|000000|0,0,0,6,18,6;0,0,26,6,18,32;0,6,6,32,18,26;6,6,0,32,18,6;6,6,26,32,18,32|",
    "0|1|0|1|0|000000|000000|000000|000000|26,0,0,32,18,6;26,0,26,32,18,32;0,6,0,26,18,32;26,6,6,32,18,26|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,8,32;0,8,0,32,10,16|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,8,32|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,8,32;0,8,16,32,10,32|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,8,32;0,8,0,16,10,32|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,8,32;16,8,0,32,10,32|",
    "0|1|0|1|0|000100|110111|000100|000100|0,0,8,32,32,32|0,0,8,32,32,32",
    "0|1|0|1|0|000010|111110|000010|000010|0,0,0,24,32,32|0,0,0,24,32,32",
    "0|1|0|1|0|001000|111011|001000|001000|0,0,0,32,32,24|0,0,0,32,32,24",
    "0|1|0|1|0|000001|111101|000001|000001|8,0,0,32,32,32|8,0,0,32,32,32",
    "0|1|0|1|0|100000|101111|100000|100000|0,0,0,32,24,32|0,0,0,32,24,32",
    "0|1|0|1|0|010000|010000|010000|010000|0,8,0,32,32,32|0,8,0,32,32,32",
    "1|0|0|1|0|000000|000000|000000|000000||",
    "0|1|0|1|0|001000|001000|001000|001000|0,0,0,32,32,8;12,12,8,20,20,32|0,0,0,32,32,8;12,12,8,20,20,32",
    "0|1|0|1|0|001000|001000|001000|001000|0,0,0,32,32,8;12,12,8,20,20,40|0,0,0,32,32,8;12,12,8,20,20,40",
    "0|1|0|1|0|000001|000001|000001|000001|24,0,0,32,32,32;0,12,12,24,20,20|24,0,0,32,32,32;0,12,12,24,20,20",
    "0|1|0|1|0|000001|000001|000001|000001|24,0,0,32,32,32;-8,12,12,24,20,20|24,0,0,32,32,32;-8,12,12,24,20,20",
    "0|1|0|1|0|000100|000100|000100|000100|0,0,24,32,32,32;12,12,0,20,20,24|0,0,24,32,32,32;12,12,0,20,20,24",
    "0|1|0|1|0|000100|000100|000100|000100|0,0,24,32,32,32;12,12,-8,20,20,24|0,0,24,32,32,32;12,12,-8,20,20,24",
    "0|1|0|1|0|000010|000010|000010|000010|0,0,0,8,32,32;8,12,12,32,20,20|0,0,0,8,32,32;8,12,12,32,20,20",
    "0|1|0|1|0|000010|000010|000010|000010|0,0,0,8,32,32;8,12,12,40,20,20|0,0,0,8,32,32;8,12,12,40,20,20",
    "0|1|0|1|0|010000|110000|010000|010000|12,0,12,20,32,20;0,24,0,12,32,32;12,24,0,32,32,12;12,24,20,32,32,32;20,24,"
    "12,32,32,20|12,0,12,20,32,20;0,24,0,12,32,32;12,24,0,32,32,12;12,24,20,32,32,32;20,24,12,32,32,20",
    "0|1|0|1|0|010000|110000|010000|010000|12,-8,12,20,32,20;0,24,0,12,32,32;12,24,0,32,32,12;12,24,20,32,32,32;20,24,"
    "12,32,32,20|12,-8,12,20,32,20;0,24,0,12,32,32;12,24,0,32,32,12;12,24,20,32,32,32;20,24,12,32,32,20",
    "0|1|0|1|0|100000|110000|100000|100000|0,0,0,32,8,32;12,8,12,20,32,20|0,0,0,32,8,32;12,8,12,20,32,20",
    "0|1|0|1|0|100000|110000|100000|100000|0,0,0,32,8,32;12,8,12,20,40,20|0,0,0,32,8,32;12,8,12,20,40,20",
    "1|1|0|1|0|011000|011000|011000|011000|0,0,0,32,32,16;0,16,16,32,32,32|0,0,0,32,32,16;0,16,16,32,32,32",
    "0|1|0|1|0|011000|011000|011000|011000|0,0,0,32,32,16;0,16,16,32,32,32|0,0,0,32,32,16;0,16,16,32,32,32",
    "1|1|0|1|0|011010|011010|011010|011010|0,0,0,16,32,32;16,0,0,32,32,16;16,16,16,32,32,32|0,0,0,16,32,32;16,0,0,32,"
    "32,16;16,16,16,32,32,32",
    "0|1|0|1|0|011010|011010|011010|011010|0,0,0,16,32,32;16,0,0,32,32,16;16,16,16,32,32,32|0,0,0,16,32,32;16,0,0,32,"
    "32,16;16,16,16,32,32,32",
    "1|1|0|1|0|011001|011001|011001|011001|0,0,0,32,32,16;16,0,16,32,32,32;0,16,16,16,32,32|0,0,0,32,32,16;16,0,16,32,"
    "32,32;0,16,16,16,32,32",
    "0|1|0|1|0|011001|011001|011001|011001|0,0,0,32,32,16;16,0,16,32,32,32;0,16,16,16,32,32|0,0,0,32,32,16;16,0,16,32,"
    "32,32;0,16,16,16,32,32",
    "1|1|0|1|0|010000|010000|010000|010000|0,0,0,16,32,16;0,16,16,32,32,32;16,16,0,32,32,16|0,0,0,16,32,16;0,16,16,32,"
    "32,32;16,16,0,32,32,16",
    "0|1|0|1|0|010000|010000|010000|010000|0,0,0,16,32,16;0,16,16,32,32,32;16,16,0,32,32,16|0,0,0,16,32,16;0,16,16,32,"
    "32,32;16,16,0,32,32,16",
    "1|1|0|1|0|010000|010000|010000|010000|16,0,0,32,32,16;0,16,0,16,32,32;16,16,16,32,32,32|16,0,0,32,32,16;0,16,0,16,"
    "32,32;16,16,16,32,32,32",
    "0|1|0|1|0|010000|010000|010000|010000|16,0,0,32,32,16;0,16,0,16,32,32;16,16,16,32,32,32|16,0,0,32,32,16;0,16,0,16,"
    "32,32;16,16,16,32,32,32",
    "1|1|0|1|0|101000|101000|101000|101000|0,0,0,32,16,32;0,16,0,32,32,16|0,0,0,32,16,32;0,16,0,32,32,16",
    "0|1|0|1|0|101000|101000|101000|101000|0,0,0,32,16,32;0,16,0,32,32,16|0,0,0,32,16,32;0,16,0,32,32,16",
    "1|1|0|1|0|101010|101010|101010|101010|0,0,0,32,16,32;0,16,0,16,32,32;16,16,0,32,32,16|0,0,0,32,16,32;0,16,0,16,32,"
    "32;16,16,0,32,32,16",
    "0|1|0|1|0|101010|101010|101010|101010|0,0,0,32,16,32;0,16,0,16,32,32;16,16,0,32,32,16|0,0,0,32,16,32;0,16,0,16,32,"
    "32;16,16,0,32,32,16",
    "1|1|0|1|0|101001|101001|101001|101001|0,0,0,32,16,32;0,16,0,32,32,16;16,16,16,32,32,32|0,0,0,32,16,32;0,16,0,32,"
    "32,16;16,16,16,32,32,32",
    "0|1|0|1|0|101001|101001|101001|101001|0,0,0,32,16,32;0,16,0,32,32,16;16,16,16,32,32,32|0,0,0,32,16,32;0,16,0,32,"
    "32,16;16,16,16,32,32,32",
    "1|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;0,16,0,16,32,16|0,0,0,32,16,32;0,16,0,16,32,16",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;0,16,0,16,32,16|0,0,0,32,16,32;0,16,0,16,32,16",
    "1|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;16,16,0,32,32,16|0,0,0,32,16,32;16,16,0,32,32,16",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;16,16,0,32,32,16|0,0,0,32,16,32;16,16,0,32,32,16",
    "1|1|0|1|0|010100|010100|010100|010100|0,0,16,32,32,32;0,16,0,32,32,16|0,0,16,32,32,32;0,16,0,32,32,16",
    "0|1|0|1|0|010100|010100|010100|010100|0,0,16,32,32,32;0,16,0,32,32,16|0,0,16,32,32,32;0,16,0,32,32,16",
    "1|1|0|1|0|010101|010101|010101|010101|0,0,16,32,32,32;16,0,0,32,32,16;0,16,0,16,32,16|0,0,16,32,32,32;16,0,0,32,"
    "32,16;0,16,0,16,32,16",
    "0|1|0|1|0|010101|010101|010101|010101|0,0,16,32,32,32;16,0,0,32,32,16;0,16,0,16,32,16|0,0,16,32,32,32;16,0,0,32,"
    "32,16;0,16,0,16,32,16",
    "1|1|0|1|0|010110|010110|010110|010110|0,0,0,16,32,32;16,0,16,32,32,32;16,16,0,32,32,16|0,0,0,16,32,32;16,0,16,32,"
    "32,32;16,16,0,32,32,16",
    "0|1|0|1|0|010110|010110|010110|010110|0,0,0,16,32,32;16,0,16,32,32,32;16,16,0,32,32,16|0,0,0,16,32,32;16,0,16,32,"
    "32,32;16,16,0,32,32,16",
    "1|1|0|1|0|010000|010000|010000|010000|16,0,16,32,32,32;0,16,0,16,32,32;16,16,0,32,32,16|16,0,16,32,32,32;0,16,0,"
    "16,32,32;16,16,0,32,32,16",
    "0|1|0|1|0|010000|010000|010000|010000|16,0,16,32,32,32;0,16,0,16,32,32;16,16,0,32,32,16|16,0,16,32,32,32;0,16,0,"
    "16,32,32;16,16,0,32,32,16",
    "1|1|0|1|0|010000|010000|010000|010000|0,0,16,16,32,32;0,16,0,32,32,16;16,16,16,32,32,32|0,0,16,16,32,32;0,16,0,32,"
    "32,16;16,16,16,32,32,32",
    "0|1|0|1|0|010000|010000|010000|010000|0,0,16,16,32,32;0,16,0,32,32,16;16,16,16,32,32,32|0,0,16,16,32,32;0,16,0,32,"
    "32,16;16,16,16,32,32,32",
    "1|1|0|1|0|100100|100100|100100|100100|0,0,0,32,16,32;0,16,16,32,32,32|0,0,0,32,16,32;0,16,16,32,32,32",
    "0|1|0|1|0|100100|100100|100100|100100|0,0,0,32,16,32;0,16,16,32,32,32|0,0,0,32,16,32;0,16,16,32,32,32",
    "1|1|0|1|0|100101|100101|100101|100101|0,0,0,32,16,32;0,16,16,32,32,32;16,16,0,32,32,16|0,0,0,32,16,32;0,16,16,32,"
    "32,32;16,16,0,32,32,16",
    "0|1|0|1|0|100101|100101|100101|100101|0,0,0,32,16,32;0,16,16,32,32,32;16,16,0,32,32,16|0,0,0,32,16,32;0,16,16,32,"
    "32,32;16,16,0,32,32,16",
    "1|1|0|1|0|100110|100110|100110|100110|0,0,0,32,16,32;0,16,0,16,32,32;16,16,16,32,32,32|0,0,0,32,16,32;0,16,0,16,"
    "32,32;16,16,16,32,32,32",
    "0|1|0|1|0|100110|100110|100110|100110|0,0,0,32,16,32;0,16,0,16,32,32;16,16,16,32,32,32|0,0,0,32,16,32;0,16,0,16,"
    "32,32;16,16,16,32,32,32",
    "1|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;16,16,16,32,32,32|0,0,0,32,16,32;16,16,16,32,32,32",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;16,16,16,32,32,32|0,0,0,32,16,32;16,16,16,32,32,32",
    "1|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;0,16,16,16,32,32|0,0,0,32,16,32;0,16,16,16,32,32",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32;0,16,16,16,32,32|0,0,0,32,16,32;0,16,16,16,32,32",
    "1|1|0|1|0|010010|010010|010010|010010|0,0,0,16,32,32;16,16,0,32,32,32|0,0,0,16,32,32;16,16,0,32,32,32",
    "0|1|0|1|0|010010|010010|010010|010010|0,0,0,16,32,32;16,16,0,32,32,32|0,0,0,16,32,32;16,16,0,32,32,32",
    "1|1|0|1|0|100010|100010|100010|100010|0,0,0,32,16,32;0,16,0,16,32,32|0,0,0,32,16,32;0,16,0,16,32,32",
    "0|1|0|1|0|100010|100010|100010|100010|0,0,0,32,16,32;0,16,0,16,32,32|0,0,0,32,16,32;0,16,0,16,32,32",
    "1|1|0|1|0|010001|010001|010001|010001|16,0,0,32,32,32;0,16,0,16,32,32|16,0,0,32,32,32;0,16,0,16,32,32",
    "0|1|0|1|0|010001|010001|010001|010001|16,0,0,32,32,32;0,16,0,16,32,32|16,0,0,32,32,32;0,16,0,16,32,32",
    "1|1|0|1|0|100001|100001|100001|100001|0,0,0,32,16,32;16,16,0,32,32,32|0,0,0,32,16,32;16,16,0,32,32,32",
    "0|1|0|1|0|100001|100001|100001|100001|0,0,0,32,16,32;16,16,0,32,32,32|0,0,0,32,16,32;16,16,0,32,32,32",
    "1|1|0|1|0|010000|010000|010000|010000|0,16,0,32,32,32|0,16,0,32,32,32",
    "0|1|0|1|0|010000|010000|010000|010000|0,16,0,32,32,32|0,16,0,32,32,32",
    "1|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32|0,0,0,32,16,32",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,16,32|0,0,0,32,16,32",
    "0|1|0|1|0|000000|000000|000000|000000||",
    "1|1|0|1|0|000100|000100|000100|000100|0,0,22,32,8,32;0,8,26,32,32,32;0,24,22,32,32,26|0,0,22,32,8,32;0,8,26,32,32,"
    "32;0,24,22,32,32,26",
    "0|1|0|1|0|000100|000100|000100|000100|0,0,22,32,8,32;0,8,26,32,32,32;0,24,22,32,32,26|0,0,22,32,8,32;0,8,26,32,32,"
    "32;0,24,22,32,32,26",
    "1|1|0|1|0|001000|001000|001000|001000|0,0,0,32,8,10;0,8,0,32,32,6;0,24,6,32,32,10|0,0,0,32,8,10;0,8,0,32,32,6;0,"
    "24,6,32,32,10",
    "0|1|0|1|0|001000|001000|001000|001000|0,0,0,32,8,10;0,8,0,32,32,6;0,24,6,32,32,10|0,0,0,32,8,10;0,8,0,32,32,6;0,"
    "24,6,32,32,10",
    "1|1|0|1|0|000001|000001|000001|000001|22,0,0,32,8,32;26,8,0,32,32,32;22,24,0,26,32,32|22,0,0,32,8,32;26,8,0,32,32,"
    "32;22,24,0,26,32,32",
    "0|1|0|1|0|000001|000001|000001|000001|22,0,0,32,8,32;26,8,0,32,32,32;22,24,0,26,32,32|22,0,0,32,8,32;26,8,0,32,32,"
    "32;22,24,0,26,32,32",
    "1|1|0|1|0|000010|000010|000010|000010|0,0,0,10,8,32;0,8,0,6,32,32;6,24,0,10,32,32|0,0,0,10,8,32;0,8,0,6,32,32;6,"
    "24,0,10,32,32",
    "0|1|0|1|0|000010|000010|000010|000010|0,0,0,10,8,32;0,8,0,6,32,32;6,24,0,10,32,32|0,0,0,10,8,32;0,8,0,6,32,32;6,"
    "24,0,10,32,32",
    "1|1|0|1|0|000000|100000|000000|000000|2,0,2,30,28,30|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,28,30|",
    "1|1|0|1|0|000000|100001|000000|000000|2,0,2,32,28,30|",
    "0|1|0|1|0|000000|100001|000000|000000|2,0,2,32,28,30|",
    "1|1|0|1|0|000000|100010|000000|000000|0,0,2,30,28,30|",
    "0|1|0|1|0|000000|100010|000000|000000|0,0,2,30,28,30|",
    "1|1|0|1|0|000000|101000|000000|000000|2,0,0,30,28,30|",
    "0|1|0|1|0|000000|101000|000000|000000|2,0,0,30,28,30|",
    "1|1|0|1|0|000000|100100|000000|000000|2,0,2,30,28,32|",
    "0|1|0|1|0|000000|100100|000000|000000|2,0,2,30,28,32|",
    "0|1|0|1|0|100000|101111|100000|100000|0,0,0,32,30,32|0,0,0,32,30,32",
    "0|0|0|1|0|000000|000000|000000|000000||",
    "0|1|0|1|0|000010|000010|000010|000000|0,0,0,6,32,32|",
    "0|1|0|1|0|000100|000100|000100|000000|0,0,26,32,32,32|",
    "0|1|0|1|0|000001|000001|000001|000000|26,0,0,32,32,32|",
    "0|1|0|1|0|001000|001000|001000|000000|0,0,0,32,32,6|",
    "1|0|0|0|0|000100|000100|000100|000000|0,0,26,32,32,32|",
    "0|0|0|0|0|000100|000100|000100|000000|0,0,26,32,32,32|",
    "1|0|0|0|0|001000|001000|001000|000000|0,0,0,32,32,6|",
    "0|0|0|0|0|001000|001000|001000|000000|0,0,0,32,32,6|",
    "1|0|0|0|0|000001|000001|000001|000000|26,0,0,32,32,32|",
    "0|0|0|0|0|000001|000001|000001|000000|26,0,0,32,32,32|",
    "1|0|0|0|0|000010|000010|000010|000000|0,0,0,6,32,32|",
    "0|0|0|0|0|000010|000010|000010|000000|0,0,0,6,32,32|",
    "1|1|0|1|0|000000|100000|000000|000000||",
    "0|1|0|1|0|000000|100000|000000|000000||",
    "1|1|0|1|0|000000|110000|000000|000000||",
    "0|1|0|1|0|000000|110000|000000|000000||",
    "1|1|0|1|0|000000|110000|000000|000000|0,28,12,32,32,20|",
    "0|1|0|1|0|000000|110000|000000|000000|0,28,12,32,32,20|",
    "1|1|0|1|0|000000|110000|000000|000000|12,28,0,20,32,32|",
    "0|1|0|1|0|000000|110000|000000|000000|12,28,0,20,32,32|",
    "0|0|1|0|0|100000|100000|100000|100000||0,0,0,32,4,32",
    "0|0|1|0|0|100000|100000|100000|100000|0,0,0,32,4,32|0,0,0,32,8,32",
    "0|0|1|0|0|100000|100000|100000|100000|0,0,0,32,8,32|0,0,0,32,12,32",
    "0|0|1|0|0|100000|100000|100000|100000|0,0,0,32,12,32|0,0,0,32,16,32",
    "0|0|1|0|0|100000|101111|100000|100000|0,0,0,32,16,32|0,0,0,32,20,32",
    "0|0|1|0|0|100000|101111|100000|100000|0,0,0,32,20,32|0,0,0,32,24,32",
    "0|0|1|0|0|100000|101111|100000|100000|0,0,0,32,24,32|0,0,0,32,28,32",
    "15|0|1|0|1|111111|111111|111111|111111|0,0,0,32,28,32|0,0,0,32,32,32",
    "1|1|0|1|0|000000|110000|000000|000000|8,0,8,24,48,24|",
    "1|1|0|1|0|000000|110010|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24|",
    "0|1|0|1|0|000000|110000|000000|000000|8,0,8,24,48,24|",
    "0|1|0|1|0|000000|110010|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24|",
    "1|1|0|1|0|000000|000000|000000|000000||",
    "1|1|0|1|0|000000|110010|000000|000000|0,0,10,22,48,22|",
    "0|1|0|1|0|000000|110010|000000|000000|0,0,10,22,48,22|",
    "1|1|0|1|0|000000|110100|000000|000000|8,0,8,24,48,24;10,0,24,22,48,32|",
    "1|1|0|1|0|000000|110110|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,24,22,48,32|",
    "0|1|0|1|0|000000|110100|000000|000000|8,0,8,24,48,24;10,0,24,22,48,32|",
    "0|1|0|1|0|000000|110110|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,24,22,48,32|",
    "1|1|0|1|0|000000|110100|000000|000000|10,0,10,22,48,32|",
    "1|1|0|1|0|000000|110110|000000|000000|0,0,10,22,48,22;10,0,22,22,48,32|",
    "0|1|0|1|0|000000|110100|000000|000000|10,0,10,22,48,32|",
    "0|1|0|1|0|000000|110110|000000|000000|0,0,10,22,48,22;10,0,22,22,48,32|",
    "1|1|0|1|0|000000|111000|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8|",
    "1|1|0|1|0|000000|111010|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8|",
    "0|1|0|1|0|000000|111000|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8|",
    "0|1|0|1|0|000000|111010|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8|",
    "1|1|0|1|0|000000|111000|000000|000000|10,0,0,22,48,22|",
    "1|1|0|1|0|000000|111010|000000|000000|0,0,10,22,48,22;10,0,0,22,48,10|",
    "0|1|0|1|0|000000|111000|000000|000000|10,0,0,22,48,22|",
    "0|1|0|1|0|000000|111010|000000|000000|0,0,10,22,48,22;10,0,0,22,48,10|",
    "1|1|0|1|0|000000|111100|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8;10,0,24,22,48,32|",
    "1|1|0|1|0|000000|111110|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8;10,0,24,22,48,"
    "32|",
    "0|1|0|1|0|000000|111100|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8;10,0,24,22,48,32|",
    "0|1|0|1|0|000000|111110|000000|000000|0,0,10,24,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8;10,0,24,22,48,"
    "32|",
    "1|1|0|1|0|000000|111100|000000|000000|10,0,0,22,48,32|",
    "1|1|0|1|0|000000|111110|000000|000000|0,0,10,22,48,22;10,0,0,22,48,10;10,0,22,22,48,32|",
    "0|1|0|1|0|000000|111100|000000|000000|10,0,0,22,48,32|",
    "0|1|0|1|0|000000|111110|000000|000000|0,0,10,22,48,22;10,0,0,22,48,10;10,0,22,22,48,32|",
    "1|1|0|1|0|000000|110001|000000|000000|8,0,8,24,48,24;24,0,10,32,48,22|",
    "1|1|0|1|0|000000|110011|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24|",
    "0|1|0|1|0|000000|110001|000000|000000|8,0,8,24,48,24;24,0,10,32,48,22|",
    "0|1|0|1|0|000000|110011|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24|",
    "1|1|0|1|0|000000|110001|000000|000000|10,0,10,32,48,22|",
    "1|1|0|1|0|000000|110011|000000|000000|0,0,10,32,48,22|",
    "0|1|0|1|0|000000|110001|000000|000000|10,0,10,32,48,22|",
    "0|1|0|1|0|000000|110011|000000|000000|0,0,10,32,48,22|",
    "1|1|0|1|0|000000|110101|000000|000000|8,0,8,24,48,24;10,0,24,22,48,32;24,0,10,32,48,22|",
    "1|1|0|1|0|000000|110111|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,24,22,48,32|",
    "0|1|0|1|0|000000|110101|000000|000000|8,0,8,24,48,24;10,0,24,22,48,32;24,0,10,32,48,22|",
    "0|1|0|1|0|000000|110111|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,24,22,48,32|",
    "1|1|0|1|0|000000|110101|000000|000000|10,0,10,22,48,32;22,0,10,32,48,22|",
    "1|1|0|1|0|000000|110111|000000|000000|0,0,10,32,48,22;10,0,22,22,48,32|",
    "0|1|0|1|0|000000|110101|000000|000000|10,0,10,22,48,32;22,0,10,32,48,22|",
    "0|1|0|1|0|000000|110111|000000|000000|0,0,10,32,48,22;10,0,22,22,48,32|",
    "1|1|0|1|0|000000|111001|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8;24,0,10,32,48,22|",
    "1|1|0|1|0|000000|111011|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8|",
    "0|1|0|1|0|000000|111001|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8;24,0,10,32,48,22|",
    "0|1|0|1|0|000000|111011|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8|",
    "1|1|0|1|0|000000|111001|000000|000000|10,0,0,22,48,22;22,0,10,32,48,22|",
    "1|1|0|1|0|000000|111011|000000|000000|0,0,10,32,48,22;10,0,0,22,48,10|",
    "0|1|0|1|0|000000|111001|000000|000000|10,0,0,22,48,22;22,0,10,32,48,22|",
    "0|1|0|1|0|000000|111011|000000|000000|0,0,10,32,48,22;10,0,0,22,48,10|",
    "1|1|0|1|0|000000|111101|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8;10,0,24,22,48,32;24,0,10,32,48,22|",
    "1|1|0|1|0|000000|111111|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8;10,0,24,22,48,"
    "32|",
    "0|1|0|1|0|000000|111101|000000|000000|8,0,8,24,48,24;10,0,0,22,48,8;10,0,24,22,48,32;24,0,10,32,48,22|",
    "0|1|0|1|0|000000|111111|000000|000000|0,0,10,32,48,22;8,0,8,24,48,10;8,0,22,24,48,24;10,0,0,22,48,8;10,0,24,22,48,"
    "32|",
    "1|1|0|1|0|000000|111101|000000|000000|10,0,0,22,48,32;22,0,10,32,48,22|",
    "1|1|0|1|0|000000|111111|000000|000000|0,0,10,32,48,22;10,0,0,22,48,10;10,0,22,22,48,32|",
    "0|1|0|1|0|000000|111101|000000|000000|10,0,0,22,48,32;22,0,10,32,48,22|",
    "0|1|0|1|0|000000|111111|000000|000000|0,0,10,32,48,22;10,0,0,22,48,10;10,0,22,22,48,32|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,30,30|",
    "1|1|0|1|0|000000|111111|000000|000000|0,0,12,32,48,20;12,0,0,20,48,12;12,0,20,20,48,32|",
    "1|1|0|1|0|000000|111101|000000|000000|12,0,0,20,48,32;20,0,12,32,48,20|",
    "0|1|0|1|0|000000|111111|000000|000000|0,0,12,32,48,20;12,0,0,20,48,12;12,0,20,20,48,32|",
    "0|1|0|1|0|000000|111101|000000|000000|12,0,0,20,48,32;20,0,12,32,48,20|",
    "1|1|0|1|0|000000|111011|000000|000000|0,0,12,32,48,20;12,0,0,20,48,12|",
    "1|1|0|1|0|000000|111001|000000|000000|12,0,0,20,48,20;20,0,12,32,48,20|",
    "0|1|0|1|0|000000|111011|000000|000000|0,0,12,32,48,20;12,0,0,20,48,12|",
    "0|1|0|1|0|000000|111001|000000|000000|12,0,0,20,48,20;20,0,12,32,48,20|",
    "1|1|0|1|0|000000|110111|000000|000000|0,0,12,32,48,20;12,0,20,20,48,32|",
    "1|1|0|1|0|000000|110101|000000|000000|12,0,12,20,48,32;20,0,12,32,48,20|",
    "0|1|0|1|0|000000|110111|000000|000000|0,0,12,32,48,20;12,0,20,20,48,32|",
    "0|1|0|1|0|000000|110101|000000|000000|12,0,12,20,48,32;20,0,12,32,48,20|",
    "1|1|0|1|0|000000|110011|000000|000000|0,0,12,32,48,20|",
    "1|1|0|1|0|000000|110001|000000|000000|12,0,12,32,48,20|",
    "0|1|0|1|0|000000|110011|000000|000000|0,0,12,32,48,20|",
    "0|1|0|1|0|000000|110001|000000|000000|12,0,12,32,48,20|",
    "1|1|0|1|0|000000|111110|000000|000000|0,0,12,20,48,20;12,0,0,20,48,12;12,0,20,20,48,32|",
    "1|1|0|1|0|000000|111100|000000|000000|12,0,0,20,48,32|",
    "0|1|0|1|0|000000|111110|000000|000000|0,0,12,20,48,20;12,0,0,20,48,12;12,0,20,20,48,32|",
    "0|1|0|1|0|000000|111100|000000|000000|12,0,0,20,48,32|",
    "1|1|0|1|0|000000|111010|000000|000000|0,0,12,20,48,20;12,0,0,20,48,12|",
    "1|1|0|1|0|000000|111000|000000|000000|12,0,0,20,48,20|",
    "0|1|0|1|0|000000|111010|000000|000000|0,0,12,20,48,20;12,0,0,20,48,12|",
    "0|1|0|1|0|000000|111000|000000|000000|12,0,0,20,48,20|",
    "1|1|0|1|0|000000|110110|000000|000000|0,0,12,20,48,20;12,0,20,20,48,32|",
    "1|1|0|1|0|000000|110100|000000|000000|12,0,12,20,48,32|",
    "0|1|0|1|0|000000|110110|000000|000000|0,0,12,20,48,20;12,0,20,20,48,32|",
    "0|1|0|1|0|000000|110100|000000|000000|12,0,12,20,48,32|",
    "1|1|0|1|0|000000|110010|000000|000000|0,0,12,20,48,20|",
    "1|1|0|1|0|000000|110000|000000|000000|12,0,12,20,48,20|",
    "0|1|0|1|0|000000|110010|000000|000000|0,0,12,20,48,20|",
    "0|1|0|1|0|000000|110000|000000|000000|12,0,12,20,48,20|",
    "15|1|0|1|1|111111|111111|111111|111111|0,0,0,32,28,32|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,16,30|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,2,30,16,30|",
    "0|1|0|1|0|000000|100000|000000|000000|10,0,2,30,16,30|",
    "0|1|0|1|0|000000|100000|000000|000000|14,0,2,30,16,30|",
    "0|1|0|1|0|000000|000000|000000|000000|18,0,2,30,16,30|",
    "0|1|0|1|0|000000|000000|000000|000000|22,0,2,30,16,30|",
    "0|1|0|1|0|000000|000000|000000|000000|26,0,2,30,16,30|",
    "0|0|0|0|0|100000|100000|100000|100000|0,0,0,32,4,32|",
    "1|1|0|1|0|000100|000100|000100|000000|0,0,26,32,32,32|",
    "1|1|0|1|0|010000|010000|010000|000000|0,26,0,32,32,32|",
    "0|1|0|1|0|010000|010000|010000|000000|0,26,0,32,32,32|",
    "1|1|0|1|0|100000|100000|100000|000000|0,0,0,32,6,32|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,6,32|",
    "1|1|0|1|0|001000|001000|001000|000000|0,0,0,32,32,6|",
    "1|1|0|1|0|000001|000001|000001|000000|26,0,0,32,32,32|",
    "1|1|0|1|0|000010|000010|000010|000000|0,0,0,6,32,32|",
    "1|1|0|1|0|000000|111111|000000|000000|0,0,14,32,32,18;14,0,0,18,32,14;14,0,18,18,32,32|",
    "1|1|0|1|0|000000|111101|000000|000000|14,0,0,18,32,32;18,0,14,32,32,18|",
    "0|1|0|1|0|000000|111111|000000|000000|0,0,14,32,32,18;14,0,0,18,32,14;14,0,18,18,32,32|",
    "0|1|0|1|0|000000|111101|000000|000000|14,0,0,18,32,32;18,0,14,32,32,18|",
    "1|1|0|1|0|000000|111011|000000|000000|0,0,14,32,32,18;14,0,0,18,32,14|",
    "1|1|0|1|0|000000|111001|000000|000000|14,0,0,18,32,18;18,0,14,32,32,18|",
    "0|1|0|1|0|000000|111011|000000|000000|0,0,14,32,32,18;14,0,0,18,32,14|",
    "0|1|0|1|0|000000|111001|000000|000000|14,0,0,18,32,18;18,0,14,32,32,18|",
    "1|1|0|1|0|000000|110111|000000|000000|0,0,14,32,32,18;14,0,18,18,32,32|",
    "1|1|0|1|0|000000|110101|000000|000000|14,0,14,18,32,32;18,0,14,32,32,18|",
    "0|1|0|1|0|000000|110111|000000|000000|0,0,14,32,32,18;14,0,18,18,32,32|",
    "0|1|0|1|0|000000|110101|000000|000000|14,0,14,18,32,32;18,0,14,32,32,18|",
    "1|1|0|1|0|000000|110011|000000|000000|0,0,14,32,32,18|",
    "1|1|0|1|0|000000|110001|000000|000000|14,0,14,32,32,18|",
    "0|1|0|1|0|000000|110011|000000|000000|0,0,14,32,32,18|",
    "0|1|0|1|0|000000|110001|000000|000000|14,0,14,32,32,18|",
    "1|1|0|1|0|000000|111110|000000|000000|0,0,14,18,32,18;14,0,0,18,32,14;14,0,18,18,32,32|",
    "1|1|0|1|0|000000|111100|000000|000000|14,0,0,18,32,32|",
    "0|1|0|1|0|000000|111110|000000|000000|0,0,14,18,32,18;14,0,0,18,32,14;14,0,18,18,32,32|",
    "0|1|0|1|0|000000|111100|000000|000000|14,0,0,18,32,32|",
    "1|1|0|1|0|000000|111010|000000|000000|0,0,14,18,32,18;14,0,0,18,32,14|",
    "1|1|0|1|0|000000|111000|000000|000000|14,0,0,18,32,18|",
    "0|1|0|1|0|000000|111010|000000|000000|0,0,14,18,32,18;14,0,0,18,32,14|",
    "0|1|0|1|0|000000|111000|000000|000000|14,0,0,18,32,18|",
    "1|1|0|1|0|000000|110110|000000|000000|0,0,14,18,32,18;14,0,18,18,32,32|",
    "1|1|0|1|0|000000|110100|000000|000000|14,0,14,18,32,32|",
    "0|1|0|1|0|000000|110110|000000|000000|0,0,14,18,32,18;14,0,18,18,32,32|",
    "0|1|0|1|0|000000|110100|000000|000000|14,0,14,18,32,32|",
    "1|1|0|1|0|000000|110010|000000|000000|0,0,14,18,32,18|",
    "1|1|0|1|0|000000|110000|000000|000000|14,0,14,18,32,18|",
    "0|1|0|1|0|000000|110010|000000|000000|0,0,14,18,32,18|",
    "0|1|0|1|0|000000|110000|000000|000000|14,0,14,18,32,18|",
    "1|1|0|1|0|000000|000000|000000|000000|0,13,13,32,19,19|",
    "0|1|0|1|0|000000|000000|000000|000000|0,13,13,32,19,19|",
    "1|1|0|1|0|000000|110000|000000|000000|13,0,13,19,32,19|",
    "0|1|0|1|0|000000|110000|000000|000000|13,0,13,19,32,19|",
    "1|1|0|1|0|000000|000000|000000|000000|13,13,0,19,19,32|",
    "0|1|0|1|0|000000|000000|000000|000000|13,13,0,19,19,32|",
    "0|1|0|1|0|000000|010000|000000|000000|0,0,12,32,48,20|",
    "0|1|0|1|0|000000|010000|000000|000000|12,0,0,20,48,32|",
    "0|0|0|0|0|000000|100000|000000|000000|2,0,2,30,3,30|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,4,30;14,4,14,18,28,18|",
    "0|1|0|1|0|000000|000000|010000|000000|0,0,0,4,32,8;0,0,24,4,32,32;4,0,0,8,32,4;4,0,28,8,32,32;24,0,0,32,32,4;24,0,"
    "28,32,32,32;28,0,4,32,32,8;28,0,24,32,32,28;0,6,8,32,8,24;4,6,4,28,8,8;4,6,24,28,8,28;8,6,0,24,32,4;8,6,28,24,32,"
    "32;0,8,8,4,32,24;28,8,8,32,32,24|",
    "0|1|0|1|0|100000|111111|100000|100000|0,0,0,32,26,32;8,26,8,24,32,24|0,0,0,32,26,32;8,26,8,24,32,24",
    "0|1|0|1|0|100000|101111|100000|100000|0,0,0,32,26,32|0,0,0,32,26,32",
    "0|1|0|1|0|000000|110000|000000|000000|2,0,2,30,32,30|",
    "0|0|0|0|0|000000|000000|000000|000000|12,14,2,20,24,10|",
    "0|0|0|0|0|000000|000000|000000|000000|12,14,22,20,24,30|",
    "0|0|0|0|0|000000|000000|000000|000000|2,14,12,10,24,20|",
    "0|0|0|0|0|000000|000000|000000|000000|22,14,12,30,24,20|",
    "0|0|0|0|0|000000|000000|000000|000000|10,10,2,22,24,14|",
    "0|0|0|0|0|000000|000000|000000|000000|10,10,18,22,24,30|",
    "0|0|0|0|0|000000|000000|000000|000000|2,10,10,14,24,22|",
    "0|0|0|0|0|000000|000000|000000|000000|18,10,10,30,24,22|",
    "0|0|0|0|0|000000|000000|000000|000000|8,6,2,24,24,18|",
    "0|0|0|0|0|000000|000000|000000|000000|8,6,14,24,24,30|",
    "0|0|0|0|0|000000|000000|000000|000000|2,6,8,18,24,24|",
    "0|0|0|0|0|000000|000000|000000|000000|14,6,8,30,24,24|",
    "0|0|0|0|0|000000|000000|000000|000000|10,16,24,22,22,32;6,18,18,10,22,32;10,18,18,26,22,24;22,18,24,26,22,32|",
    "0|0|0|0|0|000000|000000|000000|000000|10,16,0,22,22,8;6,18,0,10,22,14;10,18,8,26,22,14;22,18,0,26,22,8|",
    "0|0|0|0|0|000000|000000|000000|000000|24,16,10,32,22,22;18,18,6,24,22,26;24,18,6,32,22,10;24,18,22,32,22,26|",
    "0|0|0|0|0|000000|000000|000000|000000|0,16,10,8,22,22;0,18,6,14,22,10;0,18,22,14,22,26;8,18,10,14,22,22|",
    "0|0|0|0|0|000000|000000|000000|000000|8,12,20,24,22,32;2,16,12,8,22,32;8,16,12,30,22,20;24,16,20,30,22,32|",
    "0|0|0|0|0|000000|000000|000000|000000|8,12,0,24,22,12;2,16,0,8,22,20;8,16,12,30,22,20;24,16,0,30,22,12|",
    "0|0|0|0|0|000000|000000|000000|000000|20,12,8,32,22,24;12,16,2,20,22,30;20,16,2,32,22,8;20,16,24,32,22,30|",
    "0|0|0|0|0|000000|000000|000000|000000|0,12,8,12,22,24;0,16,2,20,22,8;0,16,24,20,22,30;12,16,8,20,22,24|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,10,22,12,22|",
    "0|0|0|0|0|000000|100000|000000|000000|8,0,8,24,16,24|",
    "0|0|0|0|0|000000|000000|000000|000000|8,8,16,24,24,32|",
    "0|0|0|0|0|000000|000000|000000|000000|8,8,0,24,24,16|",
    "0|0|0|0|0|000000|000000|000000|000000|16,8,8,32,24,24|",
    "0|0|0|0|0|000000|000000|000000|000000|0,8,8,16,24,24|",
    "0|0|0|0|0|000000|100000|000000|000000|6,0,6,26,16,26|",
    "0|0|0|0|0|000000|000000|000000|000000|6,8,16,26,24,32|",
    "0|0|0|0|0|000000|000000|000000|000000|6,8,0,26,24,16|",
    "0|0|0|0|0|000000|000000|000000|000000|16,8,6,32,24,26|",
    "0|0|0|0|0|000000|000000|000000|000000|0,8,6,16,24,26|",
    "0|1|0|1|0|000000|110000|000000|000000|4,0,4,28,8,28;8,8,6,24,10,26;12,10,8,20,32,24;6,20,0,12,32,32;12,20,0,26,32,"
    "8;12,20,24,26,32,32;20,20,8,26,32,24|",
    "0|1|0|1|0|000000|110000|000000|000000|4,0,4,28,8,28;6,8,8,26,10,24;8,10,12,24,32,20;0,20,6,8,32,26;8,20,6,32,32,"
    "12;8,20,20,32,32,26;24,20,12,32,32,20|",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,12,32|0,0,0,32,12,32",
    "0|1|0|1|0|000000|100000|010000|000000|12,0,12,20,22,20;8,8,8,12,22,24;12,8,8,24,22,12;12,8,20,24,22,24;20,8,12,24,"
    "22,20;0,20,0,8,22,32;8,20,0,32,22,8;8,20,24,32,22,32;24,20,8,32,22,24;0,22,0,4,32,32;4,22,0,32,32,4;4,22,28,32,32,"
    "32;28,22,4,32,32,28|",
    "0|1|0|1|0|000000|000000|010000|000000|8,8,8,24,22,24;12,8,0,20,16,8;0,20,0,8,22,32;8,20,0,32,22,8;8,20,24,32,22,"
    "32;24,20,8,32,22,24;0,22,0,4,32,32;4,22,0,32,32,4;4,22,28,32,32,32;28,22,4,32,32,28|",
    "0|1|0|1|0|000000|000000|010000|000000|8,8,8,24,22,24;12,8,24,20,16,32;0,20,0,8,22,32;8,20,0,32,22,8;8,20,24,32,22,"
    "32;24,20,8,32,22,24;0,22,0,4,32,32;4,22,0,32,32,4;4,22,28,32,32,32;28,22,4,32,32,28|",
    "0|1|0|1|0|000000|000000|010000|000000|0,8,12,24,16,20;8,8,8,24,22,12;8,8,20,24,22,24;8,16,12,24,22,20;0,20,0,8,22,"
    "32;8,20,0,32,22,8;8,20,24,32,22,32;24,20,8,32,22,24;0,22,0,4,32,32;4,22,0,32,32,4;4,22,28,32,32,32;28,22,4,32,32,"
    "28|",
    "0|1|0|1|0|000000|000000|010000|000000|8,8,8,24,22,24;24,8,12,32,16,20;0,20,0,8,22,32;8,20,0,32,22,8;8,20,24,32,22,"
    "32;24,20,8,32,22,24;0,22,0,4,32,32;4,22,0,32,32,4;4,22,28,32,32,32;28,22,4,32,32,28|",
    "0|0|0|0|0|100000|100000|100000|100000|0,0,0,32,2,32|",
    "0|0|0|0|0|000000|000000|000000|000000|12,12,0,20,20,32|",
    "0|0|0|0|0|000000|000000|000000|000000|0,12,12,32,20,20|",
    "0|0|0|0|0|000000|110000|000000|000000|12,0,12,20,32,20|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;6,6,0,26,26,6;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;6,6,0,26,26,6;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;6,6,0,26,26,6;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;6,6,0,26,26,6;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;6,6,0,26,26,6;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;6,6,0,26,26,6;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;6,6,0,26,26,6;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;6,6,0,26,26,6;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;6,6,26,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;6,6,0,26,26,6;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;6,6,0,26,26,6;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;6,6,0,26,26,6;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;6,6,0,26,26,6;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;6,6,0,26,26,6|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;6,6,0,26,26,6|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;6,6,0,26,26,6|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;6,6,0,26,26,6|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26;0,6,6,6,26,26|",
    "1|0|0|0|0|000000|110000|000000|000000|6,0,6,26,32,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26;0,6,6,6,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,26,26|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,32,26,26;6,6,0,26,26,6;6,6,26,26,26,32;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,0,26,26,32;26,6,6,32,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,32,26,26;6,6,0,26,26,6;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,0,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,32,26,26;6,6,0,26,26,6;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,0,26,26,26;26,6,6,32,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,32,26,26;6,6,0,26,26,6|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,0,26,26,26;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,32,26,26;6,6,26,26,26,32;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,6,26,26,32;26,6,6,32,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,32,26,26;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,6,26,26,32;26,6,6,32,26,26|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,32,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,6,32,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,32,26,26|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,6,32,26,26|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,26,26,26;6,6,0,26,26,6;6,6,26,26,26,32;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,0,26,26,32;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,26,26,26;6,6,0,26,26,6;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,0,26,26,32|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,26,26,26;6,6,0,26,26,6;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,0,26,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,26,26,26;6,6,0,26,26,6|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,0,26,26,26|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,26,26,26;6,6,26,26,26,32;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,6,26,26,32;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,26,26,26;6,6,26,26,26,32|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,6,26,26,32|",
    "1|0|0|0|0|000000|010000|000000|000000|0,6,6,26,26,26;6,26,6,26,32,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,6,6,26,32,26|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,26,26,26|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,6,26,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|0,0,0,32,32,32|",
    "0|0|0|0|0|000000|100000|000000|000000|10,-2,10,22,6,22|",
    "0|0|0|0|0|000000|100000|000000|000000|6,-2,6,26,10,26|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,6,24,14,24|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,14,30|",
    "0|1|0|1|0|000000|110000|000000|000000|2,0,4,30,32,28|",
    "1|1|0|1|0|000000|100000|000000|000000|6,0,6,26,20,26|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,6,26,20,26|",
    "1|0|0|0|0|000000|100000|000000|000000|12,0,12,20,12,20|",
    "0|0|0|0|0|000000|100000|000000|000000|12,0,12,20,12,20|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,12,26|",
    "0|0|0|0|0|000000|100000|000000|000000|6,0,6,26,12,26|",
    "1|0|0|0|0|000000|100000|000000|000000|4,0,4,28,12,28|",
    "0|0|0|0|0|000000|100000|000000|000000|4,0,4,28,12,28|",
    "1|0|0|0|0|000000|100000|000000|000000|4,0,4,28,14,28|",
    "0|0|0|0|0|000000|100000|000000|000000|4,0,4,28,14,28|",
    "1|1|0|1|0|000000|000000|000000|000000|10,10,10,22,22,22|",
    "0|1|0|1|0|000000|000000|000000|000000|10,10,10,22,22,22|",
    "0|1|0|1|0|000000|000000|000000|000000|5,0,5,11,32,11|",
    "1|0|0|0|0|010000|010000|010000|000000|0,0,0,4,32,4;0,0,28,4,32,32;28,0,0,32,32,4;28,0,28,32,32,32;0,28,4,32,32,28;"
    "4,28,0,28,32,4;4,28,28,28,32,32|",
    "0|0|0|0|0|010000|010000|010000|000000|0,0,0,4,32,4;0,0,28,4,32,32;28,0,0,32,32,4;28,0,28,32,32,32;0,28,4,32,32,28;"
    "4,28,0,28,32,4;4,28,28,28,32,32|",
    "0|1|0|1|0|000000|010000|000000|000000|4,0,12,8,26,20;24,0,12,28,26,20;8,8,4,24,32,28;4,14,10,8,26,12;4,14,20,8,26,"
    "22;24,14,10,28,26,12;24,14,20,28,26,22|",
    "0|1|0|1|0|000000|010000|000000|000000|12,0,4,20,26,8;12,0,24,20,26,28;4,8,8,28,32,24;10,14,4,12,26,8;10,14,24,12,"
    "26,28;20,14,4,22,26,8;20,14,24,22,26,28|",
    "0|1|0|1|0|000000|000000|000000|000000|8,4,0,24,28,24;4,10,6,8,22,18;24,10,6,28,22,18;4,12,18,8,20,32;24,12,18,28,"
    "20,32|",
    "0|1|0|1|0|000000|000000|000000|000000|8,4,8,24,28,32;4,10,14,8,22,26;24,10,14,28,22,26;4,12,0,8,20,14;24,12,0,28,"
    "20,14|",
    "0|1|0|1|0|000000|000000|000000|000000|0,4,8,24,28,24;6,10,4,18,22,8;6,10,24,18,22,28;18,12,4,32,20,8;18,12,24,32,"
    "20,28|",
    "0|1|0|1|0|000000|000000|000000|000000|8,4,8,32,28,24;14,10,4,26,22,8;14,10,24,26,22,28;0,12,4,14,20,8;0,12,24,14,"
    "20,28|",
    "0|1|0|1|0|000000|100000|000000|000000|8,0,4,24,24,28;4,6,10,8,18,22;24,6,10,28,18,22;4,18,12,8,32,20;24,18,12,28,"
    "32,20|",
    "0|1|0|1|0|000000|100000|000000|000000|4,0,8,28,24,24;10,6,4,22,18,8;10,6,24,22,18,28;12,18,4,20,32,8;12,18,24,20,"
    "32,28|",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,4,32;8,4,8,24,28,24|0,0,0,32,4,32;8,4,8,24,28,24",
    "0|1|0|1|0|100000|100000|100000|100000|0,0,0,32,18,32|0,0,0,32,18,32",
    "0|1|0|1|0|000000|110011|000000|000000|0,0,8,32,32,24|",
    "0|1|0|1|0|000000|111100|000000|000000|8,0,0,24,32,32|",
    "0|1|0|1|0|000000|010000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;14,26,14,18,32,18|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;14,26,0,18,30,26|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;14,26,6,18,30,32|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;0,26,14,26,30,18|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;6,26,14,32,30,18|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;14,26,0,18,30,32|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,8,24,12,24;10,12,10,22,26,22;0,26,14,32,30,18|",
    "1|1|0|1|0|000000|000000|000000|000000|10,2,10,22,16,22;12,16,12,20,20,20|",
    "0|1|0|1|0|000000|000000|000000|000000|10,2,10,22,16,22;12,16,12,20,20,20|",
    "1|1|0|1|0|000000|100000|000000|000000|10,0,10,22,14,22;12,14,12,20,18,20|",
    "0|1|0|1|0|000000|100000|000000|000000|10,0,10,22,14,22;12,14,12,20,18,20|",
    "1|1|0|1|0|100000|100000|100000|000000|0,0,0,32,14,32|",
    "0|1|0|1|0|100000|100000|100000|000000|0,0,0,32,14,32|",
    "0|1|0|1|0|101111|101111|111111|101111|0,0,0,32,4,32;0,4,0,4,32,32;4,4,0,32,32,4;4,4,28,32,32,32;28,4,4,32,32,28|",
    "1|1|0|1|0|111111|111111|111111|000000|2,0,2,30,30,30|",
    "1|0|0|0|0|000000|100000|000000|000000|14,0,14,18,12,18|",
    "0|0|0|0|0|000000|100000|000000|000000|14,0,14,18,12,18|",
    "1|0|0|0|0|000000|100000|000000|000000|10,0,12,22,12,18|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,12,22,12,18|",
    "1|0|0|0|0|000000|100000|000000|000000|10,0,12,20,12,22|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,12,20,12,22|",
    "1|0|0|0|0|000000|100000|000000|000000|10,0,10,22,12,20|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,10,22,12,20|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,16,30;14,16,14,18,28,18|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,18,26,26,32|",
    "0|0|0|0|0|000000|000000|000000|000000|6,6,18,26,26,32|",
    "1|0|0|0|0|000000|000000|000000|000000|0,6,6,14,26,26|",
    "0|0|0|0|0|000000|000000|000000|000000|0,6,6,14,26,26|",
    "1|0|0|0|0|000000|000000|000000|000000|6,6,0,26,26,14|",
    "0|0|0|0|0|000000|000000|000000|000000|6,6,0,26,26,14|",
    "1|0|0|0|0|000000|000000|000000|000000|18,6,6,32,26,26|",
    "0|0|0|0|0|000000|000000|000000|000000|18,6,6,32,26,26|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,14,26|",
    "0|0|0|0|0|000000|100000|000000|000000|6,0,6,26,14,26|",
    "1|0|0|0|0|000000|010000|000000|000000|6,18,6,26,32,26|",
    "0|0|0|0|0|000000|010000|000000|000000|6,18,6,26,32,26|",
    "1|1|0|1|0|000000|000000|000000|000000|6,6,18,26,26,32|",
    "0|1|0|1|0|000000|000000|000000|000000|6,6,18,26,26,32|",
    "1|1|0|1|0|000000|000000|000000|000000|0,6,6,14,26,26|",
    "0|1|0|1|0|000000|000000|000000|000000|0,6,6,14,26,26|",
    "1|1|0|1|0|000000|000000|000000|000000|6,6,0,26,26,14|",
    "0|1|0|1|0|000000|000000|000000|000000|6,6,0,26,26,14|",
    "1|1|0|1|0|000000|000000|000000|000000|18,6,6,32,26,26|",
    "0|1|0|1|0|000000|000000|000000|000000|18,6,6,32,26,26|",
    "1|1|0|1|0|000000|100000|000000|000000|6,0,6,26,14,26|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,6,26,14,26|",
    "1|1|0|1|0|000000|010000|000000|000000|6,18,6,26,32,26|",
    "0|1|0|1|0|000000|010000|000000|000000|6,18,6,26,32,26|",
    "1|1|0|1|0|000000|000000|000000|000000|6,6,22,26,26,32|",
    "0|1|0|1|0|000000|000000|000000|000000|6,6,22,26,26,32|",
    "1|1|0|1|0|000000|000000|000000|000000|0,6,6,10,26,26|",
    "0|1|0|1|0|000000|000000|000000|000000|0,6,6,10,26,26|",
    "1|1|0|1|0|000000|000000|000000|000000|6,6,0,26,26,10|",
    "0|1|0|1|0|000000|000000|000000|000000|6,6,0,26,26,10|",
    "1|1|0|1|0|000000|000000|000000|000000|22,6,6,32,26,26|",
    "0|1|0|1|0|000000|000000|000000|000000|22,6,6,32,26,26|",
    "1|1|0|1|0|000000|100000|000000|000000|6,0,6,26,10,26|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,6,26,10,26|",
    "1|1|0|1|0|000000|010000|000000|000000|6,22,6,26,32,26|",
    "0|1|0|1|0|000000|010000|000000|000000|6,22,6,26,32,26|",
    "1|1|0|1|0|000000|000000|000000|000000|6,6,24,26,26,32|",
    "0|1|0|1|0|000000|000000|000000|000000|6,6,24,26,26,32|",
    "1|1|0|1|0|000000|000000|000000|000000|0,6,6,8,26,26|",
    "0|1|0|1|0|000000|000000|000000|000000|0,6,6,8,26,26|",
    "1|1|0|1|0|000000|000000|000000|000000|6,6,0,26,26,8|",
    "0|1|0|1|0|000000|000000|000000|000000|6,6,0,26,26,8|",
    "1|1|0|1|0|000000|000000|000000|000000|24,6,6,32,26,26|",
    "0|1|0|1|0|000000|000000|000000|000000|24,6,6,32,26,26|",
    "1|1|0|1|0|000000|100000|000000|000000|6,0,6,26,8,26|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,6,26,8,26|",
    "1|1|0|1|0|000000|010000|000000|000000|6,24,6,26,32,26|",
    "0|1|0|1|0|000000|010000|000000|000000|6,24,6,26,32,26|",
    "1|1|0|1|0|000000|000000|000000|000000|8,8,26,24,24,32|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,26,24,24,32|",
    "1|1|0|1|0|000000|000000|000000|000000|0,8,8,6,24,24|",
    "0|1|0|1|0|000000|000000|000000|000000|0,8,8,6,24,24|",
    "1|1|0|1|0|000000|000000|000000|000000|8,8,0,24,24,6|",
    "0|1|0|1|0|000000|000000|000000|000000|8,8,0,24,24,6|",
    "1|1|0|1|0|000000|000000|000000|000000|26,8,8,32,24,24|",
    "0|1|0|1|0|000000|000000|000000|000000|26,8,8,32,24,24|",
    "1|1|0|1|0|000000|100000|000000|000000|8,0,8,24,6,24|",
    "0|1|0|1|0|000000|100000|000000|000000|8,0,8,24,6,24|",
    "1|1|0|1|0|000000|010000|000000|000000|8,26,8,24,32,24|",
    "0|1|0|1|0|000000|010000|000000|000000|8,26,8,24,32,24|",
    "15|1|0|1|0|111111|111111|111111|000000|0,0,0,32,32,32|",
    "1|0|0|0|0|000000|100000|000000|000000|6,0,6,26,28,26|",
    "0|0|0|0|0|000000|100000|000000|000000|6,0,6,26,28,26|",
    "1|1|0|1|0|000000|000000|000000|000000|12,12,0,20,20,32|",
    "0|1|0|1|0|000000|000000|000000|000000|12,12,0,20,20,32|",
    "1|1|0|1|0|000000|000000|000000|000000|0,12,12,32,20,20|",
    "0|1|0|1|0|000000|000000|000000|000000|0,12,12,32,20,20|",
    "1|1|0|1|0|000000|110000|000000|000000|12,0,12,20,32,20|",
    "0|1|0|1|0|000000|110000|000000|000000|12,0,12,20,32,20|",
    "1|1|0|1|0|000000|110000|000000|000000|10,0,10,22,32,22|",
    "0|1|0|1|0|000000|110000|000000|000000|10,0,10,22,32,22|",
    "1|1|0|1|0|000000|100000|000000|000000|10,0,10,22,22,22|",
    "0|1|0|1|0|000000|100000|000000|000000|10,0,10,22,22,22|",
    "1|1|0|1|0|000000|010000|000000|000000|10,10,10,22,32,22|",
    "0|1|0|1|0|000000|010000|000000|000000|10,10,10,22,32,22|",
    "1|1|0|1|0|000000|110000|000000|000000|8,0,8,24,32,24|",
    "0|1|0|1|0|000000|110000|000000|000000|8,0,8,24,32,24|",
    "1|1|0|1|0|000000|110000|000000|000000|6,0,6,26,32,26|",
    "0|1|0|1|0|000000|110000|000000|000000|6,0,6,26,32,26|",
    "1|1|0|1|0|000000|110000|000000|000000|4,0,4,28,32,28|",
    "0|1|0|1|0|000000|110000|000000|000000|4,0,4,28,32,28|",
    "1|1|0|1|0|000000|110000|000000|000000|6,0,6,18,32,18|",
    "0|1|0|1|0|000000|110000|000000|000000|6,0,6,18,32,18|",
    "1|1|0|1|0|000000|100000|000000|000000|6,0,6,18,22,18|",
    "0|1|0|1|0|000000|100000|000000|000000|6,0,6,18,22,18|",
    "1|1|0|1|0|000000|010000|000000|000000|6,10,6,18,32,18|",
    "0|1|0|1|0|000000|010000|000000|000000|6,10,6,18,32,18|",
    "1|1|0|1|0|000000|110000|000000|000000|4,0,4,20,32,20|",
    "0|1|0|1|0|000000|110000|000000|000000|4,0,4,20,32,20|",
    "1|1|0|1|0|000000|110000|000000|000000|2,0,2,22,32,22|",
    "0|1|0|1|0|000000|110000|000000|000000|2,0,2,22,32,22|",
    "1|1|0|1|0|000000|111010|000000|000000|0,0,0,24,32,24|",
    "0|1|0|1|0|000000|111010|000000|000000|0,0,0,24,32,24|",
    "0|0|0|0|0|010000|110000|010000|000000|12,0,12,20,32,20;0,16,0,12,32,32;12,16,0,32,32,12;12,16,20,32,32,32;20,16,"
    "12,32,32,20|",
    "1|0|0|0|0|000000|000000|000000|000000|0,22,0,32,30,32|",
    "0|0|0|0|0|000000|000000|000000|000000|0,22,0,32,30,32|",
    "1|0|0|0|0|000000|000000|000000|000000|0,22,0,32,26,32|",
    "0|0|0|0|0|000000|000000|000000|000000|0,22,0,32,26,32|",
    "1|1|0|1|0|000000|110000|000000|000000|2,0,2,30,32,30|",
    "1|0|0|0|0|000000|100000|000000|000000|8,0,8,24,16,24|",
    "0|0|0|0|0|100000|100000|100000|000000|0,0,0,32,2,32|",
}};

const std::string kBlockShapeIndexTable = join(
    {"AAABABABABABABABABABABABABABABABABABABABABABABABABABABABABABACACACACACACACACACACACACACACACACADACADACADACADACADACA"
     "DACADACADACADACADACADACADACADACADACADACADACADACADACADACADACACACABAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAEAE"
     "AEAEAEAEAEAEAEAEABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "FAFABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGA"
     "GAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAG"
     "AGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGA"
     "GAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAG"
     "AGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGA"
     "GAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAG"
     "AGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGA"
     "GAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGAGABABAHABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAIAJAIAJ"
     "AJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALA"
     "LAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJ"
     "AIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALA"
     "KALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAIAJAIAJAJAI"
     "AJAIAKALAKALALAKALAKAIAJAIAJAJAIAJAIAKALAKALALAKALAKAMANAMANAOANAOANAPANAPANAQANAQANADACADACADACADACADACADACADACA"
     "DACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACARASATAUAVAWABABABABABABAXAAAAAAAAAAAAAAAEAEAE"
     "ARASATAUAVAWABABABABABABAYAYAZAZAaAaAbAbAcAcAdAdAeAeAfAfAgAgAhAhAiAiAjAjABABABABABABABABABABABABABABABABAkAlAmAnA"
     "oApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXA"
     "BABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBYBYBYBYBYBYBY"
     "BYBYBYBYBYACACACACACACACACACACACACACACACACACABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBf"
     "BgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdB"
     "eBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBe"
     "BdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcB"
     "dBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBb"
     "BcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbB"
     "cBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBa"
     "BZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaB"
     "ZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBf"
     "BgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfB"
     "gBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBe"
     "BdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBbBcBbBcBdBeBdBeB"
     "dBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbBcBbBcBbBcBbBcBb"
     "BcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgBZBaBZBaBZBaBZBaBZBaBZBaBZBaBZBaBbBcBbBcBbB"
     "cBbBcBbBcBbBcBbBcBbBcBdBeBdBeBdBeBdBeBdBeBdBeBdBeBdBeBfBgBfBgBfBgBfBgBfBgBfBgBfBgBfBgABABACACACACACAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAFABA"
     "BABABABABABABABABABABABABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACABABABABACACACACACACACACBrBrBrBrBrBrBrBrABABABABABAB"
     "ABABAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsA"
     "XBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAX"
     "BsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXB"
     "sAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBs"
     "AXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsA"
     "XBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAX"
     "BsAXBsAXBsAXBsAXBsAXBsAXBsAXBsBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuB"
     "uBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBxByBzB0B1B2B3B4ADACADACADACADACADACADACADACADACADACADACAkAlAmAnAoAp"
     "AqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsA"
     "XBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsB5B6B7B8B7B8B7B8B5B6B7B8B7B8B7"
     "B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B"
     "8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8"
     "B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B"
     "5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5"
     "B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B"
     "6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6"
     "B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B"
     "7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7"
     "B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5",
     "B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B"
     "6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6"
     "B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B"
     "7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7"
     "B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B"
     "8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B5B6B7B8B7B8B7B8B9B+B9B+"
     "B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/"
     "CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/CAB9B+B9B+B/CAB/"
     "CAACACACACACACACACACACACACACACACACACACACACACACACACBYBYBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtB"
     "tBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "ABABABABACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACCBCCCDCECFCGCHCIAFABABBUBVBWBXABABAkA"
     "lAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHDIDIDIDIDIDIDIDIDIDIDIDIDIDIDIDIACABACACACACACACACACACACACACACACA"
     "CACABABABABDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoABDpABABABABABABABACACACACACACACACACAC"
     "ABACACABABABABABABABABDqDrDsDtDuDvDwDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxD"
     "xDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxDxAHAHAHAHAHAHAHAHAHAHAHAHAHAHAHAHDyBuDyBuDzD0DzD0DyBuDyBuD1D2D1"
     "D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD"
     "0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2"
     "DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D"
     "5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5"
     "BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4B"
     "vD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4Bv"
     "D4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD"
     "3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3"
     "BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyB"
     "uD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBu"
     "DzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD"
     "1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDz"
     "D0DzD0D5BtD5BtD1D2D1D2ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZEaEbEcEdEeEfEaEbEcEdEeEfEaEbEcEdEeEfEaEbEcEdEeEfEaEbEcEdEeEfE"
     "aEbEcEdEeEfEaEbEcEdEeEfEaEbEcEdEeEfEaEbEcEdEeEfD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZABABACACACACACACACACACACACACACACACACACACACACACACACACAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAE"
     "AEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEA"
     "EAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAE"
     "AAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEA"
     "AAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAA"
     "AEBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A"
     "7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJABABEiABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaC"
     "bCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCg"
     "ChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C"
     "+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmD"
     "nDoAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJACACACACAVEjEjEjEjEjEjEjEjEkEkEkEkEkEkEkEkACElElElElEmEmEmEmABEnABABEoEpEqErEsEtEuEvEwExEyEzE"
     "0E1E2E3E4E5E6E7AkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJABABBhBiBhBiBhBiBhBiACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACABAkAlAmAnA"
     "oApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJABABABABABABABABABABABABAFCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVC"
     "WCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCj"
     "CkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C"
     "5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHE8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8ACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACE9E9E9E9"
     "E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFDFDFEFEFFFFFGFGFHFHFIFIFHFHFIFIFHFHFIFIB"
     "hBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYDx"
     "DxDxDxDxDxDxDxDxDxDxDxDxDxDxDxFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJABABFKFLFMFNFOFKFLF"
     "MFNFOABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJADACADACADACADACADACADACADACADACADACADACADACADACABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABD6D7D8D9D+D/EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZD6D7D8D9D+D/"
     "EAEBECEDEEEFEGEHEIEJEKELEMENEOEPEQERESETEUEVEWEXEYEZAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAFAFAHAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAADyBuDyBuDzD0DzD0DyBuDyB"
     "uD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2ABABABAk"
     "AlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABABABABABFPFPFPFPFPFPFPFPFPFPFPFPFPFPFPFPABABABABBUBVBWBXA"
     "BABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABACACACACACACACACAAAAAAAABYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYB"
     "YBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "BYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYB"
     "YBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "BYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYB"
     "YBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "BYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/BSBTAyAzBEBFA2A3",
     "BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABB"
     "UBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBW"
     "BXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABABBUBVBWBXABABABABABBYBYEgEgBYBYEgEgBYBYEgEgBYB"
     "YEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBY"
     "EgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYE"
     "hEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEh"
     "EhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgE"
     "gBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBYBYEgEg"
     "BYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoD"
     "JDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDh"
     "DiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZD"
     "aDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDS"
     "DTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKD"
     "LDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDj"
     "DkDlDmDnDoBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtB"
     "tBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBv"
     "BwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvB"
     "wBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBt"
     "BtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtB"
     "tBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBv"
     "BuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvB"
     "uBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBt"
     "BtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtB"
     "tBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBv"
     "BwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvB"
     "uBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtFQFRFQFRFSFSFTFUFVFWFXFYFZFaFbFcFdFeFfFgFhFiFjFkFlFmFnFoFpFqFrFsFt"
     "FuFvFwFxFyFzF0F1F2F3F4F5F6F7F8F9F+F/"
     "GAGBGCGDGEGFGGGHGIGJGKGLGMGNGOGPGQGRGSGTGTGTGTGTGTABBUBVBWBXABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A"
     "5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJABACACACGUACGVACGVACGVACGVACACACACACACBrADABABABABABABABABABABABABABABABABABABABABABABABABAFA"
     "FAFAFAFAFAFAFABABABABABABAAABABABABABABABABABABABABAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAF"
     "AFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFA"
     "FAFAFAFAFAFAFAFAFAFAFAFAFAFAFABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A"
     "2A3A4A5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXA"
     "BABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABABABABABABABAB"
     "ABABABABABABABABABADADADADADADADADADADADADADADADADADADADADADADADADADADADABGWGWGWGXGXGXGXGXGXGXGXGXGYGYGYGZGaGZGaG"
     "ZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaABABABABABABABABABABCNBYCNBYCNBYCNBYCNBYADACADACADACADACAD"
     "ACCNBYCNBYCNBYCNBYCNBYADACADACADACADACADACCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNBYCNB"
     "YCNBYCNBYADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACGbGcGdGeGfGgGhGiABGjGkBs"
     "GlGlGlGlGlGlGlGlGlGlGlGlE8AAAAAEAEAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXA"
     "BABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQ"
     "CRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdC"
     "eCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCz"
     "C0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCd",
     "CdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyC"
     "zCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVC"
     "VCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCj"
     "CjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C"
     "5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABGoGoGpGpGqGrGsGtGuGuGvGvGwGwGwGwGwGwGwGwGwGwGw"
     "GwGwGwGwGwABGxGxGxGxGyGyGyGyGzGzGzGzG0G0G0G0G0G0G0G0G1G1G2G2G3G3G4G4G5G5G5G5G6G6G6G6G7G8G9G+G7G8G9G+G7G8G9G+"
     "G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/"
     "HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/"
     "HAACACACACABABABABABABABABABABABABABACABAAAAABABABABABABABABABABABABABACABACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAAABABBUBVBWBXABABBUBVBWBXABABBYBYBYBYDJDKDL"
     "DMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjDkDlDmDnDoDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDhDiDjD"
     "kDlDmDnDoDyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5Bt"
     "DzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD"
     "1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2BYBYEgEgBYBYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhBYBYEgEgBY"
     "BYEgEgBYBYEgEgBYBYEgEgBYBYEhEhBYBYEhEhBYBYEhEhBYBYEhEhAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBt"
     "BtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvB"
     "vBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBs"
     "AXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsAXBsABABABABABABABABABABABABABABABABA"
     "BABABABAFHBHBHBHBHBHBHBHBHBABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABHCABABABABABABABABABE8E8E8E8ABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A"
     "3A4A5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHBUBVBWBXABABABABABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA"
     "0A1A2A3A4A5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBYBYACACACACACACACACACACACACACACACACACACACACACACACACCJCKCKCLCMCMCNCOCOBYCPCPCQCRC"
     "RCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCn"
     "CnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C"
     "1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABABHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJH"
     "KHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHG"
     "HFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKH"
     "JHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHF"
     "HGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJH"
     "KHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLABHMHNHOHPHQ"
     "HRHSHTHUHVHWHXABHYHZHaHbHcHdHeHfHgHhHiHjHkHlHmHnHoHpHqHrHsHtHuHvHwHxHyHzH0H1H2H3H4H5H6H7H8H9H+H/"
     "IAIBICIDIEIFIGIHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A"
     "8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABABABABABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A"
     "3A4A5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A"
     "8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABABABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A"
     "5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1",
     "C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A"
     "9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaCbCbCcCdCdCeC"
     "fCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCk"
     "ClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHIIADBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXB"
     "WBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBW"
     "BXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWB"
     "XBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBX"
     "BWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXB"
     "WBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBW"
     "BXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWB"
     "XBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBX"
     "BWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXABCNC"
     "NBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCN"
     "BYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNBYBYCNCNB"
     "YBYCNCNBYBYCNCNBYBYCNCNBYCNABABBWBWBWBWBWBWBWBWABABABABABABABABABABABABABABABABABABABABABABABABABABABAkAlAmAnAoAp"
     "AqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXA"
     "BABBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBt"
     "BtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvB"
     "vBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBv"
     "BuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwB"
     "uBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBv"
     "BvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvB"
     "vBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBt"
     "BuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtB"
     "uBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBt"
     "BtBuBuBtBtDyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5B"
     "tDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4Bv"
     "D1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvD"
     "zD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1"
     "D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD"
     "0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2"
     "D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1D2DyBuDyBuDzD0D"
     "zD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD0D5BtD5BtD1D2D1"
     "D2DyBuDyBuDzD0DzD0DyBuDyBuD1D2D1D2D3BwD3BwDzD0DzD0D3BwD3BwD1D2D1D2D4BvD4BvDzD0DzD0D4BvD4BvD1D2D1D2D5BtD5BtDzD0DzD"
     "0D5BtD5BtD1D2D1D2AHAHAHAHAHAHAHAHAHAHAHAHAHAHAHAHABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "BhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiB"
     "lBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBp"
     "BqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhB"
     "iBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIK"
     "IJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKI"
     "JIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJ"
     "IKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJI"
     "KIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKIJIKILIMILIM"
     "INIOINIOILIMILIMINIOINIOIPIQIPIQIPIQIPIQILIMILIMINIOINIOILIMILIMINIOINIOIPIQIPIQIPIQIPIQILIMILIMINIOINIOILIMILIMI"
     "NIOINIOIPIQIPIQIPIQIPIQILIMILIMINIOINIOILIMILIMINIOINIOIPIQIPIQIPIQIPIQILIMILIMINIOINIOILIMILIMINIOINIOIPIQIPIQIP"
     "IQIPIQILIMILIMINIOINIOILIMILIMINIOINIOIPIQIPIQIPIQIPIQILIMILIMINIOINIOILIMILIMINIOINIOIPIQIPIQIPIQIPIQILIMILIMINI"
     "OINIOILIMILIMINIOINIOIPIQIPIQIPIQIPIQABIRISIRISITIUIVIWIXIYIXIYIZIaIZIaIbIcIbIcIRISIRISITIUIVIWIXIYIXIYIZIaIZIaIb"
     "IcIbIcIdIeIdIeIfIgIhIiIjIkIjIkIlImIlImInIoInIoIdIeIdIeIfIgIhIiIjIkIjIkIlImIlImInIoInIoACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACIpIpFPACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABIqIrIqIrIsItADACIqIrIqIrIsItADACIqIrIqI"
     "rIsItADACIqIrIqIrIsItADACADACADACADACADACADACADACADACADACADACADACADACADACAEAAABDpABABABABAkAlAmAnAoApAqArAsAtAuAv"
     "AwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaC"
     "bCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCg"
     "ChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C"
     "+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaC"
     "bCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCg"
     "ChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C"
     "+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaC"
     "bCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCg"
     "ChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C"
     "+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABCJCKCKCLCMCMCNCOCOBYCPCPCQCRCRCSCTCTCUCVCVCWCXCXCQCRCRCSCTCTCUCVCVCWCXCXCYCZCZCaC"
     "bCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCgChChCiCjCjCkClClCmCnCnCYCZCZCaCbCbCcCdCdCeCfCfCgChChCiCjCjCkClClCmCnCnCg"
     "ChChCiCjCjCkClClCmCnCnCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C1C2C3C3C4C5C5C6C7C7C8C9C9C"
     "+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHCoCpCpCqCrCrCsCtCtCuCvCvCwCxCxCyCzCzC0C1C1C2C3C3CwCxCxCyCzCzC0C1C"
     "1C2C3C3C4C5C5C6C7C7C8C9C9C+C/C/DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHC4C5C5C6C7C7C8C9C9C+C/C/"
     "DADBDBDCDDDDDEDFDFDGDHDHDADBDBDCDDDDDEDFDFDGDHDHABABABABABABABABABABE8E8ABABABABABABABABABACABIuEnIuEnIuEnIuEnIuE"
     "nIuEnIuEnIuEnABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAFAF"
     "AFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFIvE9ABIwIwIwIwIwIwIwIwIwIwIwI"
     "wIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIwIw"
     "IwIwIwIwIwIwIwIwIwIwIwIwIwACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACE8E8AC"});

constexpr std::array<std::string_view, 924> kBlockOutlines = {{
    "0|0.25|0.2||",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,1.0|0.0,0.0,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.75,0.875|",
    "1|0.25|0.2|0.4375,0.8125,0.4375,0.5625,1.0,0.5625|",
    "1|0.25|0.2|0.4375,0.0,0.4375,0.5625,1.0,0.5625|",
    "1|0.25|0.2|0.4375,0.625,0.4375,0.5625,1.0,0.5625|",
    "1|0.25|0.2|0.4375,0.4375,0.4375,0.5625,1.0,0.5625|",
    "1|0.25|0.2|0.4375,0.1875,0.4375,0.5625,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.1875,0.5625,0.1875;0.8125,0.0,0.0,1.0,0.5625,0.1875;0.0,0.1875,0.1875,1.0,0.5625,1.0;0."
    "1875,0.1875,0.0,0.8125,0.5625,0.1875|0.0,0.0,0.0,0.1875,0.5625,0.1875;0.8125,0.0,0.0,1.0,0.5625,0.1875;0.0,0.1875,"
    "0.1875,1.0,0.5625,1.0;0.1875,0.1875,0.0,0.8125,0.5625,0.1875",
    "0|0.25|0.2|0.0,0.0,0.8125,0.1875,0.5625,1.0;0.8125,0.0,0.8125,1.0,0.5625,1.0;0.0,0.1875,0.0,1.0,0.5625,0.8125;0."
    "1875,0.1875,0.8125,0.8125,0.5625,1.0|0.0,0.0,0.8125,0.1875,0.5625,1.0;0.8125,0.0,0.8125,1.0,0.5625,1.0;0.0,0.1875,"
    "0.0,1.0,0.5625,0.8125;0.1875,0.1875,0.8125,0.8125,0.5625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.1875,0.5625,0.1875;0.0,0.0,0.8125,0.1875,0.5625,1.0;0.0,0.1875,0.1875,1.0,0.5625,0.8125;"
    "0.1875,0.1875,0.0,1.0,0.5625,0.1875;0.1875,0.1875,0.8125,1.0,0.5625,1.0|0.0,0.0,0.0,0.1875,0.5625,0.1875;0.0,0.0,"
    "0.8125,0.1875,0.5625,1.0;0.0,0.1875,0.1875,1.0,0.5625,0.8125;0.1875,0.1875,0.0,1.0,0.5625,0.1875;0.1875,0.1875,0."
    "8125,1.0,0.5625,1.0",
    "0|0.25|0.2|0.8125,0.0,0.0,1.0,0.5625,0.1875;0.8125,0.0,0.8125,1.0,0.5625,1.0;0.0,0.1875,0.0,0.8125,0.5625,1.0;0."
    "8125,0.1875,0.1875,1.0,0.5625,0.8125|0.8125,0.0,0.0,1.0,0.5625,0.1875;0.8125,0.0,0.8125,1.0,0.5625,1.0;0.0,0.1875,"
    "0.0,0.8125,0.5625,1.0;0.8125,0.1875,0.1875,1.0,0.5625,0.8125",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0;0.0,0.25,0.0,1.0,0.3125,0.5|0.0,0.0,0.0,1.0,0.25,1.0;0.0,0.25,0.0,1.0,0.3125,"
    "0.5",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0|0.0,0.0,0.0,1.0,0.25,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0;0.0,0.25,0.5,1.0,0.3125,1.0|0.0,0.0,0.0,1.0,0.25,1.0;0.0,0.25,0.5,1.0,0.3125,"
    "1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0;0.0,0.25,0.0,0.5,0.3125,1.0|0.0,0.0,0.0,1.0,0.25,1.0;0.0,0.25,0.0,0.5,0.3125,"
    "1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0;0.5,0.25,0.0,1.0,0.3125,1.0|0.0,0.0,0.0,1.0,0.25,1.0;0.5,0.25,0.0,1.0,0.3125,"
    "1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0|",
    "0|0.25|0.2|0.0,0.0,0.25,1.0,1.0,1.0|0.0,0.0,0.25,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.75,1.0,1.0|0.0,0.0,0.0,0.75,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.75|0.0,0.0,0.0,1.0,1.0,0.75",
    "0|0.25|0.2|0.25,0.0,0.0,1.0,1.0,1.0|0.25,0.0,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.75,1.0|0.0,0.0,0.0,1.0,0.75,1.0",
    "0|0.25|0.2|0.0,0.25,0.0,1.0,1.0,1.0|0.0,0.25,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.8125,0.875|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.8125,1.0|",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.625,0.875|",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,1.0,0.875|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.25;0.375,0.375,0.25,0.625,0.625,1.0|0.0,0.0,0.0,1.0,1.0,0.25;0.375,0.375,0.25,0."
    "625,0.625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.25;0.375,0.375,0.25,0.625,0.625,1.25|0.0,0.0,0.0,1.0,1.0,0.25;0.375,0.375,0.25,0."
    "625,0.625,1.25",
    "0|0.25|0.2|0.75,0.0,0.0,1.0,1.0,1.0;0.0,0.375,0.375,0.75,0.625,0.625|0.75,0.0,0.0,1.0,1.0,1.0;0.0,0.375,0.375,0."
    "75,0.625,0.625",
    "0|0.25|0.2|0.75,0.0,0.0,1.0,1.0,1.0;-0.25,0.375,0.375,0.75,0.625,0.625|0.75,0.0,0.0,1.0,1.0,1.0;-0.25,0.375,0.375,"
    "0.75,0.625,0.625",
    "0|0.25|0.2|0.0,0.0,0.75,1.0,1.0,1.0;0.375,0.375,0.0,0.625,0.625,0.75|0.0,0.0,0.75,1.0,1.0,1.0;0.375,0.375,0.0,0."
    "625,0.625,0.75",
    "0|0.25|0.2|0.0,0.0,0.75,1.0,1.0,1.0;0.375,0.375,-0.25,0.625,0.625,0.75|0.0,0.0,0.75,1.0,1.0,1.0;0.375,0.375,-0.25,"
    "0.625,0.625,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,0.25,1.0,1.0;0.25,0.375,0.375,1.0,0.625,0.625|0.0,0.0,0.0,0.25,1.0,1.0;0.25,0.375,0.375,1."
    "0,0.625,0.625",
    "0|0.25|0.2|0.0,0.0,0.0,0.25,1.0,1.0;0.25,0.375,0.375,1.25,0.625,0.625|0.0,0.0,0.0,0.25,1.0,1.0;0.25,0.375,0.375,1."
    "25,0.625,0.625",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,1.0,0.625;0.0,0.75,0.0,0.375,1.0,1.0;0.375,0.75,0.0,1.0,1.0,0.375;0.375,0.75,0."
    "625,1.0,1.0,1.0;0.625,0.75,0.375,1.0,1.0,0.625|0.375,0.0,0.375,0.625,1.0,0.625;0.0,0.75,0.0,0.375,1.0,1.0;0.375,0."
    "75,0.0,1.0,1.0,0.375;0.375,0.75,0.625,1.0,1.0,1.0;0.625,0.75,0.375,1.0,1.0,0.625",
    "0|0.25|0.2|0.375,-0.25,0.375,0.625,1.0,0.625;0.0,0.75,0.0,0.375,1.0,1.0;0.375,0.75,0.0,1.0,1.0,0.375;0.375,0.75,0."
    "625,1.0,1.0,1.0;0.625,0.75,0.375,1.0,1.0,0.625|0.375,-0.25,0.375,0.625,1.0,0.625;0.0,0.75,0.0,0.375,1.0,1.0;0.375,"
    "0.75,0.0,1.0,1.0,0.375;0.375,0.75,0.625,1.0,1.0,1.0;0.625,0.75,0.375,1.0,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0;0.375,0.25,0.375,0.625,1.0,0.625|0.0,0.0,0.0,1.0,0.25,1.0;0.375,0.25,0.375,0."
    "625,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0;0.375,0.25,0.375,0.625,1.25,0.625|0.0,0.0,0.0,1.0,0.25,1.0;0.375,0.25,0.375,0."
    "625,1.25,0.625",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.5;0.0,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.0,1.0,1.0,0.5;0.0,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,1.0,1.0;0.5,0.0,0.0,1.0,1.0,0.5;0.5,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.0,0.5,1.0,1.0;0.5,0."
    "0,0.0,1.0,1.0,0.5;0.5,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.5;0.5,0.0,0.5,1.0,1.0,1.0;0.0,0.5,0.5,0.5,1.0,1.0|0.0,0.0,0.0,1.0,1.0,0.5;0.5,0."
    "0,0.5,1.0,1.0,1.0;0.0,0.5,0.5,0.5,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,1.0,0.5;0.0,0.5,0.5,1.0,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.0,0.5,1.0,0.5;0.0,0."
    "5,0.5,1.0,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.5,0.0,0.0,1.0,1.0,0.5;0.0,0.5,0.0,0.5,1.0,1.0;0.5,0.5,0.5,1.0,1.0,1.0|0.5,0.0,0.0,1.0,1.0,0.5;0.0,0."
    "5,0.0,0.5,1.0,1.0;0.5,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,0.5,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0."
    "5,0.0,0.5,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,1.0,1.0,0.5;0.5,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0."
    "5,0.0,1.0,1.0,0.5;0.5,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,0.5,1.0,0.5|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,0.5,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.5,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.0,1.0,0.5,1.0;0.5,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.5,1.0,1.0,1.0;0.0,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.5,1.0,1.0,1.0;0.0,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.5,1.0,1.0,1.0;0.5,0.0,0.0,1.0,1.0,0.5;0.0,0.5,0.0,0.5,1.0,0.5|0.0,0.0,0.5,1.0,1.0,1.0;0.5,0."
    "0,0.0,1.0,1.0,0.5;0.0,0.5,0.0,0.5,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,1.0,1.0;0.5,0.0,0.5,1.0,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.0,0.5,1.0,1.0;0.5,0."
    "0,0.5,1.0,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.5,0.0,0.5,1.0,1.0,1.0;0.0,0.5,0.0,0.5,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5|0.5,0.0,0.5,1.0,1.0,1.0;0.0,0."
    "5,0.0,0.5,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.5,0.5,1.0,1.0;0.0,0.5,0.0,1.0,1.0,0.5;0.5,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.5,0.5,1.0,1.0;0.0,0."
    "5,0.0,1.0,1.0,0.5;0.5,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.5,1.0,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0."
    "5,0.5,1.0,1.0,1.0;0.5,0.5,0.0,1.0,1.0,0.5",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,0.5,1.0,1.0;0.5,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0."
    "5,0.0,0.5,1.0,1.0;0.5,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.5,0.5,0.5,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.5,0.5,0.5,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.5,0.5,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.5,0.5,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,1.0,1.0;0.5,0.5,0.0,1.0,1.0,1.0|0.0,0.0,0.0,0.5,1.0,1.0;0.5,0.5,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,0.5,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.0,0.5,0.0,0.5,1.0,1.0",
    "0|0.25|0.2|0.5,0.0,0.0,1.0,1.0,1.0;0.0,0.5,0.0,0.5,1.0,1.0|0.5,0.0,0.0,1.0,1.0,1.0;0.0,0.5,0.0,0.5,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0;0.5,0.5,0.0,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0;0.5,0.5,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.5,0.0,1.0,1.0,1.0|0.0,0.5,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5,1.0|0.0,0.0,0.0,1.0,0.5,1.0",
    "1|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.625,0.6875|",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.375,0.6875|",
    "0|0.25|0.2|0.0,0.0,0.6875,1.0,0.25,1.0;0.0,0.25,0.8125,1.0,1.0,1.0;0.0,0.75,0.6875,1.0,1.0,0.8125|0.0,0.0,0.6875,"
    "1.0,0.25,1.0;0.0,0.25,0.8125,1.0,1.0,1.0;0.0,0.75,0.6875,1.0,1.0,0.8125",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,0.3125;0.0,0.25,0.0,1.0,1.0,0.1875;0.0,0.75,0.1875,1.0,1.0,0.3125|0.0,0.0,0.0,1.0,"
    "0.25,0.3125;0.0,0.25,0.0,1.0,1.0,0.1875;0.0,0.75,0.1875,1.0,1.0,0.3125",
    "0|0.25|0.2|0.6875,0.0,0.0,1.0,0.25,1.0;0.8125,0.25,0.0,1.0,1.0,1.0;0.6875,0.75,0.0,0.8125,1.0,1.0|0.6875,0.0,0.0,"
    "1.0,0.25,1.0;0.8125,0.25,0.0,1.0,1.0,1.0;0.6875,0.75,0.0,0.8125,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.3125,0.25,1.0;0.0,0.25,0.0,0.1875,1.0,1.0;0.1875,0.75,0.0,0.3125,1.0,1.0|0.0,0.0,0.0,0."
    "3125,0.25,1.0;0.0,0.25,0.0,0.1875,1.0,1.0;0.1875,0.75,0.0,0.3125,1.0,1.0",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,0.625,0.625|",
    "0|0.25|0.2|0.34375,0.1875,0.6875,0.65625,0.8125,1.0|",
    "0|0.25|0.2|0.34375,0.1875,0.0,0.65625,0.8125,0.3125|",
    "0|0.25|0.2|0.6875,0.1875,0.34375,1.0,0.8125,0.65625|",
    "0|0.25|0.2|0.0,0.1875,0.34375,0.3125,0.8125,0.65625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,1.0,0.9375;0.0625,0.9375,0.0625,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0625,1.0,1.0,0.9375;0.0,0.9375,0."
    "0625,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0;0.0625,0.9375,0."
    "0625,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0;0.0,0.9375,0.0625,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375;0.0625,0.9375,0."
    "0,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375;0.0,0.9375,0.0,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,1.0;0.0625,0.9375,0.0,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.9375,0.0,0.0,1.0,1.0,1.0;0.0,0.9375,0.0,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.9375,0.0,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.0625,0.9375,0."
    "0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0;0.0,0.9375,0.0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.9375,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.9375,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.0625,0.9375,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,1.0,1.0;0.0,0.9375,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.9375,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.9375,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0|",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.875,0.9375|0.0625,0.0,0.0625,0.9375,0.875,0.9375",
    "0|0.25|0.2|0.0625,0.0,0.0625,1.0,0.875,0.9375|0.0625,0.0,0.0625,1.0,0.875,0.9375",
    "0|0.25|0.2|0.0,0.0,0.0625,0.9375,0.875,0.9375|0.0,0.0,0.0625,0.9375,0.875,0.9375",
    "0|0.25|0.2|0.0625,0.0,0.0,0.9375,0.875,0.9375|0.0625,0.0,0.0,0.9375,0.875,0.9375",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.875,1.0|0.0625,0.0,0.0625,0.9375,0.875,1.0",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0;0."
    "9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,0.8125;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.9375,0.8125,1.0,1.0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.1875,0.0625,0.9375,0.8125,1.0,1.0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.9375,0.8125,1.0,1."
    "0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.9375,0.0625,0.1875,1.0,1.0,0."
    "8125|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,0.8125;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.1875,0.0625,0.9375,0.8125,1.0,1.0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.1875,0.0625,0.9375,0.8125,1.0,1."
    "0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.9375,0.8125,1."
    "0,1.0;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.9375,0.0625,0.1875,1.0,1.0,0."
    "8125|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.1875,1.0,0.0625,0.8125;0.9375,0.0625,0.1875,1.0,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,0.8125;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.9375,0.8125,1.0,1."
    "0|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0;0.0,0.0625,0.1875,0.0625,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0.0625,1."
    "0|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,0.8125;0.8125,0.0,0.1875,1.0,0.0625,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.1875,0.0625,0.9375,0.8125,1.0,1."
    "0|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0625,0.9375,0.8125,1."
    "0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,1.0;0.8125,0.0,0.1875,1.0,0.0625,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125;0.0,0.0625,0.1875,0.0625,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,1.0,0.0625,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.1875,1.0,0.0625,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,"
    "1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.1875,0.0625,0.0,0.8125,1.0,0.0625;0.1875,0.0625,0.9375,0.8125,1.0,1."
    "0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0625,0.0,0.8125,1.0,0."
    "0625|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,0.8125;0.1875,0.0625,0.0,0.8125,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0.8125;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.1875,0.0,0.8125,0.8125,0."
    "0625,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.0,0.8125,0.0625,0.1875|",
    "0|0.25|0.2|0.1875,0.0,0.0,0.8125,0.0625,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.1875,0.0625,0.9375,0.8125,1."
    "0,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,1.0;0.1875,0.0625,0.9375,0.8125,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0;0.0,0.0625,0.1875,0.0625,1.0,0."
    "8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.1875,0.0,0.8125,0.8125,0.0625,1.0|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125;0.0,0.0625,0.1875,0.0625,1.0,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.1875,0.8125,0.0625,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.0625,0.8125|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.25,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.375,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.75,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.875,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.9375,1.0|0.0,0.0,0.0,1.0,0.9375,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75|",
    "0|0.25|0.2|0.0,0.0,0.0,0.1875,1.0,1.0|0.0,0.0,0.0,0.1875,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.8125,1.0,1.0,1.0|0.0,0.0,0.8125,1.0,1.0,1.0",
    "0|0.25|0.2|0.8125,0.0,0.0,1.0,1.0,1.0|0.8125,0.0,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.1875|0.0,0.0,0.0,1.0,1.0,0.1875",
    "0|0.25|0.2|0.0,0.28125,0.875,1.0,0.78125,1.0|",
    "0|0.25|0.2|0.0,0.28125,0.0,1.0,0.78125,0.125|",
    "0|0.25|0.2|0.875,0.28125,0.0,1.0,0.78125,1.0|",
    "0|0.25|0.2|0.0,0.28125,0.0,0.125,0.78125,1.0|",
    "0|0.25|0.2|0.0625,0.0,0.4375,0.9375,0.625,0.5625|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125|",
    "0|0.25|0.2|0.4375,0.0,0.0625,0.5625,0.625,0.9375|",
    "0|0.25|0.2|0.0625,0.0,0.4375,0.9375,0.625,0.5625;0.0,0.875,0.375,1.0,1.0,0.625|0.0,0.875,0.375,1.0,1.0,0.625",
    "0|0.25|0.2|0.4375,0.0,0.0625,0.5625,0.625,0.9375;0.375,0.875,0.0,0.625,1.0,1.0|0.375,0.875,0.0,0.625,1.0,1.0",
    "0|0.25|0.2|0.3125,0.0,0.25,0.6875,0.375,0.75|",
    "0|0.25|0.2|0.25,0.0,0.3125,0.75,0.375,0.6875|",
    "0|0.25|0.2|0.3125,0.25,0.625,0.6875,0.75,1.0|",
    "0|0.25|0.2|0.3125,0.25,0.0,0.6875,0.75,0.375|",
    "0|0.25|0.2|0.625,0.25,0.3125,1.0,0.75,0.6875|",
    "0|0.25|0.2|0.0,0.25,0.3125,0.375,0.75,0.6875|",
    "0|0.25|0.2|0.3125,0.625,0.25,0.6875,1.0,0.75|",
    "0|0.25|0.2|0.25,0.625,0.3125,0.75,1.0,0.6875|",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.03125,0.9375|",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.0625,0.9375|",
    "0|0.25|0.2|0.3125,0.0,0.375,0.6875,0.0625,0.625|",
    "0|0.25|0.2|0.3125,0.0,0.375,0.6875,0.125,0.625|",
    "0|0.25|0.2|0.375,0.0,0.3125,0.625,0.0625,0.6875|",
    "0|0.25|0.2|0.375,0.0,0.3125,0.625,0.125,0.6875|",
    "0|0.25|0.2|0.3125,0.375,0.9375,0.6875,0.625,1.0|",
    "0|0.25|0.2|0.3125,0.375,0.875,0.6875,0.625,1.0|",
    "0|0.25|0.2|0.3125,0.375,0.0,0.6875,0.625,0.0625|",
    "0|0.25|0.2|0.3125,0.375,0.0,0.6875,0.625,0.125|",
    "0|0.25|0.2|0.9375,0.375,0.3125,1.0,0.625,0.6875|",
    "0|0.25|0.2|0.875,0.375,0.3125,1.0,0.625,0.6875|",
    "0|0.25|0.2|0.0,0.375,0.3125,0.0625,0.625,0.6875|",
    "0|0.25|0.2|0.0,0.375,0.3125,0.125,0.625,0.6875|",
    "0|0.25|0.2|0.3125,0.9375,0.375,0.6875,1.0,0.625|",
    "0|0.25|0.2|0.3125,0.875,0.375,0.6875,1.0,0.625|",
    "0|0.25|0.2|0.375,0.9375,0.3125,0.625,1.0,0.6875|",
    "0|0.25|0.2|0.375,0.875,0.3125,0.625,1.0,0.6875|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0|0.0,0.0,0.0,1.0,0.125,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.375,1.0|0.0,0.0,0.0,1.0,0.375,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.875,1.0|0.0,0.0,0.0,1.0,0.875,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75|0.25,0.0,0.25,0.75,1.5,0.75",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.25,0."
    "875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,"
    "0.75",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75|0.0,0.0,0."
    "3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875|0.0,0.0,0.3125,0.6875,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,0.6875,1.5,0.6875",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.75,0.6875,0.875,1.0|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0."
    "75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,0.875,1.0|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;"
    "0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.875,1.0|0.3125,0.0,0.3125,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.6875,0.6875,0.875,1.0|0.0,0.0,0.3125,0.6875,1.5,0.6875;"
    "0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.6875,0.6875,0.875,1.0|0.0,0.0,0.3125,0.6875,1.5,0.6875;0."
    "3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.75,0.6875,1.0,1.0|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.75,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,1.0,1.0|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0."
    "3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,1.0,1.0|0.3125,0.0,0.3125,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.6875,0.6875,1.0,1.0;0.3125,0.875,0.3125,0.6875,1.0,0."
    "6875|0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.6875,0.6875,1.0,1.0|0.0,0.0,0.3125,0.6875,1.5,0.6875;0."
    "3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0."
    "0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.0,0.6875,0.875,0.25;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;"
    "0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,0.6875|0.3125,0.0,0.0,0.6875,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125|0.0,0.0,0.3125,0.6875,1.5,0.6875;"
    "0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125|0.0,0.0,0.3125,0.6875,1.5,0.6875;0."
    "3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0|0.25,0.0,"
    "0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1."
    "5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0."
    "75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0|0.3125,0.0,0.0,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1."
    "0|0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0|"
    "0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,"
    "0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.3125,0.875,0.3125,0.6875,1.0,1.0|0.3125,0.0,0.0,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;"
    "0.3125,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0."
    "0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0|0."
    "0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,"
    "0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.0,0.6875,1.0,0.25;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0."
    "3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,1.0,0.6875|0.3125,0.0,0.0,0.6875,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.875,0.3125,0.6875,1.0,0."
    "6875|0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125|0.0,0.0,0.3125,0.6875,1.5,0.6875;0."
    "3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,"
    "0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.3125,0.875,0.0,0.6875,1.0,0.6875|0.3125,0.0,0.0,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0;"
    "0.3125,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0."
    "0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0|0."
    "0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0."
    "0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,0.75,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.75,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0|0.0,0.0,0.3125,0.75,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0."
    "25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,1.0,1.0|0.3125,0.0,0.0,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0."
    "3125,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,"
    "0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,0.6875,1.0,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0|0.0,"
    "0.0,0.3125,0.6875,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.75,0.0,0.3125,1.0,0.875,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.75,0.0,0."
    "3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.25,0.875,"
    "0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.0,0.875,"
    "0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75",
    "0|0.25|0.2|0.3125,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.0,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.75,0.6875,0.875,1.0;0.75,0.0,0.3125,1.0,0.875,0.6875|0.25,0.0,"
    "0.25,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,0.875,1.0;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.3125,0.6875,1.5,1.0;"
    "0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.6875,0.6875,0.875,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0."
    "3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.6875,0.6875,0.875,1.0;0.0,0.875,0.3125,0.6875,1.0,0.6875|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.75,0.6875,1.0,1.0;0.75,0.0,0.3125,1.0,0.875,0.6875|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,1.0,1.0;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,1.0,1.0;0.6875,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.3125,0.6875,1.5,1.0;0."
    "6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.6875,0.6875,1.0,1.0;0.3125,0.875,0.3125,0.6875,1.0,0.6875|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.6875,0.6875,1.0,1.0;0.0,0.875,0.3125,0.6875,1.0,0.6875|0."
    "0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.75,0.0,0.3125,1.0,0.875,0.6875|0.25,0.0,"
    "0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,0.6875;0.6875,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.0,0.6875,1.5,0.6875;"
    "0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125|0.0,0.0,0.3125,1.0,1.5,0.6875;0."
    "3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.0,0.875,0.3125,0.6875,1.0,0.6875|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.75,0.0,"
    "0.3125,1.0,0.875,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;"
    "0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.0,0.6875,1.5,1.0;0."
    "6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0;"
    "0.0,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0."
    "6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.75,0.0,0."
    "3125,1.0,0.875,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.875,0.3125,0.6875,1.0,1.0|"
    "0.3125,0.0,0.0,0.6875,1.5,1.0;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0."
    "3125,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0."
    "6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0."
    "0,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.75,0.0,0.3125,1.0,0.875,0.6875|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,1.0,0.6875;0.6875,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.0,0.6875,1.5,0.6875;0."
    "6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.875,0.3125,0.6875,1.0,0.6875|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.0,0.875,0.3125,0.6875,1.0,0.6875|0."
    "0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.75,0.0,0."
    "3125,1.0,0.875,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.875,0.0,0.6875,1.0,0.6875|"
    "0.3125,0.0,0.0,0.6875,1.5,1.0;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0;0."
    "3125,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0."
    "6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0;0."
    "0,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.75,0.0,0."
    "3125,1.0,0.875,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.0,0.875,0.3125,0.75,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;"
    "0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,"
    "1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,1.0,1.0;0.6875,0.0,0.3125,1.0,0.875,0.6875|0.3125,0.0,0.0,0.6875,1.5,1.0;0.6875,"
    "0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0."
    "3125,0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0."
    "6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0.0,"
    "0.875,0.3125,0.6875,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.75,0.0,0.3125,1.0,1.0,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.75,0.0,0.3125,"
    "1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.25,0.875,"
    "0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75|0.0,0.0,0."
    "3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75",
    "0|0.25|0.2|0.3125,0.0,0.3125,1.0,1.0,0.6875|0.3125,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.75,0.6875,0.875,1.0;0.75,0.0,0.3125,1.0,1.0,0.6875|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "75,0.6875,0.875,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0."
    "3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.875,0.3125,0.6875,1.0,0."
    "6875|0.3125,0.0,0.3125,0.6875,1.5,1.0;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.6875,0.6875,0.875,1.0;0.3125,0.875,0.3125,1.0,1.0,0.6875|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.6875,0.6875,0.875,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,"
    "0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.75,0.6875,1.0,1.0;0.75,0.0,0.3125,1.0,1.0,0.6875|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "75,0.6875,1.0,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0."
    "3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,1.0,1.0;0.6875,0.0,0.3125,1.0,1.0,0.6875|0.3125,0.0,0.3125,0.6875,1.5,1.0;0."
    "6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.6875,0.6875,1.0,1.0;0.3125,0.875,0.3125,1.0,1.0,0.6875|0."
    "0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.6875,0.6875,1.0,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0."
    "0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.75,0.0,0.3125,1.0,1.0,0.6875|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0."
    "3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "0,0.6875,0.875,0.25|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0."
    "3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,0.6875;0.6875,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.875,0.3125,0.6875,1.0,0."
    "6875|0.3125,0.0,0.0,0.6875,1.5,0.6875;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.875,0.3125,1.0,1.0,0.6875|"
    "0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,"
    "0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.75,0.0,"
    "0.3125,1.0,1.0,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.875,0.3125,0.6875,1.0,0.6875|"
    "0.3125,0.0,0.0,0.6875,1.5,1.0;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0;"
    "0.3125,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0."
    "6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0|0."
    "0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.75,0.0,0."
    "3125,1.0,1.0,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "0,0.6875,0.875,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0."
    "25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.875,0.3125,0.6875,1.0,1.0|0."
    "3125,0.0,0.0,0.6875,1.5,1.0;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0."
    "3125,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.0,0.6875,0.875,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0|0.0,"
    "0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.75,0.0,0.3125,1.0,1.0,0.6875|0.25,0.0,0."
    "25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;"
    "0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "0,0.6875,1.0,0.25|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0."
    "3125,0.0,0.0,0.6875,1.5,0.25",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,1.0,0.6875;0.6875,0.0,0.3125,1.0,1.0,0.6875|0.3125,0.0,0.0,0.6875,1.5,0.6875;0."
    "6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.875,0.3125,1.0,1.0,0.6875|0."
    "0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0."
    "0,0.0,0.6875,1.5,0.3125",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.75,0.0,0."
    "3125,1.0,1.0,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0."
    "6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0."
    "6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,0.875,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0."
    "25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.875,1.0;0.6875,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.875,0.0,0.6875,1.0,0.6875|0."
    "3125,0.0,0.0,0.6875,1.5,1.0;0.6875,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0;0."
    "3125,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,0.875,1.0|0.0,"
    "0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,1.0,0.75;0.3125,0.0,0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.75,0.0,0."
    "3125,1.0,1.0,0.6875|0.25,0.0,0.25,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0;0."
    "75,0.0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,"
    "0.0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0;0.25,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;"
    "0.25,0.0,0.25,0.75,1.5,0.3125;0.25,0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,"
    "1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.25,0.0,0.25,0.75,1.0,0.3125;0.25,0.0,0.6875,0.75,1.0,0.75;0.3125,0.0,0."
    "0,0.6875,1.0,0.25;0.3125,0.0,0.75,0.6875,1.0,1.0|0.0,0.0,0.3125,1.0,1.5,0.6875;0.25,0.0,0.25,0.75,1.5,0.3125;0.25,"
    "0.0,0.6875,0.75,1.5,0.75;0.3125,0.0,0.0,0.6875,1.5,0.25;0.3125,0.0,0.75,0.6875,1.5,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,1.0,1.0;0.6875,0.0,0.3125,1.0,1.0,0.6875|0.3125,0.0,0.0,0.6875,1.5,1.0;0.6875,0."
    "0,0.3125,1.0,1.5,0.6875",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,0.875,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0;0."
    "3125,0.875,0.3125,1.0,1.0,0.6875|0.0,0.0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,"
    "0.6875,1.5,1.0",
    "0|0.25|0.2|0.0,0.0,0.3125,1.0,1.0,0.6875;0.3125,0.0,0.0,0.6875,1.0,0.3125;0.3125,0.0,0.6875,0.6875,1.0,1.0|0.0,0."
    "0,0.3125,1.0,1.5,0.6875;0.3125,0.0,0.0,0.6875,1.5,0.3125;0.3125,0.0,0.6875,0.6875,1.5,1.0",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,1.0,0.9375|0.0625,0.0,0.0625,0.9375,0.9375,0.9375",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.75,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,1.0,0.625;0.375,0.0,0.0,0.625,1.0,0.375;0.375,0.0,0.625,0.625,1.0,1.0|0.0,0.0,0.375,"
    "1.0,1.0,0.625;0.375,0.0,0.0,0.625,1.0,0.375;0.375,0.0,0.625,0.625,1.0,1.0",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,1.0,1.0;0.625,0.0,0.375,1.0,1.0,0.625|0.375,0.0,0.0,0.625,1.0,1.0;0.625,0.0,0.375,"
    "1.0,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,1.0,0.625;0.375,0.0,0.0,0.625,1.0,0.375|0.0,0.0,0.375,1.0,1.0,0.625;0.375,0.0,0.0,0."
    "625,1.0,0.375",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,1.0,0.625;0.625,0.0,0.375,1.0,1.0,0.625|0.375,0.0,0.0,0.625,1.0,0.625;0.625,0.0,0."
    "375,1.0,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,1.0,0.625;0.375,0.0,0.625,0.625,1.0,1.0|0.0,0.0,0.375,1.0,1.0,0.625;0.375,0.0,0.625,"
    "0.625,1.0,1.0",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,1.0,1.0;0.625,0.0,0.375,1.0,1.0,0.625|0.375,0.0,0.375,0.625,1.0,1.0;0.625,0.0,0."
    "375,1.0,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,1.0,0.625|0.0,0.0,0.375,1.0,1.0,0.625",
    "0|0.25|0.2|0.375,0.0,0.375,1.0,1.0,0.625|0.375,0.0,0.375,1.0,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,0.625,1.0,0.625;0.375,0.0,0.0,0.625,1.0,0.375;0.375,0.0,0.625,0.625,1.0,1.0|0.0,0.0,0."
    "375,0.625,1.0,0.625;0.375,0.0,0.0,0.625,1.0,0.375;0.375,0.0,0.625,0.625,1.0,1.0",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,1.0,1.0|0.375,0.0,0.0,0.625,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.375,0.625,1.0,0.625;0.375,0.0,0.0,0.625,1.0,0.375|0.0,0.0,0.375,0.625,1.0,0.625;0.375,0.0,0."
    "0,0.625,1.0,0.375",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,1.0,0.625|0.375,0.0,0.0,0.625,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,0.625,1.0,0.625;0.375,0.0,0.625,0.625,1.0,1.0|0.0,0.0,0.375,0.625,1.0,0.625;0.375,0.0,0."
    "625,0.625,1.0,1.0",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,1.0,1.0|0.375,0.0,0.375,0.625,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.375,0.625,1.0,0.625|0.0,0.0,0.375,0.625,1.0,0.625",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,1.0,0.625|0.375,0.0,0.375,0.625,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,1.0,0.625|",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,1.0,1.0|",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.5,0.9375|0.0625,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.1875,0.0,0.0625,0.9375,0.5,0.9375|0.1875,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.3125,0.0,0.0625,0.9375,0.5,0.9375|0.3125,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.4375,0.0,0.0625,0.9375,0.5,0.9375|0.4375,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.5625,0.0,0.0625,0.9375,0.5,0.9375|0.5625,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.6875,0.0,0.0625,0.9375,0.5,0.9375|0.6875,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.8125,0.0,0.0625,0.9375,0.5,0.9375|0.8125,0.0,0.0625,0.9375,0.5,0.9375",
    "0|0.25|0.2|0.0,0.8125,0.0,1.0,1.0,1.0|0.0,0.8125,0.0,1.0,1.0,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.1875,1.0|0.0,0.0,0.0,1.0,0.1875,1.0",
    "0|0.25|0.2|0.0,0.0,0.4375,1.0,1.0,0.5625;0.4375,0.0,0.0,0.5625,1.0,0.4375;0.4375,0.0,0.5625,0.5625,1.0,1.0|",
    "0|0.25|0.2|0.4375,0.0,0.0,0.5625,1.0,1.0;0.5625,0.0,0.4375,1.0,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.4375,1.0,1.0,0.5625;0.4375,0.0,0.0,0.5625,1.0,0.4375|",
    "0|0.25|0.2|0.4375,0.0,0.0,0.5625,1.0,0.5625;0.5625,0.0,0.4375,1.0,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.4375,1.0,1.0,0.5625;0.4375,0.0,0.5625,0.5625,1.0,1.0|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,1.0,1.0;0.5625,0.0,0.4375,1.0,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.4375,1.0,1.0,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,1.0,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.4375,0.5625,1.0,0.5625;0.4375,0.0,0.0,0.5625,1.0,0.4375;0.4375,0.0,0.5625,0.5625,1.0,1.0|",
    "0|0.25|0.2|0.4375,0.0,0.0,0.5625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.4375,0.5625,1.0,0.5625;0.4375,0.0,0.0,0.5625,1.0,0.4375|",
    "0|0.25|0.2|0.4375,0.0,0.0,0.5625,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.4375,0.5625,1.0,0.5625;0.4375,0.0,0.5625,0.5625,1.0,1.0|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.4375,0.5625,1.0,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,1.0,0.5625|",
    "0|0.25|0.2|0.0,0.40625,0.40625,1.0,0.59375,0.59375|0.0,0.40625,0.40625,1.0,0.59375,0.59375",
    "0|0.25|0.2|0.40625,0.0,0.40625,0.59375,1.0,0.59375|0.40625,0.0,0.40625,0.59375,1.0,0.59375",
    "0|0.25|0.2|0.40625,0.40625,0.0,0.59375,0.59375,1.0|0.40625,0.40625,0.0,0.59375,0.59375,1.0",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,0.625,0.625|",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.375,0.625,0.625,0.625|",
    "0|0.25|0.2|0.375,0.0,0.375,1.0,0.625,0.625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.125,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.25,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.375,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.5,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.625,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.75,0.5625|",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.875,0.5625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.0625,0.9375,0.0625,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0."
    "0625,1.0,1.0,0.9375;0.0,0.9375,0.0625,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0."
    "0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.9375,0."
    "0625,0.0625,1.0,1.0,1.0;0.0625,0.9375,0.0625,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.9375,0.0625,0.0625,1.0,1.0,1.0;0.0,0.9375,0."
    "0625,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.9375,0."
    "0625,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.9375,0.0625,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.9375,0."
    "0625,0.0,1.0,1.0,0.9375;0.0625,0.9375,0.0,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0,1.0,1.0,0.9375;0.0,0.9375,0."
    "0,0.9375,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.9375,0."
    "0625,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0;0.0625,0.9375,0."
    "0,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0;0.0,0.9375,0.0,0.9375,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.0625,0.9375,0.0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.0,0.9375,0."
    "0625,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "9375,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.9375,0.0625,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.0625,0."
    "9375,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0;0.0,0.9375,0.0,1.0,1.0,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.9375,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.9375,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,0.8125,0.625|",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,0.8125,0.625|0.0,0.0,0.375,1.0,1.5,0.625",
    "0|0.25|0.2|0.0,0.0,0.375,1.0,1.0,0.625|0.0,0.0,0.375,1.0,1.5,0.625",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,0.8125,1.0|",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,0.8125,1.0|0.375,0.0,0.0,0.625,1.5,1.0",
    "0|0.25|0.2|0.375,0.0,0.0,0.625,1.0,1.0|0.375,0.0,0.0,0.625,1.5,1.0",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.09375,0.9375|0.0625,0.0,0.0625,0.9375,0.09375,0.9375",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.3125,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.6875,1.0|",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.125,0.9375;0.4375,0.125,0.4375,0.5625,0.875,0.5625|0.0625,0.0,0.0625,0.9375,"
    "0.125,0.9375;0.4375,0.125,0.4375,0.5625,0.875,0.5625",
    "0|0.25|0.2|0.0,0.0,0.0,0.125,1.0,0.25;0.0,0.0,0.75,0.125,1.0,1.0;0.125,0.0,0.0,0.25,1.0,0.125;0.125,0.0,0.875,0."
    "25,1.0,1.0;0.75,0.0,0.0,1.0,1.0,0.125;0.75,0.0,0.875,1.0,1.0,1.0;0.875,0.0,0.125,1.0,1.0,0.25;0.875,0.0,0.75,1.0,"
    "1.0,0.875;0.0,0.1875,0.25,1.0,0.25,0.75;0.125,0.1875,0.125,0.875,0.25,0.25;0.125,0.1875,0.75,0.875,0.25,0.875;0."
    "25,0.1875,0.0,0.75,1.0,0.125;0.25,0.1875,0.875,0.75,1.0,1.0;0.0,0.25,0.25,0.125,1.0,0.75;0.875,0.25,0.25,1.0,1.0,"
    "0.75|0.0,0.0,0.0,0.125,1.0,0.25;0.0,0.0,0.75,0.125,1.0,1.0;0.125,0.0,0.0,0.25,1.0,0.125;0.125,0.0,0.875,0.25,1.0,"
    "1.0;0.75,0.0,0.0,1.0,1.0,0.125;0.75,0.0,0.875,1.0,1.0,1.0;0.875,0.0,0.125,1.0,1.0,0.25;0.875,0.0,0.75,1.0,1.0,0."
    "875;0.0,0.1875,0.25,1.0,0.25,0.75;0.125,0.1875,0.125,0.875,0.25,0.25;0.125,0.1875,0.75,0.875,0.25,0.875;0.25,0."
    "1875,0.0,0.75,1.0,0.125;0.25,0.1875,0.875,0.75,1.0,1.0;0.0,0.25,0.25,0.125,1.0,0.75;0.875,0.25,0.25,1.0,1.0,0.75",
    "0|0.25|0.2|0.0,0.375,0.0,1.0,0.75,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.8125,1.0;0.25,0.8125,0.25,0.75,1.0,0.75|0.0,0.0,0.0,1.0,0.8125,1.0;0.25,0.8125,0.25,"
    "0.75,1.0,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.8125,1.0|0.0,0.0,0.0,1.0,0.8125,1.0",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,1.0,0.9375|0.0625,0.0,0.0625,0.9375,1.0,0.9375",
    "0|0.25|0.2|0.375,0.4375,0.0625,0.625,0.75,0.3125|0.375,0.4375,0.0625,0.625,0.75,0.3125",
    "0|0.25|0.2|0.375,0.4375,0.6875,0.625,0.75,0.9375|0.375,0.4375,0.6875,0.625,0.75,0.9375",
    "0|0.25|0.2|0.0625,0.4375,0.375,0.3125,0.75,0.625|0.0625,0.4375,0.375,0.3125,0.75,0.625",
    "0|0.25|0.2|0.6875,0.4375,0.375,0.9375,0.75,0.625|0.6875,0.4375,0.375,0.9375,0.75,0.625",
    "0|0.25|0.2|0.3125,0.3125,0.0625,0.6875,0.75,0.4375|0.3125,0.3125,0.0625,0.6875,0.75,0.4375",
    "0|0.25|0.2|0.3125,0.3125,0.5625,0.6875,0.75,0.9375|0.3125,0.3125,0.5625,0.6875,0.75,0.9375",
    "0|0.25|0.2|0.0625,0.3125,0.3125,0.4375,0.75,0.6875|0.0625,0.3125,0.3125,0.4375,0.75,0.6875",
    "0|0.25|0.2|0.5625,0.3125,0.3125,0.9375,0.75,0.6875|0.5625,0.3125,0.3125,0.9375,0.75,0.6875",
    "0|0.25|0.2|0.25,0.1875,0.0625,0.75,0.75,0.5625|0.25,0.1875,0.0625,0.75,0.75,0.5625",
    "0|0.25|0.2|0.25,0.1875,0.4375,0.75,0.75,0.9375|0.25,0.1875,0.4375,0.75,0.75,0.9375",
    "0|0.25|0.2|0.0625,0.1875,0.25,0.5625,0.75,0.75|0.0625,0.1875,0.25,0.5625,0.75,0.75",
    "0|0.25|0.2|0.4375,0.1875,0.25,0.9375,0.75,0.75|0.4375,0.1875,0.25,0.9375,0.75,0.75",
    "0|0.25|0.2|0.3125,0.5,0.75,0.6875,0.6875,1.0;0.1875,0.5625,0.5625,0.3125,0.6875,1.0;0.3125,0.5625,0.5625,0.8125,0."
    "6875,0.75;0.6875,0.5625,0.75,0.8125,0.6875,1.0|0.3125,0.5,0.75,0.6875,0.6875,1.0;0.1875,0.5625,0.5625,0.3125,0."
    "6875,1.0;0.3125,0.5625,0.5625,0.8125,0.6875,0.75;0.6875,0.5625,0.75,0.8125,0.6875,1.0",
    "0|0.25|0.2|0.3125,0.5,0.0,0.6875,0.6875,0.25;0.1875,0.5625,0.0,0.3125,0.6875,0.4375;0.3125,0.5625,0.25,0.8125,0."
    "6875,0.4375;0.6875,0.5625,0.0,0.8125,0.6875,0.25|0.3125,0.5,0.0,0.6875,0.6875,0.25;0.1875,0.5625,0.0,0.3125,0."
    "6875,0.4375;0.3125,0.5625,0.25,0.8125,0.6875,0.4375;0.6875,0.5625,0.0,0.8125,0.6875,0.25",
    "0|0.25|0.2|0.75,0.5,0.3125,1.0,0.6875,0.6875;0.5625,0.5625,0.1875,0.75,0.6875,0.8125;0.75,0.5625,0.1875,1.0,0."
    "6875,0.3125;0.75,0.5625,0.6875,1.0,0.6875,0.8125|0.75,0.5,0.3125,1.0,0.6875,0.6875;0.5625,0.5625,0.1875,0.75,0."
    "6875,0.8125;0.75,0.5625,0.1875,1.0,0.6875,0.3125;0.75,0.5625,0.6875,1.0,0.6875,0.8125",
    "0|0.25|0.2|0.0,0.5,0.3125,0.25,0.6875,0.6875;0.0,0.5625,0.1875,0.4375,0.6875,0.3125;0.0,0.5625,0.6875,0.4375,0."
    "6875,0.8125;0.25,0.5625,0.3125,0.4375,0.6875,0.6875|0.0,0.5,0.3125,0.25,0.6875,0.6875;0.0,0.5625,0.1875,0.4375,0."
    "6875,0.3125;0.0,0.5625,0.6875,0.4375,0.6875,0.8125;0.25,0.5625,0.3125,0.4375,0.6875,0.6875",
    "0|0.25|0.2|0.25,0.375,0.625,0.75,0.6875,1.0;0.0625,0.5,0.375,0.25,0.6875,1.0;0.25,0.5,0.375,0.9375,0.6875,0.625;0."
    "75,0.5,0.625,0.9375,0.6875,1.0|0.25,0.375,0.625,0.75,0.6875,1.0;0.0625,0.5,0.375,0.25,0.6875,1.0;0.25,0.5,0.375,0."
    "9375,0.6875,0.625;0.75,0.5,0.625,0.9375,0.6875,1.0",
    "0|0.25|0.2|0.25,0.375,0.0,0.75,0.6875,0.375;0.0625,0.5,0.0,0.25,0.6875,0.625;0.25,0.5,0.375,0.9375,0.6875,0.625;0."
    "75,0.5,0.0,0.9375,0.6875,0.375|0.25,0.375,0.0,0.75,0.6875,0.375;0.0625,0.5,0.0,0.25,0.6875,0.625;0.25,0.5,0.375,0."
    "9375,0.6875,0.625;0.75,0.5,0.0,0.9375,0.6875,0.375",
    "0|0.25|0.2|0.625,0.375,0.25,1.0,0.6875,0.75;0.375,0.5,0.0625,0.625,0.6875,0.9375;0.625,0.5,0.0625,1.0,0.6875,0.25;"
    "0.625,0.5,0.75,1.0,0.6875,0.9375|0.625,0.375,0.25,1.0,0.6875,0.75;0.375,0.5,0.0625,0.625,0.6875,0.9375;0.625,0.5,"
    "0.0625,1.0,0.6875,0.25;0.625,0.5,0.75,1.0,0.6875,0.9375",
    "0|0.25|0.2|0.0,0.375,0.25,0.375,0.6875,0.75;0.0,0.5,0.0625,0.625,0.6875,0.25;0.0,0.5,0.75,0.625,0.6875,0.9375;0."
    "375,0.5,0.25,0.625,0.6875,0.75|0.0,0.375,0.25,0.375,0.6875,0.75;0.0,0.5,0.0625,0.625,0.6875,0.25;0.0,0.5,0.75,0."
    "625,0.6875,0.9375;0.375,0.5,0.25,0.625,0.6875,0.75",
    "0|0.25|0.2|0.3125,0.0,0.625,0.6875,0.625,1.0|",
    "0|0.25|0.2|0.3125,0.0,0.0,0.6875,0.625,0.375|",
    "0|0.25|0.2|0.625,0.0,0.3125,1.0,0.625,0.6875|",
    "0|0.25|0.2|0.0,0.0,0.3125,0.375,0.625,0.6875|",
    "0|0.25|0.2|0.0,0.0625,0.0,1.0,0.15625,1.0|",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.375,0.6875|0.3125,0.0,0.3125,0.6875,0.375,0.6875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.1875,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.4375,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5625,1.0|",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,0.5,0.75|0.25,0.0,0.25,0.75,0.5,0.75",
    "0|0.25|0.2|0.25,0.25,0.5,0.75,0.75,1.0|0.25,0.25,0.5,0.75,0.75,1.0",
    "0|0.25|0.2|0.25,0.25,0.0,0.75,0.75,0.5|0.25,0.25,0.0,0.75,0.75,0.5",
    "0|0.25|0.2|0.5,0.25,0.25,1.0,0.75,0.75|0.5,0.25,0.25,1.0,0.75,0.75",
    "0|0.25|0.2|0.0,0.25,0.25,0.5,0.75,0.75|0.0,0.25,0.25,0.5,0.75,0.75",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,0.53125,0.75|0.25,0.0,0.25,0.75,0.5,0.75",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.5,0.8125|0.1875,0.0,0.1875,0.8125,0.5,0.8125",
    "0|0.25|0.2|0.1875,0.25,0.5,0.8125,0.75,1.0|0.1875,0.25,0.5,0.8125,0.75,1.0",
    "0|0.25|0.2|0.1875,0.25,0.0,0.8125,0.75,0.5|0.1875,0.25,0.0,0.8125,0.75,0.5",
    "0|0.25|0.2|0.5,0.25,0.1875,1.0,0.75,0.8125|0.5,0.25,0.1875,1.0,0.75,0.8125",
    "0|0.25|0.2|0.0,0.25,0.1875,0.5,0.75,0.8125|0.0,0.25,0.1875,0.5,0.75,0.8125",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.25,0.875;0.25,0.25,0.1875,0.75,0.3125,0.8125;0.375,0.3125,0.25,0.625,1.0,0.75;"
    "0.1875,0.625,0.0,0.375,1.0,1.0;0.375,0.625,0.0,0.8125,1.0,0.25;0.375,0.625,0.75,0.8125,1.0,1.0;0.625,0.625,0.25,0."
    "8125,1.0,0.75|0.125,0.0,0.125,0.875,0.25,0.875;0.25,0.25,0.1875,0.75,0.3125,0.8125;0.375,0.3125,0.25,0.625,1.0,0."
    "75;0.1875,0.625,0.0,0.375,1.0,1.0;0.375,0.625,0.0,0.8125,1.0,0.25;0.375,0.625,0.75,0.8125,1.0,1.0;0.625,0.625,0."
    "25,0.8125,1.0,0.75",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.25,0.875;0.1875,0.25,0.25,0.8125,0.3125,0.75;0.25,0.3125,0.375,0.75,1.0,0.625;"
    "0.0,0.625,0.1875,0.25,1.0,0.8125;0.25,0.625,0.1875,1.0,1.0,0.375;0.25,0.625,0.625,1.0,1.0,0.8125;0.75,0.625,0.375,"
    "1.0,1.0,0.625|0.125,0.0,0.125,0.875,0.25,0.875;0.1875,0.25,0.25,0.8125,0.3125,0.75;0.25,0.3125,0.375,0.75,1.0,0."
    "625;0.0,0.625,0.1875,0.25,1.0,0.8125;0.25,0.625,0.1875,1.0,1.0,0.375;0.25,0.625,0.625,1.0,1.0,0.8125;0.75,0.625,0."
    "375,1.0,1.0,0.625",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,0.6875,0.625;0.25,0.25,0.25,0.375,0.6875,0.75;0.375,0.25,0.25,0.75,0.6875,0.375;"
    "0.375,0.25,0.625,0.75,0.6875,0.75;0.625,0.25,0.375,0.75,0.6875,0.625;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,"
    "1.0,0.6875,0.25;0.25,0.625,0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,"
    "0.6875,0.0,1.0,1.0,0.125;0.125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875|0.375,0.0,0.375,0.625,0."
    "6875,0.625;0.25,0.25,0.25,0.375,0.6875,0.75;0.375,0.25,0.25,0.75,0.6875,0.375;0.375,0.25,0.625,0.75,0.6875,0.75;0."
    "625,0.25,0.375,0.75,0.6875,0.625;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,1.0,0.6875,0.25;0.25,0.625,0.75,1.0,"
    "0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0.6875,0.0,1.0,1.0,0.125;0.125,0."
    "6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.6875,0.75;0.375,0.25,0.0,0.625,0.5,0.25;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,"
    "0.0,1.0,0.6875,0.25;0.25,0.625,0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0."
    "125,0.6875,0.0,1.0,1.0,0.125;0.125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875|0.25,0.25,0.25,0.75,"
    "0.6875,0.75;0.375,0.25,0.0,0.625,0.5,0.25;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,1.0,0.6875,0.25;0.25,0.625,"
    "0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0.6875,0.0,1.0,1.0,0.125;0."
    "125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.6875,0.75;0.375,0.25,0.75,0.625,0.5,1.0;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,"
    "0.0,1.0,0.6875,0.25;0.25,0.625,0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0."
    "125,0.6875,0.0,1.0,1.0,0.125;0.125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875|0.25,0.25,0.25,0.75,"
    "0.6875,0.75;0.375,0.25,0.75,0.625,0.5,1.0;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,1.0,0.6875,0.25;0.25,0.625,"
    "0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0.6875,0.0,1.0,1.0,0.125;0."
    "125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.25,0.375,0.75,0.5,0.625;0.25,0.25,0.25,0.75,0.6875,0.375;0.25,0.25,0.625,0.75,0.6875,0.75;0.25,0."
    "5,0.375,0.75,0.6875,0.625;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,1.0,0.6875,0.25;0.25,0.625,0.75,1.0,0.6875,"
    "1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0.6875,0.0,1.0,1.0,0.125;0.125,0.6875,0."
    "875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875|0.0,0.25,0.375,0.75,0.5,0.625;0.25,0.25,0.25,0.75,0.6875,0.375;0."
    "25,0.25,0.625,0.75,0.6875,0.75;0.25,0.5,0.375,0.75,0.6875,0.625;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,1.0,"
    "0.6875,0.25;0.25,0.625,0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0."
    "6875,0.0,1.0,1.0,0.125;0.125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.6875,0.75;0.75,0.25,0.375,1.0,0.5,0.625;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,"
    "0.0,1.0,0.6875,0.25;0.25,0.625,0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0."
    "125,0.6875,0.0,1.0,1.0,0.125;0.125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875|0.25,0.25,0.25,0.75,"
    "0.6875,0.75;0.75,0.25,0.375,1.0,0.5,0.625;0.0,0.625,0.0,0.25,0.6875,1.0;0.25,0.625,0.0,1.0,0.6875,0.25;0.25,0.625,"
    "0.75,1.0,0.6875,1.0;0.75,0.625,0.25,1.0,0.6875,0.75;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0.6875,0.0,1.0,1.0,0.125;0."
    "125,0.6875,0.875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.875,1.0,0.78125,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.78125,0.125|",
    "0|0.25|0.2|0.875,0.0,0.0,1.0,0.78125,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.125,0.78125,1.0|",
    "0|0.25|0.2|0.375,0.375,0.0,0.625,0.625,1.0|0.375,0.375,0.0,0.625,0.625,1.0",
    "0|0.25|0.2|0.0,0.375,0.375,1.0,0.625,0.625|0.0,0.375,0.375,1.0,0.625,0.625",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0."
    "8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0."
    "8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,"
    "0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0."
    "8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0."
    "8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0."
    "8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0."
    "8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0."
    "8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.8125,0.1875,0.1875,1.0,0."
    "8125,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.8125,0.1875,0.1875,1.0,0."
    "8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,"
    "0.8125,0.1875;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0."
    "1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.8125,0.1875,0.1875,1.0,"
    "0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.8125,0.1875,0.1875,"
    "1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0."
    "8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0."
    "8125,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0."
    "8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.8125,0."
    "8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0."
    "1875,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,"
    "0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,"
    "1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0."
    "8125,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0."
    "8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,1."
    "0,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,"
    "0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.8125,0.1875,0.1875,"
    "1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,"
    "0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0."
    "8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,"
    "0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0."
    "1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0."
    "8125,0.8125,1.0|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0."
    "8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875|0.1875,0.0,0.1875,0.8125,1."
    "0,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,"
    "0.8125,0.1875|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.0,0."
    "8125,0.8125,0.1875",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875|0.1875,0.0,0.1875,0.8125,"
    "0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0|0.1875,0.0,0.1875,0.8125,1."
    "0,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0.8125,0."
    "8125,0.8125,1.0|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125;0.1875,0.1875,0."
    "8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0|0.1875,0.0,0.1875,0.8125,"
    "0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,1."
    "0,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,"
    "0.8125,0.8125;0.0,0.1875,0.1875,0.1875,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.8125,0.8125|0.1875,0.0,0.1875,0.8125,0.8125,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0."
    "8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,"
    "1.0,0.8125|0.1875,0.1875,0.0,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,"
    "1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,"
    "0.8125,1.0",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.1875,0.0,0.8125,0."
    "8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.8125,0.1875,0.8125,"
    "1.0,0.8125|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.8125,0.1875,0.8125,"
    "1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0.1875,0."
    "8125,1.0,0.8125|0.1875,0.1875,0.0,0.8125,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0."
    "1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875|0.0,0.1875,0.1875,1.0,0."
    "8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.1875,0.0,0.8125,"
    "0.8125,0.8125;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,"
    "1.0,0.8125|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,"
    "1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.1875,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0.1875,0."
    "8125,1.0,0.8125|0.1875,0.1875,0.1875,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0."
    "1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0|0.0,0.1875,0.1875,1.0,0."
    "8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.1875,0.1875,0.8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.1875,0.1875,0."
    "8125,0.8125,1.0;0.8125,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.0,0.1875,0.1875,1.0,0."
    "8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.1875,1.0,0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.1875,0.1875,0.1875,1.0,"
    "0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,1.0,0.8125,0.8125|0.0,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.1875,1.0,0.8125,0.8125|0.1875,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0."
    "8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0."
    "8125,0.8125,0.1875;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.1875,0.1875,0.0,0.8125,0."
    "8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0.8125,0."
    "8125,0.8125,1.0|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.1875,0."
    "8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,1.0|0.1875,0.1875,0.0,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.8125,0.1875,0."
    "8125,1.0,0.8125|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875;0.1875,0.8125,0."
    "1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.1875,0.1875,0.0,0.8125,"
    "0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875|0.0,0.1875,0.1875,0.8125,"
    "0.8125,0.8125;0.1875,0.1875,0.0,0.8125,0.8125,0.1875",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.8125|0.1875,0.1875,0.0,0.8125,0.8125,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0."
    "8125,1.0,0.8125|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0;0.1875,0.8125,0."
    "1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.1875,0.8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.1875,0.1875,0.1875,0."
    "8125,0.8125,1.0;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0|0.0,0.1875,0.1875,0.8125,"
    "0.8125,0.8125;0.1875,0.1875,0.8125,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.1875,0.1875,0.1875,0.8125,0.8125,1.0|0.1875,0.1875,0.1875,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125|0.0,0.1875,0.1875,0.8125,"
    "0.8125,0.8125;0.1875,0.8125,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.1875,0.8125,1.0,0.8125|0.1875,0.1875,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.8125,0.8125,0.8125|0.0,0.1875,0.1875,0.8125,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.1875,0.8125,0.8125,0.8125|0.1875,0.1875,0.1875,0.8125,0.8125,0.8125",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.625,0.6875|",
    "0|0.25|0.2|0.3125,-0.0625,0.3125,0.6875,0.1875,0.6875|0.3125,-0.0625,0.3125,0.6875,0.1875,0.6875",
    "0|0.25|0.2|0.1875,-0.0625,0.1875,0.8125,0.875,0.8125|0.1875,-0.0625,0.1875,0.8125,0.3125,0.8125",
    "0|0.25|0.2|0.1875,-0.0625,0.1875,0.8125,1.0,0.8125|0.1875,-0.0625,0.1875,0.8125,0.3125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.6875,0.8125|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.9375,0.8125|",
    "0|0.25|0.2|0.3125,0.3125,0.3125,0.6875,0.6875,0.6875|",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.75,0.4375,0.75|0.1875,0.0,0.1875,0.75,0.4375,0.75",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.4375,0.9375|0.0625,0.0,0.0625,0.9375,0.4375,0.9375",
    "0|0.25|0.2|0.0625,0.0,0.125,0.9375,1.0,0.875|0.0625,0.0,0.125,0.9375,1.0,0.875",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.625,0.8125|0.1875,0.0,0.1875,0.8125,0.625,0.8125",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.9375,0.875|",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.25,0.875|",
    "0|0.25|0.2|0.0,0.25,0.3125,1.0,0.75,1.0|",
    "0|0.25|0.2|0.0,0.25,0.0,1.0,0.75,0.6875|",
    "0|0.25|0.2|0.3125,0.25,0.0,1.0,0.75,1.0|",
    "0|0.25|0.2|0.0,0.25,0.0,0.6875,0.75,1.0|",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,0.375,0.625|0.375,0.0,0.375,0.625,0.375,0.625",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.375,0.8125|0.1875,0.0,0.1875,0.8125,0.375,0.8125",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.375,0.875|0.125,0.0,0.125,0.875,0.375,0.875",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.4375,0.875|0.125,0.0,0.125,0.875,0.4375,0.875",
    "0|0.25|0.2|0.3125,0.3125,0.3125,0.6875,0.6875,0.6875|0.3125,0.3125,0.3125,0.6875,0.6875,0.6875",
    "1|0.25|0.2|0.25,0.0,0.25,0.75,0.75,0.75|",
    "1|0.25|0.2|0.3125,0.0,0.3125,0.6875,1.0,0.6875|0.15625,0.0,0.15625,0.34375,1.0,0.34375",
    "1|0.25|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125|0.15625,0.0,0.15625,0.34375,1.0,0.34375",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,0.125;0.0,0.125,0.875,0.125,1.0,1.0;0.875,0.125,0.0,"
    "1.0,1.0,0.125;0.875,0.125,0.875,1.0,1.0,1.0;0.0,0.875,0.125,1.0,1.0,0.875;0.125,0.875,0.0,0.875,1.0,0.125;0.125,0."
    "875,0.875,0.875,1.0,1.0|0.0,0.0,0.0,0.125,1.0,0.125;0.0,0.0,0.875,0.125,1.0,1.0;0.875,0.0,0.0,1.0,1.0,0.125;0.875,"
    "0.0,0.875,1.0,1.0,1.0;0.0,0.875,0.125,1.0,1.0,0.875;0.125,0.875,0.0,0.875,1.0,0.125;0.125,0.875,0.875,0.875,1.0,1."
    "0",
    "0|0.25|0.2|0.0,0.0,0.0,0.125,1.0,0.125;0.0,0.0,0.875,0.125,1.0,1.0;0.875,0.0,0.0,1.0,1.0,0.125;0.875,0.0,0.875,1."
    "0,1.0,1.0;0.0,0.875,0.125,1.0,1.0,0.875;0.125,0.875,0.0,0.875,1.0,0.125;0.125,0.875,0.875,0.875,1.0,1.0|0.0,0.0,0."
    "0,0.125,1.0,0.125;0.0,0.0,0.875,0.125,1.0,1.0;0.875,0.0,0.0,1.0,1.0,0.125;0.875,0.0,0.875,1.0,1.0,1.0;0.0,0.875,0."
    "125,1.0,1.0,0.875;0.125,0.875,0.0,0.875,1.0,0.125;0.125,0.875,0.875,0.875,1.0,1.0",
    "0|0.25|0.2|0.125,0.0,0.375,0.25,0.8125,0.625;0.75,0.0,0.375,0.875,0.8125,0.625;0.25,0.25,0.125,0.75,1.0,0.875;0."
    "125,0.4375,0.3125,0.25,0.8125,0.375;0.125,0.4375,0.625,0.25,0.8125,0.6875;0.75,0.4375,0.3125,0.875,0.8125,0.375;0."
    "75,0.4375,0.625,0.875,0.8125,0.6875|0.125,0.0,0.375,0.25,0.8125,0.625;0.75,0.0,0.375,0.875,0.8125,0.625;0.25,0.25,"
    "0.125,0.75,1.0,0.875;0.125,0.4375,0.3125,0.25,0.8125,0.375;0.125,0.4375,0.625,0.25,0.8125,0.6875;0.75,0.4375,0."
    "3125,0.875,0.8125,0.375;0.75,0.4375,0.625,0.875,0.8125,0.6875",
    "0|0.25|0.2|0.375,0.0,0.125,0.625,0.8125,0.25;0.375,0.0,0.75,0.625,0.8125,0.875;0.125,0.25,0.25,0.875,1.0,0.75;0."
    "3125,0.4375,0.125,0.375,0.8125,0.25;0.3125,0.4375,0.75,0.375,0.8125,0.875;0.625,0.4375,0.125,0.6875,0.8125,0.25;0."
    "625,0.4375,0.75,0.6875,0.8125,0.875|0.375,0.0,0.125,0.625,0.8125,0.25;0.375,0.0,0.75,0.625,0.8125,0.875;0.125,0."
    "25,0.25,0.875,1.0,0.75;0.3125,0.4375,0.125,0.375,0.8125,0.25;0.3125,0.4375,0.75,0.375,0.8125,0.875;0.625,0.4375,0."
    "125,0.6875,0.8125,0.25;0.625,0.4375,0.75,0.6875,0.8125,0.875",
    "0|0.25|0.2|0.25,0.125,0.0,0.75,0.875,0.75;0.125,0.3125,0.1875,0.25,0.6875,0.5625;0.75,0.3125,0.1875,0.875,0.6875,"
    "0.5625;0.125,0.375,0.5625,0.25,0.625,1.0;0.75,0.375,0.5625,0.875,0.625,1.0|0.25,0.125,0.0,0.75,0.875,0.75;0.125,0."
    "3125,0.1875,0.25,0.6875,0.5625;0.75,0.3125,0.1875,0.875,0.6875,0.5625;0.125,0.375,0.5625,0.25,0.625,1.0;0.75,0."
    "375,0.5625,0.875,0.625,1.0",
    "0|0.25|0.2|0.25,0.125,0.25,0.75,0.875,1.0;0.125,0.3125,0.4375,0.25,0.6875,0.8125;0.75,0.3125,0.4375,0.875,0.6875,"
    "0.8125;0.125,0.375,0.0,0.25,0.625,0.4375;0.75,0.375,0.0,0.875,0.625,0.4375|0.25,0.125,0.25,0.75,0.875,1.0;0.125,0."
    "3125,0.4375,0.25,0.6875,0.8125;0.75,0.3125,0.4375,0.875,0.6875,0.8125;0.125,0.375,0.0,0.25,0.625,0.4375;0.75,0."
    "375,0.0,0.875,0.625,0.4375",
    "0|0.25|0.2|0.0,0.125,0.25,0.75,0.875,0.75;0.1875,0.3125,0.125,0.5625,0.6875,0.25;0.1875,0.3125,0.75,0.5625,0.6875,"
    "0.875;0.5625,0.375,0.125,1.0,0.625,0.25;0.5625,0.375,0.75,1.0,0.625,0.875|0.0,0.125,0.25,0.75,0.875,0.75;0.1875,0."
    "3125,0.125,0.5625,0.6875,0.25;0.1875,0.3125,0.75,0.5625,0.6875,0.875;0.5625,0.375,0.125,1.0,0.625,0.25;0.5625,0."
    "375,0.75,1.0,0.625,0.875",
    "0|0.25|0.2|0.25,0.125,0.25,1.0,0.875,0.75;0.4375,0.3125,0.125,0.8125,0.6875,0.25;0.4375,0.3125,0.75,0.8125,0.6875,"
    "0.875;0.0,0.375,0.125,0.4375,0.625,0.25;0.0,0.375,0.75,0.4375,0.625,0.875|0.25,0.125,0.25,1.0,0.875,0.75;0.4375,0."
    "3125,0.125,0.8125,0.6875,0.25;0.4375,0.3125,0.75,0.8125,0.6875,0.875;0.0,0.375,0.125,0.4375,0.625,0.25;0.0,0.375,"
    "0.75,0.4375,0.625,0.875",
    "0|0.25|0.2|0.25,0.0,0.125,0.75,0.75,0.875;0.125,0.1875,0.3125,0.25,0.5625,0.6875;0.75,0.1875,0.3125,0.875,0.5625,"
    "0.6875;0.125,0.5625,0.375,0.25,1.0,0.625;0.75,0.5625,0.375,0.875,1.0,0.625|0.25,0.0,0.125,0.75,0.75,0.875;0.125,0."
    "1875,0.3125,0.25,0.5625,0.6875;0.75,0.1875,0.3125,0.875,0.5625,0.6875;0.125,0.5625,0.375,0.25,1.0,0.625;0.75,0."
    "5625,0.375,0.875,1.0,0.625",
    "0|0.25|0.2|0.125,0.0,0.25,0.875,0.75,0.75;0.3125,0.1875,0.125,0.6875,0.5625,0.25;0.3125,0.1875,0.75,0.6875,0.5625,"
    "0.875;0.375,0.5625,0.125,0.625,1.0,0.25;0.375,0.5625,0.75,0.625,1.0,0.875|0.125,0.0,0.25,0.875,0.75,0.75;0.3125,0."
    "1875,0.125,0.6875,0.5625,0.25;0.3125,0.1875,0.75,0.6875,0.5625,0.875;0.375,0.5625,0.125,0.625,1.0,0.25;0.375,0."
    "5625,0.75,0.625,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75;0.0,0.625,0.0625,0.25,0.875,0.3333333125;0."
    "25,0.625,0.0625,1.0,0.875,0.25;0.75,0.625,0.25,1.0,0.875,0.3333333125;0.0,0.75,0.3333333125,0.25,1.0,0.6041666875;"
    "0.75,0.75,0.3333333125,1.0,1.0,0.6041666875;0.0,0.875,0.6041666875,1.0,1.125,0.875;0.25,0.875,0.3333333125,0.75,1."
    "0,0.6041666875|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75;0.0,0.625,0.6666666875,0.25,0.875,0.9375;0."
    "25,0.625,0.75,1.0,0.875,0.9375;0.75,0.625,0.6666666875,1.0,0.875,0.75;0.0,0.75,0.3958333125,0.25,1.0,0.6666666875;"
    "0.75,0.75,0.3958333125,1.0,1.0,0.6666666875;0.0,0.875,0.125,1.0,1.125,0.3958333125;0.25,0.875,0.3958333125,0.75,1."
    "0,0.6666666875|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75;0.0625,0.625,0.0,0.25,0.875,1.0;0.25,0.625,0."
    "0,0.3333333125,0.875,0.25;0.25,0.625,0.75,0.3333333125,0.875,1.0;0.3333333125,0.75,0.0,0.6041666875,1.0,0.25;0."
    "3333333125,0.75,0.75,0.6041666875,1.0,1.0;0.3333333125,0.875,0.25,0.875,1.0,0.75;0.6041666875,0.875,0.0,0.875,1."
    "125,0.25;0.6041666875,0.875,0.75,0.875,1.125,1.0;0.6041666875,1.0,0.25,0.875,1.125,0.75|0.0,0.0,0.0,1.0,0.125,1.0;"
    "0.25,0.125,0.25,0.75,0.875,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75;0.6666666875,0.625,0.0,0.9375,0.875,0.25;0."
    "6666666875,0.625,0.75,0.9375,0.875,1.0;0.75,0.625,0.25,0.9375,0.875,0.75;0.3958333125,0.75,0.0,0.6666666875,1.0,0."
    "25;0.3958333125,0.75,0.75,0.6666666875,1.0,1.0;0.125,0.875,0.0,0.3958333125,1.125,1.0;0.3958333125,0.875,0.25,0."
    "6666666875,1.0,0.75|0.0,0.0,0.0,1.0,0.125,1.0;0.25,0.125,0.25,0.75,0.875,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5625,1.0|0.0,0.0,0.0,1.0,0.5625,1.0",
    "0|0.25|0.2|0.0,0.0,0.25,1.0,1.0,0.75|0.0,0.0,0.25,1.0,1.0,0.75",
    "0|0.25|0.2|0.25,0.0,0.0,0.75,1.0,1.0|0.25,0.0,0.0,0.75,1.0,1.0",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.4375,0.5625,1."
    "0,0.5625|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.4375,0.5625,1.0,"
    "0.5625",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.0,0.5625,0."
    "9375,0.8125|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.0,0.5625,0."
    "9375,0.8125",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.1875,0.5625,0."
    "9375,1.0|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.1875,0.5625,0."
    "9375,1.0",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.0,0.8125,0.4375,0.8125,0."
    "9375,0.5625|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.0,0.8125,0.4375,0.8125,0."
    "9375,0.5625",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.1875,0.8125,0.4375,1.0,0."
    "9375,0.5625|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.1875,0.8125,0.4375,1.0,0."
    "9375,0.5625",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.0,0.5625,0."
    "9375,1.0|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.4375,0.8125,0.0,0.5625,0.9375,"
    "1.0",
    "0|0.25|0.2|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.0,0.8125,0.4375,1.0,0.9375,0."
    "5625|0.25,0.25,0.25,0.75,0.375,0.75;0.3125,0.375,0.3125,0.6875,0.8125,0.6875;0.0,0.8125,0.4375,1.0,0.9375,0.5625",
    "0|0.25|0.2|0.3125,0.0625,0.3125,0.6875,0.5,0.6875;0.375,0.5,0.375,0.625,0.625,0.625|0.3125,0.0625,0.3125,0.6875,0."
    "5,0.6875;0.375,0.5,0.375,0.625,0.625,0.625",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.4375,0.6875;0.375,0.4375,0.375,0.625,0.5625,0.625|0.3125,0.0,0.3125,0.6875,"
    "0.4375,0.6875;0.375,0.4375,0.375,0.625,0.5625,0.625",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.4375,1.0|0.0,0.0,0.0,1.0,0.4375,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.5,0.8125|",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,0.5625,0.75|",
    "0|0.25|0.2|0.125,0.0,0.125,0.875,0.1875,0.875|",
    "0|0.25|0.2|0.25,0.5625,0.25,0.75,1.0,0.75|",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,0.9375,0.75|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0.125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,"
    "1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0.125,0.0,"
    "1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.1875,1.0;0.0,0.1875,0.0,0.125,1.0,1.0;0.125,0.1875,0.0,1.0,1.0,0.125;0.125,0.1875,0."
    "875,1.0,1.0,1.0;0.875,0.1875,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.3125,1.0;0.0,0.3125,0.0,0.125,1.0,1.0;0.125,0.3125,0.0,1.0,1.0,0.125;0.125,0.3125,0."
    "875,1.0,1.0,1.0;0.875,0.3125,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.4375,1.0;0.0,0.4375,0.0,0.125,1.0,1.0;0.125,0.4375,0.0,1.0,1.0,0.125;0.125,0.4375,0."
    "875,1.0,1.0,1.0;0.875,0.4375,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.5625,1.0;0.0,0.5625,0.0,0.125,1.0,1.0;0.125,0.5625,0.0,1.0,1.0,0.125;0.125,0.5625,0."
    "875,1.0,1.0,1.0;0.875,0.5625,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.6875,1.0;0.0,0.6875,0.0,0.125,1.0,1.0;0.125,0.6875,0.0,1.0,1.0,0.125;0.125,0.6875,0."
    "875,1.0,1.0,1.0;0.875,0.6875,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.8125,1.0;0.0,0.8125,0.0,0.125,1.0,1.0;0.125,0.8125,0.0,1.0,1.0,0.125;0.125,0.8125,0."
    "875,1.0,1.0,1.0;0.875,0.8125,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.9375,1.0;0.0,0.9375,0.0,0.125,1.0,1.0;0.125,0.9375,0.0,1.0,1.0,0.125;0.125,0.9375,0."
    "875,1.0,1.0,1.0;0.875,0.9375,0.125,1.0,1.0,0.875|0.0,0.0,0.0,1.0,0.125,1.0;0.0,0.125,0.0,0.125,1.0,1.0;0.125,0."
    "125,0.0,1.0,1.0,0.125;0.125,0.125,0.875,1.0,1.0,1.0;0.875,0.125,0.125,1.0,1.0,0.875",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,1.0|0.0625,0.0,0.0625,0.9375,0.9375,0.9375",
    "0|0.25|0.2|0.4375,0.0,0.4375,0.5625,0.375,0.5625|0.4375,0.0,0.4375,0.5625,0.375,0.5625",
    "0|0.25|0.2|0.3125,0.0,0.375,0.6875,0.375,0.5625|0.3125,0.0,0.375,0.6875,0.375,0.5625",
    "0|0.25|0.2|0.3125,0.0,0.375,0.625,0.375,0.6875|0.3125,0.0,0.375,0.625,0.375,0.6875",
    "0|0.25|0.2|0.3125,0.0,0.3125,0.6875,0.375,0.625|0.3125,0.0,0.3125,0.6875,0.375,0.625",
    "0|0.25|0.2|0.0625,0.0,0.0625,0.9375,0.5,0.9375;0.4375,0.5,0.4375,0.5625,0.875,0.5625|0.0625,0.0,0.0625,0.9375,0.5,"
    "0.9375;0.4375,0.5,0.4375,0.5625,0.875,0.5625",
    "0|0.25|0.2|0.1875,0.1875,0.5625,0.8125,0.8125,1.0|0.1875,0.1875,0.5625,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.4375,0.8125,0.8125|0.0,0.1875,0.1875,0.4375,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.4375|0.1875,0.1875,0.0,0.8125,0.8125,0.4375",
    "0|0.25|0.2|0.5625,0.1875,0.1875,1.0,0.8125,0.8125|0.5625,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.4375,0.8125|0.1875,0.0,0.1875,0.8125,0.4375,0.8125",
    "0|0.25|0.2|0.1875,0.5625,0.1875,0.8125,1.0,0.8125|0.1875,0.5625,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.6875,0.8125,0.8125,1.0|0.1875,0.1875,0.6875,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.3125,0.8125,0.8125|0.0,0.1875,0.1875,0.3125,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.3125|0.1875,0.1875,0.0,0.8125,0.8125,0.3125",
    "0|0.25|0.2|0.6875,0.1875,0.1875,1.0,0.8125,0.8125|0.6875,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.3125,0.8125|0.1875,0.0,0.1875,0.8125,0.3125,0.8125",
    "0|0.25|0.2|0.1875,0.6875,0.1875,0.8125,1.0,0.8125|0.1875,0.6875,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.75,0.8125,0.8125,1.0|0.1875,0.1875,0.75,0.8125,0.8125,1.0",
    "0|0.25|0.2|0.0,0.1875,0.1875,0.25,0.8125,0.8125|0.0,0.1875,0.1875,0.25,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.1875,0.0,0.8125,0.8125,0.25|0.1875,0.1875,0.0,0.8125,0.8125,0.25",
    "0|0.25|0.2|0.75,0.1875,0.1875,1.0,0.8125,0.8125|0.75,0.1875,0.1875,1.0,0.8125,0.8125",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.25,0.8125|0.1875,0.0,0.1875,0.8125,0.25,0.8125",
    "0|0.25|0.2|0.1875,0.75,0.1875,0.8125,1.0,0.8125|0.1875,0.75,0.1875,0.8125,1.0,0.8125",
    "0|0.25|0.2|0.25,0.25,0.8125,0.75,0.75,1.0|0.25,0.25,0.8125,0.75,0.75,1.0",
    "0|0.25|0.2|0.0,0.25,0.25,0.1875,0.75,0.75|0.0,0.25,0.25,0.1875,0.75,0.75",
    "0|0.25|0.2|0.25,0.25,0.0,0.75,0.75,0.1875|0.25,0.25,0.0,0.75,0.75,0.1875",
    "0|0.25|0.2|0.8125,0.25,0.25,1.0,0.75,0.75|0.8125,0.25,0.25,1.0,0.75,0.75",
    "0|0.25|0.2|0.25,0.0,0.25,0.75,0.1875,0.75|0.25,0.0,0.25,0.75,0.1875,0.75",
    "0|0.25|0.2|0.25,0.8125,0.25,0.75,1.0,0.75|0.25,0.8125,0.25,0.75,1.0,0.75",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.5,1.0",
    "0|0.25|0.2|0.1875,0.0,0.1875,0.8125,0.875,0.8125|0.1875,0.0,0.1875,0.8125,0.875,0.8125",
    "0|0.125|0.2|0.3125,0.0,0.3125,0.6875,1.0,0.6875|0.3125,0.0,0.3125,0.6875,1.0,0.6875",
    "0|0.125|0.2|0.3125,0.0,0.3125,0.6875,0.6875,0.6875|0.3125,0.0,0.3125,0.6875,0.6875,0.6875",
    "0|0.125|0.2|0.3125,0.3125,0.3125,0.6875,1.0,0.6875|0.3125,0.3125,0.3125,0.6875,1.0,0.6875",
    "0|0.125|0.2|0.25,0.0,0.25,0.75,1.0,0.75|0.25,0.0,0.25,0.75,1.0,0.75",
    "0|0.125|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125|0.1875,0.0,0.1875,0.8125,1.0,0.8125",
    "0|0.125|0.2|0.125,0.0,0.125,0.875,1.0,0.875|0.125,0.0,0.125,0.875,1.0,0.875",
    "1|0.125|0.2|0.3125,0.0,0.3125,0.6875,1.0,0.6875|0.1875,0.0,0.1875,0.5625,1.0,0.5625",
    "1|0.125|0.2|0.3125,0.0,0.3125,0.6875,0.6875,0.6875|0.1875,0.0,0.1875,0.5625,0.6875,0.5625",
    "1|0.125|0.2|0.3125,0.3125,0.3125,0.6875,1.0,0.6875|0.1875,0.3125,0.1875,0.5625,1.0,0.5625",
    "1|0.125|0.2|0.25,0.0,0.25,0.75,1.0,0.75|0.125,0.0,0.125,0.625,1.0,0.625",
    "1|0.125|0.2|0.1875,0.0,0.1875,0.8125,1.0,0.8125|0.0625,0.0,0.0625,0.6875,1.0,0.6875",
    "1|0.125|0.2|0.125,0.0,0.125,0.875,1.0,0.875|0.0,0.0,0.0,0.75,1.0,0.75",
    "0|0.25|0.2|0.125,0.8125,0.125,0.875,1.0,0.875|",
    "0|0.25|0.2|0.375,0.0,0.375,0.625,1.0,0.625;0.0,0.5,0.0,0.375,1.0,1.0;0.375,0.5,0.0,1.0,1.0,0.375;0.375,0.5,0.625,"
    "1.0,1.0,1.0;0.625,0.5,0.375,1.0,1.0,0.625|0.375,0.0,0.375,0.625,1.0,0.625;0.0,0.5,0.0,0.375,1.0,1.0;0.375,0.5,0.0,"
    "1.0,1.0,0.375;0.375,0.5,0.625,1.0,1.0,1.0;0.625,0.5,0.375,1.0,1.0,0.625",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,0.1875,0.5|",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,0.1875,1.0|",
    "0|0.25|0.2|0.5,0.0,0.5,1.0,0.1875,1.0|",
    "0|0.25|0.2|0.5,0.0,0.0,1.0,0.1875,1.0|",
    "0|0.25|0.2|0.0,0.0,0.5,0.5,0.1875,1.0|",
    "0|0.25|0.2|0.0,0.0,0.5,1.0,0.1875,1.0|",
    "0|0.25|0.2|0.5,0.0,0.0,1.0,0.1875,0.5|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.1875,0.5|",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,0.0625,0.5|",
    "0|0.25|0.2|0.0,0.0,0.0,0.5,0.0625,1.0|",
    "0|0.25|0.2|0.5,0.0,0.5,1.0,0.0625,1.0|",
    "0|0.25|0.2|0.5,0.0,0.0,1.0,0.0625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.5,0.5,0.0625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.5,1.0,0.0625,1.0|",
    "0|0.25|0.2|0.5,0.0,0.0,1.0,0.0625,0.5|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,0.5|",
    "0|0.25|0.2|0.3125,0.0,0.5625,0.6875,0.9375,0.9375;0.0,0.6875,0.0,0.3125,0.9375,1.0;0.3125,0.6875,0.0,1.0,0.9375,0."
    "5625;0.3125,0.6875,0.9375,1.0,0.9375,1.0;0.6875,0.6875,0.5625,1.0,0.9375,0.9375|0.0,0.6875,0.0,1.0,0.9375,1.0",
    "0|0.25|0.2|0.3125,0.0,0.5625,0.6875,0.8125,0.9375;0.0,0.6875,0.0,0.3125,0.8125,1.0;0.3125,0.6875,0.0,1.0,0.8125,0."
    "5625;0.3125,0.6875,0.9375,1.0,0.8125,1.0;0.6875,0.6875,0.5625,1.0,0.8125,0.9375|0.0,0.6875,0.0,1.0,0.8125,1.0",
    "0|0.25|0.2|0.3125,0.0,0.5625,0.6875,0.8125,0.9375|",
    "0|0.25|0.2|0.3125,0.0,0.0625,0.6875,0.9375,0.4375;0.0,0.6875,0.0,0.3125,0.9375,1.0;0.3125,0.6875,0.0,1.0,0.9375,0."
    "0625;0.3125,0.6875,0.4375,1.0,0.9375,1.0;0.6875,0.6875,0.0625,1.0,0.9375,0.4375|0.0,0.6875,0.0,1.0,0.9375,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0625,0.6875,0.8125,0.4375;0.0,0.6875,0.0,0.3125,0.8125,1.0;0.3125,0.6875,0.0,1.0,0.8125,0."
    "0625;0.3125,0.6875,0.4375,1.0,0.8125,1.0;0.6875,0.6875,0.0625,1.0,0.8125,0.4375|0.0,0.6875,0.0,1.0,0.8125,1.0",
    "0|0.25|0.2|0.3125,0.0,0.0625,0.6875,0.8125,0.4375|",
    "0|0.25|0.2|0.5625,0.0,0.3125,0.9375,0.9375,0.6875;0.0,0.6875,0.0,0.5625,0.9375,1.0;0.5625,0.6875,0.0,1.0,0.9375,0."
    "3125;0.5625,0.6875,0.6875,1.0,0.9375,1.0;0.9375,0.6875,0.3125,1.0,0.9375,0.6875|0.0,0.6875,0.0,1.0,0.9375,1.0",
    "0|0.25|0.2|0.5625,0.0,0.3125,0.9375,0.8125,0.6875;0.0,0.6875,0.0,0.5625,0.8125,1.0;0.5625,0.6875,0.0,1.0,0.8125,0."
    "3125;0.5625,0.6875,0.6875,1.0,0.8125,1.0;0.9375,0.6875,0.3125,1.0,0.8125,0.6875|0.0,0.6875,0.0,1.0,0.8125,1.0",
    "0|0.25|0.2|0.5625,0.0,0.3125,0.9375,0.8125,0.6875|",
    "0|0.25|0.2|0.0625,0.0,0.3125,0.4375,0.9375,0.6875;0.0,0.6875,0.0,0.0625,0.9375,1.0;0.0625,0.6875,0.0,1.0,0.9375,0."
    "3125;0.0625,0.6875,0.6875,1.0,0.9375,1.0;0.4375,0.6875,0.3125,1.0,0.9375,0.6875|0.0,0.6875,0.0,1.0,0.9375,1.0",
    "0|0.25|0.2|0.0625,0.0,0.3125,0.4375,0.8125,0.6875;0.0,0.6875,0.0,0.0625,0.8125,1.0;0.0625,0.6875,0.0,1.0,0.8125,0."
    "3125;0.0625,0.6875,0.6875,1.0,0.8125,1.0;0.4375,0.6875,0.3125,1.0,0.8125,0.6875|0.0,0.6875,0.0,1.0,0.8125,1.0",
    "0|0.25|0.2|0.0625,0.0,0.3125,0.4375,0.8125,0.6875|",
    "0|0.25|0.2|0.3125,0.0,0.5625,0.6875,1.0,0.9375|",
    "0|0.25|0.2|0.3125,0.0,0.0625,0.6875,1.0,0.4375|",
    "0|0.25|0.2|0.5625,0.0,0.3125,0.9375,1.0,0.6875|",
    "0|0.25|0.2|0.0625,0.0,0.3125,0.4375,1.0,0.6875|",
    "0|0.25|0.1|0.125,0.0,0.125,0.875,0.8125,0.875|",
    "0|0.25|0.2|0.125,0.625,0.125,0.875,1.0,0.875|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.09375,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.9375,1.0,0.625,1.0|0.0,0.0,"
    "0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,0.625,1.0|0.0,0.0,0."
    "0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.0,0.625,"
    "0.9375,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,"
    "1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625|0.0,0.0,"
    "0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625|0.0,0.0,0."
    "0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.0,0.0625,0.9375,1.0,0.625,1.0|0.0,0.0,0.0,"
    "1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1."
    "0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.0,0.625,0.9375,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0,0.625,"
    "0.0,0.0625,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,"
    "1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,0.625,1.0|0.0,0.0,0.0,1."
    "0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.0,0.625,0.0,0.0625,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,"
    "0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.0,0.625,0.0,0.0625,1.0,0.0625;0.0,0.625,0.9375,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1."
    "0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.9375,0.0625,0.0,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.9375,0.0625,0.0,1.0,0.625,1.0|0.0,0.0,0.0,"
    "1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.9375,0.0625,0.0,1.0,0.625,1.0|0.0,0.0,0.0,1."
    "0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0,1.0,0.625,0.9375|0.0,0.0,"
    "0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.9375,1.0,0.625,1.0;0.9375,0."
    "0625,0.0,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,0.625,1.0;0.9375,0."
    "0625,0.0,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0,1.0,0.625,0.9375|0.0,0.0,0."
    "0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.9375,0."
    "0625,0.0,1.0,0.625,0.9375;0.0,0.625,0.9375,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.9375,0."
    "0625,0.0,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.9375,0.0625,0.0625,1.0,0.625,1.0|0.0,0.0,"
    "0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.9375,0."
    "0625,0.0625,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.9375,0."
    "0625,0.0625,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.0,0.0625,0.9375,1.0,0.625,1.0;0.9375,0."
    "0625,0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,"
    "0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375;0.0,0.625,0.9375,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0."
    "0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.9375,0.0625,0.0625,1.0,0.625,1.0|0.0,0.0,0."
    "0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.9375,0."
    "0625,0.0625,1.0,0.625,1.0;0.0,0.625,0.0,0.0625,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.9375,0."
    "0625,0.0625,1.0,0.625,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,"
    "0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625|0.0,0.0,0.0,1.0,0."
    "0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0."
    "0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625;0.0,0.625,0.9375,0."
    "0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,0.625,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0|0.0,0.0,0.0,1."
    "0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.9375,0.0625,0.0,1.0,1.0,1.0|0.0,0.0,0.0,1.0,"
    "0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0,1.0,1.0,0.9375;0.9375,0."
    "625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.9375,1.0,0.625,1.0;0.9375,0."
    "0625,0.0,1.0,1.0,0.9375;0.9375,0.625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,0.625,1.0;0.9375,0."
    "0625,0.0,1.0,1.0,0.9375;0.9375,0.625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0,1.0,1.0,0.9375|0.0,0.0,0.0,"
    "1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.9375,0."
    "0625,0.0,1.0,1.0,0.9375;0.0,0.625,0.9375,0.0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.9375,1.0,1.0,1.0;0.9375,0."
    "0625,0.0,1.0,1.0,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.9375,0.0625,0.0625,1.0,1.0,1.0;0.9375,0."
    "625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.9375,0."
    "0625,0.0625,1.0,1.0,1.0;0.9375,0.625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.9375,0."
    "0625,0.0625,1.0,1.0,1.0;0.9375,0.625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.0,0.0625,0.9375,1.0,0.625,1.0;0.9375,0."
    "0625,0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625;0.9375,0.625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,"
    "1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625;0.9375,0.625,0.9375,"
    "1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625;0.9375,0.625,0.9375,"
    "1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,0.625,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,"
    "0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.0,0.625,0.9375,0.0625,1.0,1.0;0.9375,0.625,0.0,1.0,"
    "1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,0.625,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625|0.0,0.0,0.0,1.0,0."
    "0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.9375,0.0625,0.0625,1.0,1.0,1.0|0.0,0.0,0.0,"
    "1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.9375,0."
    "0625,0.0625,1.0,1.0,1.0;0.0,0.625,0.0,0.0625,1.0,0.0625|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.9375,0."
    "0625,0.0625,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,"
    "0.0625,1.0,1.0,0.9375;0.9375,0.625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625;0.9375,0.625,0.9375,"
    "1.0,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,0.625,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.9375,0.625,0.9375,1.0,1.0,1.0|0.0,0.0,0.0,1.0,0."
    "0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,1.0,1.0,0.0625;0.0,0.0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0."
    "0625,1.0,1.0,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,0.625,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625;0.0,0.625,0.9375,0."
    "0625,1.0,1.0|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.0625,1.0;0.0,0.0625,0.0,0.0625,1.0,1.0;0.0625,0.0625,0.0,1.0,1.0,0.0625;0.0625,0."
    "0625,0.9375,1.0,1.0,1.0;0.9375,0.0625,0.0625,1.0,1.0,0.9375|0.0,0.0,0.0,1.0,0.0625,1.0",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.0,0.625,0.9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.0,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.0,0.625,0."
    "9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0,0.625,0.0,0.0625,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.0,0.625,0."
    "0,0.0625,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.0,0.625,0.0,"
    "0.0625,1.0,0.0625;0.0,0.625,0.9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.9375,0.0,0.0,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.9375,0.0,0.0,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.9375,0.0,0.0,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,0.625,0.9375;0.0,0.625,0."
    "9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.9375,0.0,0.0625,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.9375,0.0,0.0625,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.9375,0.0,0.0625,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.0,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0."
    "0,0.0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,"
    "0.0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,"
    "0.0625,1.0,0.625,0.9375;0.0,0.625,0.9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,0.625,1.0;0.0,0.625,0."
    "0,0.0625,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,0.625,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,"
    "0.0625,1.0,0.625,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0."
    "0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,0.625,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625;0.0,0.625,0.9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,0.625,0.9375|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.9375,0.0,0.0,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375;0.9375,0.625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375;0.9375,0."
    "625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375;0.9375,0.625,"
    "0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0,1.0,1.0,0.9375;0.0,0.625,0."
    "9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0;0.9375,0.625,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0;0.9375,0."
    "625,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0;0.9375,0.625,"
    "0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.0,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0625,1.0,1.0,0.9375;0.9375,0."
    "625,0.0,1.0,1.0,0.0625;0.9375,0.625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0."
    "0,0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625;0.9375,0.625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,"
    "0.0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625;0.9375,0.625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,0.625,0.0625;0.0,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0.0625,1.0,1.0,0.9375;0.9375,0.625,"
    "0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,"
    "0.0625,1.0,1.0,0.9375;0.0,0.625,0.9375,0.0625,1.0,1.0;0.9375,0.625,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,0.625,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,1.0,0.9375;0.9375,0.625,0.0,1.0,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.9375,0.0,0.0625,1.0,1.0,1.0;0.0,0.625,0.0,"
    "0.0625,1.0,0.0625|",
    "0|0.25|0.2|0.0,0.0,0.0,1.0,1.0,0.0625;0.0,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0.0625,1.0,1.0,0.9375;0.9375,0.625,"
    "0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,"
    "0.0625,1.0,1.0,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625;0.9375,0.625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,1.0,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,0.625,1.0;0.9375,0.0,0."
    "0625,1.0,1.0,0.9375;0.9375,0.625,0.9375,1.0,1.0,1.0|",
    "0|0.25|0.2|0.0,0.0,0.0,0.0625,0.625,1.0;0.0625,0.0,0.0,1.0,1.0,0.0625;0.0625,0.0,0.9375,1.0,1.0,1.0;0.9375,0.0,0."
    "0625,1.0,1.0,0.9375;0.0,0.625,0.0,0.0625,1.0,0.0625;0.0,0.625,0.9375,0.0625,1.0,1.0|",
    "0|0.25|0.2|0.0625,0.125,0.0625,0.9375,1.0,0.9375|",
}};

const std::string kBlockOutlineIndexTable = join(
    {"AAABABABABABABABABABABABABABABABABABABABABABABABABABABABABABACACACACACACACACACACACACACACACACADADADADAEAEAEAEAFAFA"
     "FAFAEAEAEAEAGAGAGAGAEAEAEAEAHAHAHAHAEAEAEAEAEAEAEAEAEAEAEAEACACABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAIABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAJAKAJAK"
     "AKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMA"
     "MALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAK"
     "AJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMA"
     "LAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALAJAKAJAKAKAJ"
     "AKAJALAMALAMAMALAMALAJAKAJAKAKAJAKAJALAMALAMAMALAMALANAOANAOAPAOAPAOAQAOAQAOARAOARAOASASASASATATATATATATATATASASA"
     "SASATATATATATATATATASASASASATATATATATATATATASASASASATATATATATATATATAUAVAWAXAYAZABABABABABABAIAaAaAaAbAbAcAdACAeAe"
     "AUAVAWAXAYAZABABABABABABAfAfAgAgAhAhAiAiAjAjAkAkAlAlAmAmAnAnAoAoApApAqAqABABABABABABABABABABABABABABABABArArAsAsA"
     "tAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEA"
     "BABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBD"
     "BDBEBEABABAAAAAAAAAAAAAAAAAAAAAAAABFBFBFBFBFBFBFBFBFBFBFBFBFBFBFBGBGABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJ"
     "BJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJB"
     "JBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBI"
     "BIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIB"
     "IBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBH"
     "BHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHB"
     "HBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBK"
     "BKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKB"
     "KBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJ"
     "BJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJB"
     "JBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBI"
     "BJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBIBIBIBIBIBIBIBIB"
     "IBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBHBI"
     "BIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBHBHBHBHBHBHBHBHBHB"
     "HBHBHBHBHBHBHBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBJBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKABAB"
     "BLBMBNBOBPBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiB"
     "jBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBb"
     "BcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTB"
     "UBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBs"
     "BtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkB"
     "lBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBd"
     "BeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVB"
     "WBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBu"
     "BvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBnBoBpBqBrBsBtBuBvBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmB"
     "nBoBpBqBrBsBtBuBvBvABABABABABABABABABABABABABABABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4"
     "A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzB1B2B3B4B5B6B7B8B9B1B"
     "2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4"
     "B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B"
     "7B8B9B1B2B3B4B5B6B7B8B9B1B2B3B4B5B6B7B8B9B+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/"
     "CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/"
     "CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/CACBCCCDCECFCGB+B/"
     "CACBCCCDCECFCGCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKC"
     "LCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCN"
     "COCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCHCICJCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYC"
     "QCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCS"
     "CTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUCVCWCXCYCQCRCSCTCUC"
     "VCWCXCYCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCg"
     "ChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZC"
     "aCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCqCiCjCkCl"
     "CmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnC"
     "oCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCq"
     "CiCjCkClCmCnCoCpCqCiCjCkClCmCnCoCpCqCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsC"
     "tCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCv"
     "CwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzCrCsCtCuCvCwCxCyCzC0C1C2C3C4C5C6C"
     "7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0"
     "C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C"
     "3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C0C1C2C3C4C5C6C7C8C9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/"
     "DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/"
     "DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/DADBDCDDDEDFC9C+C/"
     "DADBDCDDDEDFABABABABASDGDHATDIDJDKAIDLDLDLDLDLDLDLDLABABABABABABABABDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDNDNDODODPDPDODODND"
     "NDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDODO"
     "DQDQDPDPDNDNASASASASATATATATATATATATASASASASASASASASArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A"
     "6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9DRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRD"
     "SDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUDVDVDW"
     "DWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWD"
     "WDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDW"
     "DWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWD"
     "WDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDW"
     "DWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWD"
     "WDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDW"
     "DWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWD"
     "WDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDW"
     "DWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDV",
     "DVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXD"
     "XDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDV"
     "DWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXD"
     "WDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDW"
     "DWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWD"
     "WDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDVDVDWDWDWDWDWDWDXDXDWDWDWDWDWDWDYDYDYDY"
     "DZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYD"
     "ZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDYDYDYDYDZDZDZDZDaDaDaDaDbDbDbDbDcDcDdDdDe"
     "DeDfDfDgDgDgDgDhDhDhDhDiDjDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPD"
     "PDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDiDjDiDjDiDjDiDjDiDjDiDjDiDjDiDjDiDjDiDjDiDjABABABABBLBLBMBMBNBNBOBOBPBP"
     "DkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzD0AOD1BED2AYD3ABABABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyA"
     "yAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYGZGZGZGZGZGZGZG"
     "ZGZGZGZGZGZGZGZGZGaABAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeABABABABGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGo"
     "GnGoGpGqGpGqABABABABABABABABABBLBMBNBOBPBLBMBNBOBPABGrGsABABABABABABABABGtGuGvGwGxGyGzD0D0D0D0D0D0D0D0D0D0D0D0D0D"
     "0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0AIAIAIAIAIAI"
     "AIAIAIAIAIAIAIAIAIAIDODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G"
     "1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0"
     "G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G"
     "1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0"
     "DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1D"
     "QDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DO"
     "DODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DOD"
     "ODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDN"
     "DNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDND"
     "NDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDP"
     "DPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPD"
     "PG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQ"
     "G1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1ABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFHGHGHHHHHIHIHGHGHHHHHIHIHGHGHHHHHIHIHGHGHHHHHIHIHGHGHHHHHIHIHGHGHHHHHIHIHGHGHHHHHIHIHGHGH"
     "HHHHIHIHGHGHHHHHIHIG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFABABHJHKHLHMHJHKHLHMHNHOHPHQHRHSHTHFHNHOHPHQHRHSHTHFBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhB"
     "iBjBkBlBmBnBoBpBqBrBsBtBuAIHUHVHUHVHWHXHWHXHYHZHYHZHaHbHaHbHcHdHcHdHeHfHeHfHgHhHgHhHiHjHiHjHkHlHkHlHmHnHmHnHoHpHo"
     "HpHqHrHqHrHsHtHsHtHuHvHuHvHwHxHwHxHyBvHyBvBQBRBQBRBSBTBSBTBUBVBUBVBWBXBWBXBYBZBYBZBaBbBaBbBcBdBcBdBeBfBeBfBgBhBgB"
     "hBiBjBiBjBkBlBkBlBmBnBmBnBoBpBoBpBqBrBqBrBsBtBsBtBuAIBuAIHUHVHUHVHWHXHWHXHYHZHYHZHaHbHaHbHcHdHcHdHeHfHeHfHgHhHgHh"
     "HiHjHiHjHkHlHkHlHmHnHmHnHoHpHoHpHqHrHqHrHsHtHsHtHuHvHuHvHwHxHwHxHyBvHyBvBQBRBQBRBSBTBSBTBUBVBUBVBWBXBWBXBYBZBYBZB"
     "aBbBaBbBcBdBcBdBeBfBeBfBgBhBgBhBiBjBiBjBkBlBkBlBmBnBmBnBoBpBoBpBqBrBqBrBsBtBsBtBuAIBuAIHzHzH0H0GrGrH1H1HzHzH0H0Gr"
     "GrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A"
     "9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABABH5ABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A"
     "5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABD4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABGbGcGbGcGdG"
     "eGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5"
     "A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9H6ATH7DKAYH8H8H8H8H8H8H8H8H9H9H9H9H9H9H9H9H+H/H/H/H/"
     "IAIAIAIAABIBABABICIDIEIFIGIHIIIJIKILIMINIOIPIQIRISITIUIVArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A"
     "5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABABBwBwBwBwBwBwBwBwIWIWIXIXIYIYIZIZIWIWIXIXIYIYIZIZIaIaIaIaIaIaIaIaI"
     "aIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaIaAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABABABABABABABABABABABABABD4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYIbIbIbIbIbIbIbI"
     "bIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbASIcDGH6DHIdATIeASIcDGH6DHIdATIeDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDw"
     "DxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkD"
     "lDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDp"
     "DqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxD"
     "wDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDk"
     "DlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhI"
     "hIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhIhIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIf"
     "IfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhIhIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfI"
     "fIfIfIfIgIgIhIhIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhIhIiIiIjIjIkIkIkIkIk"
     "IkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIgIgIhIhIiIiIjIjIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlI"
     "lIlIlIlIlIlIlIlIlIlIlImImInInIoIoIpIpIqIqIrIrIqIqIrIrIqIqIrIrBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzDjDi"
     "DiDiDiDiDiDiDiDiDiDiDiDiDiDiDjDiDiDiDiDiDiDiDiDiDiDiDiDiDiDiD0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D1D1D1D1D1D1D1D1D1D1D"
     "1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1ABABIsItIuIvIwIsItIuIvIwABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAz"
     "A0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ASASASASATATATATATATATATASASASASATATATATATATATATABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFG2G3G2G3G4G5G4G5G6G7G6G7G8G9G8G9G+G/G+G/"
     "HAHBHAHBHCHDHCHDHEHFHEHFArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABABABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "ADODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0"
     "DNDNDNDNG1G1G1G1ABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABABABABABIxIxIxIxIxIxIxIxIxIxIxIxI"
     "xIxIxIxABABABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABAIAIAIAIAIAIA"
     "IAIAIAIAIAIDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMIyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1Iy"
     "IzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1ABABABArArAsAsAtAtAuAuAvAvA"
     "wAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0",
     "A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABB"
     "DBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBE"
     "BEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABABBDBDBEBEABABABABABHzHzH0H0GrGrH1H1HzHzH0H0GrG"
     "rH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGr"
     "H1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH"
     "4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4"
     "H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H"
     "1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0GrGrH1H1"
     "HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4GbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqG"
     "bGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGn"
     "GoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjG"
     "kGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGg"
     "GfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcG"
     "bGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGn"
     "GoGpGqGpGqDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDND"
     "NDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDP"
     "DQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPD"
     "QDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDN"
     "DNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDND"
     "NDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDP"
     "DODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPD"
     "ODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODN"
     "DNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODND"
     "NDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDP"
     "DQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPD"
     "ODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNI2I3I2I3GqGqI4I5I6I7I8I9I+I/"
     "JAJBJCJDJEJFJGJHJIJJJKJLJMJNJOJPJQJRJSJTJUJVJWJXJYJZJaJbJcJdJeJfJgJhJiJjJkJlJmJnJoJpJqJrJsJtJuJvJwJxJyJzJ0J1J2J3A"
     "BABABABABABABBDBDBEBEABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/"
     "A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABBGJ4AAJ5AAJ6AAJ7J8J7J9J7AIAIASDGDHATDLAIABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABJ+"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6"
     "A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEA"
     "BABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBD"
     "BDBEBEABABABABABABABABABABABABABABABABABABIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeIeAIABJ/J/J/"
     "KAKAKAKAKAKAKAKAKAKBKBKBKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCKCABABABABABABABABABABKDKDK"
     "DKDKDKDKDKDKDKDKDKDKDKDKDKDKDKDKDKDKEKEKEKEKEKEKEKEKEKEKEKEKEKEKEKEKEKEKEKEKFKFKGKGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKG"
     "KGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKGKGKHKHKIKIKFKFKGK"
     "GKHKHKIKIKJKJKKKKKLKLKMKMABKNKNKOKPKPKPKPKQKQKPKPKPKPKQKQIbAAAAAAAAArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2"
     "A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEA"
     "BABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABD4D5D6D4D5D6AAD7D8AAD7D8D9"
     "D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEf",
     "EgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3E4E5E6E7E5E"
     "6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYD4D5D6D4D5D6AAD"
     "7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYKRKRKRKRKRKRKRK"
     "RKRKRKRKRKRKRKRKRKSKSKSKSKSKSKSKSKSKSKSKSKSKSKSKSABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABKTKTKUKUKVKWKXKYKZKZKaKaKbKbKbKbKcKcKcKcKdKdKdKdKeKeKeKeABKfKfKfKfKgKgKgKgKhKhKhKhKiKiKiKiKiKiKiKiKjKjKkKkKlK"
     "lKmKmKnKnKnKnKoKoKoKoKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKrKrKrKrKrKr"
     "KrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrK"
     "rKrKsAdAdAIABABABABABABABABABABABABABKtABAaKuABABABABABABABABABABABABABKtABKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKv"
     "KvKvKvKvKvKvKvAdKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwDMAaABABBDBDBEBEABABBDBDBEBEABABDiDjDiDjGbGcG"
     "bGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGnGoGpGqGpGqGbGcGbGcGdGeGdGeGfGgGfGgGhGiGhGiGjGkGjGkGlGmGlGmGnGoGn"
     "GoGpGqGpGqDODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDND"
     "NG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDP"
     "G1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1HzHzH0H0GrGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4HzHzH0H0G"
     "rGrH1H1HzHzH0H0GrGrH1H1H2H2H3H3GsGsH4H4H2H2H3H3GsGsH4H4ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5"
     "A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9DkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpD"
     "qDrDsDtDuDvDwDxDwDxDyDzDyDzDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODP"
     "DPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPD"
     "PDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDRDRDSDSDTDTDUDUDRDRDSDSDTDTDUDUABABABABA"
     "BABABABABABABABABABABABABABABABABKxKyKzK0K1K2K3K4K4ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABK5ABABABABABABABABABIbIbIbIbABABArArAsAsAtAtAuA"
     "uAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYBDBDBEBEABABABA"
     "BABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABArArAsAsAtAtA"
     "uAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABDiDjDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzD4D5D"
     "6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABABK6K6K6K6K"
     "7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9"
     "K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K"
     "7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9"
     "K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K"
     "7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+"
     "K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+ABK/K/LALALBLBLCLCLDLDLELEABK/K/"
     "LALALBLBLCLCLDLDLELELFLFLGLGLHLHLILILJLJLKLKLLLLLMLMLNLNLOLOLPLPLQLQLRLRLSLSLTLTLULULVLVLWLWABBDBDBEBEABABArArAsA"
     "sAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABBDBDBEBEABA"
     "BArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABABABABABABB"
     "DBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABBDBDBEBEABA"
     "BArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABABABABBDBDB"
     "EBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+",
     "E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABBDBDBEBEABABA"
     "rArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9D4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYAIAIBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEABHUHVHUHVHWHXHWHXHYHZHYHZHaHbHaHbHcHdHcHdHeHfHeHfHgHhHgHhHiHjHiHjHk"
     "HlHkHlHmHnHmHnHoHpHoHpHqHrHqHrHsHtHsHtHuHvHuHvHwHxHwHxHyBvHyBvBQBRBQBRBSBTBSBTBUBVBUBVBWBXBWBXBYBZBYBZBaBbBaBbBcB"
     "dBcBdBeBfBeBfBgBhBgBhBiBjBiBjBkBlBkBlBmBnBmBnBoBpBoBpBqBrBqBrBsBtBsBtBuAIBuAIABABLXLXLXLXLXLXLXLXABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A"
     "9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEA"
     "BABBDBDBEBEABABBDBDBEBEABABDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODP"
     "DPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPD"
     "PDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQ"
     "DNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQD"
     "NDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODP"
     "DPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPD"
     "PDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODO"
     "DNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODOD"
     "NDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDP"
     "DPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G"
     "0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1"
     "DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0D"
     "QDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQ"
     "DQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DOD"
     "ODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1DODO"
     "DODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDNDNG0G0G0G0DNDND"
     "NDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPDPG1G1G1G1DNDNDN"
     "DNG0G0G0G0DNDNDNDNG1G1G1G1DODODODOG0G0G0G0DODODODOG1G1G1G1DQDQDQDQG0G0G0G0DQDQDQDQG1G1G1G1DPDPDPDPG0G0G0G0DPDPDPD"
     "PG1G1G1G1DNDNDNDNG0G0G0G0DNDNDNDNG1G1G1G1AIAIAIAIAIAIAIAIAIAIAIAIAIAIAIAIABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB"
     "0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxBy"
     "ByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwB"
     "wBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLY"
     "LYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYL"
     "YLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLY"
     "LYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYL"
     "YLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLY"
     "LYLYLYLYLYLYLYLYI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqI"
     "2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqI2I2I2I2I3I3I3I3I2"
     "I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqG"
     "qGqGqGqGqGqGqI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3GqGqGqGqGqGqGqGqABLZLZLZLZLaLaLbLbLcLcLcLcLdLdLdLdLeLeLeLeLZLZLZLZLa"
     "LaLbLbLcLcLcLcLdLdLdLdLeLeLeLeLfLfLfLfLgLgLhLhLiLiLiLiLjLjLjLjLkLkLkLkLfLfLfLfLgLgLhLhLiLiLiLiLjLjLjLjLkLkLkLkAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdLlLmLmIx"
     "LnLoIcIcLpLqIcIcLrLsIcIcLtLuIcIcLnLoIcIcLpLqIcIcLrLsIcIcLtLuIcIcLvLwBvBvLxLyBvBvLzL0BvBvL1L2BvBvABL3L3L3L3L4L4L5L"
     "5L6L6L6L6L7L7L8L8L9L9L9L9L+L+L/L/"
     "MAMAMAMAMBMBMCMCMDMDMEMEMFMFMGMGMHMHMHMHMHMHMHMHMHMHMHMHMHMHMHMHMIMIABABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyA"
     "zAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABD4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABArArAsAsAtAtA"
     "uAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABD4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABArArAsAsAtAtA"
     "uAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABD4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABArArAsAsAtAtA"
     "uAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABD4D5D6D4D5D6AAD7D8AAD7D8D9D+D/D9D+D/"
     "EAEBECEAEBECEDEEEFEDEEEFEGEHEIEGEHEIEJEKELEJEKELEMENEOEMENEOEPEQEREPEQERESETEUESETEUEVEWEXEVEWEXEYEZEaEYEZEaEbEcE"
     "dEbEcEdEeEfEgEeEfEgEhEiEjEhEiEjEkElEmEkElEmEnEoEpEnEoEpEqErEsEqErEsEtEuEvEtEuEvEwExEyEwExEyEzE0E1EzE0E1E2E3E4E2E3"
     "E4E5E6E7E5E6E7E8E9E+E8E9E+E/FAFBE/"
     "FAFBFCFDFEFCFDFEFFFGFHFFFGFHFIFJFKFIFJFKFLFMFNFLFMFNFOFPFQFOFPFQFRFSFTFRFSFTFUFVFWFUFVFWFXFYFZFXFYFZFaFbFcFaFbFcF"
     "dFeFfFdFeFfFgFhFiFgFhFiFjFkFlFjFkFlFmFnFoFmFnFoFpFqFrFpFqFrFsFtFuFsFtFuFvFwFxFvFwFxFyFzF0FyFzF0F1F2F3F1F2F3F4F5F6"
     "F4F5F6F7F8F9F7F8F9F+F/GAF+F/"
     "GAGBGCGDGBGCGDGEGFGGGEGFGGGHGIGJGHGIGJGKGLGMGKGLGMGNGOGPGNGOGPGQGRGSGQGRGSGTGUGVGTGUGVGWGXGYGWGXGYABABABABABABABA"
     "BABABIbIbABABABABABABABABABMJABIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABIfIfABIxMKMLMMMNMOMPMQMRMSMTMUMVMWMXMYMZMaMbMcMdMeMfMgMhMiMjMkMlMmMnMoMpMqMrMsMtMuMvMwMxMyMz"
     "M0M1M2M3M4M5M6M7M8M9M+M/"
     "NANBNCNDNENFNGNHNINJNKNLNMNNNONPNQNRNSNTNUNVNWNXNYNZAINaBuNbNcNdBrNeBqNfNgNhNiNjNkNlNmNnBnNoBmNpNqNrBjNsBiNtNuNvN"
     "wNxNyNzN0N1N2N3N4N5N6N7N8N9N+N/"
     "OAOBOCODOEOFOGOHBfOIBeOJOKOLBbOMBaONOOOPOQOROSOTOUOVBXOWBWOXOYOZBTOaBSObAdBFBFIbIbAI"});

constexpr std::array<std::string_view, 120> kSupportRulesTable = {{
    "#0|||||||||||",
    "|#1||||||||||",
    "#2|||||||||||",
    "r|||||||||||",
    "#3|||||||||||",
    "#4|||||||||||",
    "#5|||||||||||",
    "||||||#4|||||",
    "|||#6||||||||",
    "#7|||||||||||",
    "c|||||||||||",
    "|||*||||||||",
    "||*|||||||||",
    "|||||*||||||",
    "||||*|||||||",
    "#8|#9|#9|#9|#9|#9||||||",
    "#10|||||||||||",
    "#11|||||||||||",
    "#12|||||||||||",
    "#13|||||||||||",
    "#14|||||||||||",
    "*|||||||||||",
    "|||#13||||||||",
    "||#13|||||||||",
    "|||||#13||||||",
    "||||#13|||||||",
    "|c||||||||||",
    "|*||||||||||",
    "#15|||||||||||",
    "#16|||||||||||",
    "#17|||||||||||",
    "#18|||||||||||",
    "#19||||||#20|||||",
    "|#21|#22|#23|#24|#24||||||",
    "|#21|#22|#23||#24||||||",
    "||#22|#23|#24|#24||||||",
    "||#22|#23||#24||||||",
    "|#21|#22||#24|#24||||||",
    "|#21|#22|||#24||||||",
    "||#22||#24|#24||||||",
    "||#22|||#24||||||",
    "|#21||#23|#24|#24||||||",
    "|#21||#23||#24||||||",
    "|||#23|#24|#24||||||",
    "|||#23||#24||||||",
    "|#21|||#24|#24||||||",
    "|#21||||#24||||||",
    "||||#24|#24||||||",
    "|||||#24||||||",
    "|#21|#22|#23|#24|||||||",
    "|#21|#22|#23||||||||",
    "||#22|#23|#24|||||||",
    "||#22|#23||||||||",
    "|#21|#22||#24|||||||",
    "|#21|#22|||||||||",
    "||#22||#24|||||||",
    "||#22|||||||||",
    "|#21||#23|#24|||||||",
    "|#21||#23||||||||",
    "|||#23|#24|||||||",
    "|||#23||||||||",
    "|#21|||#24|||||||",
    "|#21||||||||||",
    "||||#24|||||||",
    "#21|||||||||||",
    "|#25||||||||||",
    "#26|||||||||||",
    "#27|||||||||||",
    "||#28|||||||||",
    "|||#28||||||||",
    "||||#28|||||||",
    "|||||#28||||||",
    "#29|||||||||||",
    "#30|||||||||||",
    "#31|||||||||||",
    "#32|||||||||||",
    "#33|||||||||||",
    "#34|||||||||||",
    "#35|||||||||||",
    "#36|||||||||||",
    "#37|||||||||||",
    "#38|||||||||||",
    "#39|||||||||||",
    "#40|||||||||||",
    "#41|||||||||||",
    "#42|||||||||||",
    "#43|||||||||||",
    "#44|||||||||||",
    "#45|||||||||||",
    "#46|||||||||||",
    "#47|||||||||||",
    "#48|||||||||||",
    "#49|||||||||||",
    "#50|||||||||||",
    "#51|||||||||||",
    "#52|||||||||||",
    "#53|||||||||||",
    "#54|||||||||||",
    "|#55||||||||||",
    "#56|||||||||||",
    "#57|||||||||||",
    "#58|||||||||||",
    "#59|||||||||||",
    "#60|||||||||||",
    "#61|||||||||||",
    "#62|||||||||||",
    "#63|||||||||||",
    "#64|||||||||||",
    "#65|||||||||||",
    "#66|||||||||||",
    "#67|||||||||||",
    "#68|||||||||||",
    "#69|||||||||||",
    "|#70||||||||||",
    "#71|||||||||||",
    "#72|||||||||||",
    "#73||||||#2|||||",
    "#74|||||||||||",
    "#75|||||||||||",
    "|#76||||||||||",
}};

constexpr std::array<std::string_view, 77> kSupportSetsTable = {{
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgDAAAAgA==",
    "AAAAAAAAAAAAAAAAQA==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAABAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgDAAAAgA==",
    "AA8AAIADAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAOD/"
    "HwAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAgDAAAAgA==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF3////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "AAAAAAAAAAAAAAAAAAAAAAAAEA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgA==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAHAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgDAAAAgA==",
    "/v//A5D///////////9/AID0p///////f/9//vc3nCcAAAAAAAAAAMNhf2j+/wHw/wcAwLBoDIBi/AAAAAAAAAAAsPP/HwDgfw78///4AwAAANz/"
    "A0D//38AUIl/////////AwAAAPz/E/8DAAAAEgAAAAAA/gYAfvmCAQDg/4fxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/AABAfP+PiPjnuk8=",
    "AOD/AwAA+L///////w8AAIDwh///////f/9/sPcHEAAAAAAAAAAAAAAgAgAAAAAAAAAAALAAAAAAOAAAAAAAAAAAAAAAAADgHwD4/y/wAwAAAMD/"
    "AwD4/38AAAgAAAAAAAAAAAAAAAAAEAAAAAAAEAAAAAAAAgIAAgAAAAAAHgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAfPcAAAAAgE8=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAGA==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAA8PP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABA=",
    "/v//A5D///////////////8M4P///////wAA/v8/vPf/8//////7/8Nff+j+/////////4Dvv9/z/AMAAAAAAADw+/f/////f/8PAPAP/P////////"
    "//////8aF/////////////////8/9/8MEHHv7//////f//ffmC/5///4f/fw8A4P9//////////+//////////////P8D/Awj////nvg==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAA4P8DAMNJf2j+/wHw/////4BoHp5jxAMAAAAAAABw8PP///"
    "8fYA4MAPAMAAAAABwAAED//38AUoF/////////AwAAAPz/U/8DAAAAAgAAAPD//xQAfPmCYQbg/4f1DA8AAABAIXOemTPzzIz6//8/AAAAwP8/AMB/"
    "YAjPzPznvg==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAINBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAIA4MAPAIAAAAABwAAEAHAAAAWIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjDcAAAAA4P8DAMNZf2j+/wHw/////4BoHoBjxAMAAAAAAABwsPP///"
    "8fYA4MAPAMAAAAABwAAED//38AUoF/////////AwAAAPz/U/8DAAAAAgAAAPD//xQAfPmCYQbg/Yf1DA8AAABAIXOemTPzzIz6//8/AAAAwP8/AMB/"
    "YAjPzPznvg==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACA",
    "AA8AAIADAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgDAAAAgA==",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAWIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAA/v8/jCcABgAAAAAQAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAID/WYF/////////AwAAAPz/E/8DAAAAAgAAAAAA/AQAfPmCAYDh/4fxCA4AAABAIWIcESPiiIj6//8/AMA/wP8/"
    "AABAAAiPiPjnug==",
    "/v//A5D///////////9/AAAE4P///38AAAAAfgAwnCcAEAAAAAAAAMNFfWj+/wHw/wcAwADvLIBy/AAAAAAAAAAAsPf/"
    "HwDgf34MAPAKAAAAADwAAEAHAAAA2IF///////////8DAPz/E/8DAAAAAv5/AAAA/AQAfPmCARjg/4fzGg4AAABAoWpdVavqqor6////PwAAwP8/"
    "AABAAAifmfnnug==",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAWIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/AQAfPmCAQDg/4fxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAAAiPiPjnug==",
    "/v//A5D///////////9/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAONHfWj//////wcAwADvrcBy/AAAAAAAAAAAvPf/HwDgf/////8LAAAAAPz///"
    "8HAAAA+KF/////////////////E/8DAAAAAv7//w8A/A6AffmChxng/4f7Ow4AAABA4e59d+/uu+v+/////z/A//8/AABAgAi/u/vnugE=",
    "AAAAACAAAAAAAAAAAAAAAAAAGAAAAAAAAAAAAAAAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAGAAAAAAAAAAAAAAAADAD8////BQE=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACA==",
    "AAAAAAAAQAAEQIA=",
    "/v////////////////////////////////////////////////////////////////////////////////////////////////////////////////"
    "//////////////////////////////////P////////////////////////////////////////////////////////////////////38=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABA",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACA",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAIA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAB",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAC",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAE",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAI",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAQ",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAg",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAABA",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAACA",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAQ==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAABA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAQ=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAg=",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF3////////AwAAAPz/H/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "/v//A5D///////////9/AAAE4P///38AAAAA/v8/nCcAFgAA4P8TAMNNf2j+/wHw/////4DvPp5z/AMAAAAAAABw8Pf/////"
    "f34MAPAOAAAAADwAAED/////24F///////////8DAPz/U/8DAAAAEv5/APD//xQAfPmCYZ7h/4f3Hg8AAABAoXvf3bv77o76////P8A/wP8/AMB/"
    "YAjf3f3nvg==",
    "AA8AAIAPAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAGAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgDAAAAgA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAE=",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/AQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAEAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgDAAAAgA==",
    "/v//A5D///////8/APB/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAONHfWj//////wcAwADvrcBy/AAAAAAAAAAAvPf/HwDgf/////8LAAAAAPz///"
    "8HAAAA8KF/////////////////E/8DAAAAAv7//w8A/A6AffmOhxng/4f7Ow4AAABA4e59d+/uu+v+/////z/A//8/AABAgAi/u/vnugE=",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmyAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYAiPiPjnug==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAC",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAE",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAI",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AADAYAiPiPjnug==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYQiPiPjnug==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMNBfWj+/wHw/wcAwABoDIBixAAAAAAAAAAAsPP/"
    "HwAAYA4MAPAIAAAAABwAAEAHAAAAUIF/////////AwAAAPz/E/8DAAAAAgAAAAAA/gQAfPmCAQDg/YfxCA4AAABAIWIcESPiiIj6//8/AAAAwP8/"
    "AABAYgiPiPjnug==",
    "/v//A5D///////8/APB/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAONHfWj//////wcAwADvrcBy/AAAAAAAAAAAvPf/HwDgf/////8LAAAAAPz///"
    "8HAAAA8KF/////////////////E/8DAAAAAv7//w8A/A6AffmChxng/4f7Ow4AAABA4e59d+/uu+v+/////z/A//8/AABAjAi/u/vnugE=",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAABAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAADgD",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg=",
    "AAAAACAAAAAAAAAAAAAAAAAAGAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAADAD8////BQE=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAE=",
    "/v//A5D///////////9/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAONHfWj//////wcAwADvrcBy/AAAAAAAAAAAvPf/HwDgf/////8LAAAAAPz///"
    "8HAAAA+KF/////////////////E/8DAAAAAv7//w8A/A6AffmChxng/4f7Ow4AAABA4e59d+/uu+v+/////z/A//8/AABAgAi/u/vnugM=",
}};

constexpr std::array<std::int32_t, 1556> kRandomTickingStatesTable = {{
    8,     9,     30,    31,    32,    33,    34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
    44,    45,    46,    47,    48,    49,    50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
    60,    61,    62,    63,    64,    65,    66,    67,    68,    69,    70,    71,    72,    73,    74,    75,
    76,    77,    78,    79,    80,    81,    82,    83,    84,    85,    86,    87,    105,   106,   107,   108,
    109,   110,   111,   112,   113,   114,   115,   116,   117,   118,   119,   120,   293,   294,   321,   322,
    349,   350,   377,   378,   405,   406,   433,   434,   461,   462,   489,   490,   517,   518,   545,   546,
    573,   574,   601,   602,   629,   630,   657,   658,   3828,  3829,  6867,  6868,  6869,  6870,  6871,  6872,
    6873,  6875,  6876,  6877,  6878,  6879,  6880,  6881,  6882,  8551,  8553,  8589,  8590,  8591,  8592,  8593,
    8594,  8595,  8596,  8597,  9010,  9011,  9012,  9013,  9014,  9015,  9016,  9017,  9018,  9019,  9020,  9021,
    9022,  9023,  9024,  9025,  9028,  9029,  9030,  9031,  9032,  9033,  9034,  9035,  9036,  9037,  9038,  9039,
    9040,  9041,  9042,  9043,  9100,  9101,  10137, 10138, 10139, 10140, 10141, 10142, 10143, 10144, 10145, 10146,
    10147, 10148, 10149, 10150, 10151, 10152, 10153, 10154, 10155, 10156, 10157, 10158, 10159, 10160, 10161, 10162,
    10163, 10164, 10165, 10166, 10167, 10168, 10169, 10170, 10171, 10172, 10173, 10174, 10175, 10176, 10177, 10178,
    10179, 10180, 10181, 10182, 10183, 10184, 10185, 10186, 10187, 10188, 10189, 10190, 10191, 10192, 10193, 10194,
    10195, 10196, 10197, 10198, 10199, 10200, 10201, 10202, 10203, 10204, 10205, 10206, 10207, 10208, 10209, 10210,
    10211, 10212, 10213, 10214, 10215, 10216, 10217, 10218, 10219, 10220, 10221, 10222, 10223, 10224, 10225, 10226,
    10227, 10228, 10229, 10230, 10231, 10232, 10399, 10400, 10401, 10402, 10403, 10404, 10405, 10406, 10407, 10408,
    10409, 10410, 10411, 10412, 10413, 10414, 10415, 10416, 10489, 10490, 10491, 10492, 10493, 10494, 10495, 10496,
    10497, 10498, 10499, 10500, 10501, 10502, 10503, 10504, 10505, 10506, 10507, 10508, 10509, 10510, 10511, 10512,
    10513, 10514, 10515, 10516, 10517, 10518, 10519, 10520, 10521, 10522, 10523, 10524, 10525, 10526, 10527, 10528,
    10529, 10530, 10531, 10532, 10533, 10534, 10535, 10536, 11065, 11066, 11594, 11595, 11596, 11628, 11629, 11630,
    11631, 11632, 11633, 11634, 11635, 12815, 12816, 12817, 12818, 12819, 12820, 12821, 12823, 12824, 12825, 12826,
    12827, 12828, 12829, 17506, 17507, 17508, 17509, 17510, 17603, 17604, 17606, 17608, 17610, 17612, 17617, 17618,
    17619, 19248, 19249, 19250, 19251, 19252, 19253, 19254, 19255, 19256, 19257, 19258, 19259, 19260, 19261, 19262,
    19263, 19264, 19265, 19266, 19267, 19268, 19269, 19270, 19271, 19272, 19276, 19277, 19278, 19279, 19280, 19281,
    19282, 19283, 19284, 19285, 19286, 19287, 19291, 19292, 19293, 19294, 19295, 19296, 19297, 19298, 19299, 19300,
    19301, 19302, 19303, 19304, 19305, 19306, 19307, 19308, 19309, 19310, 19311, 19312, 19313, 19314, 19315, 19316,
    19317, 19318, 19319, 19320, 19321, 19322, 19464, 19465, 19467, 19469, 19471, 19473, 19475, 25031, 25032, 25033,
    25034, 25035, 25036, 25037, 25038, 25039, 25040, 25041, 25042, 25127, 25128, 25129, 25143, 25160, 25163, 25164,
    25165, 25166, 25167, 25168, 25169, 25170, 25171, 25172, 25173, 25174, 25175, 25176, 25177, 25178, 25179, 25180,
    25181, 25182, 25183, 25184, 25185, 25186, 25187, 25190, 25191, 25192, 25193, 25194, 25195, 25196, 25197, 25198,
    25199, 25200, 25201, 25202, 25203, 25204, 25205, 25206, 25207, 25208, 25209, 25210, 25211, 25212, 25213, 25214,
    27601, 33216, 33217, 33218, 33226, 33227, 33228, 33234, 33235, 33236, 33242, 33243, 33244, 33245, 33246, 33247,
    33248, 33249, 33250, 33251, 33252, 33253, 33254, 33255, 33256, 33257, 33258, 33259, 33260, 33261, 33262, 33263,
    33264, 33265, 33266, 33267, 33268, 33269, 33270, 33271, 33272, 33273, 33274, 33275, 33276, 33277, 33278, 33279,
    33280, 33281, 33282, 33283, 33284, 33285, 33286, 33287, 33288, 33289, 33290, 33291, 33292, 33293, 33294, 33295,
    33296, 33297, 33298, 33299, 33300, 33301, 33302, 33303, 33304, 33305, 33306, 33307, 33308, 33309, 33310, 33311,
    33312, 33313, 33314, 33315, 33316, 33317, 33318, 33319, 33320, 33321, 33322, 33323, 33324, 33325, 33326, 33327,
    33328, 33329, 33330, 33331, 33332, 33333, 33334, 33335, 33336, 33337, 33338, 33339, 33340, 33341, 33342, 33343,
    33344, 33345, 33346, 33347, 33348, 33349, 33350, 33351, 33352, 33353, 33354, 33355, 33356, 33357, 33358, 33359,
    33360, 33361, 33362, 33363, 33364, 33365, 33366, 33367, 33368, 33369, 33370, 33371, 33372, 33373, 33374, 33375,
    33376, 33377, 33378, 33379, 33380, 33381, 33382, 33383, 33384, 33385, 33386, 33387, 33388, 33389, 33390, 33391,
    33392, 33393, 33394, 33395, 33396, 33397, 33398, 33399, 33400, 33401, 33402, 33403, 33404, 33405, 33406, 33407,
    33408, 33409, 33410, 33411, 33412, 33413, 33414, 33415, 33416, 33417, 33418, 33419, 33420, 33421, 33422, 33423,
    33424, 33425, 33426, 33427, 33428, 33429, 33430, 33431, 33432, 33433, 33434, 33435, 33436, 33437, 33438, 33439,
    33440, 33441, 33442, 33443, 33444, 33445, 33446, 33447, 33448, 33449, 33450, 33451, 33452, 33453, 33454, 33455,
    33456, 33457, 33458, 33459, 33460, 33461, 33462, 33463, 33464, 33465, 33466, 33467, 33468, 33469, 33470, 33471,
    33472, 33473, 33474, 33475, 33476, 33477, 33478, 33479, 33480, 33481, 33882, 33883, 33884, 33885, 33886, 33887,
    33888, 33889, 33890, 33891, 33892, 33893, 33894, 33895, 33896, 33897, 33898, 33899, 33930, 33931, 33932, 33933,
    33934, 33935, 33936, 33937, 33938, 33939, 33940, 33941, 33942, 33943, 33944, 33945, 33946, 33947, 33948, 33949,
    33950, 33951, 33952, 33953, 33954, 33955, 33956, 33957, 33958, 33959, 33960, 33961, 33962, 33963, 33964, 33965,
    33966, 33967, 33968, 33969, 33970, 33971, 33972, 33973, 33974, 33975, 33976, 33977, 33978, 33979, 33980, 33981,
    33982, 33983, 33984, 33985, 33986, 33987, 33988, 33989, 33990, 33991, 33992, 33993, 33994, 33995, 33996, 33997,
    33998, 33999, 34000, 34001, 34002, 34003, 34004, 34005, 34006, 34007, 34008, 34009, 34010, 34011, 34012, 34013,
    34014, 34015, 34016, 34017, 34018, 34019, 34020, 34021, 34022, 34023, 34024, 34025, 34026, 34027, 34028, 34029,
    34030, 34031, 34032, 34033, 34034, 34035, 34036, 34037, 34038, 34039, 34040, 34041, 34042, 34043, 34044, 34045,
    34046, 34047, 34048, 34049, 34050, 34051, 34052, 34053, 34054, 34055, 34056, 34057, 34058, 34059, 34060, 34061,
    34062, 34063, 34064, 34065, 34066, 34067, 34068, 34069, 34070, 34071, 34072, 34073, 34074, 34075, 34076, 34077,
    34078, 34079, 34080, 34081, 34082, 34083, 34084, 34085, 34086, 34087, 34088, 34089, 34090, 34091, 34092, 34093,
    34094, 34095, 34096, 34097, 34098, 34099, 34100, 34101, 34102, 34103, 34104, 34105, 34106, 34107, 34108, 34109,
    34110, 34111, 34112, 34113, 34114, 34115, 34116, 34117, 34118, 34119, 34120, 34121, 34442, 34443, 34444, 34445,
    34446, 34447, 34448, 34449, 34450, 34451, 34452, 34453, 34454, 34455, 34456, 34457, 34458, 34459, 34460, 34461,
    34462, 34463, 34464, 34465, 34466, 34467, 34468, 34469, 34470, 34471, 34472, 34473, 34474, 34475, 34476, 34477,
    34478, 34479, 34480, 34481, 34482, 34483, 34484, 34485, 34486, 34487, 34488, 34489, 34490, 34491, 34492, 34493,
    34494, 34495, 34496, 34497, 34498, 34499, 34500, 34501, 34502, 34503, 34504, 34505, 34506, 34507, 34508, 34509,
    34510, 34511, 34512, 34513, 34514, 34515, 34516, 34517, 34518, 34519, 34520, 34521, 34522, 34523, 34524, 34525,
    34526, 34527, 34528, 34529, 34530, 34531, 34532, 34533, 34534, 34535, 34536, 34537, 34538, 34539, 34540, 34541,
    34542, 34543, 34544, 34545, 34546, 34547, 34548, 34549, 34550, 34551, 34552, 34553, 34554, 34555, 34556, 34557,
    34558, 34559, 34560, 34561, 34562, 34563, 34564, 34565, 34566, 34567, 34568, 34569, 34570, 34571, 34572, 34573,
    34574, 34575, 34576, 34577, 34578, 34579, 34580, 34581, 34582, 34583, 34584, 34585, 34586, 34587, 34588, 34589,
    34590, 34591, 34592, 34593, 34594, 34595, 34596, 34597, 34598, 34599, 34600, 34601, 34602, 34603, 34604, 34605,
    34606, 34607, 34608, 34609, 34610, 34611, 34612, 34613, 34614, 34615, 34616, 34617, 34618, 34619, 34620, 34621,
    34622, 34623, 34624, 34625, 34626, 34627, 34628, 34629, 34630, 34631, 34632, 34633, 34954, 34955, 34956, 34957,
    34958, 34959, 34970, 34971, 34972, 34973, 34974, 34975, 34976, 34977, 34978, 34979, 34980, 34981, 35002, 35003,
    35004, 35005, 35006, 35007, 35008, 35009, 35010, 35011, 35012, 35013, 35014, 35015, 35016, 35017, 35018, 35019,
    35020, 35021, 35022, 35023, 35024, 35025, 35026, 35027, 35028, 35029, 35030, 35031, 35032, 35033, 35034, 35035,
    35036, 35037, 35038, 35039, 35040, 35041, 35042, 35043, 35044, 35045, 35046, 35047, 35048, 35049, 35050, 35051,
    35052, 35053, 35054, 35055, 35056, 35057, 35058, 35059, 35060, 35061, 35062, 35063, 35064, 35065, 35066, 35067,
    35068, 35069, 35070, 35071, 35072, 35073, 35194, 35195, 35196, 35197, 35198, 35199, 35200, 35201, 35202, 35203,
    35204, 35205, 35206, 35207, 35208, 35209, 35210, 35211, 35212, 35213, 35214, 35215, 35216, 35217, 35218, 35219,
    35220, 35221, 35222, 35223, 35224, 35225, 35226, 35227, 35228, 35229, 35230, 35231, 35232, 35233, 35234, 35235,
    35236, 35237, 35238, 35239, 35240, 35241, 35242, 35243, 35244, 35245, 35246, 35247, 35248, 35249, 35250, 35251,
    35252, 35253, 35254, 35255, 35256, 35257, 35258, 35259, 35260, 35261, 35262, 35263, 35264, 35265, 35266, 35267,
    35268, 35269, 35270, 35271, 35272, 35273, 35274, 35275, 35276, 35277, 35278, 35279, 35280, 35281, 35282, 35283,
    35284, 35285, 35286, 35287, 35288, 35289, 35450, 35451, 35452, 35453, 35454, 35455, 35456, 35457, 35458, 35459,
    35460, 35461, 35462, 35463, 35464, 35465, 35466, 35467, 35468, 35469, 35470, 35471, 35472, 35473, 35474, 35475,
    35476, 35477, 35478, 35479, 35480, 35481, 35482, 35483, 35484, 35485, 35486, 35487, 35488, 35489, 35490, 35491,
    35492, 35493, 35494, 35495, 35496, 35497, 35498, 35499, 35500, 35501, 35502, 35503, 35504, 35505, 35506, 35507,
    35508, 35509, 35510, 35511, 35512, 35513, 35514, 35515, 35516, 35517, 35518, 35519, 35520, 35521, 35643, 35644,
    35645, 35646, 35647, 35648, 35649, 35650, 35651, 35652, 35653, 35654, 35655, 35656, 35657, 35658, 35659, 35660,
    35661, 35662, 35663, 35664, 35665, 35666, 35667, 35668, 35669, 35670, 35671, 35672, 35673, 35674, 35675, 35676,
    35677, 35678, 35679, 35680, 35681, 35682, 35683, 35684, 35685, 35686, 35687, 35688, 35689, 35690, 35691, 35692,
    35693, 35694, 35695, 35696, 35697, 35698, 35699, 35700, 35701, 35702, 35703, 35704, 35705, 35706, 35707, 35708,
    35709, 35710, 35711, 35712, 35713, 35714, 35715, 35716, 35717, 35718, 35719, 35720, 35721, 35722, 35723, 35724,
    35725, 35726, 35727, 35728, 35729, 35730, 35731, 35732, 35733, 35734, 35735, 35736, 35737, 35738, 35739, 35740,
    35741, 35742, 35743, 35744, 35745, 35746, 35747, 35748, 35749, 35750, 35751, 35752, 35753, 35754, 35755, 35756,
    35757, 35758, 35759, 35760, 35761, 35762, 35763, 35764, 35765, 35766, 35767, 35768, 35769, 35770, 35771, 35772,
    37835, 37836, 37837, 37838,
}};

constexpr std::array<std::pair<std::string_view, std::int32_t>, 347> kFuelValuesTable = {{
    {"acacia_boat", 1200},
    {"acacia_button", 100},
    {"acacia_chest_boat", 1200},
    {"acacia_door", 200},
    {"acacia_fence", 300},
    {"acacia_fence_gate", 300},
    {"acacia_hanging_sign", 800},
    {"acacia_log", 300},
    {"acacia_planks", 300},
    {"acacia_pressure_plate", 300},
    {"acacia_sapling", 100},
    {"acacia_shelf", 300},
    {"acacia_sign", 200},
    {"acacia_slab", 150},
    {"acacia_stairs", 300},
    {"acacia_trapdoor", 300},
    {"acacia_wood", 300},
    {"azalea", 100},
    {"bamboo", 50},
    {"bamboo_block", 300},
    {"bamboo_button", 100},
    {"bamboo_chest_raft", 1200},
    {"bamboo_door", 200},
    {"bamboo_fence", 300},
    {"bamboo_fence_gate", 300},
    {"bamboo_hanging_sign", 800},
    {"bamboo_mosaic", 300},
    {"bamboo_mosaic_slab", 150},
    {"bamboo_mosaic_stairs", 300},
    {"bamboo_planks", 300},
    {"bamboo_pressure_plate", 300},
    {"bamboo_raft", 1200},
    {"bamboo_shelf", 300},
    {"bamboo_sign", 200},
    {"bamboo_slab", 150},
    {"bamboo_stairs", 300},
    {"bamboo_trapdoor", 300},
    {"barrel", 300},
    {"birch_boat", 1200},
    {"birch_button", 100},
    {"birch_chest_boat", 1200},
    {"birch_door", 200},
    {"birch_fence", 300},
    {"birch_fence_gate", 300},
    {"birch_hanging_sign", 800},
    {"birch_log", 300},
    {"birch_planks", 300},
    {"birch_pressure_plate", 300},
    {"birch_sapling", 100},
    {"birch_shelf", 300},
    {"birch_sign", 200},
    {"birch_slab", 150},
    {"birch_stairs", 300},
    {"birch_trapdoor", 300},
    {"birch_wood", 300},
    {"black_banner", 300},
    {"black_carpet", 67},
    {"black_cushion", 50},
    {"black_wool", 100},
    {"black_wool_slab", 50},
    {"black_wool_stairs", 100},
    {"blaze_rod", 2400},
    {"blue_banner", 300},
    {"blue_carpet", 67},
    {"blue_cushion", 50},
    {"blue_wool", 100},
    {"blue_wool_slab", 50},
    {"blue_wool_stairs", 100},
    {"bookshelf", 300},
    {"bow", 300},
    {"bowl", 100},
    {"brown_banner", 300},
    {"brown_carpet", 67},
    {"brown_cushion", 50},
    {"brown_wool", 100},
    {"brown_wool_slab", 50},
    {"brown_wool_stairs", 100},
    {"cartography_table", 300},
    {"charcoal", 1600},
    {"cherry_boat", 1200},
    {"cherry_button", 100},
    {"cherry_chest_boat", 1200},
    {"cherry_door", 200},
    {"cherry_fence", 300},
    {"cherry_fence_gate", 300},
    {"cherry_hanging_sign", 800},
    {"cherry_log", 300},
    {"cherry_planks", 300},
    {"cherry_pressure_plate", 300},
    {"cherry_sapling", 100},
    {"cherry_shelf", 300},
    {"cherry_sign", 200},
    {"cherry_slab", 150},
    {"cherry_stairs", 300},
    {"cherry_trapdoor", 300},
    {"cherry_wood", 300},
    {"chest", 300},
    {"chiseled_bookshelf", 300},
    {"coal", 1600},
    {"coal_block", 16000},
    {"composter", 300},
    {"crafting_table", 300},
    {"crossbow", 300},
    {"cyan_banner", 300},
    {"cyan_carpet", 67},
    {"cyan_cushion", 50},
    {"cyan_wool", 100},
    {"cyan_wool_slab", 50},
    {"cyan_wool_stairs", 100},
    {"dark_oak_boat", 1200},
    {"dark_oak_button", 100},
    {"dark_oak_chest_boat", 1200},
    {"dark_oak_door", 200},
    {"dark_oak_fence", 300},
    {"dark_oak_fence_gate", 300},
    {"dark_oak_hanging_sign", 800},
    {"dark_oak_log", 300},
    {"dark_oak_planks", 300},
    {"dark_oak_pressure_plate", 300},
    {"dark_oak_sapling", 100},
    {"dark_oak_shelf", 300},
    {"dark_oak_sign", 200},
    {"dark_oak_slab", 150},
    {"dark_oak_stairs", 300},
    {"dark_oak_trapdoor", 300},
    {"dark_oak_wood", 300},
    {"daylight_detector", 300},
    {"dead_bush", 100},
    {"dried_kelp_block", 4001},
    {"fishing_rod", 300},
    {"fletching_table", 300},
    {"flowering_azalea", 100},
    {"gray_banner", 300},
    {"gray_carpet", 67},
    {"gray_cushion", 50},
    {"gray_wool", 100},
    {"gray_wool_slab", 50},
    {"gray_wool_stairs", 100},
    {"green_banner", 300},
    {"green_carpet", 67},
    {"green_cushion", 50},
    {"green_wool", 100},
    {"green_wool_slab", 50},
    {"green_wool_stairs", 100},
    {"jukebox", 300},
    {"jungle_boat", 1200},
    {"jungle_button", 100},
    {"jungle_chest_boat", 1200},
    {"jungle_door", 200},
    {"jungle_fence", 300},
    {"jungle_fence_gate", 300},
    {"jungle_hanging_sign", 800},
    {"jungle_log", 300},
    {"jungle_planks", 300},
    {"jungle_pressure_plate", 300},
    {"jungle_sapling", 100},
    {"jungle_shelf", 300},
    {"jungle_sign", 200},
    {"jungle_slab", 150},
    {"jungle_stairs", 300},
    {"jungle_trapdoor", 300},
    {"jungle_wood", 300},
    {"ladder", 300},
    {"lava_bucket", 20000},
    {"leaf_litter", 100},
    {"lectern", 300},
    {"light_blue_banner", 300},
    {"light_blue_carpet", 67},
    {"light_blue_cushion", 50},
    {"light_blue_wool", 100},
    {"light_blue_wool_slab", 50},
    {"light_blue_wool_stairs", 100},
    {"light_gray_banner", 300},
    {"light_gray_carpet", 67},
    {"light_gray_cushion", 50},
    {"light_gray_wool", 100},
    {"light_gray_wool_slab", 50},
    {"light_gray_wool_stairs", 100},
    {"lime_banner", 300},
    {"lime_carpet", 67},
    {"lime_cushion", 50},
    {"lime_wool", 100},
    {"lime_wool_slab", 50},
    {"lime_wool_stairs", 100},
    {"loom", 300},
    {"magenta_banner", 300},
    {"magenta_carpet", 67},
    {"magenta_cushion", 50},
    {"magenta_wool", 100},
    {"magenta_wool_slab", 50},
    {"magenta_wool_stairs", 100},
    {"mangrove_boat", 1200},
    {"mangrove_button", 100},
    {"mangrove_chest_boat", 1200},
    {"mangrove_door", 200},
    {"mangrove_fence", 300},
    {"mangrove_fence_gate", 300},
    {"mangrove_hanging_sign", 800},
    {"mangrove_log", 300},
    {"mangrove_planks", 300},
    {"mangrove_pressure_plate", 300},
    {"mangrove_propagule", 100},
    {"mangrove_roots", 300},
    {"mangrove_shelf", 300},
    {"mangrove_sign", 200},
    {"mangrove_slab", 150},
    {"mangrove_stairs", 300},
    {"mangrove_trapdoor", 300},
    {"mangrove_wood", 300},
    {"note_block", 300},
    {"oak_boat", 1200},
    {"oak_button", 100},
    {"oak_chest_boat", 1200},
    {"oak_door", 200},
    {"oak_fence", 300},
    {"oak_fence_gate", 300},
    {"oak_hanging_sign", 800},
    {"oak_log", 300},
    {"oak_planks", 300},
    {"oak_pressure_plate", 300},
    {"oak_sapling", 100},
    {"oak_shelf", 300},
    {"oak_sign", 200},
    {"oak_slab", 150},
    {"oak_stairs", 300},
    {"oak_trapdoor", 300},
    {"oak_wood", 300},
    {"orange_banner", 300},
    {"orange_carpet", 67},
    {"orange_cushion", 50},
    {"orange_wool", 100},
    {"orange_wool_slab", 50},
    {"orange_wool_stairs", 100},
    {"pale_oak_boat", 1200},
    {"pale_oak_button", 100},
    {"pale_oak_chest_boat", 1200},
    {"pale_oak_door", 200},
    {"pale_oak_fence", 300},
    {"pale_oak_fence_gate", 300},
    {"pale_oak_hanging_sign", 800},
    {"pale_oak_log", 300},
    {"pale_oak_planks", 300},
    {"pale_oak_pressure_plate", 300},
    {"pale_oak_sapling", 100},
    {"pale_oak_shelf", 300},
    {"pale_oak_sign", 200},
    {"pale_oak_slab", 150},
    {"pale_oak_stairs", 300},
    {"pale_oak_trapdoor", 300},
    {"pale_oak_wood", 300},
    {"pink_banner", 300},
    {"pink_carpet", 67},
    {"pink_cushion", 50},
    {"pink_wool", 100},
    {"pink_wool_slab", 50},
    {"pink_wool_stairs", 100},
    {"poplar_boat", 1200},
    {"poplar_button", 100},
    {"poplar_chest_boat", 1200},
    {"poplar_door", 200},
    {"poplar_fence", 300},
    {"poplar_fence_gate", 300},
    {"poplar_hanging_sign", 800},
    {"poplar_log", 300},
    {"poplar_planks", 300},
    {"poplar_pressure_plate", 300},
    {"poplar_sapling", 100},
    {"poplar_shelf", 300},
    {"poplar_sign", 200},
    {"poplar_slab", 150},
    {"poplar_stairs", 300},
    {"poplar_trapdoor", 300},
    {"poplar_wood", 300},
    {"purple_banner", 300},
    {"purple_carpet", 67},
    {"purple_cushion", 50},
    {"purple_wool", 100},
    {"purple_wool_slab", 50},
    {"purple_wool_stairs", 100},
    {"red_banner", 300},
    {"red_carpet", 67},
    {"red_cushion", 50},
    {"red_wool", 100},
    {"red_wool_slab", 50},
    {"red_wool_stairs", 100},
    {"scaffolding", 50},
    {"short_dry_grass", 100},
    {"smithing_table", 300},
    {"spruce_boat", 1200},
    {"spruce_button", 100},
    {"spruce_chest_boat", 1200},
    {"spruce_door", 200},
    {"spruce_fence", 300},
    {"spruce_fence_gate", 300},
    {"spruce_hanging_sign", 800},
    {"spruce_log", 300},
    {"spruce_planks", 300},
    {"spruce_pressure_plate", 300},
    {"spruce_sapling", 100},
    {"spruce_shelf", 300},
    {"spruce_sign", 200},
    {"spruce_slab", 150},
    {"spruce_stairs", 300},
    {"spruce_trapdoor", 300},
    {"spruce_wood", 300},
    {"stick", 100},
    {"stripped_acacia_log", 300},
    {"stripped_acacia_wood", 300},
    {"stripped_bamboo_block", 300},
    {"stripped_birch_log", 300},
    {"stripped_birch_wood", 300},
    {"stripped_cherry_log", 300},
    {"stripped_cherry_wood", 300},
    {"stripped_dark_oak_log", 300},
    {"stripped_dark_oak_wood", 300},
    {"stripped_jungle_log", 300},
    {"stripped_jungle_wood", 300},
    {"stripped_mangrove_log", 300},
    {"stripped_mangrove_wood", 300},
    {"stripped_oak_log", 300},
    {"stripped_oak_wood", 300},
    {"stripped_pale_oak_log", 300},
    {"stripped_pale_oak_wood", 300},
    {"stripped_poplar_log", 300},
    {"stripped_poplar_wood", 300},
    {"stripped_spruce_log", 300},
    {"stripped_spruce_wood", 300},
    {"tall_dry_grass", 100},
    {"trapped_chest", 300},
    {"white_banner", 300},
    {"white_carpet", 67},
    {"white_cushion", 50},
    {"white_wool", 100},
    {"white_wool_slab", 50},
    {"white_wool_stairs", 100},
    {"wooden_axe", 200},
    {"wooden_hoe", 200},
    {"wooden_pickaxe", 200},
    {"wooden_shovel", 200},
    {"wooden_spear", 200},
    {"wooden_sword", 200},
    {"yellow_banner", 300},
    {"yellow_carpet", 67},
    {"yellow_cushion", 50},
    {"yellow_wool", 100},
    {"yellow_wool_slab", 50},
    {"yellow_wool_stairs", 100},
}};

constexpr std::array<std::int32_t, 2974> kRedstoneConductorStatesTable = {{
    1,     2,     3,     4,     5,     6,     7,     8,     9,     10,    11,    12,    13,    14,    15,    16,
    17,    18,    19,    20,    21,    22,    23,    24,    25,    26,    27,    28,    29,    88,    121,   122,
    123,   124,   125,   126,   127,   128,   129,   130,   131,   132,   133,   134,   135,   136,   137,   138,
    139,   140,   141,   142,   143,   144,   145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
    155,   156,   157,   158,   159,   160,   161,   162,   163,   164,   165,   166,   167,   168,   169,   170,
    171,   172,   173,   174,   175,   176,   177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
    187,   188,   189,   190,   191,   192,   193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
    203,   204,   205,   206,   207,   208,   209,   210,   211,   212,   213,   214,   215,   216,   217,   218,
    219,   220,   221,   222,   223,   224,   225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
    235,   236,   237,   238,   239,   240,   241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
    251,   252,   253,   254,   255,   256,   257,   258,   259,   260,   261,   262,   263,   264,   265,   266,
    659,   660,   662,   663,   664,   665,   666,   667,   668,   669,   670,   671,   672,   673,   674,   675,
    676,   677,   678,   679,   680,   681,   682,   683,   684,   685,   686,   687,   688,   689,   690,   691,
    692,   693,   694,   695,   696,   697,   698,   699,   700,   701,   702,   703,   704,   705,   706,   707,
    708,   709,   710,   711,   712,   713,   714,   715,   716,   717,   718,   719,   720,   721,   722,   723,
    724,   725,   726,   727,   728,   729,   730,   731,   732,   733,   734,   735,   736,   737,   738,   739,
    740,   741,   742,   743,   744,   745,   746,   747,   748,   749,   750,   751,   752,   753,   754,   755,
    756,   757,   758,   759,   760,   761,   762,   763,   764,   765,   766,   767,   768,   769,   770,   771,
    772,   773,   774,   775,   776,   777,   778,   779,   780,   781,   782,   783,   784,   785,   786,   787,
    788,   789,   790,   791,   792,   793,   794,   795,   796,   797,   798,   799,   800,   801,   802,   803,
    804,   805,   806,   807,   808,   809,   810,   811,   812,   813,   814,   815,   816,   817,   818,   819,
    820,   821,   822,   823,   824,   825,   826,   827,   828,   829,   830,   831,   832,   833,   834,   835,
    836,   837,   838,   839,   840,   841,   842,   843,   844,   845,   846,   847,   848,   849,   850,   851,
    852,   853,   854,   855,   856,   857,   858,   859,   860,   861,   862,   863,   864,   865,   866,   867,
    868,   869,   870,   871,   872,   873,   874,   875,   876,   877,   878,   879,   880,   881,   882,   883,
    884,   885,   886,   887,   888,   889,   890,   891,   892,   893,   894,   895,   896,   897,   898,   899,
    900,   901,   902,   903,   904,   905,   906,   907,   908,   909,   910,   911,   912,   913,   914,   915,
    916,   917,   918,   919,   920,   921,   922,   923,   924,   925,   926,   927,   928,   929,   930,   931,
    932,   933,   934,   935,   936,   937,   938,   939,   940,   941,   942,   943,   944,   945,   946,   947,
    948,   949,   950,   951,   952,   953,   954,   955,   956,   957,   958,   959,   960,   961,   962,   963,
    964,   965,   966,   967,   968,   969,   970,   971,   972,   973,   974,   975,   976,   977,   978,   979,
    980,   981,   982,   983,   984,   985,   986,   987,   988,   989,   990,   991,   992,   993,   994,   995,
    996,   997,   998,   999,   1000,  1001,  1002,  1003,  1004,  1005,  1006,  1007,  1008,  1009,  1010,  1011,
    1012,  1013,  1014,  1015,  1016,  1017,  1018,  1019,  1020,  1021,  1022,  1023,  1024,  1025,  1026,  1027,
    1028,  1029,  1030,  1031,  1032,  1033,  1034,  1035,  1036,  1037,  1038,  1039,  1040,  1041,  1042,  1043,
    1044,  1045,  1046,  1047,  1048,  1049,  1050,  1051,  1052,  1053,  1054,  1055,  1056,  1057,  1058,  1059,
    1060,  1061,  1062,  1063,  1064,  1065,  1066,  1067,  1068,  1069,  1070,  1071,  1072,  1073,  1074,  1075,
    1076,  1077,  1078,  1079,  1080,  1081,  1082,  1083,  1084,  1085,  1086,  1087,  1088,  1089,  1090,  1091,
    1092,  1093,  1094,  1095,  1096,  1097,  1098,  1099,  1100,  1101,  1102,  1103,  1104,  1105,  1106,  1107,
    1108,  1109,  1110,  1111,  1112,  1113,  1114,  1115,  1116,  1117,  1118,  1119,  1120,  1121,  1122,  1123,
    1124,  1125,  1126,  1127,  1128,  1129,  1130,  1131,  1132,  1133,  1134,  1135,  1136,  1137,  1138,  1139,
    1140,  1141,  1142,  1143,  1144,  1145,  1146,  1147,  1148,  1149,  1150,  1151,  1152,  1153,  1154,  1155,
    1156,  1157,  1158,  1159,  1160,  1161,  1162,  1163,  1164,  1165,  1166,  1167,  1168,  1169,  1170,  1171,
    1172,  1173,  1174,  1175,  1176,  1177,  1178,  1179,  1180,  1181,  1182,  1183,  1184,  1185,  1186,  1187,
    1188,  1189,  1190,  1191,  1192,  1193,  1194,  1195,  1196,  1197,  1198,  1199,  1200,  1201,  1202,  1203,
    1204,  1205,  1206,  1207,  1208,  1209,  1210,  1211,  1212,  1213,  1214,  1215,  1216,  1217,  1218,  1219,
    1220,  1221,  1222,  1223,  1224,  1225,  1226,  1227,  1228,  1229,  1230,  1231,  1232,  1233,  1234,  1235,
    1236,  1237,  1238,  1239,  1240,  1241,  1242,  1243,  1244,  1245,  1246,  1247,  1248,  1249,  1250,  1251,
    1252,  1253,  1254,  1255,  1256,  1257,  1258,  1259,  1260,  1261,  1262,  1263,  1264,  1265,  1266,  1267,
    1268,  1269,  1270,  1271,  1272,  1273,  1274,  1275,  1276,  1277,  1278,  1279,  1280,  1281,  1282,  1283,
    1284,  1285,  1286,  1287,  1288,  1289,  1290,  1291,  1292,  1293,  1294,  1295,  1296,  1297,  1298,  1299,
    1300,  1301,  1302,  1303,  1304,  1305,  1306,  1307,  1308,  1309,  1310,  1311,  1312,  1313,  1314,  1315,
    1316,  1317,  1318,  1319,  1320,  1321,  1322,  1323,  1324,  1325,  1326,  1327,  1328,  1329,  1330,  1331,
    1332,  1333,  1334,  1335,  1336,  1337,  1338,  1339,  1340,  1341,  1342,  1343,  1344,  1345,  1346,  1347,
    1348,  1349,  1350,  1351,  1352,  1353,  1354,  1355,  1356,  1357,  1358,  1359,  1360,  1361,  1362,  1363,
    1364,  1365,  1366,  1367,  1368,  1369,  1370,  1371,  1372,  1373,  1374,  1375,  1376,  1377,  1378,  1379,
    1380,  1381,  1382,  1383,  1384,  1385,  1386,  1387,  1388,  1389,  1390,  1391,  1392,  1393,  1394,  1395,
    1396,  1397,  1398,  1399,  1400,  1401,  1402,  1403,  1404,  1405,  1406,  1407,  1408,  1409,  1410,  1411,
    1412,  1413,  1414,  1415,  1416,  1417,  1418,  1419,  1420,  1421,  1422,  1423,  1424,  1425,  1426,  1427,
    1428,  1429,  1430,  1431,  1432,  1433,  1434,  1435,  1436,  1437,  1438,  1439,  1440,  1441,  1442,  1443,
    1444,  1445,  1446,  1447,  1448,  1449,  1450,  1451,  1452,  1453,  1454,  1455,  1456,  1457,  1458,  1459,
    1460,  1461,  1462,  1463,  1464,  1465,  1466,  1467,  1468,  1469,  1470,  1471,  1472,  1473,  1474,  1475,
    1476,  1477,  1478,  1479,  1480,  1481,  1482,  1483,  1484,  1485,  1486,  1487,  1488,  1489,  1490,  1491,
    1492,  1493,  1494,  1495,  1496,  1497,  1498,  1499,  1500,  1501,  1502,  1503,  1504,  1505,  1506,  1507,
    1508,  1509,  1510,  1511,  1512,  1513,  1514,  1515,  1516,  1517,  1518,  1519,  1520,  1521,  1522,  1523,
    1524,  1525,  1526,  1527,  1528,  1529,  1530,  1531,  1532,  1533,  1534,  1535,  1536,  1537,  1538,  1539,
    1540,  1541,  1542,  1543,  1544,  1545,  1546,  1547,  1548,  1549,  1550,  1551,  1552,  1553,  1554,  1555,
    1556,  1557,  1558,  1559,  1560,  1561,  1562,  1563,  1564,  1565,  1566,  1567,  1568,  1569,  1570,  1571,
    1572,  1573,  1574,  1575,  1576,  1577,  1578,  1579,  1580,  1581,  1582,  1583,  1584,  1585,  1586,  1587,
    1588,  1589,  1590,  1591,  1592,  1593,  1594,  1595,  1596,  1597,  1598,  1599,  1600,  1601,  1602,  1603,
    1604,  1605,  1606,  1607,  1608,  1609,  1610,  1611,  1612,  1613,  1614,  1615,  1616,  1617,  1618,  1619,
    1620,  1621,  1622,  1623,  1624,  1625,  1626,  1627,  1628,  1629,  1630,  1631,  1632,  1633,  1634,  1635,
    1636,  1637,  1638,  1639,  1640,  1641,  1642,  1643,  1644,  1645,  1646,  1647,  1648,  1649,  1650,  1651,
    1652,  1653,  1654,  1655,  1656,  1657,  1658,  1659,  1660,  1661,  1662,  1663,  1664,  1665,  1666,  1667,
    1668,  1669,  1670,  1671,  1672,  1673,  1674,  1675,  1676,  1677,  1678,  1679,  1680,  1681,  1682,  1683,
    1684,  1685,  1686,  1687,  1688,  1689,  1690,  1691,  1692,  1693,  1694,  1695,  1696,  1697,  1698,  1699,
    1700,  1701,  1702,  1703,  1704,  1705,  1706,  1707,  1708,  1709,  1710,  1711,  1712,  1713,  1714,  1715,
    1716,  1717,  1718,  1719,  1720,  1721,  1722,  1723,  1724,  1725,  1726,  1727,  1728,  1729,  1730,  1731,
    1732,  1733,  1734,  1735,  1736,  1737,  1738,  1739,  1740,  1741,  1742,  1743,  1744,  1745,  1746,  1747,
    1748,  1749,  1750,  1751,  1752,  1753,  1754,  1755,  1756,  1757,  1758,  1759,  1760,  1761,  1762,  1763,
    1764,  1765,  1766,  1767,  1768,  1769,  1770,  1771,  1772,  1773,  1774,  1775,  1776,  1777,  1778,  1779,
    1780,  1781,  1782,  1783,  1784,  1785,  1786,  1787,  1788,  1789,  1790,  1791,  1792,  1793,  1794,  1795,
    1796,  1797,  1798,  1799,  1800,  1801,  1802,  1803,  1804,  1805,  1806,  1807,  1808,  1809,  1810,  1811,
    1812,  1813,  1814,  1815,  1816,  1817,  1818,  1819,  1820,  1821,  1822,  1823,  1824,  1825,  1826,  1827,
    1828,  1829,  1830,  1831,  1832,  1833,  1834,  1835,  1836,  1837,  1838,  1839,  1840,  1841,  1842,  1843,
    1844,  1845,  1846,  1847,  1848,  1849,  1850,  1851,  1852,  1853,  1854,  1855,  1856,  1857,  1858,  1859,
    1860,  1861,  1862,  1863,  1864,  1865,  1866,  1867,  1868,  1869,  1870,  1871,  1872,  1873,  1874,  1875,
    1876,  1877,  1878,  1879,  1880,  1881,  1882,  1883,  1884,  1885,  1886,  1887,  1888,  1889,  1890,  1891,
    1892,  1893,  1894,  1895,  1896,  1897,  1898,  1899,  1900,  1901,  1902,  1903,  1904,  1905,  1906,  1907,
    1908,  1909,  1910,  1911,  1912,  1913,  1914,  1915,  1916,  1917,  1918,  1919,  1920,  1921,  1922,  1923,
    1924,  1925,  1926,  1927,  1928,  1929,  1930,  1931,  1932,  1933,  1934,  1935,  1936,  1937,  1938,  1939,
    1940,  1941,  1942,  1943,  1944,  1945,  1946,  1947,  1948,  1949,  1950,  1951,  1952,  1953,  1954,  1955,
    1956,  1957,  1958,  1959,  1960,  1961,  1962,  1963,  1964,  1965,  1966,  1967,  1968,  1969,  1970,  1971,
    1972,  1973,  1974,  1975,  1976,  1977,  1978,  1979,  1980,  1981,  1982,  1983,  1984,  1985,  1986,  1987,
    1988,  1989,  1990,  1991,  1992,  1993,  1994,  1995,  1996,  1997,  1998,  1999,  2000,  2001,  2002,  2003,
    2004,  2005,  2006,  2007,  2008,  2009,  2010,  2011,  2012,  2013,  2014,  2015,  2016,  2017,  2018,  2019,
    2020,  2021,  2022,  2023,  2024,  2025,  2026,  2027,  2028,  2029,  2409,  2410,  2411,  2412,  2413,  2414,
    2415,  2416,  2417,  2418,  2419,  2420,  2421,  2422,  2423,  2424,  3709,  3710,  3715,  3716,  3721,  3722,
    3727,  3728,  3733,  3734,  3739,  3740,  3745,  3746,  3751,  3752,  3757,  3758,  3763,  3764,  3769,  3770,
    3775,  3776,  3781,  3782,  3787,  3788,  3793,  3794,  3799,  3800,  3830,  3831,  3832,  3835,  3836,  3837,
    3838,  3839,  3840,  3841,  3842,  3843,  3844,  3845,  3846,  3847,  3848,  3849,  3850,  3851,  3852,  3853,
    3854,  3855,  3856,  3857,  3858,  3859,  3860,  3861,  3862,  3863,  3864,  3865,  3866,  3867,  3868,  3869,
    3870,  3871,  3872,  3873,  3874,  3875,  3876,  3877,  3878,  3879,  3880,  3881,  3882,  3883,  3884,  3885,
    3886,  3887,  3888,  3889,  3890,  3891,  3892,  3893,  3894,  3895,  3896,  3897,  3898,  3899,  3900,  3901,
    3902,  3903,  3904,  3905,  3906,  3907,  3908,  3909,  3910,  3911,  3912,  3913,  3914,  3915,  3916,  3917,
    3918,  3919,  3920,  3921,  3922,  3923,  3924,  3925,  3926,  3927,  3928,  3929,  3930,  3931,  3932,  3933,
    3934,  3935,  3936,  3937,  3938,  3939,  3940,  3941,  3942,  3943,  3944,  3945,  3946,  3947,  3948,  3949,
    3950,  3951,  3952,  3953,  3954,  3955,  3956,  3957,  3958,  3959,  3960,  3961,  3962,  3963,  3964,  3965,
    3966,  3967,  3968,  3969,  3970,  3971,  3972,  3973,  3974,  3975,  3976,  3977,  3978,  3979,  3980,  3981,
    3982,  3983,  3984,  3985,  3986,  3987,  3988,  3989,  3990,  3991,  3992,  3993,  3994,  3995,  3996,  3997,
    3998,  3999,  4000,  4001,  4002,  4003,  4004,  4005,  4006,  4007,  4008,  4009,  4010,  4011,  4012,  4013,
    4014,  4015,  4016,  4017,  4018,  4019,  4020,  4021,  4022,  4023,  4024,  4025,  4026,  4027,  4028,  4029,
    4030,  4031,  4032,  4033,  4034,  4035,  4036,  4037,  4038,  4039,  4040,  4041,  4042,  4043,  4044,  4045,
    4046,  4047,  4048,  4049,  4050,  4051,  4052,  4053,  4054,  4055,  4056,  4057,  4058,  4059,  4060,  4061,
    4062,  4063,  4064,  4065,  4066,  4067,  4068,  4069,  4070,  4071,  4072,  4073,  4074,  4075,  4076,  4077,
    4078,  4079,  4080,  4081,  4082,  4083,  4084,  4085,  4086,  4087,  4088,  4089,  4090,  4091,  4924,  4925,
    5444,  5445,  5446,  5447,  5448,  5449,  5450,  5451,  5452,  5453,  5454,  5455,  5456,  5457,  5458,  5459,
    5460,  5461,  5462,  6863,  6864,  6865,  6866,  6883,  6884,  6885,  6886,  6887,  6888,  6889,  6890,  8551,
    8552,  8553,  8554,  8598,  8599,  8604,  8605,  9027,  9044,  9045,  9046,  9047,  9080,  9081,  9082,  9083,
    9084,  9085,  9086,  9087,  9088,  9102,  9103,  9104,  9105,  9106,  9107,  9108,  9109,  9901,  9902,  9903,
    9904,  9905,  9906,  9907,  9908,  9909,  9910,  9911,  9912,  9913,  9914,  9915,  9916,  9917,  9918,  9919,
    9920,  9921,  9922,  9923,  9924,  9925,  9926,  9927,  9928,  9929,  9930,  9931,  9932,  9933,  9934,  9935,
    9936,  9937,  9938,  9939,  9940,  9941,  9942,  9943,  9944,  9945,  9946,  9947,  9948,  9949,  9950,  9951,
    9952,  9953,  9954,  9955,  9956,  9957,  9958,  9959,  9960,  9961,  9962,  9963,  9964,  9965,  9966,  9967,
    9968,  9969,  9970,  9971,  9972,  9973,  9974,  9975,  9976,  9977,  9978,  9979,  9980,  9981,  9982,  9983,
    9984,  9985,  9986,  9987,  9988,  9989,  9990,  9991,  9992,  9993,  9994,  9995,  9996,  9997,  9998,  9999,
    10000, 10001, 10002, 10003, 10004, 10005, 10006, 10007, 10008, 10009, 10010, 10011, 10012, 10013, 10014, 10015,
    10016, 10017, 10018, 10019, 10020, 10021, 10022, 10023, 10024, 10025, 10026, 10027, 10028, 10029, 10030, 10031,
    10032, 10033, 10034, 10035, 10036, 10037, 10038, 10039, 10040, 10041, 10042, 10043, 10044, 10045, 10046, 10047,
    10048, 10049, 10050, 10051, 10052, 10053, 10054, 10055, 10056, 10057, 10058, 10059, 10060, 10061, 10062, 10063,
    10064, 10065, 10066, 10067, 10068, 10069, 10070, 10071, 10072, 10073, 10074, 10075, 10076, 10077, 10078, 10079,
    10080, 10081, 10082, 10083, 10084, 10085, 10086, 10087, 10088, 10089, 10090, 10091, 10092, 10093, 10094, 10095,
    10096, 10097, 10098, 10099, 10100, 10101, 10102, 10103, 10104, 10479, 10480, 11065, 11066, 11068, 11069, 11154,
    11155, 11480, 11481, 11624, 11626, 11627, 11728, 11729, 11882, 12123, 12124, 12125, 12126, 12127, 12128, 12129,
    12130, 12131, 12132, 12133, 12134, 13492, 13503, 13504, 13505, 13506, 13507, 13612, 13613, 13614, 13615, 13616,
    13617, 13618, 13619, 13620, 13621, 13622, 13623, 13624, 13625, 13626, 13627, 13628, 13629, 13630, 13631, 13632,
    13633, 13634, 13635, 13636, 13637, 13638, 13639, 14792, 14793, 14794, 14891, 14892, 14893, 15138, 15139, 15144,
    15145, 15150, 15151, 15153, 15154, 15155, 15172, 15173, 15174, 15175, 15180, 15181, 15586, 15919, 15920, 15921,
    16006, 16007, 16012, 16013, 16018, 16019, 16024, 16025, 16030, 16031, 16036, 16037, 16042, 16043, 16048, 16049,
    16054, 16055, 16060, 16061, 16066, 16067, 16072, 16073, 16078, 16079, 16084, 16085, 16090, 16091, 16096, 16097,
    16102, 16103, 16108, 16109, 16114, 16115, 16120, 16121, 16126, 16127, 16132, 16133, 16138, 16139, 16144, 16145,
    16146, 16151, 16152, 16153, 16154, 16155, 17512, 17517, 17518, 17519, 17520, 17521, 17602, 17623, 17624, 17625,
    17626, 17627, 17628, 17629, 17630, 17631, 17632, 17633, 17634, 17635, 17636, 17637, 17638, 17639, 17640, 17641,
    17642, 17643, 17644, 17645, 17646, 17655, 17656, 17657, 17658, 17659, 17660, 17674, 17675, 17676, 17677, 17678,
    17679, 17680, 17681, 17682, 17683, 17684, 17685, 17686, 17687, 17688, 17689, 17690, 17691, 17692, 17693, 17694,
    17695, 17696, 17697, 17698, 17699, 17700, 17701, 17702, 17703, 17704, 17705, 17706, 17707, 17708, 17709, 17710,
    17711, 17712, 17713, 17714, 17715, 17716, 17717, 17718, 17719, 17720, 17721, 17722, 17723, 17724, 17725, 17726,
    17727, 17728, 17729, 17730, 17731, 17732, 17733, 17734, 17735, 17736, 17737, 17738, 17739, 17740, 17741, 17742,
    17743, 17744, 17745, 17746, 17747, 17748, 17749, 17750, 17751, 17752, 17753, 17754, 17755, 17756, 17757, 17758,
    17759, 17760, 17761, 17762, 17763, 17764, 17765, 17766, 17767, 17768, 17769, 17770, 17771, 17772, 17773, 17774,
    17775, 17776, 17777, 17778, 17779, 17780, 17781, 17782, 17783, 17784, 17785, 17786, 17787, 17788, 17789, 17790,
    17791, 17792, 17793, 17794, 17795, 17796, 17797, 17798, 17799, 17800, 17801, 17802, 17803, 17804, 17805, 17806,
    17807, 17808, 17809, 17810, 17811, 17812, 17813, 17814, 17815, 17816, 17817, 17818, 17819, 17820, 17821, 17822,
    17823, 17824, 17825, 17826, 17827, 17828, 17829, 17830, 17831, 17832, 17833, 17834, 17835, 17836, 17837, 17838,
    17839, 17840, 17841, 17842, 17843, 17844, 17845, 17846, 17847, 17848, 17849, 17850, 17851, 17852, 17853, 17854,
    17855, 19140, 19141, 19146, 19147, 19152, 19153, 19158, 19159, 19164, 19165, 19170, 19171, 19176, 19177, 19182,
    19183, 19188, 19189, 19194, 19195, 19200, 19201, 19206, 19207, 19212, 19213, 19218, 19219, 19224, 19225, 19230,
    19231, 19232, 19233, 19234, 19235, 19236, 19237, 19238, 19239, 19240, 19241, 19242, 19243, 19244, 19245, 19246,
    19247, 19275, 19323, 19324, 19325, 19326, 19327, 19328, 19329, 19330, 19331, 19332, 19461, 20606, 20607, 20612,
    20613, 20618, 20619, 20624, 20625, 20630, 20631, 20636, 20637, 20642, 20643, 20648, 20649, 20654, 20655, 20660,
    20661, 20666, 20667, 20672, 20673, 20678, 20679, 24924, 24925, 24926, 24927, 24928, 24929, 24930, 24931, 24932,
    24933, 24934, 24935, 24936, 24937, 24938, 24939, 24940, 24941, 24942, 24943, 24944, 24945, 24946, 24947, 24948,
    24949, 24950, 24951, 24952, 24953, 24954, 24955, 24956, 24957, 24986, 25131, 25132, 25133, 25134, 25135, 25136,
    25137, 25138, 25139, 25140, 25141, 25142, 25143, 25145, 25148, 25149, 25150, 25151, 25152, 25153, 25154, 25155,
    25156, 25157, 25158, 25159, 25160, 25162, 25218, 25219, 25224, 25225, 25230, 25231, 25908, 25909, 25910, 25911,
    25912, 25913, 25914, 25915, 25916, 25917, 25918, 25919, 25920, 25921, 25922, 25923, 25924, 25925, 25926, 25927,
    25928, 25938, 25939, 25940, 25941, 25942, 25943, 25944, 25945, 25946, 25947, 25948, 25949, 25950, 25951, 25952,
    25953, 25954, 25955, 25956, 25957, 25958, 25959, 25960, 25961, 25962, 25963, 25964, 25965, 25966, 25967, 25968,
    25969, 25970, 25971, 25972, 25973, 25974, 25975, 25976, 25977, 25978, 25979, 25980, 25981, 25982, 25983, 25984,
    25985, 25986, 25987, 25988, 25989, 25990, 25991, 25992, 25993, 25994, 25995, 25996, 25997, 25998, 25999, 26000,
    26001, 26003, 26004, 26005, 26006, 26007, 26008, 26009, 26010, 26011, 26016, 26017, 26426, 26427, 26428, 26429,
    26430, 26431, 26436, 26437, 26842, 26927, 26928, 27279, 27280, 27281, 27588, 27601, 27650, 27655, 27656, 28061,
    28066, 28067, 28472, 28473, 28478, 28479, 28884, 28885, 28886, 28887, 28888, 28889, 28890, 28895, 28896, 29301,
    29306, 29307, 29712, 29717, 29718, 30123, 30124, 30129, 30130, 30535, 30540, 30541, 30946, 30951, 30952, 31357,
    31358, 31359, 31360, 31361, 31366, 31367, 31772, 31777, 31778, 32183, 32188, 32189, 33076, 33205, 33206, 33215,
    33216, 33217, 33218, 33219, 33220, 33221, 33222, 33223, 33224, 33225, 33226, 33227, 33228, 33229, 33230, 33231,
    33232, 33233, 33234, 33235, 33236, 33237, 33238, 33239, 33240, 33241, 33886, 33887, 33892, 33893, 33898, 33899,
    33904, 33905, 33910, 33911, 33916, 33917, 33922, 33923, 33928, 33929, 35642, 35829, 35888, 35889, 35890, 35891,
    35892, 35893, 35978, 35979, 36304, 36389, 36390, 36715, 36800, 36801, 37126, 37211, 37212, 37537, 37538, 37539,
    37540, 37541, 37542, 37543, 37544, 37545, 37546, 37549, 37550, 37551, 37552, 37553, 37554, 37555, 37556, 37557,
    37559, 37576, 37577, 37578, 37579, 37580, 37581, 37582, 37583, 37584, 37585, 37586, 37587, 37588, 37589, 37590,
    37591, 37592, 37593, 37594, 37595, 37596, 37597, 37598, 37599, 37600, 37601, 37602, 37603, 37604, 37605, 37606,
    37607, 37608, 37609, 37610, 37611, 37612, 37613, 37614, 37615, 37616, 37617, 37618, 37619, 37620, 37621, 37622,
    37623, 37624, 37625, 37626, 37627, 37628, 37629, 37630, 37631, 37632, 37633, 37634, 37635, 37636, 37637, 37638,
    37639, 37640, 37641, 37642, 37643, 37644, 37645, 37646, 37647, 37648, 37649, 37650, 37651, 37652, 37653, 37654,
    37655, 37656, 37657, 37658, 37659, 37660, 37661, 37662, 37663, 37664, 37665, 37666, 37667, 37670,
}};

constexpr std::array<std::pair<std::int32_t, std::string_view>, 7290> kPushReactionsTable = {{
    {30, "DESTROY"},      {31, "DESTROY"},      {32, "DESTROY"},      {33, "DESTROY"},      {34, "DESTROY"},
    {35, "DESTROY"},      {36, "DESTROY"},      {37, "DESTROY"},      {38, "DESTROY"},      {39, "DESTROY"},
    {40, "DESTROY"},      {41, "DESTROY"},      {42, "DESTROY"},      {43, "DESTROY"},      {44, "DESTROY"},
    {45, "DESTROY"},      {46, "DESTROY"},      {47, "DESTROY"},      {48, "DESTROY"},      {49, "DESTROY"},
    {50, "DESTROY"},      {51, "DESTROY"},      {52, "DESTROY"},      {53, "DESTROY"},      {54, "DESTROY"},
    {55, "DESTROY"},      {56, "DESTROY"},      {57, "DESTROY"},      {58, "DESTROY"},      {59, "DESTROY"},
    {60, "DESTROY"},      {61, "DESTROY"},      {62, "DESTROY"},      {63, "DESTROY"},      {64, "DESTROY"},
    {65, "DESTROY"},      {66, "DESTROY"},      {67, "DESTROY"},      {68, "DESTROY"},      {69, "DESTROY"},
    {70, "DESTROY"},      {71, "DESTROY"},      {72, "DESTROY"},      {73, "DESTROY"},      {74, "DESTROY"},
    {75, "DESTROY"},      {76, "DESTROY"},      {77, "DESTROY"},      {78, "DESTROY"},      {79, "DESTROY"},
    {80, "DESTROY"},      {81, "DESTROY"},      {82, "DESTROY"},      {83, "DESTROY"},      {84, "DESTROY"},
    {85, "DESTROY"},      {86, "DESTROY"},      {87, "DESTROY"},      {89, "DESTROY"},      {90, "DESTROY"},
    {91, "DESTROY"},      {92, "DESTROY"},      {93, "DESTROY"},      {94, "DESTROY"},      {95, "DESTROY"},
    {96, "DESTROY"},      {97, "DESTROY"},      {98, "DESTROY"},      {99, "DESTROY"},      {100, "DESTROY"},
    {101, "DESTROY"},     {102, "DESTROY"},     {103, "DESTROY"},     {104, "DESTROY"},     {105, "DESTROY"},
    {106, "DESTROY"},     {107, "DESTROY"},     {108, "DESTROY"},     {109, "DESTROY"},     {110, "DESTROY"},
    {111, "DESTROY"},     {112, "DESTROY"},     {113, "DESTROY"},     {114, "DESTROY"},     {115, "DESTROY"},
    {116, "DESTROY"},     {117, "DESTROY"},     {118, "DESTROY"},     {119, "DESTROY"},     {120, "DESTROY"},
    {122, "DESTROY"},     {123, "DESTROY"},     {124, "DESTROY"},     {125, "DESTROY"},     {128, "DESTROY"},
    {129, "DESTROY"},     {130, "DESTROY"},     {131, "DESTROY"},     {267, "DESTROY"},     {268, "DESTROY"},
    {269, "DESTROY"},     {270, "DESTROY"},     {271, "DESTROY"},     {272, "DESTROY"},     {273, "DESTROY"},
    {274, "DESTROY"},     {275, "DESTROY"},     {276, "DESTROY"},     {277, "DESTROY"},     {278, "DESTROY"},
    {279, "DESTROY"},     {280, "DESTROY"},     {281, "DESTROY"},     {282, "DESTROY"},     {283, "DESTROY"},
    {284, "DESTROY"},     {285, "DESTROY"},     {286, "DESTROY"},     {287, "DESTROY"},     {288, "DESTROY"},
    {289, "DESTROY"},     {290, "DESTROY"},     {291, "DESTROY"},     {292, "DESTROY"},     {293, "DESTROY"},
    {294, "DESTROY"},     {295, "DESTROY"},     {296, "DESTROY"},     {297, "DESTROY"},     {298, "DESTROY"},
    {299, "DESTROY"},     {300, "DESTROY"},     {301, "DESTROY"},     {302, "DESTROY"},     {303, "DESTROY"},
    {304, "DESTROY"},     {305, "DESTROY"},     {306, "DESTROY"},     {307, "DESTROY"},     {308, "DESTROY"},
    {309, "DESTROY"},     {310, "DESTROY"},     {311, "DESTROY"},     {312, "DESTROY"},     {313, "DESTROY"},
    {314, "DESTROY"},     {315, "DESTROY"},     {316, "DESTROY"},     {317, "DESTROY"},     {318, "DESTROY"},
    {319, "DESTROY"},     {320, "DESTROY"},     {321, "DESTROY"},     {322, "DESTROY"},     {323, "DESTROY"},
    {324, "DESTROY"},     {325, "DESTROY"},     {326, "DESTROY"},     {327, "DESTROY"},     {328, "DESTROY"},
    {329, "DESTROY"},     {330, "DESTROY"},     {331, "DESTROY"},     {332, "DESTROY"},     {333, "DESTROY"},
    {334, "DESTROY"},     {335, "DESTROY"},     {336, "DESTROY"},     {337, "DESTROY"},     {338, "DESTROY"},
    {339, "DESTROY"},     {340, "DESTROY"},     {341, "DESTROY"},     {342, "DESTROY"},     {343, "DESTROY"},
    {344, "DESTROY"},     {345, "DESTROY"},     {346, "DESTROY"},     {347, "DESTROY"},     {348, "DESTROY"},
    {349, "DESTROY"},     {350, "DESTROY"},     {351, "DESTROY"},     {352, "DESTROY"},     {353, "DESTROY"},
    {354, "DESTROY"},     {355, "DESTROY"},     {356, "DESTROY"},     {357, "DESTROY"},     {358, "DESTROY"},
    {359, "DESTROY"},     {360, "DESTROY"},     {361, "DESTROY"},     {362, "DESTROY"},     {363, "DESTROY"},
    {364, "DESTROY"},     {365, "DESTROY"},     {366, "DESTROY"},     {367, "DESTROY"},     {368, "DESTROY"},
    {369, "DESTROY"},     {370, "DESTROY"},     {371, "DESTROY"},     {372, "DESTROY"},     {373, "DESTROY"},
    {374, "DESTROY"},     {375, "DESTROY"},     {376, "DESTROY"},     {377, "DESTROY"},     {378, "DESTROY"},
    {379, "DESTROY"},     {380, "DESTROY"},     {381, "DESTROY"},     {382, "DESTROY"},     {383, "DESTROY"},
    {384, "DESTROY"},     {385, "DESTROY"},     {386, "DESTROY"},     {387, "DESTROY"},     {388, "DESTROY"},
    {389, "DESTROY"},     {390, "DESTROY"},     {391, "DESTROY"},     {392, "DESTROY"},     {393, "DESTROY"},
    {394, "DESTROY"},     {395, "DESTROY"},     {396, "DESTROY"},     {397, "DESTROY"},     {398, "DESTROY"},
    {399, "DESTROY"},     {400, "DESTROY"},     {401, "DESTROY"},     {402, "DESTROY"},     {403, "DESTROY"},
    {404, "DESTROY"},     {405, "DESTROY"},     {406, "DESTROY"},     {407, "DESTROY"},     {408, "DESTROY"},
    {409, "DESTROY"},     {410, "DESTROY"},     {411, "DESTROY"},     {412, "DESTROY"},     {413, "DESTROY"},
    {414, "DESTROY"},     {415, "DESTROY"},     {416, "DESTROY"},     {417, "DESTROY"},     {418, "DESTROY"},
    {419, "DESTROY"},     {420, "DESTROY"},     {421, "DESTROY"},     {422, "DESTROY"},     {423, "DESTROY"},
    {424, "DESTROY"},     {425, "DESTROY"},     {426, "DESTROY"},     {427, "DESTROY"},     {428, "DESTROY"},
    {429, "DESTROY"},     {430, "DESTROY"},     {431, "DESTROY"},     {432, "DESTROY"},     {433, "DESTROY"},
    {434, "DESTROY"},     {435, "DESTROY"},     {436, "DESTROY"},     {437, "DESTROY"},     {438, "DESTROY"},
    {439, "DESTROY"},     {440, "DESTROY"},     {441, "DESTROY"},     {442, "DESTROY"},     {443, "DESTROY"},
    {444, "DESTROY"},     {445, "DESTROY"},     {446, "DESTROY"},     {447, "DESTROY"},     {448, "DESTROY"},
    {449, "DESTROY"},     {450, "DESTROY"},     {451, "DESTROY"},     {452, "DESTROY"},     {453, "DESTROY"},
    {454, "DESTROY"},     {455, "DESTROY"},     {456, "DESTROY"},     {457, "DESTROY"},     {458, "DESTROY"},
    {459, "DESTROY"},     {460, "DESTROY"},     {461, "DESTROY"},     {462, "DESTROY"},     {463, "DESTROY"},
    {464, "DESTROY"},     {465, "DESTROY"},     {466, "DESTROY"},     {467, "DESTROY"},     {468, "DESTROY"},
    {469, "DESTROY"},     {470, "DESTROY"},     {471, "DESTROY"},     {472, "DESTROY"},     {473, "DESTROY"},
    {474, "DESTROY"},     {475, "DESTROY"},     {476, "DESTROY"},     {477, "DESTROY"},     {478, "DESTROY"},
    {479, "DESTROY"},     {480, "DESTROY"},     {481, "DESTROY"},     {482, "DESTROY"},     {483, "DESTROY"},
    {484, "DESTROY"},     {485, "DESTROY"},     {486, "DESTROY"},     {487, "DESTROY"},     {488, "DESTROY"},
    {489, "DESTROY"},     {490, "DESTROY"},     {491, "DESTROY"},     {492, "DESTROY"},     {493, "DESTROY"},
    {494, "DESTROY"},     {495, "DESTROY"},     {496, "DESTROY"},     {497, "DESTROY"},     {498, "DESTROY"},
    {499, "DESTROY"},     {500, "DESTROY"},     {501, "DESTROY"},     {502, "DESTROY"},     {503, "DESTROY"},
    {504, "DESTROY"},     {505, "DESTROY"},     {506, "DESTROY"},     {507, "DESTROY"},     {508, "DESTROY"},
    {509, "DESTROY"},     {510, "DESTROY"},     {511, "DESTROY"},     {512, "DESTROY"},     {513, "DESTROY"},
    {514, "DESTROY"},     {515, "DESTROY"},     {516, "DESTROY"},     {517, "DESTROY"},     {518, "DESTROY"},
    {519, "DESTROY"},     {520, "DESTROY"},     {521, "DESTROY"},     {522, "DESTROY"},     {523, "DESTROY"},
    {524, "DESTROY"},     {525, "DESTROY"},     {526, "DESTROY"},     {527, "DESTROY"},     {528, "DESTROY"},
    {529, "DESTROY"},     {530, "DESTROY"},     {531, "DESTROY"},     {532, "DESTROY"},     {533, "DESTROY"},
    {534, "DESTROY"},     {535, "DESTROY"},     {536, "DESTROY"},     {537, "DESTROY"},     {538, "DESTROY"},
    {539, "DESTROY"},     {540, "DESTROY"},     {541, "DESTROY"},     {542, "DESTROY"},     {543, "DESTROY"},
    {544, "DESTROY"},     {545, "DESTROY"},     {546, "DESTROY"},     {547, "DESTROY"},     {548, "DESTROY"},
    {549, "DESTROY"},     {550, "DESTROY"},     {551, "DESTROY"},     {552, "DESTROY"},     {553, "DESTROY"},
    {554, "DESTROY"},     {555, "DESTROY"},     {556, "DESTROY"},     {557, "DESTROY"},     {558, "DESTROY"},
    {559, "DESTROY"},     {560, "DESTROY"},     {561, "DESTROY"},     {562, "DESTROY"},     {563, "DESTROY"},
    {564, "DESTROY"},     {565, "DESTROY"},     {566, "DESTROY"},     {567, "DESTROY"},     {568, "DESTROY"},
    {569, "DESTROY"},     {570, "DESTROY"},     {571, "DESTROY"},     {572, "DESTROY"},     {573, "DESTROY"},
    {574, "DESTROY"},     {575, "DESTROY"},     {576, "DESTROY"},     {577, "DESTROY"},     {578, "DESTROY"},
    {579, "DESTROY"},     {580, "DESTROY"},     {581, "DESTROY"},     {582, "DESTROY"},     {583, "DESTROY"},
    {584, "DESTROY"},     {585, "DESTROY"},     {586, "DESTROY"},     {587, "DESTROY"},     {588, "DESTROY"},
    {589, "DESTROY"},     {590, "DESTROY"},     {591, "DESTROY"},     {592, "DESTROY"},     {593, "DESTROY"},
    {594, "DESTROY"},     {595, "DESTROY"},     {596, "DESTROY"},     {597, "DESTROY"},     {598, "DESTROY"},
    {599, "DESTROY"},     {600, "DESTROY"},     {601, "DESTROY"},     {602, "DESTROY"},     {603, "DESTROY"},
    {604, "DESTROY"},     {605, "DESTROY"},     {606, "DESTROY"},     {607, "DESTROY"},     {608, "DESTROY"},
    {609, "DESTROY"},     {610, "DESTROY"},     {611, "DESTROY"},     {612, "DESTROY"},     {613, "DESTROY"},
    {614, "DESTROY"},     {615, "DESTROY"},     {616, "DESTROY"},     {617, "DESTROY"},     {618, "DESTROY"},
    {619, "DESTROY"},     {620, "DESTROY"},     {621, "DESTROY"},     {622, "DESTROY"},     {623, "DESTROY"},
    {624, "DESTROY"},     {625, "DESTROY"},     {626, "DESTROY"},     {627, "DESTROY"},     {628, "DESTROY"},
    {629, "DESTROY"},     {630, "DESTROY"},     {631, "DESTROY"},     {632, "DESTROY"},     {633, "DESTROY"},
    {634, "DESTROY"},     {635, "DESTROY"},     {636, "DESTROY"},     {637, "DESTROY"},     {638, "DESTROY"},
    {639, "DESTROY"},     {640, "DESTROY"},     {641, "DESTROY"},     {642, "DESTROY"},     {643, "DESTROY"},
    {644, "DESTROY"},     {645, "DESTROY"},     {646, "DESTROY"},     {647, "DESTROY"},     {648, "DESTROY"},
    {649, "DESTROY"},     {650, "DESTROY"},     {651, "DESTROY"},     {652, "DESTROY"},     {653, "DESTROY"},
    {654, "DESTROY"},     {655, "DESTROY"},     {656, "DESTROY"},     {657, "DESTROY"},     {658, "DESTROY"},
    {2030, "DESTROY"},    {2031, "DESTROY"},    {2032, "DESTROY"},    {2033, "DESTROY"},    {2034, "DESTROY"},
    {2035, "DESTROY"},    {2036, "DESTROY"},    {2037, "DESTROY"},    {2038, "DESTROY"},    {2039, "DESTROY"},
    {2040, "DESTROY"},    {2041, "DESTROY"},    {2042, "DESTROY"},    {2043, "DESTROY"},    {2044, "DESTROY"},
    {2045, "DESTROY"},    {2046, "DESTROY"},    {2047, "DESTROY"},    {2048, "DESTROY"},    {2049, "DESTROY"},
    {2050, "DESTROY"},    {2051, "DESTROY"},    {2052, "DESTROY"},    {2053, "DESTROY"},    {2054, "DESTROY"},
    {2055, "DESTROY"},    {2056, "DESTROY"},    {2057, "DESTROY"},    {2058, "DESTROY"},    {2059, "DESTROY"},
    {2060, "DESTROY"},    {2061, "DESTROY"},    {2062, "DESTROY"},    {2063, "DESTROY"},    {2064, "DESTROY"},
    {2065, "DESTROY"},    {2066, "DESTROY"},    {2067, "DESTROY"},    {2068, "DESTROY"},    {2069, "DESTROY"},
    {2070, "DESTROY"},    {2071, "DESTROY"},    {2072, "DESTROY"},    {2073, "DESTROY"},    {2074, "DESTROY"},
    {2075, "DESTROY"},    {2076, "DESTROY"},    {2077, "DESTROY"},    {2078, "DESTROY"},    {2079, "DESTROY"},
    {2080, "DESTROY"},    {2081, "DESTROY"},    {2082, "DESTROY"},    {2083, "DESTROY"},    {2084, "DESTROY"},
    {2085, "DESTROY"},    {2086, "DESTROY"},    {2087, "DESTROY"},    {2088, "DESTROY"},    {2089, "DESTROY"},
    {2090, "DESTROY"},    {2091, "DESTROY"},    {2092, "DESTROY"},    {2093, "DESTROY"},    {2094, "DESTROY"},
    {2095, "DESTROY"},    {2096, "DESTROY"},    {2097, "DESTROY"},    {2098, "DESTROY"},    {2099, "DESTROY"},
    {2100, "DESTROY"},    {2101, "DESTROY"},    {2102, "DESTROY"},    {2103, "DESTROY"},    {2104, "DESTROY"},
    {2105, "DESTROY"},    {2106, "DESTROY"},    {2107, "DESTROY"},    {2108, "DESTROY"},    {2109, "DESTROY"},
    {2110, "DESTROY"},    {2111, "DESTROY"},    {2112, "DESTROY"},    {2113, "DESTROY"},    {2114, "DESTROY"},
    {2115, "DESTROY"},    {2116, "DESTROY"},    {2117, "DESTROY"},    {2118, "DESTROY"},    {2119, "DESTROY"},
    {2120, "DESTROY"},    {2121, "DESTROY"},    {2122, "DESTROY"},    {2123, "DESTROY"},    {2124, "DESTROY"},
    {2125, "DESTROY"},    {2126, "DESTROY"},    {2127, "DESTROY"},    {2128, "DESTROY"},    {2129, "DESTROY"},
    {2130, "DESTROY"},    {2131, "DESTROY"},    {2132, "DESTROY"},    {2133, "DESTROY"},    {2134, "DESTROY"},
    {2135, "DESTROY"},    {2136, "DESTROY"},    {2137, "DESTROY"},    {2138, "DESTROY"},    {2139, "DESTROY"},
    {2140, "DESTROY"},    {2141, "DESTROY"},    {2142, "DESTROY"},    {2143, "DESTROY"},    {2144, "DESTROY"},
    {2145, "DESTROY"},    {2146, "DESTROY"},    {2147, "DESTROY"},    {2148, "DESTROY"},    {2149, "DESTROY"},
    {2150, "DESTROY"},    {2151, "DESTROY"},    {2152, "DESTROY"},    {2153, "DESTROY"},    {2154, "DESTROY"},
    {2155, "DESTROY"},    {2156, "DESTROY"},    {2157, "DESTROY"},    {2158, "DESTROY"},    {2159, "DESTROY"},
    {2160, "DESTROY"},    {2161, "DESTROY"},    {2162, "DESTROY"},    {2163, "DESTROY"},    {2164, "DESTROY"},
    {2165, "DESTROY"},    {2166, "DESTROY"},    {2167, "DESTROY"},    {2168, "DESTROY"},    {2169, "DESTROY"},
    {2170, "DESTROY"},    {2171, "DESTROY"},    {2172, "DESTROY"},    {2173, "DESTROY"},    {2174, "DESTROY"},
    {2175, "DESTROY"},    {2176, "DESTROY"},    {2177, "DESTROY"},    {2178, "DESTROY"},    {2179, "DESTROY"},
    {2180, "DESTROY"},    {2181, "DESTROY"},    {2182, "DESTROY"},    {2183, "DESTROY"},    {2184, "DESTROY"},
    {2185, "DESTROY"},    {2186, "DESTROY"},    {2187, "DESTROY"},    {2188, "DESTROY"},    {2189, "DESTROY"},
    {2190, "DESTROY"},    {2191, "DESTROY"},    {2192, "DESTROY"},    {2193, "DESTROY"},    {2194, "DESTROY"},
    {2195, "DESTROY"},    {2196, "DESTROY"},    {2197, "DESTROY"},    {2198, "DESTROY"},    {2199, "DESTROY"},
    {2200, "DESTROY"},    {2201, "DESTROY"},    {2202, "DESTROY"},    {2203, "DESTROY"},    {2204, "DESTROY"},
    {2205, "DESTROY"},    {2206, "DESTROY"},    {2207, "DESTROY"},    {2208, "DESTROY"},    {2209, "DESTROY"},
    {2210, "DESTROY"},    {2211, "DESTROY"},    {2212, "DESTROY"},    {2213, "DESTROY"},    {2214, "DESTROY"},
    {2215, "DESTROY"},    {2216, "DESTROY"},    {2217, "DESTROY"},    {2218, "DESTROY"},    {2219, "DESTROY"},
    {2220, "DESTROY"},    {2221, "DESTROY"},    {2222, "DESTROY"},    {2223, "DESTROY"},    {2224, "DESTROY"},
    {2225, "DESTROY"},    {2226, "DESTROY"},    {2227, "DESTROY"},    {2228, "DESTROY"},    {2229, "DESTROY"},
    {2230, "DESTROY"},    {2231, "DESTROY"},    {2232, "DESTROY"},    {2233, "DESTROY"},    {2234, "DESTROY"},
    {2235, "DESTROY"},    {2236, "DESTROY"},    {2237, "DESTROY"},    {2238, "DESTROY"},    {2239, "DESTROY"},
    {2240, "DESTROY"},    {2241, "DESTROY"},    {2242, "DESTROY"},    {2243, "DESTROY"},    {2244, "DESTROY"},
    {2245, "DESTROY"},    {2246, "DESTROY"},    {2247, "DESTROY"},    {2248, "DESTROY"},    {2249, "DESTROY"},
    {2250, "DESTROY"},    {2251, "DESTROY"},    {2252, "DESTROY"},    {2253, "DESTROY"},    {2254, "DESTROY"},
    {2255, "DESTROY"},    {2256, "DESTROY"},    {2257, "DESTROY"},    {2258, "DESTROY"},    {2259, "DESTROY"},
    {2260, "DESTROY"},    {2261, "DESTROY"},    {2262, "DESTROY"},    {2263, "DESTROY"},    {2264, "DESTROY"},
    {2265, "DESTROY"},    {2266, "DESTROY"},    {2267, "DESTROY"},    {2268, "DESTROY"},    {2269, "DESTROY"},
    {2270, "DESTROY"},    {2271, "DESTROY"},    {2272, "DESTROY"},    {2273, "DESTROY"},    {2274, "DESTROY"},
    {2275, "DESTROY"},    {2276, "DESTROY"},    {2277, "DESTROY"},    {2278, "DESTROY"},    {2279, "DESTROY"},
    {2280, "DESTROY"},    {2281, "DESTROY"},    {2282, "DESTROY"},    {2283, "DESTROY"},    {2284, "DESTROY"},
    {2285, "DESTROY"},    {2286, "DESTROY"},    {2287, "DESTROY"},    {2288, "DESTROY"},    {2289, "DESTROY"},
    {2290, "DESTROY"},    {2291, "DESTROY"},    {2292, "DESTROY"},    {2293, "DESTROY"},    {2294, "DESTROY"},
    {2295, "DESTROY"},    {2296, "DESTROY"},    {2297, "DESTROY"},    {2298, "DESTROY"},    {2299, "DESTROY"},
    {2300, "DESTROY"},    {2301, "DESTROY"},    {2350, "BLOCK"},      {2351, "BLOCK"},      {2352, "BLOCK"},
    {2353, "BLOCK"},      {2354, "BLOCK"},      {2355, "BLOCK"},      {2356, "BLOCK"},      {2357, "BLOCK"},
    {2358, "BLOCK"},      {2359, "BLOCK"},      {2360, "BLOCK"},      {2361, "BLOCK"},      {2362, "DESTROY"},
    {2363, "DESTROY"},    {2364, "DESTROY"},    {2365, "DESTROY"},    {2366, "DESTROY"},    {2367, "DESTROY"},
    {2368, "DESTROY"},    {2369, "DESTROY"},    {2370, "DESTROY"},    {2371, "DESTROY"},    {2372, "DESTROY"},
    {2373, "BLOCK"},      {2374, "BLOCK"},      {2375, "BLOCK"},      {2376, "BLOCK"},      {2377, "BLOCK"},
    {2378, "BLOCK"},      {2379, "BLOCK"},      {2380, "BLOCK"},      {2381, "BLOCK"},      {2382, "BLOCK"},
    {2383, "BLOCK"},      {2384, "BLOCK"},      {2385, "BLOCK"},      {2386, "BLOCK"},      {2387, "BLOCK"},
    {2388, "BLOCK"},      {2389, "BLOCK"},      {2390, "BLOCK"},      {2391, "BLOCK"},      {2392, "BLOCK"},
    {2393, "BLOCK"},      {2394, "BLOCK"},      {2395, "BLOCK"},      {2396, "BLOCK"},      {2397, "BLOCK"},
    {2398, "BLOCK"},      {2399, "BLOCK"},      {2400, "BLOCK"},      {2401, "BLOCK"},      {2402, "BLOCK"},
    {2403, "BLOCK"},      {2404, "BLOCK"},      {2405, "BLOCK"},      {2406, "BLOCK"},      {2407, "BLOCK"},
    {2408, "BLOCK"},      {3801, "BLOCK"},      {3802, "BLOCK"},      {3803, "BLOCK"},      {3804, "BLOCK"},
    {3805, "BLOCK"},      {3806, "BLOCK"},      {3807, "BLOCK"},      {3808, "BLOCK"},      {3809, "BLOCK"},
    {3810, "BLOCK"},      {3811, "BLOCK"},      {3812, "BLOCK"},      {3813, "DESTROY"},    {3814, "DESTROY"},
    {3815, "DESTROY"},    {3816, "DESTROY"},    {3817, "DESTROY"},    {3818, "DESTROY"},    {3819, "DESTROY"},
    {3820, "DESTROY"},    {3821, "DESTROY"},    {3822, "DESTROY"},    {3823, "DESTROY"},    {3824, "DESTROY"},
    {3825, "DESTROY"},    {3826, "DESTROY"},    {3827, "DESTROY"},    {3828, "DESTROY"},    {3829, "DESTROY"},
    {4925, "BLOCK"},      {4926, "DESTROY"},    {4927, "DESTROY"},    {4928, "DESTROY"},    {4929, "DESTROY"},
    {4930, "DESTROY"},    {4931, "DESTROY"},    {4932, "DESTROY"},    {4933, "DESTROY"},    {4934, "DESTROY"},
    {4935, "DESTROY"},    {4936, "DESTROY"},    {4937, "DESTROY"},    {4938, "DESTROY"},    {4939, "DESTROY"},
    {4940, "DESTROY"},    {4941, "DESTROY"},    {4942, "DESTROY"},    {4943, "DESTROY"},    {4944, "DESTROY"},
    {4945, "DESTROY"},    {4946, "DESTROY"},    {4947, "DESTROY"},    {4948, "DESTROY"},    {4949, "DESTROY"},
    {4950, "DESTROY"},    {4951, "DESTROY"},    {4952, "DESTROY"},    {4953, "DESTROY"},    {4954, "DESTROY"},
    {4955, "DESTROY"},    {4956, "DESTROY"},    {4957, "DESTROY"},    {4958, "DESTROY"},    {4959, "DESTROY"},
    {4960, "DESTROY"},    {4961, "DESTROY"},    {4962, "DESTROY"},    {4963, "DESTROY"},    {4964, "DESTROY"},
    {4965, "DESTROY"},    {4966, "DESTROY"},    {4967, "DESTROY"},    {4968, "DESTROY"},    {4969, "DESTROY"},
    {4970, "DESTROY"},    {4971, "DESTROY"},    {4972, "DESTROY"},    {4973, "DESTROY"},    {4974, "DESTROY"},
    {4975, "DESTROY"},    {4976, "DESTROY"},    {4977, "DESTROY"},    {4978, "DESTROY"},    {4979, "DESTROY"},
    {4980, "DESTROY"},    {4981, "DESTROY"},    {4982, "DESTROY"},    {4983, "DESTROY"},    {4984, "DESTROY"},
    {4985, "DESTROY"},    {4986, "DESTROY"},    {4987, "DESTROY"},    {4988, "DESTROY"},    {4989, "DESTROY"},
    {4990, "DESTROY"},    {4991, "DESTROY"},    {4992, "DESTROY"},    {4993, "DESTROY"},    {4994, "DESTROY"},
    {4995, "DESTROY"},    {4996, "DESTROY"},    {4997, "DESTROY"},    {4998, "DESTROY"},    {4999, "DESTROY"},
    {5000, "DESTROY"},    {5001, "DESTROY"},    {5002, "DESTROY"},    {5003, "DESTROY"},    {5004, "DESTROY"},
    {5005, "DESTROY"},    {5006, "DESTROY"},    {5007, "DESTROY"},    {5008, "DESTROY"},    {5009, "DESTROY"},
    {5010, "DESTROY"},    {5011, "DESTROY"},    {5012, "DESTROY"},    {5013, "DESTROY"},    {5014, "DESTROY"},
    {5015, "DESTROY"},    {5016, "DESTROY"},    {5017, "DESTROY"},    {5018, "DESTROY"},    {5019, "DESTROY"},
    {5020, "DESTROY"},    {5021, "DESTROY"},    {5022, "DESTROY"},    {5023, "DESTROY"},    {5024, "DESTROY"},
    {5025, "DESTROY"},    {5026, "DESTROY"},    {5027, "DESTROY"},    {5028, "DESTROY"},    {5029, "DESTROY"},
    {5030, "DESTROY"},    {5031, "DESTROY"},    {5032, "DESTROY"},    {5033, "DESTROY"},    {5034, "DESTROY"},
    {5035, "DESTROY"},    {5036, "DESTROY"},    {5037, "DESTROY"},    {5038, "DESTROY"},    {5039, "DESTROY"},
    {5040, "DESTROY"},    {5041, "DESTROY"},    {5042, "DESTROY"},    {5043, "DESTROY"},    {5044, "DESTROY"},
    {5045, "DESTROY"},    {5046, "DESTROY"},    {5047, "DESTROY"},    {5048, "DESTROY"},    {5049, "DESTROY"},
    {5050, "DESTROY"},    {5051, "DESTROY"},    {5052, "DESTROY"},    {5053, "DESTROY"},    {5054, "DESTROY"},
    {5055, "DESTROY"},    {5056, "DESTROY"},    {5057, "DESTROY"},    {5058, "DESTROY"},    {5059, "DESTROY"},
    {5060, "DESTROY"},    {5061, "DESTROY"},    {5062, "DESTROY"},    {5063, "DESTROY"},    {5064, "DESTROY"},
    {5065, "DESTROY"},    {5066, "DESTROY"},    {5067, "DESTROY"},    {5068, "DESTROY"},    {5069, "DESTROY"},
    {5070, "DESTROY"},    {5071, "DESTROY"},    {5072, "DESTROY"},    {5073, "DESTROY"},    {5074, "DESTROY"},
    {5075, "DESTROY"},    {5076, "DESTROY"},    {5077, "DESTROY"},    {5078, "DESTROY"},    {5079, "DESTROY"},
    {5080, "DESTROY"},    {5081, "DESTROY"},    {5082, "DESTROY"},    {5083, "DESTROY"},    {5084, "DESTROY"},
    {5085, "DESTROY"},    {5086, "DESTROY"},    {5087, "DESTROY"},    {5088, "DESTROY"},    {5089, "DESTROY"},
    {5090, "DESTROY"},    {5091, "DESTROY"},    {5092, "DESTROY"},    {5093, "DESTROY"},    {5094, "DESTROY"},
    {5095, "DESTROY"},    {5096, "DESTROY"},    {5097, "DESTROY"},    {5098, "DESTROY"},    {5099, "DESTROY"},
    {5100, "DESTROY"},    {5101, "DESTROY"},    {5102, "DESTROY"},    {5103, "DESTROY"},    {5104, "DESTROY"},
    {5105, "DESTROY"},    {5106, "DESTROY"},    {5107, "DESTROY"},    {5108, "DESTROY"},    {5109, "DESTROY"},
    {5110, "DESTROY"},    {5111, "DESTROY"},    {5112, "DESTROY"},    {5113, "DESTROY"},    {5114, "DESTROY"},
    {5115, "DESTROY"},    {5116, "DESTROY"},    {5117, "DESTROY"},    {5118, "DESTROY"},    {5119, "DESTROY"},
    {5120, "DESTROY"},    {5121, "DESTROY"},    {5122, "DESTROY"},    {5123, "DESTROY"},    {5124, "DESTROY"},
    {5125, "DESTROY"},    {5126, "DESTROY"},    {5127, "DESTROY"},    {5128, "DESTROY"},    {5129, "DESTROY"},
    {5130, "DESTROY"},    {5131, "DESTROY"},    {5132, "DESTROY"},    {5133, "DESTROY"},    {5134, "DESTROY"},
    {5135, "DESTROY"},    {5136, "DESTROY"},    {5137, "DESTROY"},    {5138, "DESTROY"},    {5139, "DESTROY"},
    {5140, "DESTROY"},    {5141, "DESTROY"},    {5142, "DESTROY"},    {5143, "DESTROY"},    {5144, "DESTROY"},
    {5145, "DESTROY"},    {5146, "DESTROY"},    {5147, "DESTROY"},    {5148, "DESTROY"},    {5149, "DESTROY"},
    {5150, "DESTROY"},    {5151, "DESTROY"},    {5152, "DESTROY"},    {5153, "DESTROY"},    {5154, "DESTROY"},
    {5155, "DESTROY"},    {5156, "DESTROY"},    {5157, "DESTROY"},    {5158, "DESTROY"},    {5159, "DESTROY"},
    {5160, "DESTROY"},    {5161, "DESTROY"},    {5162, "DESTROY"},    {5163, "DESTROY"},    {5164, "DESTROY"},
    {5165, "DESTROY"},    {5166, "DESTROY"},    {5167, "DESTROY"},    {5168, "DESTROY"},    {5169, "DESTROY"},
    {5170, "DESTROY"},    {5171, "DESTROY"},    {5172, "DESTROY"},    {5173, "DESTROY"},    {5174, "DESTROY"},
    {5175, "DESTROY"},    {5176, "DESTROY"},    {5177, "DESTROY"},    {5178, "DESTROY"},    {5179, "DESTROY"},
    {5180, "DESTROY"},    {5181, "DESTROY"},    {5182, "DESTROY"},    {5183, "DESTROY"},    {5184, "DESTROY"},
    {5185, "DESTROY"},    {5186, "DESTROY"},    {5187, "DESTROY"},    {5188, "DESTROY"},    {5189, "DESTROY"},
    {5190, "DESTROY"},    {5191, "DESTROY"},    {5192, "DESTROY"},    {5193, "DESTROY"},    {5194, "DESTROY"},
    {5195, "DESTROY"},    {5196, "DESTROY"},    {5197, "DESTROY"},    {5198, "DESTROY"},    {5199, "DESTROY"},
    {5200, "DESTROY"},    {5201, "DESTROY"},    {5202, "DESTROY"},    {5203, "DESTROY"},    {5204, "DESTROY"},
    {5205, "DESTROY"},    {5206, "DESTROY"},    {5207, "DESTROY"},    {5208, "DESTROY"},    {5209, "DESTROY"},
    {5210, "DESTROY"},    {5211, "DESTROY"},    {5212, "DESTROY"},    {5213, "DESTROY"},    {5214, "DESTROY"},
    {5215, "DESTROY"},    {5216, "DESTROY"},    {5217, "DESTROY"},    {5218, "DESTROY"},    {5219, "DESTROY"},
    {5220, "DESTROY"},    {5221, "DESTROY"},    {5222, "DESTROY"},    {5223, "DESTROY"},    {5224, "DESTROY"},
    {5225, "DESTROY"},    {5226, "DESTROY"},    {5227, "DESTROY"},    {5228, "DESTROY"},    {5229, "DESTROY"},
    {5230, "DESTROY"},    {5231, "DESTROY"},    {5232, "DESTROY"},    {5233, "DESTROY"},    {5234, "DESTROY"},
    {5235, "DESTROY"},    {5236, "DESTROY"},    {5237, "DESTROY"},    {5238, "DESTROY"},    {5239, "DESTROY"},
    {5240, "DESTROY"},    {5241, "DESTROY"},    {5242, "DESTROY"},    {5243, "DESTROY"},    {5244, "DESTROY"},
    {5245, "DESTROY"},    {5246, "DESTROY"},    {5247, "DESTROY"},    {5248, "DESTROY"},    {5249, "DESTROY"},
    {5250, "DESTROY"},    {5251, "DESTROY"},    {5252, "DESTROY"},    {5253, "DESTROY"},    {5254, "DESTROY"},
    {5255, "DESTROY"},    {5256, "DESTROY"},    {5257, "DESTROY"},    {5258, "DESTROY"},    {5259, "DESTROY"},
    {5260, "DESTROY"},    {5261, "DESTROY"},    {5262, "DESTROY"},    {5263, "DESTROY"},    {5264, "DESTROY"},
    {5265, "DESTROY"},    {5266, "DESTROY"},    {5267, "DESTROY"},    {5268, "DESTROY"},    {5269, "DESTROY"},
    {5270, "DESTROY"},    {5271, "DESTROY"},    {5272, "DESTROY"},    {5273, "DESTROY"},    {5274, "DESTROY"},
    {5275, "DESTROY"},    {5276, "DESTROY"},    {5277, "DESTROY"},    {5278, "DESTROY"},    {5279, "DESTROY"},
    {5280, "DESTROY"},    {5281, "DESTROY"},    {5282, "DESTROY"},    {5283, "DESTROY"},    {5284, "DESTROY"},
    {5285, "DESTROY"},    {5286, "DESTROY"},    {5287, "DESTROY"},    {5288, "DESTROY"},    {5289, "DESTROY"},
    {5290, "DESTROY"},    {5291, "DESTROY"},    {5292, "DESTROY"},    {5293, "DESTROY"},    {5294, "DESTROY"},
    {5295, "DESTROY"},    {5296, "DESTROY"},    {5297, "DESTROY"},    {5298, "DESTROY"},    {5299, "DESTROY"},
    {5300, "DESTROY"},    {5301, "DESTROY"},    {5302, "DESTROY"},    {5303, "DESTROY"},    {5304, "DESTROY"},
    {5305, "DESTROY"},    {5306, "DESTROY"},    {5307, "DESTROY"},    {5308, "DESTROY"},    {5309, "DESTROY"},
    {5310, "DESTROY"},    {5311, "DESTROY"},    {5312, "DESTROY"},    {5313, "DESTROY"},    {5314, "DESTROY"},
    {5315, "DESTROY"},    {5316, "DESTROY"},    {5317, "DESTROY"},    {5318, "DESTROY"},    {5319, "DESTROY"},
    {5320, "DESTROY"},    {5321, "DESTROY"},    {5322, "DESTROY"},    {5323, "DESTROY"},    {5324, "DESTROY"},
    {5325, "DESTROY"},    {5326, "DESTROY"},    {5327, "DESTROY"},    {5328, "DESTROY"},    {5329, "DESTROY"},
    {5330, "DESTROY"},    {5331, "DESTROY"},    {5332, "DESTROY"},    {5333, "DESTROY"},    {5334, "DESTROY"},
    {5335, "DESTROY"},    {5336, "DESTROY"},    {5337, "DESTROY"},    {5338, "DESTROY"},    {5339, "DESTROY"},
    {5340, "DESTROY"},    {5341, "DESTROY"},    {5342, "DESTROY"},    {5343, "DESTROY"},    {5344, "DESTROY"},
    {5345, "DESTROY"},    {5346, "DESTROY"},    {5347, "DESTROY"},    {5348, "DESTROY"},    {5349, "DESTROY"},
    {5350, "DESTROY"},    {5351, "DESTROY"},    {5352, "DESTROY"},    {5353, "DESTROY"},    {5354, "DESTROY"},
    {5355, "DESTROY"},    {5356, "DESTROY"},    {5357, "DESTROY"},    {5358, "DESTROY"},    {5359, "DESTROY"},
    {5360, "DESTROY"},    {5361, "DESTROY"},    {5362, "DESTROY"},    {5363, "DESTROY"},    {5364, "DESTROY"},
    {5365, "DESTROY"},    {5366, "DESTROY"},    {5367, "DESTROY"},    {5368, "DESTROY"},    {5369, "DESTROY"},
    {5370, "DESTROY"},    {5371, "DESTROY"},    {5372, "DESTROY"},    {5373, "DESTROY"},    {5374, "DESTROY"},
    {5375, "DESTROY"},    {5376, "DESTROY"},    {5377, "DESTROY"},    {5378, "DESTROY"},    {5379, "DESTROY"},
    {5380, "DESTROY"},    {5381, "DESTROY"},    {5382, "DESTROY"},    {5383, "DESTROY"},    {5384, "DESTROY"},
    {5385, "DESTROY"},    {5386, "DESTROY"},    {5387, "DESTROY"},    {5388, "DESTROY"},    {5389, "DESTROY"},
    {5390, "DESTROY"},    {5391, "DESTROY"},    {5392, "DESTROY"},    {5393, "DESTROY"},    {5394, "DESTROY"},
    {5395, "DESTROY"},    {5396, "DESTROY"},    {5397, "DESTROY"},    {5398, "DESTROY"},    {5399, "DESTROY"},
    {5400, "DESTROY"},    {5401, "DESTROY"},    {5402, "DESTROY"},    {5403, "DESTROY"},    {5404, "DESTROY"},
    {5405, "DESTROY"},    {5406, "DESTROY"},    {5407, "DESTROY"},    {5408, "DESTROY"},    {5409, "DESTROY"},
    {5410, "DESTROY"},    {5411, "DESTROY"},    {5412, "DESTROY"},    {5413, "DESTROY"},    {5414, "DESTROY"},
    {5415, "DESTROY"},    {5416, "DESTROY"},    {5417, "DESTROY"},    {5418, "DESTROY"},    {5419, "DESTROY"},
    {5420, "DESTROY"},    {5421, "DESTROY"},    {5422, "DESTROY"},    {5423, "DESTROY"},    {5424, "DESTROY"},
    {5425, "DESTROY"},    {5426, "DESTROY"},    {5427, "DESTROY"},    {5428, "DESTROY"},    {5429, "DESTROY"},
    {5430, "DESTROY"},    {5431, "DESTROY"},    {5432, "DESTROY"},    {5433, "DESTROY"},    {5434, "DESTROY"},
    {5435, "DESTROY"},    {5436, "DESTROY"},    {5437, "DESTROY"},    {5438, "DESTROY"},    {5439, "DESTROY"},
    {5440, "DESTROY"},    {5441, "DESTROY"},    {5442, "DESTROY"},    {5443, "DESTROY"},    {5567, "DESTROY"},
    {5568, "DESTROY"},    {5569, "DESTROY"},    {5570, "DESTROY"},    {5571, "DESTROY"},    {5572, "DESTROY"},
    {5573, "DESTROY"},    {5574, "DESTROY"},    {5575, "DESTROY"},    {5576, "DESTROY"},    {5577, "DESTROY"},
    {5578, "DESTROY"},    {5579, "DESTROY"},    {5580, "DESTROY"},    {5581, "DESTROY"},    {5582, "DESTROY"},
    {5583, "DESTROY"},    {5584, "DESTROY"},    {5585, "DESTROY"},    {5586, "DESTROY"},    {5587, "DESTROY"},
    {5588, "DESTROY"},    {5589, "DESTROY"},    {5590, "DESTROY"},    {5591, "DESTROY"},    {5592, "DESTROY"},
    {5593, "DESTROY"},    {5594, "DESTROY"},    {5595, "DESTROY"},    {5596, "DESTROY"},    {5597, "DESTROY"},
    {5598, "DESTROY"},    {5599, "DESTROY"},    {5600, "DESTROY"},    {5601, "DESTROY"},    {5602, "DESTROY"},
    {5603, "DESTROY"},    {5604, "DESTROY"},    {5605, "DESTROY"},    {5606, "DESTROY"},    {5607, "DESTROY"},
    {5608, "DESTROY"},    {5609, "DESTROY"},    {5610, "DESTROY"},    {5611, "DESTROY"},    {5612, "DESTROY"},
    {5613, "DESTROY"},    {5614, "DESTROY"},    {5615, "DESTROY"},    {5616, "DESTROY"},    {5617, "DESTROY"},
    {5618, "DESTROY"},    {5619, "DESTROY"},    {5620, "DESTROY"},    {5621, "DESTROY"},    {5622, "DESTROY"},
    {5623, "DESTROY"},    {5624, "DESTROY"},    {5625, "DESTROY"},    {5626, "DESTROY"},    {5627, "DESTROY"},
    {5628, "DESTROY"},    {5629, "DESTROY"},    {5630, "DESTROY"},    {5631, "DESTROY"},    {5632, "DESTROY"},
    {5633, "DESTROY"},    {5634, "DESTROY"},    {5635, "DESTROY"},    {5636, "DESTROY"},    {5637, "DESTROY"},
    {5638, "DESTROY"},    {5639, "DESTROY"},    {5640, "DESTROY"},    {5641, "DESTROY"},    {5642, "DESTROY"},
    {5643, "DESTROY"},    {5644, "DESTROY"},    {5645, "DESTROY"},    {5646, "DESTROY"},    {5647, "DESTROY"},
    {5648, "DESTROY"},    {5649, "DESTROY"},    {5650, "DESTROY"},    {5651, "DESTROY"},    {5652, "DESTROY"},
    {5653, "DESTROY"},    {5654, "DESTROY"},    {5655, "DESTROY"},    {5656, "DESTROY"},    {5657, "DESTROY"},
    {5658, "DESTROY"},    {5659, "DESTROY"},    {5660, "DESTROY"},    {5661, "DESTROY"},    {5662, "DESTROY"},
    {5663, "DESTROY"},    {5664, "DESTROY"},    {5665, "DESTROY"},    {5666, "DESTROY"},    {5667, "DESTROY"},
    {5668, "DESTROY"},    {5669, "DESTROY"},    {5670, "DESTROY"},    {5671, "DESTROY"},    {5672, "DESTROY"},
    {5673, "DESTROY"},    {5674, "DESTROY"},    {5675, "DESTROY"},    {5676, "DESTROY"},    {5677, "DESTROY"},
    {5678, "DESTROY"},    {5679, "DESTROY"},    {5680, "DESTROY"},    {5681, "DESTROY"},    {5682, "DESTROY"},
    {5683, "DESTROY"},    {5684, "DESTROY"},    {5685, "DESTROY"},    {5686, "DESTROY"},    {5687, "DESTROY"},
    {5688, "DESTROY"},    {5689, "DESTROY"},    {5690, "DESTROY"},    {5691, "DESTROY"},    {5692, "DESTROY"},
    {5693, "DESTROY"},    {5694, "DESTROY"},    {5695, "DESTROY"},    {5696, "DESTROY"},    {5697, "DESTROY"},
    {5698, "DESTROY"},    {5699, "DESTROY"},    {5700, "DESTROY"},    {5701, "DESTROY"},    {5702, "DESTROY"},
    {5703, "DESTROY"},    {5704, "DESTROY"},    {5705, "DESTROY"},    {5706, "DESTROY"},    {5707, "DESTROY"},
    {5708, "DESTROY"},    {5709, "DESTROY"},    {5710, "DESTROY"},    {5711, "DESTROY"},    {5712, "DESTROY"},
    {5713, "DESTROY"},    {5714, "DESTROY"},    {5715, "DESTROY"},    {5716, "DESTROY"},    {5717, "DESTROY"},
    {5718, "DESTROY"},    {5719, "DESTROY"},    {5720, "DESTROY"},    {5721, "DESTROY"},    {5722, "DESTROY"},
    {5723, "DESTROY"},    {5724, "DESTROY"},    {5725, "DESTROY"},    {5726, "DESTROY"},    {5727, "DESTROY"},
    {5728, "DESTROY"},    {5729, "DESTROY"},    {5730, "DESTROY"},    {5731, "DESTROY"},    {5732, "DESTROY"},
    {5733, "DESTROY"},    {5734, "DESTROY"},    {5735, "DESTROY"},    {5736, "DESTROY"},    {5737, "DESTROY"},
    {5738, "DESTROY"},    {5739, "DESTROY"},    {5740, "DESTROY"},    {5741, "DESTROY"},    {5742, "DESTROY"},
    {5743, "DESTROY"},    {5744, "DESTROY"},    {5745, "DESTROY"},    {5746, "DESTROY"},    {5747, "DESTROY"},
    {5748, "DESTROY"},    {5749, "DESTROY"},    {5750, "DESTROY"},    {5751, "DESTROY"},    {5752, "DESTROY"},
    {5753, "DESTROY"},    {5754, "DESTROY"},    {5755, "DESTROY"},    {5756, "DESTROY"},    {5757, "DESTROY"},
    {5758, "DESTROY"},    {5759, "DESTROY"},    {5760, "DESTROY"},    {5761, "DESTROY"},    {5762, "DESTROY"},
    {5763, "DESTROY"},    {5764, "DESTROY"},    {5765, "DESTROY"},    {5766, "DESTROY"},    {5767, "DESTROY"},
    {5768, "DESTROY"},    {5769, "DESTROY"},    {5770, "DESTROY"},    {5771, "DESTROY"},    {5772, "DESTROY"},
    {5773, "DESTROY"},    {5774, "DESTROY"},    {5775, "DESTROY"},    {5776, "DESTROY"},    {5777, "DESTROY"},
    {5778, "DESTROY"},    {5779, "DESTROY"},    {5780, "DESTROY"},    {5781, "DESTROY"},    {5782, "DESTROY"},
    {5783, "DESTROY"},    {5784, "DESTROY"},    {5785, "DESTROY"},    {5786, "DESTROY"},    {5787, "DESTROY"},
    {5788, "DESTROY"},    {5789, "DESTROY"},    {5790, "DESTROY"},    {5791, "DESTROY"},    {5792, "DESTROY"},
    {5793, "DESTROY"},    {5794, "DESTROY"},    {5795, "DESTROY"},    {5796, "DESTROY"},    {5797, "DESTROY"},
    {5798, "DESTROY"},    {5799, "DESTROY"},    {5800, "DESTROY"},    {5801, "DESTROY"},    {5802, "DESTROY"},
    {5803, "DESTROY"},    {5804, "DESTROY"},    {5805, "DESTROY"},    {5806, "DESTROY"},    {5807, "DESTROY"},
    {5808, "DESTROY"},    {5809, "DESTROY"},    {5810, "DESTROY"},    {5811, "DESTROY"},    {5812, "DESTROY"},
    {5813, "DESTROY"},    {5814, "DESTROY"},    {5815, "DESTROY"},    {5816, "DESTROY"},    {5817, "DESTROY"},
    {5818, "DESTROY"},    {5819, "DESTROY"},    {5820, "DESTROY"},    {5821, "DESTROY"},    {5822, "DESTROY"},
    {5823, "DESTROY"},    {5824, "DESTROY"},    {5825, "DESTROY"},    {5826, "DESTROY"},    {5827, "DESTROY"},
    {5828, "DESTROY"},    {5829, "DESTROY"},    {5830, "DESTROY"},    {5831, "DESTROY"},    {5832, "DESTROY"},
    {5833, "DESTROY"},    {5834, "DESTROY"},    {5835, "DESTROY"},    {5836, "DESTROY"},    {5837, "DESTROY"},
    {5838, "DESTROY"},    {5839, "DESTROY"},    {5840, "DESTROY"},    {5841, "DESTROY"},    {5842, "DESTROY"},
    {5843, "DESTROY"},    {5844, "DESTROY"},    {5845, "DESTROY"},    {5846, "DESTROY"},    {5847, "DESTROY"},
    {5848, "DESTROY"},    {5849, "DESTROY"},    {5850, "DESTROY"},    {5851, "DESTROY"},    {5852, "DESTROY"},
    {5853, "DESTROY"},    {5854, "DESTROY"},    {5855, "DESTROY"},    {5856, "DESTROY"},    {5857, "DESTROY"},
    {5858, "DESTROY"},    {5859, "DESTROY"},    {5860, "DESTROY"},    {5861, "DESTROY"},    {5862, "DESTROY"},
    {5863, "DESTROY"},    {5864, "DESTROY"},    {5865, "DESTROY"},    {5866, "DESTROY"},    {5867, "DESTROY"},
    {5868, "DESTROY"},    {5869, "DESTROY"},    {5870, "DESTROY"},    {5871, "DESTROY"},    {5872, "DESTROY"},
    {5873, "DESTROY"},    {5874, "DESTROY"},    {5875, "DESTROY"},    {5876, "DESTROY"},    {5877, "DESTROY"},
    {5878, "DESTROY"},    {5879, "DESTROY"},    {5880, "DESTROY"},    {5881, "DESTROY"},    {5882, "DESTROY"},
    {5883, "DESTROY"},    {5884, "DESTROY"},    {5885, "DESTROY"},    {5886, "DESTROY"},    {5887, "DESTROY"},
    {5888, "DESTROY"},    {5889, "DESTROY"},    {5890, "DESTROY"},    {5891, "DESTROY"},    {5892, "DESTROY"},
    {5893, "DESTROY"},    {5894, "DESTROY"},    {5895, "DESTROY"},    {5896, "DESTROY"},    {5897, "DESTROY"},
    {5898, "DESTROY"},    {5899, "DESTROY"},    {5900, "DESTROY"},    {5901, "DESTROY"},    {5902, "DESTROY"},
    {5903, "DESTROY"},    {5904, "DESTROY"},    {5905, "DESTROY"},    {5906, "DESTROY"},    {5907, "DESTROY"},
    {5908, "DESTROY"},    {5909, "DESTROY"},    {5910, "DESTROY"},    {5911, "DESTROY"},    {5912, "DESTROY"},
    {5913, "DESTROY"},    {5914, "DESTROY"},    {5915, "DESTROY"},    {5916, "DESTROY"},    {5917, "DESTROY"},
    {5918, "DESTROY"},    {5919, "DESTROY"},    {5920, "DESTROY"},    {5921, "DESTROY"},    {5922, "DESTROY"},
    {5923, "DESTROY"},    {5924, "DESTROY"},    {5925, "DESTROY"},    {5926, "DESTROY"},    {5927, "DESTROY"},
    {5928, "DESTROY"},    {5929, "DESTROY"},    {5930, "DESTROY"},    {5931, "DESTROY"},    {5932, "DESTROY"},
    {5933, "DESTROY"},    {5934, "DESTROY"},    {5935, "DESTROY"},    {5936, "DESTROY"},    {5937, "DESTROY"},
    {5938, "DESTROY"},    {5939, "DESTROY"},    {5940, "DESTROY"},    {5941, "DESTROY"},    {5942, "DESTROY"},
    {5943, "DESTROY"},    {5944, "DESTROY"},    {5945, "DESTROY"},    {5946, "DESTROY"},    {5947, "DESTROY"},
    {5948, "DESTROY"},    {5949, "DESTROY"},    {5950, "DESTROY"},    {5951, "DESTROY"},    {5952, "DESTROY"},
    {5953, "DESTROY"},    {5954, "DESTROY"},    {5955, "DESTROY"},    {5956, "DESTROY"},    {5957, "DESTROY"},
    {5958, "DESTROY"},    {5959, "DESTROY"},    {5960, "DESTROY"},    {5961, "DESTROY"},    {5962, "DESTROY"},
    {5963, "DESTROY"},    {5964, "DESTROY"},    {5965, "DESTROY"},    {5966, "DESTROY"},    {5967, "DESTROY"},
    {5968, "DESTROY"},    {5969, "DESTROY"},    {5970, "DESTROY"},    {5971, "DESTROY"},    {5972, "DESTROY"},
    {5973, "DESTROY"},    {5974, "DESTROY"},    {5975, "DESTROY"},    {5976, "DESTROY"},    {5977, "DESTROY"},
    {5978, "DESTROY"},    {5979, "DESTROY"},    {5980, "DESTROY"},    {5981, "DESTROY"},    {5982, "DESTROY"},
    {5983, "DESTROY"},    {5984, "DESTROY"},    {5985, "DESTROY"},    {5986, "DESTROY"},    {5987, "DESTROY"},
    {5988, "DESTROY"},    {5989, "DESTROY"},    {5990, "DESTROY"},    {5991, "DESTROY"},    {5992, "DESTROY"},
    {5993, "DESTROY"},    {5994, "DESTROY"},    {5995, "DESTROY"},    {5996, "DESTROY"},    {5997, "DESTROY"},
    {5998, "DESTROY"},    {5999, "DESTROY"},    {6000, "DESTROY"},    {6001, "DESTROY"},    {6002, "DESTROY"},
    {6003, "DESTROY"},    {6004, "DESTROY"},    {6005, "DESTROY"},    {6006, "DESTROY"},    {6007, "DESTROY"},
    {6008, "DESTROY"},    {6009, "DESTROY"},    {6010, "DESTROY"},    {6011, "DESTROY"},    {6012, "DESTROY"},
    {6013, "DESTROY"},    {6014, "DESTROY"},    {6015, "DESTROY"},    {6016, "DESTROY"},    {6017, "DESTROY"},
    {6018, "DESTROY"},    {6019, "DESTROY"},    {6020, "DESTROY"},    {6021, "DESTROY"},    {6022, "DESTROY"},
    {6023, "DESTROY"},    {6024, "DESTROY"},    {6025, "DESTROY"},    {6026, "DESTROY"},    {6027, "DESTROY"},
    {6028, "DESTROY"},    {6029, "DESTROY"},    {6030, "DESTROY"},    {6031, "DESTROY"},    {6032, "DESTROY"},
    {6033, "DESTROY"},    {6034, "DESTROY"},    {6035, "DESTROY"},    {6036, "DESTROY"},    {6037, "DESTROY"},
    {6038, "DESTROY"},    {6039, "DESTROY"},    {6040, "DESTROY"},    {6041, "DESTROY"},    {6042, "DESTROY"},
    {6043, "DESTROY"},    {6044, "DESTROY"},    {6045, "DESTROY"},    {6046, "DESTROY"},    {6047, "DESTROY"},
    {6048, "DESTROY"},    {6049, "DESTROY"},    {6050, "DESTROY"},    {6051, "DESTROY"},    {6052, "DESTROY"},
    {6053, "DESTROY"},    {6054, "DESTROY"},    {6055, "DESTROY"},    {6056, "DESTROY"},    {6057, "DESTROY"},
    {6058, "DESTROY"},    {6059, "DESTROY"},    {6060, "DESTROY"},    {6061, "DESTROY"},    {6062, "DESTROY"},
    {6063, "DESTROY"},    {6064, "DESTROY"},    {6065, "DESTROY"},    {6066, "DESTROY"},    {6067, "DESTROY"},
    {6068, "DESTROY"},    {6069, "DESTROY"},    {6070, "DESTROY"},    {6071, "DESTROY"},    {6072, "DESTROY"},
    {6073, "DESTROY"},    {6074, "DESTROY"},    {6075, "DESTROY"},    {6076, "DESTROY"},    {6077, "DESTROY"},
    {6078, "DESTROY"},    {6079, "DESTROY"},    {6080, "DESTROY"},    {6081, "DESTROY"},    {6082, "DESTROY"},
    {6083, "DESTROY"},    {6084, "DESTROY"},    {6085, "DESTROY"},    {6086, "DESTROY"},    {6087, "DESTROY"},
    {6088, "DESTROY"},    {6089, "DESTROY"},    {6090, "DESTROY"},    {6091, "DESTROY"},    {6092, "DESTROY"},
    {6093, "DESTROY"},    {6094, "DESTROY"},    {6095, "DESTROY"},    {6096, "DESTROY"},    {6097, "DESTROY"},
    {6098, "DESTROY"},    {6099, "DESTROY"},    {6100, "DESTROY"},    {6101, "DESTROY"},    {6102, "DESTROY"},
    {6103, "DESTROY"},    {6104, "DESTROY"},    {6105, "DESTROY"},    {6106, "DESTROY"},    {6107, "DESTROY"},
    {6108, "DESTROY"},    {6109, "DESTROY"},    {6110, "DESTROY"},    {6111, "DESTROY"},    {6112, "DESTROY"},
    {6113, "DESTROY"},    {6114, "DESTROY"},    {6115, "DESTROY"},    {6116, "DESTROY"},    {6117, "DESTROY"},
    {6118, "DESTROY"},    {6119, "DESTROY"},    {6120, "DESTROY"},    {6121, "DESTROY"},    {6122, "DESTROY"},
    {6123, "DESTROY"},    {6124, "DESTROY"},    {6125, "DESTROY"},    {6126, "DESTROY"},    {6127, "DESTROY"},
    {6128, "DESTROY"},    {6129, "DESTROY"},    {6130, "DESTROY"},    {6131, "DESTROY"},    {6132, "DESTROY"},
    {6133, "DESTROY"},    {6134, "DESTROY"},    {6135, "DESTROY"},    {6136, "DESTROY"},    {6137, "DESTROY"},
    {6138, "DESTROY"},    {6139, "DESTROY"},    {6140, "DESTROY"},    {6141, "DESTROY"},    {6142, "DESTROY"},
    {6143, "DESTROY"},    {6144, "DESTROY"},    {6145, "DESTROY"},    {6146, "DESTROY"},    {6147, "DESTROY"},
    {6148, "DESTROY"},    {6149, "DESTROY"},    {6150, "DESTROY"},    {6151, "DESTROY"},    {6152, "DESTROY"},
    {6153, "DESTROY"},    {6154, "DESTROY"},    {6155, "DESTROY"},    {6156, "DESTROY"},    {6157, "DESTROY"},
    {6158, "DESTROY"},    {6159, "DESTROY"},    {6160, "DESTROY"},    {6161, "DESTROY"},    {6162, "DESTROY"},
    {6163, "DESTROY"},    {6164, "DESTROY"},    {6165, "DESTROY"},    {6166, "DESTROY"},    {6167, "DESTROY"},
    {6168, "DESTROY"},    {6169, "DESTROY"},    {6170, "DESTROY"},    {6171, "DESTROY"},    {6172, "DESTROY"},
    {6173, "DESTROY"},    {6174, "DESTROY"},    {6175, "DESTROY"},    {6176, "DESTROY"},    {6177, "DESTROY"},
    {6178, "DESTROY"},    {6179, "DESTROY"},    {6180, "DESTROY"},    {6181, "DESTROY"},    {6182, "DESTROY"},
    {6183, "DESTROY"},    {6184, "DESTROY"},    {6185, "DESTROY"},    {6186, "DESTROY"},    {6187, "DESTROY"},
    {6188, "DESTROY"},    {6189, "DESTROY"},    {6190, "DESTROY"},    {6191, "DESTROY"},    {6192, "DESTROY"},
    {6193, "DESTROY"},    {6194, "DESTROY"},    {6195, "DESTROY"},    {6196, "DESTROY"},    {6197, "DESTROY"},
    {6198, "DESTROY"},    {6199, "DESTROY"},    {6200, "DESTROY"},    {6201, "DESTROY"},    {6202, "DESTROY"},
    {6203, "DESTROY"},    {6204, "DESTROY"},    {6205, "DESTROY"},    {6206, "DESTROY"},    {6207, "DESTROY"},
    {6208, "DESTROY"},    {6209, "DESTROY"},    {6210, "DESTROY"},    {6211, "DESTROY"},    {6212, "DESTROY"},
    {6213, "DESTROY"},    {6214, "DESTROY"},    {6215, "DESTROY"},    {6216, "DESTROY"},    {6217, "DESTROY"},
    {6218, "DESTROY"},    {6219, "DESTROY"},    {6220, "DESTROY"},    {6221, "DESTROY"},    {6222, "DESTROY"},
    {6223, "DESTROY"},    {6224, "DESTROY"},    {6225, "DESTROY"},    {6226, "DESTROY"},    {6227, "DESTROY"},
    {6228, "DESTROY"},    {6229, "DESTROY"},    {6230, "DESTROY"},    {6231, "DESTROY"},    {6232, "DESTROY"},
    {6233, "DESTROY"},    {6234, "DESTROY"},    {6235, "DESTROY"},    {6236, "DESTROY"},    {6237, "DESTROY"},
    {6238, "DESTROY"},    {6239, "DESTROY"},    {6240, "DESTROY"},    {6241, "DESTROY"},    {6242, "DESTROY"},
    {6243, "DESTROY"},    {6244, "DESTROY"},    {6245, "DESTROY"},    {6246, "DESTROY"},    {6247, "DESTROY"},
    {6248, "DESTROY"},    {6249, "DESTROY"},    {6250, "DESTROY"},    {6251, "DESTROY"},    {6252, "DESTROY"},
    {6253, "DESTROY"},    {6254, "DESTROY"},    {6255, "DESTROY"},    {6256, "DESTROY"},    {6257, "DESTROY"},
    {6258, "DESTROY"},    {6259, "DESTROY"},    {6260, "DESTROY"},    {6261, "DESTROY"},    {6262, "DESTROY"},
    {6263, "DESTROY"},    {6264, "DESTROY"},    {6265, "DESTROY"},    {6266, "DESTROY"},    {6267, "DESTROY"},
    {6268, "DESTROY"},    {6269, "DESTROY"},    {6270, "DESTROY"},    {6271, "DESTROY"},    {6272, "DESTROY"},
    {6273, "DESTROY"},    {6274, "DESTROY"},    {6275, "DESTROY"},    {6276, "DESTROY"},    {6277, "DESTROY"},
    {6278, "DESTROY"},    {6279, "DESTROY"},    {6280, "DESTROY"},    {6281, "DESTROY"},    {6282, "DESTROY"},
    {6283, "DESTROY"},    {6284, "DESTROY"},    {6285, "DESTROY"},    {6286, "DESTROY"},    {6287, "DESTROY"},
    {6288, "DESTROY"},    {6289, "DESTROY"},    {6290, "DESTROY"},    {6291, "DESTROY"},    {6292, "DESTROY"},
    {6293, "DESTROY"},    {6294, "DESTROY"},    {6295, "DESTROY"},    {6296, "DESTROY"},    {6297, "DESTROY"},
    {6298, "DESTROY"},    {6299, "DESTROY"},    {6300, "DESTROY"},    {6301, "DESTROY"},    {6302, "DESTROY"},
    {6303, "DESTROY"},    {6304, "DESTROY"},    {6305, "DESTROY"},    {6306, "DESTROY"},    {6307, "DESTROY"},
    {6308, "DESTROY"},    {6309, "DESTROY"},    {6310, "DESTROY"},    {6311, "DESTROY"},    {6312, "DESTROY"},
    {6313, "DESTROY"},    {6314, "DESTROY"},    {6315, "DESTROY"},    {6316, "DESTROY"},    {6317, "DESTROY"},
    {6318, "DESTROY"},    {6319, "DESTROY"},    {6320, "DESTROY"},    {6321, "DESTROY"},    {6322, "DESTROY"},
    {6323, "DESTROY"},    {6324, "DESTROY"},    {6325, "DESTROY"},    {6326, "DESTROY"},    {6327, "DESTROY"},
    {6328, "DESTROY"},    {6329, "DESTROY"},    {6330, "DESTROY"},    {6331, "DESTROY"},    {6332, "DESTROY"},
    {6333, "DESTROY"},    {6334, "DESTROY"},    {6335, "DESTROY"},    {6336, "DESTROY"},    {6337, "DESTROY"},
    {6338, "DESTROY"},    {6339, "DESTROY"},    {6340, "DESTROY"},    {6341, "DESTROY"},    {6342, "DESTROY"},
    {6343, "DESTROY"},    {6344, "DESTROY"},    {6345, "DESTROY"},    {6346, "DESTROY"},    {6347, "DESTROY"},
    {6348, "DESTROY"},    {6349, "DESTROY"},    {6350, "DESTROY"},    {6351, "DESTROY"},    {6352, "DESTROY"},
    {6353, "DESTROY"},    {6354, "DESTROY"},    {6355, "DESTROY"},    {6356, "DESTROY"},    {6357, "DESTROY"},
    {6358, "DESTROY"},    {6359, "DESTROY"},    {6360, "DESTROY"},    {6361, "DESTROY"},    {6362, "DESTROY"},
    {6363, "DESTROY"},    {6364, "DESTROY"},    {6365, "DESTROY"},    {6366, "DESTROY"},    {6367, "DESTROY"},
    {6368, "DESTROY"},    {6369, "DESTROY"},    {6370, "DESTROY"},    {6371, "DESTROY"},    {6372, "DESTROY"},
    {6373, "DESTROY"},    {6374, "DESTROY"},    {6375, "DESTROY"},    {6376, "DESTROY"},    {6377, "DESTROY"},
    {6378, "DESTROY"},    {6379, "DESTROY"},    {6380, "DESTROY"},    {6381, "DESTROY"},    {6382, "DESTROY"},
    {6383, "DESTROY"},    {6384, "DESTROY"},    {6385, "DESTROY"},    {6386, "DESTROY"},    {6387, "DESTROY"},
    {6388, "DESTROY"},    {6389, "DESTROY"},    {6390, "DESTROY"},    {6391, "DESTROY"},    {6392, "DESTROY"},
    {6393, "DESTROY"},    {6394, "DESTROY"},    {6395, "DESTROY"},    {6396, "DESTROY"},    {6397, "DESTROY"},
    {6398, "DESTROY"},    {6399, "DESTROY"},    {6400, "DESTROY"},    {6401, "DESTROY"},    {6402, "DESTROY"},
    {6403, "DESTROY"},    {6404, "DESTROY"},    {6405, "DESTROY"},    {6406, "DESTROY"},    {6407, "DESTROY"},
    {6408, "DESTROY"},    {6409, "DESTROY"},    {6410, "DESTROY"},    {6411, "DESTROY"},    {6412, "DESTROY"},
    {6413, "DESTROY"},    {6414, "DESTROY"},    {6415, "DESTROY"},    {6416, "DESTROY"},    {6417, "DESTROY"},
    {6418, "DESTROY"},    {6419, "DESTROY"},    {6420, "DESTROY"},    {6421, "DESTROY"},    {6422, "DESTROY"},
    {6423, "DESTROY"},    {6424, "DESTROY"},    {6425, "DESTROY"},    {6426, "DESTROY"},    {6427, "DESTROY"},
    {6428, "DESTROY"},    {6429, "DESTROY"},    {6430, "DESTROY"},    {6431, "DESTROY"},    {6432, "DESTROY"},
    {6433, "DESTROY"},    {6434, "DESTROY"},    {6435, "DESTROY"},    {6436, "DESTROY"},    {6437, "DESTROY"},
    {6438, "DESTROY"},    {6439, "DESTROY"},    {6440, "DESTROY"},    {6441, "DESTROY"},    {6442, "DESTROY"},
    {6443, "DESTROY"},    {6444, "DESTROY"},    {6445, "DESTROY"},    {6446, "DESTROY"},    {6447, "DESTROY"},
    {6448, "DESTROY"},    {6449, "DESTROY"},    {6450, "DESTROY"},    {6451, "DESTROY"},    {6452, "DESTROY"},
    {6453, "DESTROY"},    {6454, "DESTROY"},    {6455, "DESTROY"},    {6456, "DESTROY"},    {6457, "DESTROY"},
    {6458, "DESTROY"},    {6459, "DESTROY"},    {6460, "DESTROY"},    {6461, "DESTROY"},    {6462, "DESTROY"},
    {6463, "DESTROY"},    {6464, "DESTROY"},    {6465, "DESTROY"},    {6466, "DESTROY"},    {6467, "DESTROY"},
    {6468, "DESTROY"},    {6469, "DESTROY"},    {6470, "DESTROY"},    {6471, "DESTROY"},    {6472, "DESTROY"},
    {6473, "DESTROY"},    {6474, "DESTROY"},    {6475, "DESTROY"},    {6476, "DESTROY"},    {6477, "DESTROY"},
    {6478, "DESTROY"},    {6479, "DESTROY"},    {6480, "DESTROY"},    {6481, "DESTROY"},    {6482, "DESTROY"},
    {6483, "DESTROY"},    {6484, "DESTROY"},    {6485, "DESTROY"},    {6486, "DESTROY"},    {6487, "DESTROY"},
    {6488, "DESTROY"},    {6489, "DESTROY"},    {6490, "DESTROY"},    {6491, "DESTROY"},    {6492, "DESTROY"},
    {6493, "DESTROY"},    {6494, "DESTROY"},    {6495, "DESTROY"},    {6496, "DESTROY"},    {6497, "DESTROY"},
    {6498, "DESTROY"},    {6499, "DESTROY"},    {6500, "DESTROY"},    {6501, "DESTROY"},    {6502, "DESTROY"},
    {6503, "DESTROY"},    {6504, "DESTROY"},    {6505, "DESTROY"},    {6506, "DESTROY"},    {6507, "DESTROY"},
    {6508, "DESTROY"},    {6509, "DESTROY"},    {6510, "DESTROY"},    {6511, "DESTROY"},    {6512, "DESTROY"},
    {6513, "DESTROY"},    {6514, "DESTROY"},    {6515, "DESTROY"},    {6516, "DESTROY"},    {6517, "DESTROY"},
    {6518, "DESTROY"},    {6519, "DESTROY"},    {6520, "DESTROY"},    {6521, "DESTROY"},    {6522, "DESTROY"},
    {6523, "DESTROY"},    {6524, "DESTROY"},    {6525, "DESTROY"},    {6526, "DESTROY"},    {6527, "DESTROY"},
    {6528, "DESTROY"},    {6529, "DESTROY"},    {6530, "DESTROY"},    {6531, "DESTROY"},    {6532, "DESTROY"},
    {6533, "DESTROY"},    {6534, "DESTROY"},    {6535, "DESTROY"},    {6536, "DESTROY"},    {6537, "DESTROY"},
    {6538, "DESTROY"},    {6539, "DESTROY"},    {6540, "DESTROY"},    {6541, "DESTROY"},    {6542, "DESTROY"},
    {6543, "DESTROY"},    {6544, "DESTROY"},    {6545, "DESTROY"},    {6546, "DESTROY"},    {6547, "DESTROY"},
    {6548, "DESTROY"},    {6549, "DESTROY"},    {6550, "DESTROY"},    {6551, "DESTROY"},    {6552, "DESTROY"},
    {6553, "DESTROY"},    {6554, "DESTROY"},    {6555, "DESTROY"},    {6556, "DESTROY"},    {6557, "DESTROY"},
    {6558, "DESTROY"},    {6559, "DESTROY"},    {6560, "DESTROY"},    {6561, "DESTROY"},    {6562, "DESTROY"},
    {6563, "DESTROY"},    {6564, "DESTROY"},    {6565, "DESTROY"},    {6566, "DESTROY"},    {6567, "DESTROY"},
    {6568, "DESTROY"},    {6569, "DESTROY"},    {6570, "DESTROY"},    {6571, "DESTROY"},    {6572, "DESTROY"},
    {6573, "DESTROY"},    {6574, "DESTROY"},    {6575, "DESTROY"},    {6576, "DESTROY"},    {6577, "DESTROY"},
    {6578, "DESTROY"},    {6579, "DESTROY"},    {6580, "DESTROY"},    {6581, "DESTROY"},    {6582, "DESTROY"},
    {6583, "DESTROY"},    {6584, "DESTROY"},    {6585, "DESTROY"},    {6586, "DESTROY"},    {6587, "DESTROY"},
    {6588, "DESTROY"},    {6589, "DESTROY"},    {6590, "DESTROY"},    {6591, "DESTROY"},    {6592, "DESTROY"},
    {6593, "DESTROY"},    {6594, "DESTROY"},    {6595, "DESTROY"},    {6596, "DESTROY"},    {6597, "DESTROY"},
    {6598, "DESTROY"},    {6599, "DESTROY"},    {6600, "DESTROY"},    {6601, "DESTROY"},    {6602, "DESTROY"},
    {6603, "DESTROY"},    {6604, "DESTROY"},    {6605, "DESTROY"},    {6606, "DESTROY"},    {6607, "DESTROY"},
    {6608, "DESTROY"},    {6609, "DESTROY"},    {6610, "DESTROY"},    {6611, "DESTROY"},    {6612, "DESTROY"},
    {6613, "DESTROY"},    {6614, "DESTROY"},    {6615, "DESTROY"},    {6616, "DESTROY"},    {6617, "DESTROY"},
    {6618, "DESTROY"},    {6619, "DESTROY"},    {6620, "DESTROY"},    {6621, "DESTROY"},    {6622, "DESTROY"},
    {6623, "DESTROY"},    {6624, "DESTROY"},    {6625, "DESTROY"},    {6626, "DESTROY"},    {6627, "DESTROY"},
    {6628, "DESTROY"},    {6629, "DESTROY"},    {6630, "DESTROY"},    {6631, "DESTROY"},    {6632, "DESTROY"},
    {6633, "DESTROY"},    {6634, "DESTROY"},    {6635, "DESTROY"},    {6636, "DESTROY"},    {6637, "DESTROY"},
    {6638, "DESTROY"},    {6639, "DESTROY"},    {6640, "DESTROY"},    {6641, "DESTROY"},    {6642, "DESTROY"},
    {6643, "DESTROY"},    {6644, "DESTROY"},    {6645, "DESTROY"},    {6646, "DESTROY"},    {6647, "DESTROY"},
    {6648, "DESTROY"},    {6649, "DESTROY"},    {6650, "DESTROY"},    {6651, "DESTROY"},    {6652, "DESTROY"},
    {6653, "DESTROY"},    {6654, "DESTROY"},    {6655, "DESTROY"},    {6656, "DESTROY"},    {6657, "DESTROY"},
    {6658, "DESTROY"},    {6659, "DESTROY"},    {6660, "DESTROY"},    {6661, "DESTROY"},    {6662, "DESTROY"},
    {6663, "DESTROY"},    {6664, "DESTROY"},    {6665, "DESTROY"},    {6666, "DESTROY"},    {6667, "DESTROY"},
    {6668, "DESTROY"},    {6669, "DESTROY"},    {6670, "DESTROY"},    {6671, "DESTROY"},    {6672, "DESTROY"},
    {6673, "DESTROY"},    {6674, "DESTROY"},    {6675, "DESTROY"},    {6676, "DESTROY"},    {6677, "DESTROY"},
    {6678, "DESTROY"},    {6679, "DESTROY"},    {6680, "DESTROY"},    {6681, "DESTROY"},    {6682, "DESTROY"},
    {6683, "DESTROY"},    {6684, "DESTROY"},    {6685, "DESTROY"},    {6686, "DESTROY"},    {6687, "DESTROY"},
    {6688, "DESTROY"},    {6689, "DESTROY"},    {6690, "DESTROY"},    {6691, "DESTROY"},    {6692, "DESTROY"},
    {6693, "DESTROY"},    {6694, "DESTROY"},    {6695, "DESTROY"},    {6696, "DESTROY"},    {6697, "DESTROY"},
    {6698, "DESTROY"},    {6699, "DESTROY"},    {6700, "DESTROY"},    {6701, "DESTROY"},    {6702, "DESTROY"},
    {6703, "DESTROY"},    {6704, "DESTROY"},    {6705, "DESTROY"},    {6706, "DESTROY"},    {6707, "DESTROY"},
    {6708, "DESTROY"},    {6709, "DESTROY"},    {6710, "DESTROY"},    {6711, "DESTROY"},    {6712, "DESTROY"},
    {6713, "DESTROY"},    {6714, "DESTROY"},    {6715, "DESTROY"},    {6716, "DESTROY"},    {6717, "DESTROY"},
    {6718, "DESTROY"},    {6719, "DESTROY"},    {6720, "DESTROY"},    {6721, "DESTROY"},    {6722, "DESTROY"},
    {6723, "DESTROY"},    {6724, "DESTROY"},    {6725, "DESTROY"},    {6726, "DESTROY"},    {6727, "DESTROY"},
    {6728, "DESTROY"},    {6729, "DESTROY"},    {6730, "DESTROY"},    {6731, "DESTROY"},    {6732, "DESTROY"},
    {6733, "DESTROY"},    {6734, "DESTROY"},    {6735, "DESTROY"},    {6736, "DESTROY"},    {6737, "DESTROY"},
    {6738, "DESTROY"},    {6739, "DESTROY"},    {6740, "DESTROY"},    {6741, "DESTROY"},    {6742, "DESTROY"},
    {6743, "DESTROY"},    {6744, "DESTROY"},    {6745, "DESTROY"},    {6746, "DESTROY"},    {6747, "DESTROY"},
    {6748, "DESTROY"},    {6749, "DESTROY"},    {6750, "DESTROY"},    {6751, "DESTROY"},    {6752, "DESTROY"},
    {6753, "DESTROY"},    {6754, "DESTROY"},    {6755, "DESTROY"},    {6756, "DESTROY"},    {6757, "DESTROY"},
    {6758, "DESTROY"},    {6759, "DESTROY"},    {6760, "DESTROY"},    {6761, "DESTROY"},    {6762, "DESTROY"},
    {6763, "DESTROY"},    {6764, "DESTROY"},    {6765, "DESTROY"},    {6766, "DESTROY"},    {6767, "DESTROY"},
    {6768, "DESTROY"},    {6769, "DESTROY"},    {6770, "DESTROY"},    {6771, "DESTROY"},    {6772, "DESTROY"},
    {6773, "DESTROY"},    {6774, "DESTROY"},    {6775, "DESTROY"},    {6776, "DESTROY"},    {6777, "DESTROY"},
    {6778, "DESTROY"},    {6779, "DESTROY"},    {6780, "DESTROY"},    {6781, "DESTROY"},    {6782, "DESTROY"},
    {6783, "DESTROY"},    {6784, "DESTROY"},    {6785, "DESTROY"},    {6786, "DESTROY"},    {6787, "DESTROY"},
    {6788, "DESTROY"},    {6789, "DESTROY"},    {6790, "DESTROY"},    {6791, "DESTROY"},    {6792, "DESTROY"},
    {6793, "DESTROY"},    {6794, "DESTROY"},    {6795, "DESTROY"},    {6796, "DESTROY"},    {6797, "DESTROY"},
    {6798, "DESTROY"},    {6799, "DESTROY"},    {6800, "DESTROY"},    {6801, "DESTROY"},    {6802, "DESTROY"},
    {6803, "DESTROY"},    {6804, "DESTROY"},    {6805, "DESTROY"},    {6806, "DESTROY"},    {6807, "DESTROY"},
    {6808, "DESTROY"},    {6809, "DESTROY"},    {6810, "DESTROY"},    {6811, "DESTROY"},    {6812, "DESTROY"},
    {6813, "DESTROY"},    {6814, "DESTROY"},    {6815, "DESTROY"},    {6816, "DESTROY"},    {6817, "DESTROY"},
    {6818, "DESTROY"},    {6819, "DESTROY"},    {6820, "DESTROY"},    {6821, "DESTROY"},    {6822, "DESTROY"},
    {6823, "DESTROY"},    {6824, "DESTROY"},    {6825, "DESTROY"},    {6826, "DESTROY"},    {6827, "DESTROY"},
    {6828, "DESTROY"},    {6829, "DESTROY"},    {6830, "DESTROY"},    {6831, "DESTROY"},    {6832, "DESTROY"},
    {6833, "DESTROY"},    {6834, "DESTROY"},    {6835, "DESTROY"},    {6836, "DESTROY"},    {6837, "DESTROY"},
    {6838, "DESTROY"},    {6839, "DESTROY"},    {6840, "DESTROY"},    {6841, "DESTROY"},    {6842, "DESTROY"},
    {6843, "DESTROY"},    {6844, "DESTROY"},    {6845, "DESTROY"},    {6846, "DESTROY"},    {6847, "DESTROY"},
    {6848, "DESTROY"},    {6849, "DESTROY"},    {6850, "DESTROY"},    {6851, "DESTROY"},    {6852, "DESTROY"},
    {6853, "DESTROY"},    {6854, "DESTROY"},    {6855, "DESTROY"},    {6856, "DESTROY"},    {6857, "DESTROY"},
    {6858, "DESTROY"},    {6859, "DESTROY"},    {6860, "DESTROY"},    {6861, "DESTROY"},    {6862, "DESTROY"},
    {6867, "DESTROY"},    {6868, "DESTROY"},    {6869, "DESTROY"},    {6870, "DESTROY"},    {6871, "DESTROY"},
    {6872, "DESTROY"},    {6873, "DESTROY"},    {6874, "DESTROY"},    {7243, "DESTROY"},    {7244, "DESTROY"},
    {7245, "DESTROY"},    {7246, "DESTROY"},    {7247, "DESTROY"},    {7248, "DESTROY"},    {7249, "DESTROY"},
    {7250, "DESTROY"},    {7251, "DESTROY"},    {7252, "DESTROY"},    {7253, "DESTROY"},    {7254, "DESTROY"},
    {7255, "DESTROY"},    {7256, "DESTROY"},    {7257, "DESTROY"},    {7258, "DESTROY"},    {7259, "DESTROY"},
    {7260, "DESTROY"},    {7261, "DESTROY"},    {7262, "DESTROY"},    {7263, "DESTROY"},    {7264, "DESTROY"},
    {7265, "DESTROY"},    {7266, "DESTROY"},    {7267, "DESTROY"},    {7268, "DESTROY"},    {7269, "DESTROY"},
    {7270, "DESTROY"},    {7271, "DESTROY"},    {7272, "DESTROY"},    {7273, "DESTROY"},    {7274, "DESTROY"},
    {7275, "DESTROY"},    {7276, "DESTROY"},    {7277, "DESTROY"},    {7278, "DESTROY"},    {7279, "DESTROY"},
    {7280, "DESTROY"},    {7281, "DESTROY"},    {7282, "DESTROY"},    {7283, "DESTROY"},    {7284, "DESTROY"},
    {7285, "DESTROY"},    {7286, "DESTROY"},    {7287, "DESTROY"},    {7288, "DESTROY"},    {7289, "DESTROY"},
    {7290, "DESTROY"},    {7291, "DESTROY"},    {7292, "DESTROY"},    {7293, "DESTROY"},    {7294, "DESTROY"},
    {7295, "DESTROY"},    {7296, "DESTROY"},    {7297, "DESTROY"},    {7298, "DESTROY"},    {7299, "DESTROY"},
    {7300, "DESTROY"},    {7301, "DESTROY"},    {7302, "DESTROY"},    {7303, "DESTROY"},    {7304, "DESTROY"},
    {7305, "DESTROY"},    {7306, "DESTROY"},    {7307, "DESTROY"},    {7308, "DESTROY"},    {7309, "DESTROY"},
    {7310, "DESTROY"},    {7311, "DESTROY"},    {7312, "DESTROY"},    {7313, "DESTROY"},    {7314, "DESTROY"},
    {8439, "DESTROY"},    {8440, "DESTROY"},    {8441, "DESTROY"},    {8442, "DESTROY"},    {8443, "DESTROY"},
    {8444, "DESTROY"},    {8445, "DESTROY"},    {8446, "DESTROY"},    {8447, "DESTROY"},    {8448, "DESTROY"},
    {8449, "DESTROY"},    {8450, "DESTROY"},    {8451, "DESTROY"},    {8452, "DESTROY"},    {8453, "DESTROY"},
    {8454, "DESTROY"},    {8455, "DESTROY"},    {8456, "DESTROY"},    {8457, "DESTROY"},    {8458, "DESTROY"},
    {8459, "DESTROY"},    {8460, "DESTROY"},    {8461, "DESTROY"},    {8462, "DESTROY"},    {8463, "DESTROY"},
    {8464, "DESTROY"},    {8465, "DESTROY"},    {8466, "DESTROY"},    {8467, "DESTROY"},    {8468, "DESTROY"},
    {8469, "DESTROY"},    {8470, "DESTROY"},    {8471, "DESTROY"},    {8472, "DESTROY"},    {8473, "DESTROY"},
    {8474, "DESTROY"},    {8475, "DESTROY"},    {8476, "DESTROY"},    {8477, "DESTROY"},    {8478, "DESTROY"},
    {8479, "DESTROY"},    {8480, "DESTROY"},    {8481, "DESTROY"},    {8482, "DESTROY"},    {8483, "DESTROY"},
    {8484, "DESTROY"},    {8485, "DESTROY"},    {8486, "DESTROY"},    {8487, "DESTROY"},    {8488, "DESTROY"},
    {8489, "DESTROY"},    {8490, "DESTROY"},    {8491, "DESTROY"},    {8492, "DESTROY"},    {8493, "DESTROY"},
    {8494, "DESTROY"},    {8495, "DESTROY"},    {8496, "DESTROY"},    {8497, "DESTROY"},    {8498, "DESTROY"},
    {8499, "DESTROY"},    {8500, "DESTROY"},    {8501, "DESTROY"},    {8502, "DESTROY"},    {8503, "DESTROY"},
    {8504, "DESTROY"},    {8505, "DESTROY"},    {8506, "DESTROY"},    {8507, "DESTROY"},    {8508, "DESTROY"},
    {8509, "DESTROY"},    {8510, "DESTROY"},    {8511, "DESTROY"},    {8512, "DESTROY"},    {8513, "DESTROY"},
    {8514, "DESTROY"},    {8515, "DESTROY"},    {8516, "DESTROY"},    {8517, "DESTROY"},    {8518, "DESTROY"},
    {8519, "DESTROY"},    {8520, "DESTROY"},    {8521, "DESTROY"},    {8522, "DESTROY"},    {8523, "DESTROY"},
    {8524, "DESTROY"},    {8525, "DESTROY"},    {8526, "DESTROY"},    {8527, "DESTROY"},    {8528, "DESTROY"},
    {8529, "DESTROY"},    {8530, "DESTROY"},    {8531, "DESTROY"},    {8532, "DESTROY"},    {8533, "DESTROY"},
    {8534, "DESTROY"},    {8535, "DESTROY"},    {8536, "DESTROY"},    {8537, "DESTROY"},    {8538, "DESTROY"},
    {8539, "DESTROY"},    {8540, "DESTROY"},    {8541, "DESTROY"},    {8542, "DESTROY"},    {8543, "DESTROY"},
    {8544, "DESTROY"},    {8545, "DESTROY"},    {8546, "DESTROY"},    {8547, "DESTROY"},    {8548, "DESTROY"},
    {8549, "DESTROY"},    {8550, "DESTROY"},    {8555, "DESTROY"},    {8556, "DESTROY"},    {8557, "DESTROY"},
    {8558, "DESTROY"},    {8559, "DESTROY"},    {8560, "DESTROY"},    {8561, "DESTROY"},    {8562, "DESTROY"},
    {8563, "DESTROY"},    {8564, "DESTROY"},    {8565, "DESTROY"},    {8566, "DESTROY"},    {8567, "DESTROY"},
    {8568, "DESTROY"},    {8569, "DESTROY"},    {8570, "DESTROY"},    {8571, "DESTROY"},    {8572, "DESTROY"},
    {8573, "DESTROY"},    {8574, "DESTROY"},    {8575, "DESTROY"},    {8576, "DESTROY"},    {8577, "DESTROY"},
    {8578, "DESTROY"},    {8579, "DESTROY"},    {8580, "DESTROY"},    {8581, "DESTROY"},    {8582, "DESTROY"},
    {8583, "DESTROY"},    {8584, "DESTROY"},    {8585, "DESTROY"},    {8586, "DESTROY"},    {8587, "DESTROY"},
    {8588, "DESTROY"},    {8589, "DESTROY"},    {8590, "DESTROY"},    {8591, "DESTROY"},    {8592, "DESTROY"},
    {8593, "DESTROY"},    {8594, "DESTROY"},    {8595, "DESTROY"},    {8596, "DESTROY"},    {9010, "DESTROY"},
    {9011, "DESTROY"},    {9012, "DESTROY"},    {9013, "DESTROY"},    {9014, "DESTROY"},    {9015, "DESTROY"},
    {9016, "DESTROY"},    {9017, "DESTROY"},    {9018, "DESTROY"},    {9019, "DESTROY"},    {9020, "DESTROY"},
    {9021, "DESTROY"},    {9022, "DESTROY"},    {9023, "DESTROY"},    {9024, "DESTROY"},    {9025, "DESTROY"},
    {9026, "DESTROY"},    {9028, "DESTROY"},    {9029, "DESTROY"},    {9030, "DESTROY"},    {9031, "DESTROY"},
    {9032, "DESTROY"},    {9033, "DESTROY"},    {9034, "DESTROY"},    {9035, "DESTROY"},    {9036, "DESTROY"},
    {9037, "DESTROY"},    {9038, "DESTROY"},    {9039, "DESTROY"},    {9040, "DESTROY"},    {9041, "DESTROY"},
    {9042, "DESTROY"},    {9043, "DESTROY"},    {9089, "DESTROY"},    {9090, "DESTROY"},    {9091, "DESTROY"},
    {9092, "DESTROY"},    {9093, "DESTROY"},    {9094, "DESTROY"},    {9095, "DESTROY"},    {9096, "DESTROY"},
    {9097, "DESTROY"},    {9098, "DESTROY"},    {9100, "BLOCK"},      {9101, "BLOCK"},      {9102, "DESTROY"},
    {9103, "DESTROY"},    {9104, "DESTROY"},    {9105, "DESTROY"},    {9106, "DESTROY"},    {9107, "DESTROY"},
    {9108, "DESTROY"},    {9109, "DESTROY"},    {9110, "DESTROY"},    {9111, "DESTROY"},    {9112, "DESTROY"},
    {9113, "DESTROY"},    {9114, "DESTROY"},    {9115, "DESTROY"},    {9116, "DESTROY"},    {9117, "DESTROY"},
    {9118, "DESTROY"},    {9119, "DESTROY"},    {9120, "DESTROY"},    {9121, "DESTROY"},    {9122, "DESTROY"},
    {9123, "DESTROY"},    {9124, "DESTROY"},    {9125, "DESTROY"},    {9126, "DESTROY"},    {9127, "DESTROY"},
    {9128, "DESTROY"},    {9129, "DESTROY"},    {9130, "DESTROY"},    {9131, "DESTROY"},    {9132, "DESTROY"},
    {9133, "DESTROY"},    {9134, "DESTROY"},    {9135, "DESTROY"},    {9136, "DESTROY"},    {9137, "DESTROY"},
    {9138, "DESTROY"},    {9139, "DESTROY"},    {9140, "DESTROY"},    {9141, "DESTROY"},    {9142, "DESTROY"},
    {9143, "DESTROY"},    {9144, "DESTROY"},    {9145, "DESTROY"},    {9146, "DESTROY"},    {9147, "DESTROY"},
    {9148, "DESTROY"},    {9149, "DESTROY"},    {9150, "DESTROY"},    {9151, "DESTROY"},    {9152, "DESTROY"},
    {9153, "DESTROY"},    {9154, "DESTROY"},    {9155, "DESTROY"},    {9156, "DESTROY"},    {9157, "DESTROY"},
    {9158, "DESTROY"},    {9159, "DESTROY"},    {9160, "DESTROY"},    {9161, "DESTROY"},    {9162, "DESTROY"},
    {9163, "DESTROY"},    {9164, "DESTROY"},    {9165, "DESTROY"},    {9166, "DESTROY"},    {9167, "DESTROY"},
    {9168, "DESTROY"},    {9169, "DESTROY"},    {9170, "DESTROY"},    {9171, "DESTROY"},    {9172, "DESTROY"},
    {9173, "DESTROY"},    {9174, "DESTROY"},    {9175, "DESTROY"},    {9176, "DESTROY"},    {9177, "DESTROY"},
    {9178, "DESTROY"},    {9179, "DESTROY"},    {9180, "DESTROY"},    {10479, "DESTROY"},   {10480, "DESTROY"},
    {10481, "DESTROY"},   {10482, "DESTROY"},   {10483, "DESTROY"},   {10484, "DESTROY"},   {10485, "DESTROY"},
    {10486, "DESTROY"},   {10487, "DESTROY"},   {10488, "DESTROY"},   {10489, "DESTROY"},   {10490, "DESTROY"},
    {10491, "DESTROY"},   {10492, "DESTROY"},   {10493, "DESTROY"},   {10494, "DESTROY"},   {10495, "DESTROY"},
    {10496, "DESTROY"},   {10497, "DESTROY"},   {10498, "DESTROY"},   {10499, "DESTROY"},   {10500, "DESTROY"},
    {10501, "DESTROY"},   {10502, "DESTROY"},   {10503, "DESTROY"},   {10504, "DESTROY"},   {10505, "DESTROY"},
    {10506, "DESTROY"},   {10507, "DESTROY"},   {10508, "DESTROY"},   {10509, "DESTROY"},   {10510, "DESTROY"},
    {10511, "DESTROY"},   {10512, "DESTROY"},   {10513, "DESTROY"},   {10514, "DESTROY"},   {10515, "DESTROY"},
    {10516, "DESTROY"},   {10517, "DESTROY"},   {10518, "DESTROY"},   {10519, "DESTROY"},   {10520, "DESTROY"},
    {10521, "DESTROY"},   {10522, "DESTROY"},   {10523, "DESTROY"},   {10524, "DESTROY"},   {10525, "DESTROY"},
    {10526, "DESTROY"},   {10527, "DESTROY"},   {10528, "DESTROY"},   {10529, "DESTROY"},   {10530, "DESTROY"},
    {10531, "DESTROY"},   {10532, "DESTROY"},   {10533, "DESTROY"},   {10534, "DESTROY"},   {10535, "DESTROY"},
    {10536, "DESTROY"},   {10537, "DESTROY"},   {10538, "DESTROY"},   {10539, "DESTROY"},   {10540, "DESTROY"},
    {10541, "DESTROY"},   {10542, "DESTROY"},   {10543, "DESTROY"},   {10544, "DESTROY"},   {10545, "DESTROY"},
    {10546, "DESTROY"},   {10547, "DESTROY"},   {10548, "DESTROY"},   {10549, "DESTROY"},   {10550, "DESTROY"},
    {10551, "DESTROY"},   {10552, "DESTROY"},   {10553, "DESTROY"},   {10554, "DESTROY"},   {10555, "DESTROY"},
    {10556, "DESTROY"},   {10557, "DESTROY"},   {10558, "DESTROY"},   {10559, "DESTROY"},   {10560, "DESTROY"},
    {10561, "DESTROY"},   {10562, "DESTROY"},   {10563, "DESTROY"},   {10564, "DESTROY"},   {10565, "DESTROY"},
    {10566, "DESTROY"},   {10567, "DESTROY"},   {10568, "DESTROY"},   {10569, "DESTROY"},   {10570, "DESTROY"},
    {10571, "DESTROY"},   {10572, "DESTROY"},   {10573, "DESTROY"},   {10574, "DESTROY"},   {10575, "DESTROY"},
    {10576, "DESTROY"},   {10577, "DESTROY"},   {10578, "DESTROY"},   {10579, "DESTROY"},   {10580, "DESTROY"},
    {10581, "DESTROY"},   {10582, "DESTROY"},   {10583, "DESTROY"},   {10584, "DESTROY"},   {10585, "DESTROY"},
    {10586, "DESTROY"},   {10587, "DESTROY"},   {10588, "DESTROY"},   {10589, "DESTROY"},   {10590, "DESTROY"},
    {10591, "DESTROY"},   {10592, "DESTROY"},   {10593, "DESTROY"},   {10594, "DESTROY"},   {10595, "DESTROY"},
    {10596, "DESTROY"},   {10597, "DESTROY"},   {10598, "DESTROY"},   {10599, "DESTROY"},   {10600, "DESTROY"},
    {10601, "DESTROY"},   {10602, "DESTROY"},   {10603, "DESTROY"},   {10604, "DESTROY"},   {10605, "DESTROY"},
    {10606, "DESTROY"},   {10607, "DESTROY"},   {10608, "DESTROY"},   {10609, "DESTROY"},   {10610, "DESTROY"},
    {10611, "DESTROY"},   {10612, "DESTROY"},   {10613, "DESTROY"},   {10614, "DESTROY"},   {10615, "DESTROY"},
    {10616, "DESTROY"},   {10617, "DESTROY"},   {10618, "DESTROY"},   {10619, "DESTROY"},   {10620, "DESTROY"},
    {10621, "DESTROY"},   {10622, "DESTROY"},   {10623, "DESTROY"},   {10624, "DESTROY"},   {10625, "DESTROY"},
    {10626, "DESTROY"},   {10627, "DESTROY"},   {10628, "DESTROY"},   {10629, "DESTROY"},   {10630, "DESTROY"},
    {10631, "DESTROY"},   {10632, "DESTROY"},   {10633, "DESTROY"},   {10634, "DESTROY"},   {10635, "DESTROY"},
    {10636, "DESTROY"},   {10637, "DESTROY"},   {10638, "DESTROY"},   {10639, "DESTROY"},   {10640, "DESTROY"},
    {10641, "DESTROY"},   {10642, "DESTROY"},   {10643, "DESTROY"},   {10644, "DESTROY"},   {10645, "DESTROY"},
    {10646, "DESTROY"},   {10647, "DESTROY"},   {10648, "DESTROY"},   {10649, "DESTROY"},   {10650, "DESTROY"},
    {10651, "DESTROY"},   {10652, "DESTROY"},   {10653, "DESTROY"},   {10654, "DESTROY"},   {10655, "DESTROY"},
    {10656, "DESTROY"},   {10657, "DESTROY"},   {10658, "DESTROY"},   {10659, "DESTROY"},   {10660, "DESTROY"},
    {10661, "DESTROY"},   {10662, "DESTROY"},   {10663, "DESTROY"},   {10664, "DESTROY"},   {10665, "DESTROY"},
    {10666, "DESTROY"},   {10667, "DESTROY"},   {10668, "DESTROY"},   {10669, "DESTROY"},   {10670, "DESTROY"},
    {10671, "DESTROY"},   {10672, "DESTROY"},   {10673, "DESTROY"},   {10674, "DESTROY"},   {10675, "DESTROY"},
    {10676, "DESTROY"},   {10677, "DESTROY"},   {10678, "DESTROY"},   {10679, "DESTROY"},   {10680, "DESTROY"},
    {10681, "DESTROY"},   {10682, "DESTROY"},   {10683, "DESTROY"},   {10684, "DESTROY"},   {10685, "DESTROY"},
    {10686, "DESTROY"},   {10687, "DESTROY"},   {10688, "DESTROY"},   {10689, "DESTROY"},   {10690, "DESTROY"},
    {10691, "DESTROY"},   {10692, "DESTROY"},   {10693, "DESTROY"},   {10694, "DESTROY"},   {10695, "DESTROY"},
    {10696, "DESTROY"},   {10697, "DESTROY"},   {10698, "DESTROY"},   {10699, "DESTROY"},   {10700, "DESTROY"},
    {10701, "DESTROY"},   {10702, "DESTROY"},   {10703, "DESTROY"},   {10704, "DESTROY"},   {10705, "DESTROY"},
    {10706, "DESTROY"},   {10707, "DESTROY"},   {10708, "DESTROY"},   {10709, "DESTROY"},   {10710, "DESTROY"},
    {10711, "DESTROY"},   {10712, "DESTROY"},   {10713, "DESTROY"},   {10714, "DESTROY"},   {10715, "DESTROY"},
    {10716, "DESTROY"},   {10717, "DESTROY"},   {10718, "DESTROY"},   {10719, "DESTROY"},   {10720, "DESTROY"},
    {10721, "DESTROY"},   {10722, "DESTROY"},   {10723, "DESTROY"},   {10724, "DESTROY"},   {10725, "DESTROY"},
    {10726, "DESTROY"},   {10727, "DESTROY"},   {10728, "DESTROY"},   {10729, "DESTROY"},   {10730, "DESTROY"},
    {10731, "DESTROY"},   {10732, "DESTROY"},   {10733, "DESTROY"},   {10734, "DESTROY"},   {10735, "DESTROY"},
    {10736, "DESTROY"},   {10737, "DESTROY"},   {10738, "DESTROY"},   {10739, "DESTROY"},   {10740, "DESTROY"},
    {10741, "DESTROY"},   {10742, "DESTROY"},   {10743, "DESTROY"},   {10744, "DESTROY"},   {10745, "DESTROY"},
    {10746, "DESTROY"},   {10747, "DESTROY"},   {10748, "DESTROY"},   {10749, "DESTROY"},   {10750, "DESTROY"},
    {10751, "DESTROY"},   {10752, "DESTROY"},   {10753, "DESTROY"},   {10754, "DESTROY"},   {10755, "DESTROY"},
    {10756, "DESTROY"},   {10757, "DESTROY"},   {10758, "DESTROY"},   {10759, "DESTROY"},   {10760, "DESTROY"},
    {10761, "DESTROY"},   {10762, "DESTROY"},   {10763, "DESTROY"},   {10764, "DESTROY"},   {10765, "DESTROY"},
    {10766, "DESTROY"},   {10767, "DESTROY"},   {10768, "DESTROY"},   {10769, "DESTROY"},   {10770, "DESTROY"},
    {10771, "DESTROY"},   {10772, "DESTROY"},   {10773, "DESTROY"},   {10774, "DESTROY"},   {10775, "DESTROY"},
    {10776, "DESTROY"},   {10777, "DESTROY"},   {10778, "DESTROY"},   {10779, "DESTROY"},   {10780, "DESTROY"},
    {10781, "DESTROY"},   {10782, "DESTROY"},   {10783, "DESTROY"},   {10784, "DESTROY"},   {10785, "DESTROY"},
    {10786, "DESTROY"},   {10787, "DESTROY"},   {10788, "DESTROY"},   {10789, "DESTROY"},   {10790, "DESTROY"},
    {10791, "DESTROY"},   {10792, "DESTROY"},   {11067, "DESTROY"},   {11594, "DESTROY"},   {11595, "DESTROY"},
    {11596, "DESTROY"},   {11597, "DESTROY"},   {11615, "BLOCK"},     {11625, "DESTROY"},   {11628, "DESTROY"},
    {11629, "DESTROY"},   {11630, "DESTROY"},   {11631, "DESTROY"},   {11632, "DESTROY"},   {11633, "DESTROY"},
    {11634, "DESTROY"},   {11635, "DESTROY"},   {11636, "DESTROY"},   {11637, "DESTROY"},   {11638, "DESTROY"},
    {11639, "DESTROY"},   {11640, "DESTROY"},   {11641, "DESTROY"},   {11642, "DESTROY"},   {11643, "DESTROY"},
    {11644, "DESTROY"},   {11645, "DESTROY"},   {11646, "DESTROY"},   {11647, "DESTROY"},   {11738, "DESTROY"},
    {11739, "DESTROY"},   {11740, "DESTROY"},   {11741, "DESTROY"},   {11742, "DESTROY"},   {11743, "DESTROY"},
    {11744, "DESTROY"},   {11745, "DESTROY"},   {11746, "DESTROY"},   {11747, "DESTROY"},   {11748, "DESTROY"},
    {11749, "DESTROY"},   {11750, "DESTROY"},   {11751, "DESTROY"},   {11752, "DESTROY"},   {11753, "DESTROY"},
    {11754, "DESTROY"},   {11755, "DESTROY"},   {11756, "DESTROY"},   {11757, "DESTROY"},   {11758, "DESTROY"},
    {11759, "DESTROY"},   {11760, "DESTROY"},   {11761, "DESTROY"},   {11762, "DESTROY"},   {11763, "DESTROY"},
    {11764, "DESTROY"},   {11765, "DESTROY"},   {11766, "DESTROY"},   {11767, "DESTROY"},   {11768, "DESTROY"},
    {11769, "DESTROY"},   {11770, "DESTROY"},   {11771, "DESTROY"},   {11772, "DESTROY"},   {11773, "DESTROY"},
    {11774, "DESTROY"},   {11775, "DESTROY"},   {11776, "DESTROY"},   {11777, "DESTROY"},   {11778, "DESTROY"},
    {11779, "DESTROY"},   {11780, "DESTROY"},   {11781, "DESTROY"},   {11782, "DESTROY"},   {11783, "DESTROY"},
    {11784, "DESTROY"},   {11785, "DESTROY"},   {11786, "DESTROY"},   {11787, "DESTROY"},   {11788, "DESTROY"},
    {11789, "DESTROY"},   {11790, "DESTROY"},   {11791, "DESTROY"},   {11792, "DESTROY"},   {11793, "DESTROY"},
    {11794, "DESTROY"},   {11795, "DESTROY"},   {11796, "DESTROY"},   {11797, "DESTROY"},   {11798, "DESTROY"},
    {11799, "DESTROY"},   {11800, "DESTROY"},   {11801, "DESTROY"},   {11802, "DESTROY"},   {11803, "DESTROY"},
    {11804, "DESTROY"},   {11805, "DESTROY"},   {11806, "DESTROY"},   {11807, "DESTROY"},   {11808, "DESTROY"},
    {11809, "DESTROY"},   {11810, "DESTROY"},   {11811, "DESTROY"},   {11812, "DESTROY"},   {11813, "DESTROY"},
    {11814, "DESTROY"},   {11815, "DESTROY"},   {11816, "DESTROY"},   {11817, "DESTROY"},   {11818, "DESTROY"},
    {11819, "DESTROY"},   {11820, "DESTROY"},   {11821, "DESTROY"},   {11822, "DESTROY"},   {11823, "DESTROY"},
    {11824, "DESTROY"},   {11825, "DESTROY"},   {11826, "DESTROY"},   {11827, "DESTROY"},   {11828, "DESTROY"},
    {11829, "DESTROY"},   {11830, "DESTROY"},   {11831, "DESTROY"},   {11832, "DESTROY"},   {11833, "DESTROY"},
    {11834, "DESTROY"},   {11835, "DESTROY"},   {11836, "DESTROY"},   {11837, "DESTROY"},   {11838, "DESTROY"},
    {11839, "DESTROY"},   {11840, "DESTROY"},   {11841, "DESTROY"},   {11842, "DESTROY"},   {11843, "DESTROY"},
    {11844, "DESTROY"},   {11845, "DESTROY"},   {11846, "DESTROY"},   {11847, "DESTROY"},   {11848, "DESTROY"},
    {11849, "DESTROY"},   {11850, "DESTROY"},   {11851, "DESTROY"},   {11852, "DESTROY"},   {11853, "DESTROY"},
    {11854, "DESTROY"},   {11855, "DESTROY"},   {11856, "DESTROY"},   {11857, "DESTROY"},   {11858, "DESTROY"},
    {11859, "DESTROY"},   {11860, "DESTROY"},   {11861, "DESTROY"},   {11862, "DESTROY"},   {11863, "DESTROY"},
    {11864, "DESTROY"},   {11865, "DESTROY"},   {11866, "DESTROY"},   {11867, "DESTROY"},   {11868, "DESTROY"},
    {11869, "DESTROY"},   {11870, "DESTROY"},   {11871, "DESTROY"},   {11872, "DESTROY"},   {11873, "DESTROY"},
    {11874, "DESTROY"},   {11875, "DESTROY"},   {11876, "DESTROY"},   {11877, "DESTROY"},   {11878, "DESTROY"},
    {11879, "DESTROY"},   {11880, "DESTROY"},   {11881, "DESTROY"},   {12784, "DESTROY"},   {12785, "DESTROY"},
    {12786, "DESTROY"},   {12787, "DESTROY"},   {12788, "DESTROY"},   {12789, "DESTROY"},   {12790, "DESTROY"},
    {12791, "DESTROY"},   {12792, "DESTROY"},   {12793, "DESTROY"},   {12794, "DESTROY"},   {12795, "DESTROY"},
    {12796, "DESTROY"},   {12797, "DESTROY"},   {12798, "DESTROY"},   {12799, "DESTROY"},   {12800, "DESTROY"},
    {12801, "DESTROY"},   {12802, "DESTROY"},   {12803, "DESTROY"},   {12804, "DESTROY"},   {12805, "DESTROY"},
    {12806, "DESTROY"},   {12807, "DESTROY"},   {12808, "DESTROY"},   {12809, "DESTROY"},   {12810, "DESTROY"},
    {12811, "DESTROY"},   {12812, "DESTROY"},   {12813, "DESTROY"},   {12814, "DESTROY"},   {12815, "DESTROY"},
    {12816, "DESTROY"},   {12817, "DESTROY"},   {12818, "DESTROY"},   {12819, "DESTROY"},   {12820, "DESTROY"},
    {12821, "DESTROY"},   {12822, "DESTROY"},   {12823, "DESTROY"},   {12824, "DESTROY"},   {12825, "DESTROY"},
    {12826, "DESTROY"},   {12827, "DESTROY"},   {12828, "DESTROY"},   {12829, "DESTROY"},   {12830, "DESTROY"},
    {12831, "DESTROY"},   {12832, "DESTROY"},   {12833, "DESTROY"},   {12834, "DESTROY"},   {12835, "DESTROY"},
    {12836, "DESTROY"},   {12837, "DESTROY"},   {12838, "DESTROY"},   {12839, "DESTROY"},   {12840, "DESTROY"},
    {12841, "DESTROY"},   {12842, "DESTROY"},   {12843, "DESTROY"},   {12844, "DESTROY"},   {12845, "DESTROY"},
    {12846, "DESTROY"},   {12847, "DESTROY"},   {12848, "DESTROY"},   {12849, "DESTROY"},   {12850, "DESTROY"},
    {12851, "DESTROY"},   {12852, "DESTROY"},   {12853, "DESTROY"},   {12854, "DESTROY"},   {12855, "DESTROY"},
    {12856, "DESTROY"},   {12857, "DESTROY"},   {12858, "DESTROY"},   {12859, "DESTROY"},   {12860, "DESTROY"},
    {12861, "DESTROY"},   {12862, "DESTROY"},   {12863, "DESTROY"},   {12864, "DESTROY"},   {12865, "DESTROY"},
    {12866, "DESTROY"},   {12867, "DESTROY"},   {12868, "DESTROY"},   {12869, "DESTROY"},   {12870, "DESTROY"},
    {12871, "DESTROY"},   {12872, "DESTROY"},   {12873, "DESTROY"},   {12874, "DESTROY"},   {12875, "DESTROY"},
    {12876, "DESTROY"},   {12877, "DESTROY"},   {12878, "DESTROY"},   {12879, "DESTROY"},   {12880, "DESTROY"},
    {12881, "DESTROY"},   {12882, "DESTROY"},   {12883, "DESTROY"},   {12884, "DESTROY"},   {12885, "DESTROY"},
    {12886, "DESTROY"},   {12887, "DESTROY"},   {12888, "DESTROY"},   {12889, "DESTROY"},   {12890, "DESTROY"},
    {12891, "DESTROY"},   {12892, "DESTROY"},   {12893, "DESTROY"},   {12894, "DESTROY"},   {12895, "DESTROY"},
    {12896, "DESTROY"},   {12897, "DESTROY"},   {12898, "DESTROY"},   {12899, "DESTROY"},   {12900, "DESTROY"},
    {12901, "DESTROY"},   {12902, "DESTROY"},   {12903, "DESTROY"},   {12904, "DESTROY"},   {12905, "DESTROY"},
    {12906, "DESTROY"},   {12907, "DESTROY"},   {12908, "DESTROY"},   {12909, "DESTROY"},   {12910, "DESTROY"},
    {12911, "DESTROY"},   {12912, "DESTROY"},   {12913, "DESTROY"},   {12914, "DESTROY"},   {12915, "DESTROY"},
    {12916, "DESTROY"},   {12917, "DESTROY"},   {12918, "DESTROY"},   {12919, "DESTROY"},   {12920, "DESTROY"},
    {12921, "DESTROY"},   {12922, "DESTROY"},   {12923, "DESTROY"},   {12924, "DESTROY"},   {12925, "DESTROY"},
    {12926, "DESTROY"},   {12927, "DESTROY"},   {12928, "DESTROY"},   {12929, "DESTROY"},   {12930, "DESTROY"},
    {12931, "DESTROY"},   {12932, "DESTROY"},   {12933, "DESTROY"},   {12934, "DESTROY"},   {12935, "DESTROY"},
    {12936, "DESTROY"},   {12937, "DESTROY"},   {12938, "DESTROY"},   {12939, "DESTROY"},   {12940, "DESTROY"},
    {12941, "DESTROY"},   {12942, "DESTROY"},   {12943, "DESTROY"},   {12944, "DESTROY"},   {12945, "DESTROY"},
    {12946, "DESTROY"},   {12947, "DESTROY"},   {12948, "DESTROY"},   {12949, "DESTROY"},   {12950, "DESTROY"},
    {12951, "DESTROY"},   {12952, "DESTROY"},   {12953, "DESTROY"},   {12954, "DESTROY"},   {12955, "DESTROY"},
    {12956, "DESTROY"},   {12957, "DESTROY"},   {12958, "DESTROY"},   {12959, "DESTROY"},   {12960, "DESTROY"},
    {12961, "DESTROY"},   {12962, "DESTROY"},   {12963, "DESTROY"},   {12964, "DESTROY"},   {12965, "DESTROY"},
    {12966, "DESTROY"},   {12967, "DESTROY"},   {12968, "DESTROY"},   {12969, "DESTROY"},   {12970, "DESTROY"},
    {12971, "DESTROY"},   {12972, "DESTROY"},   {12973, "DESTROY"},   {12974, "DESTROY"},   {12975, "DESTROY"},
    {12976, "DESTROY"},   {12977, "DESTROY"},   {12978, "DESTROY"},   {12979, "DESTROY"},   {12980, "DESTROY"},
    {12981, "DESTROY"},   {12982, "DESTROY"},   {12983, "DESTROY"},   {12984, "DESTROY"},   {12985, "DESTROY"},
    {12986, "DESTROY"},   {12987, "DESTROY"},   {12988, "DESTROY"},   {12989, "DESTROY"},   {12990, "DESTROY"},
    {12991, "DESTROY"},   {12992, "DESTROY"},   {12993, "DESTROY"},   {12994, "DESTROY"},   {12995, "DESTROY"},
    {12996, "DESTROY"},   {12997, "DESTROY"},   {12998, "DESTROY"},   {12999, "DESTROY"},   {13000, "DESTROY"},
    {13001, "DESTROY"},   {13002, "DESTROY"},   {13003, "DESTROY"},   {13004, "DESTROY"},   {13005, "DESTROY"},
    {13006, "DESTROY"},   {13007, "DESTROY"},   {13008, "DESTROY"},   {13009, "DESTROY"},   {13010, "DESTROY"},
    {13011, "DESTROY"},   {13012, "DESTROY"},   {13013, "DESTROY"},   {13014, "DESTROY"},   {13015, "DESTROY"},
    {13016, "DESTROY"},   {13017, "DESTROY"},   {13018, "DESTROY"},   {13019, "DESTROY"},   {13020, "DESTROY"},
    {13021, "DESTROY"},   {13022, "DESTROY"},   {13023, "DESTROY"},   {13024, "DESTROY"},   {13025, "DESTROY"},
    {13026, "DESTROY"},   {13027, "DESTROY"},   {13028, "DESTROY"},   {13029, "DESTROY"},   {13030, "DESTROY"},
    {13031, "DESTROY"},   {13032, "DESTROY"},   {13033, "DESTROY"},   {13034, "DESTROY"},   {13035, "DESTROY"},
    {13036, "DESTROY"},   {13037, "DESTROY"},   {13038, "DESTROY"},   {13039, "DESTROY"},   {13040, "DESTROY"},
    {13041, "DESTROY"},   {13042, "DESTROY"},   {13043, "DESTROY"},   {13044, "DESTROY"},   {13045, "DESTROY"},
    {13046, "DESTROY"},   {13047, "DESTROY"},   {13048, "DESTROY"},   {13049, "DESTROY"},   {13050, "DESTROY"},
    {13051, "DESTROY"},   {13052, "DESTROY"},   {13053, "DESTROY"},   {13054, "DESTROY"},   {13055, "DESTROY"},
    {13056, "DESTROY"},   {13057, "DESTROY"},   {13058, "DESTROY"},   {13059, "DESTROY"},   {13060, "DESTROY"},
    {13061, "DESTROY"},   {13062, "DESTROY"},   {13063, "DESTROY"},   {13064, "DESTROY"},   {13065, "DESTROY"},
    {13066, "DESTROY"},   {13067, "DESTROY"},   {13068, "DESTROY"},   {13069, "DESTROY"},   {13070, "DESTROY"},
    {13071, "DESTROY"},   {13072, "DESTROY"},   {13073, "DESTROY"},   {13074, "DESTROY"},   {13075, "DESTROY"},
    {13076, "DESTROY"},   {13077, "DESTROY"},   {13078, "DESTROY"},   {13079, "DESTROY"},   {13080, "DESTROY"},
    {13081, "DESTROY"},   {13082, "DESTROY"},   {13083, "DESTROY"},   {13084, "DESTROY"},   {13085, "DESTROY"},
    {13086, "DESTROY"},   {13087, "DESTROY"},   {13088, "DESTROY"},   {13089, "DESTROY"},   {13090, "DESTROY"},
    {13091, "DESTROY"},   {13092, "DESTROY"},   {13093, "DESTROY"},   {13094, "DESTROY"},   {13095, "DESTROY"},
    {13096, "DESTROY"},   {13097, "DESTROY"},   {13098, "DESTROY"},   {13099, "DESTROY"},   {13100, "DESTROY"},
    {13101, "DESTROY"},   {13102, "DESTROY"},   {13103, "DESTROY"},   {13104, "DESTROY"},   {13105, "DESTROY"},
    {13106, "DESTROY"},   {13107, "DESTROY"},   {13108, "DESTROY"},   {13109, "DESTROY"},   {13110, "DESTROY"},
    {13111, "DESTROY"},   {13112, "DESTROY"},   {13113, "DESTROY"},   {13114, "DESTROY"},   {13115, "DESTROY"},
    {13116, "DESTROY"},   {13117, "DESTROY"},   {13118, "DESTROY"},   {13119, "DESTROY"},   {13120, "DESTROY"},
    {13121, "DESTROY"},   {13122, "DESTROY"},   {13123, "DESTROY"},   {13124, "DESTROY"},   {13125, "DESTROY"},
    {13126, "DESTROY"},   {13127, "DESTROY"},   {13128, "DESTROY"},   {13129, "DESTROY"},   {13130, "DESTROY"},
    {13131, "DESTROY"},   {13132, "DESTROY"},   {13133, "DESTROY"},   {13134, "DESTROY"},   {13135, "DESTROY"},
    {13136, "DESTROY"},   {13137, "DESTROY"},   {13138, "DESTROY"},   {13139, "DESTROY"},   {13140, "DESTROY"},
    {13141, "DESTROY"},   {13142, "DESTROY"},   {13143, "DESTROY"},   {13144, "DESTROY"},   {13145, "DESTROY"},
    {13146, "DESTROY"},   {13147, "DESTROY"},   {13148, "DESTROY"},   {13149, "DESTROY"},   {13150, "DESTROY"},
    {13151, "DESTROY"},   {13152, "DESTROY"},   {13153, "DESTROY"},   {13154, "DESTROY"},   {13155, "DESTROY"},
    {13156, "DESTROY"},   {13157, "DESTROY"},   {13158, "DESTROY"},   {13159, "DESTROY"},   {13160, "DESTROY"},
    {13161, "DESTROY"},   {13162, "DESTROY"},   {13163, "DESTROY"},   {13164, "DESTROY"},   {13165, "DESTROY"},
    {13166, "DESTROY"},   {13167, "DESTROY"},   {13168, "DESTROY"},   {13169, "DESTROY"},   {13170, "DESTROY"},
    {13171, "DESTROY"},   {13172, "DESTROY"},   {13173, "DESTROY"},   {13174, "DESTROY"},   {13175, "DESTROY"},
    {13176, "DESTROY"},   {13177, "DESTROY"},   {13178, "DESTROY"},   {13179, "DESTROY"},   {13180, "DESTROY"},
    {13181, "DESTROY"},   {13182, "DESTROY"},   {13183, "DESTROY"},   {13184, "DESTROY"},   {13185, "DESTROY"},
    {13186, "DESTROY"},   {13187, "DESTROY"},   {13188, "DESTROY"},   {13189, "DESTROY"},   {13190, "DESTROY"},
    {13191, "DESTROY"},   {13192, "DESTROY"},   {13193, "DESTROY"},   {13194, "DESTROY"},   {13195, "DESTROY"},
    {13196, "DESTROY"},   {13197, "DESTROY"},   {13198, "DESTROY"},   {13199, "DESTROY"},   {13200, "DESTROY"},
    {13201, "DESTROY"},   {13202, "DESTROY"},   {13203, "DESTROY"},   {13204, "DESTROY"},   {13205, "DESTROY"},
    {13206, "DESTROY"},   {13207, "DESTROY"},   {13208, "DESTROY"},   {13209, "DESTROY"},   {13210, "DESTROY"},
    {13211, "DESTROY"},   {13212, "DESTROY"},   {13213, "DESTROY"},   {13214, "DESTROY"},   {13215, "DESTROY"},
    {13216, "DESTROY"},   {13217, "DESTROY"},   {13218, "DESTROY"},   {13219, "DESTROY"},   {13220, "DESTROY"},
    {13221, "DESTROY"},   {13222, "DESTROY"},   {13223, "DESTROY"},   {13224, "DESTROY"},   {13225, "DESTROY"},
    {13226, "DESTROY"},   {13227, "DESTROY"},   {13228, "DESTROY"},   {13229, "DESTROY"},   {13230, "DESTROY"},
    {13231, "DESTROY"},   {13232, "DESTROY"},   {13233, "DESTROY"},   {13234, "DESTROY"},   {13235, "DESTROY"},
    {13236, "DESTROY"},   {13237, "DESTROY"},   {13238, "DESTROY"},   {13239, "DESTROY"},   {13240, "DESTROY"},
    {13241, "DESTROY"},   {13242, "DESTROY"},   {13243, "DESTROY"},   {13244, "DESTROY"},   {13245, "DESTROY"},
    {13246, "DESTROY"},   {13247, "DESTROY"},   {13248, "DESTROY"},   {13249, "DESTROY"},   {13250, "DESTROY"},
    {13251, "DESTROY"},   {13252, "DESTROY"},   {13253, "DESTROY"},   {13254, "DESTROY"},   {13255, "DESTROY"},
    {13256, "DESTROY"},   {13257, "DESTROY"},   {13258, "DESTROY"},   {13259, "DESTROY"},   {13260, "DESTROY"},
    {13261, "DESTROY"},   {13262, "DESTROY"},   {13263, "DESTROY"},   {13264, "DESTROY"},   {13265, "DESTROY"},
    {13266, "DESTROY"},   {13267, "DESTROY"},   {13268, "DESTROY"},   {13269, "DESTROY"},   {13270, "DESTROY"},
    {13271, "DESTROY"},   {13272, "DESTROY"},   {13273, "DESTROY"},   {13274, "DESTROY"},   {13275, "DESTROY"},
    {13276, "DESTROY"},   {13277, "DESTROY"},   {13278, "DESTROY"},   {13279, "DESTROY"},   {13280, "DESTROY"},
    {13281, "DESTROY"},   {13282, "DESTROY"},   {13283, "DESTROY"},   {13284, "DESTROY"},   {13285, "DESTROY"},
    {13286, "DESTROY"},   {13287, "DESTROY"},   {13288, "DESTROY"},   {13289, "DESTROY"},   {13290, "DESTROY"},
    {13291, "DESTROY"},   {13292, "DESTROY"},   {13293, "DESTROY"},   {13294, "DESTROY"},   {13295, "DESTROY"},
    {13296, "DESTROY"},   {13297, "DESTROY"},   {13298, "DESTROY"},   {13299, "DESTROY"},   {13300, "DESTROY"},
    {13301, "DESTROY"},   {13302, "DESTROY"},   {13303, "DESTROY"},   {13304, "DESTROY"},   {13305, "DESTROY"},
    {13306, "DESTROY"},   {13307, "DESTROY"},   {13308, "DESTROY"},   {13309, "DESTROY"},   {13310, "DESTROY"},
    {13311, "DESTROY"},   {13312, "DESTROY"},   {13313, "DESTROY"},   {13314, "DESTROY"},   {13315, "DESTROY"},
    {13316, "DESTROY"},   {13317, "DESTROY"},   {13318, "DESTROY"},   {13319, "DESTROY"},   {13320, "DESTROY"},
    {13321, "DESTROY"},   {13322, "DESTROY"},   {13323, "DESTROY"},   {13324, "DESTROY"},   {13325, "DESTROY"},
    {13326, "DESTROY"},   {13327, "DESTROY"},   {13328, "DESTROY"},   {13329, "DESTROY"},   {13330, "DESTROY"},
    {13331, "DESTROY"},   {13332, "DESTROY"},   {13333, "DESTROY"},   {13334, "DESTROY"},   {13335, "DESTROY"},
    {13336, "DESTROY"},   {13337, "DESTROY"},   {13338, "DESTROY"},   {13339, "DESTROY"},   {13340, "DESTROY"},
    {13341, "DESTROY"},   {13342, "DESTROY"},   {13343, "DESTROY"},   {13344, "DESTROY"},   {13345, "DESTROY"},
    {13346, "DESTROY"},   {13347, "DESTROY"},   {13348, "DESTROY"},   {13349, "DESTROY"},   {13350, "DESTROY"},
    {13351, "DESTROY"},   {13352, "DESTROY"},   {13353, "DESTROY"},   {13354, "DESTROY"},   {13355, "DESTROY"},
    {13356, "DESTROY"},   {13357, "DESTROY"},   {13358, "DESTROY"},   {13359, "DESTROY"},   {13360, "DESTROY"},
    {13361, "DESTROY"},   {13362, "DESTROY"},   {13363, "DESTROY"},   {13364, "DESTROY"},   {13365, "DESTROY"},
    {13366, "DESTROY"},   {13367, "DESTROY"},   {13368, "DESTROY"},   {13369, "DESTROY"},   {13370, "DESTROY"},
    {13371, "DESTROY"},   {13372, "DESTROY"},   {13373, "DESTROY"},   {13374, "DESTROY"},   {13375, "BLOCK"},
    {13376, "BLOCK"},     {13377, "BLOCK"},     {13378, "BLOCK"},     {13379, "BLOCK"},     {13380, "BLOCK"},
    {13381, "BLOCK"},     {13382, "BLOCK"},     {13383, "BLOCK"},     {13384, "BLOCK"},     {13385, "BLOCK"},
    {13386, "BLOCK"},     {13411, "DESTROY"},   {13412, "DESTROY"},   {13413, "DESTROY"},   {13414, "DESTROY"},
    {13415, "DESTROY"},   {13416, "DESTROY"},   {13417, "DESTROY"},   {13418, "DESTROY"},   {13419, "DESTROY"},
    {13420, "DESTROY"},   {13421, "DESTROY"},   {13422, "DESTROY"},   {13423, "DESTROY"},   {13424, "DESTROY"},
    {13425, "DESTROY"},   {13426, "DESTROY"},   {13427, "DESTROY"},   {13428, "DESTROY"},   {13429, "DESTROY"},
    {13430, "DESTROY"},   {13431, "DESTROY"},   {13432, "DESTROY"},   {13433, "DESTROY"},   {13434, "DESTROY"},
    {13435, "DESTROY"},   {13436, "DESTROY"},   {13437, "DESTROY"},   {13438, "DESTROY"},   {13439, "DESTROY"},
    {13440, "DESTROY"},   {13441, "DESTROY"},   {13442, "DESTROY"},   {13443, "DESTROY"},   {13444, "DESTROY"},
    {13445, "DESTROY"},   {13446, "DESTROY"},   {13447, "DESTROY"},   {13448, "DESTROY"},   {13449, "DESTROY"},
    {13450, "DESTROY"},   {13451, "DESTROY"},   {13452, "DESTROY"},   {13453, "DESTROY"},   {13454, "DESTROY"},
    {13455, "DESTROY"},   {13456, "DESTROY"},   {13457, "DESTROY"},   {13458, "DESTROY"},   {14793, "BLOCK"},
    {14794, "BLOCK"},     {15587, "DESTROY"},   {15588, "DESTROY"},   {15589, "DESTROY"},   {15590, "DESTROY"},
    {15591, "DESTROY"},   {15592, "DESTROY"},   {15593, "DESTROY"},   {15594, "DESTROY"},   {15595, "DESTROY"},
    {15596, "DESTROY"},   {15597, "DESTROY"},   {15598, "DESTROY"},   {16796, "DESTROY"},   {16797, "DESTROY"},
    {16798, "DESTROY"},   {16799, "DESTROY"},   {16800, "DESTROY"},   {16801, "DESTROY"},   {16802, "DESTROY"},
    {16803, "DESTROY"},   {16804, "DESTROY"},   {16805, "DESTROY"},   {16806, "DESTROY"},   {16807, "DESTROY"},
    {16808, "DESTROY"},   {16809, "DESTROY"},   {16810, "DESTROY"},   {16811, "DESTROY"},   {16812, "DESTROY"},
    {16813, "DESTROY"},   {16814, "DESTROY"},   {16815, "DESTROY"},   {16816, "DESTROY"},   {16817, "DESTROY"},
    {16818, "DESTROY"},   {16819, "DESTROY"},   {16820, "DESTROY"},   {16821, "DESTROY"},   {16822, "DESTROY"},
    {16823, "DESTROY"},   {16824, "DESTROY"},   {16825, "DESTROY"},   {16826, "DESTROY"},   {16827, "DESTROY"},
    {16828, "DESTROY"},   {16829, "DESTROY"},   {16830, "DESTROY"},   {16831, "DESTROY"},   {16832, "DESTROY"},
    {16833, "DESTROY"},   {16834, "DESTROY"},   {16835, "DESTROY"},   {16836, "DESTROY"},   {16837, "DESTROY"},
    {16838, "DESTROY"},   {16839, "DESTROY"},   {16840, "DESTROY"},   {16841, "DESTROY"},   {16842, "DESTROY"},
    {16843, "DESTROY"},   {16844, "DESTROY"},   {16845, "DESTROY"},   {16846, "DESTROY"},   {16847, "DESTROY"},
    {16848, "DESTROY"},   {16849, "DESTROY"},   {16850, "DESTROY"},   {16851, "DESTROY"},   {16852, "DESTROY"},
    {16853, "DESTROY"},   {16854, "DESTROY"},   {16855, "DESTROY"},   {16856, "DESTROY"},   {16857, "DESTROY"},
    {16858, "DESTROY"},   {16859, "DESTROY"},   {16860, "DESTROY"},   {16861, "DESTROY"},   {16862, "DESTROY"},
    {16863, "DESTROY"},   {16864, "DESTROY"},   {16865, "DESTROY"},   {16866, "DESTROY"},   {16867, "DESTROY"},
    {16868, "DESTROY"},   {16869, "DESTROY"},   {16870, "DESTROY"},   {16871, "DESTROY"},   {16872, "DESTROY"},
    {16873, "DESTROY"},   {16874, "DESTROY"},   {16875, "DESTROY"},   {16876, "DESTROY"},   {16877, "DESTROY"},
    {16878, "DESTROY"},   {16879, "DESTROY"},   {16880, "DESTROY"},   {16881, "DESTROY"},   {16882, "DESTROY"},
    {16883, "DESTROY"},   {16884, "DESTROY"},   {16885, "DESTROY"},   {16886, "DESTROY"},   {16887, "DESTROY"},
    {16888, "DESTROY"},   {16889, "DESTROY"},   {16890, "DESTROY"},   {16891, "DESTROY"},   {16892, "DESTROY"},
    {16893, "DESTROY"},   {16894, "DESTROY"},   {16895, "DESTROY"},   {16896, "DESTROY"},   {16897, "DESTROY"},
    {16898, "DESTROY"},   {16899, "DESTROY"},   {16900, "DESTROY"},   {16901, "DESTROY"},   {16902, "DESTROY"},
    {16903, "DESTROY"},   {16904, "DESTROY"},   {16905, "DESTROY"},   {16906, "DESTROY"},   {16907, "DESTROY"},
    {16908, "DESTROY"},   {16909, "DESTROY"},   {16910, "DESTROY"},   {16911, "DESTROY"},   {16912, "DESTROY"},
    {16913, "DESTROY"},   {16914, "DESTROY"},   {16915, "DESTROY"},   {16916, "DESTROY"},   {16917, "DESTROY"},
    {16918, "DESTROY"},   {16919, "DESTROY"},   {16920, "DESTROY"},   {16921, "DESTROY"},   {16922, "DESTROY"},
    {16923, "DESTROY"},   {16924, "DESTROY"},   {16925, "DESTROY"},   {16926, "DESTROY"},   {16927, "DESTROY"},
    {16928, "DESTROY"},   {16929, "DESTROY"},   {16930, "DESTROY"},   {16931, "DESTROY"},   {16932, "DESTROY"},
    {16933, "DESTROY"},   {16934, "DESTROY"},   {16935, "DESTROY"},   {16936, "DESTROY"},   {16937, "DESTROY"},
    {16938, "DESTROY"},   {16939, "DESTROY"},   {16940, "DESTROY"},   {16941, "DESTROY"},   {16942, "DESTROY"},
    {16943, "DESTROY"},   {16944, "DESTROY"},   {16945, "DESTROY"},   {16946, "DESTROY"},   {16947, "DESTROY"},
    {16948, "DESTROY"},   {16949, "DESTROY"},   {16950, "DESTROY"},   {16951, "DESTROY"},   {16952, "DESTROY"},
    {16953, "DESTROY"},   {16954, "DESTROY"},   {16955, "DESTROY"},   {16956, "DESTROY"},   {16957, "DESTROY"},
    {16958, "DESTROY"},   {16959, "DESTROY"},   {16960, "DESTROY"},   {16961, "DESTROY"},   {16962, "DESTROY"},
    {16963, "DESTROY"},   {16964, "DESTROY"},   {16965, "DESTROY"},   {16966, "DESTROY"},   {16967, "DESTROY"},
    {16968, "DESTROY"},   {16969, "DESTROY"},   {16970, "DESTROY"},   {16971, "DESTROY"},   {16972, "DESTROY"},
    {16973, "DESTROY"},   {16974, "DESTROY"},   {16975, "DESTROY"},   {16976, "DESTROY"},   {16977, "DESTROY"},
    {16978, "DESTROY"},   {16979, "DESTROY"},   {16980, "DESTROY"},   {16981, "DESTROY"},   {16982, "DESTROY"},
    {16983, "DESTROY"},   {16984, "DESTROY"},   {16985, "DESTROY"},   {16986, "DESTROY"},   {16987, "DESTROY"},
    {16988, "DESTROY"},   {16989, "DESTROY"},   {16990, "DESTROY"},   {16991, "DESTROY"},   {16992, "DESTROY"},
    {16993, "DESTROY"},   {16994, "DESTROY"},   {16995, "DESTROY"},   {16996, "DESTROY"},   {16997, "DESTROY"},
    {16998, "DESTROY"},   {16999, "DESTROY"},   {17000, "DESTROY"},   {17001, "DESTROY"},   {17002, "DESTROY"},
    {17003, "DESTROY"},   {17004, "DESTROY"},   {17005, "DESTROY"},   {17006, "DESTROY"},   {17007, "DESTROY"},
    {17008, "DESTROY"},   {17009, "DESTROY"},   {17010, "DESTROY"},   {17011, "DESTROY"},   {17012, "DESTROY"},
    {17013, "DESTROY"},   {17014, "DESTROY"},   {17015, "DESTROY"},   {17016, "DESTROY"},   {17017, "DESTROY"},
    {17018, "DESTROY"},   {17019, "DESTROY"},   {17020, "DESTROY"},   {17021, "DESTROY"},   {17022, "DESTROY"},
    {17023, "DESTROY"},   {17024, "DESTROY"},   {17025, "DESTROY"},   {17026, "DESTROY"},   {17027, "DESTROY"},
    {17028, "DESTROY"},   {17029, "DESTROY"},   {17030, "DESTROY"},   {17031, "DESTROY"},   {17032, "DESTROY"},
    {17033, "DESTROY"},   {17034, "DESTROY"},   {17035, "DESTROY"},   {17036, "DESTROY"},   {17037, "DESTROY"},
    {17038, "DESTROY"},   {17039, "DESTROY"},   {17040, "DESTROY"},   {17041, "DESTROY"},   {17042, "DESTROY"},
    {17043, "DESTROY"},   {17044, "DESTROY"},   {17045, "DESTROY"},   {17046, "DESTROY"},   {17047, "DESTROY"},
    {17048, "DESTROY"},   {17049, "DESTROY"},   {17050, "DESTROY"},   {17051, "DESTROY"},   {17052, "DESTROY"},
    {17053, "DESTROY"},   {17054, "DESTROY"},   {17055, "DESTROY"},   {17056, "DESTROY"},   {17057, "DESTROY"},
    {17058, "DESTROY"},   {17059, "DESTROY"},   {17060, "DESTROY"},   {17061, "DESTROY"},   {17062, "DESTROY"},
    {17063, "DESTROY"},   {17064, "DESTROY"},   {17065, "DESTROY"},   {17066, "DESTROY"},   {17067, "DESTROY"},
    {17068, "DESTROY"},   {17069, "DESTROY"},   {17070, "DESTROY"},   {17071, "DESTROY"},   {17072, "DESTROY"},
    {17073, "DESTROY"},   {17074, "DESTROY"},   {17075, "DESTROY"},   {17076, "DESTROY"},   {17077, "DESTROY"},
    {17078, "DESTROY"},   {17079, "DESTROY"},   {17080, "DESTROY"},   {17081, "DESTROY"},   {17082, "DESTROY"},
    {17083, "DESTROY"},   {17084, "DESTROY"},   {17085, "DESTROY"},   {17086, "DESTROY"},   {17087, "DESTROY"},
    {17088, "DESTROY"},   {17089, "DESTROY"},   {17090, "DESTROY"},   {17091, "DESTROY"},   {17092, "DESTROY"},
    {17093, "DESTROY"},   {17094, "DESTROY"},   {17095, "DESTROY"},   {17096, "DESTROY"},   {17097, "DESTROY"},
    {17098, "DESTROY"},   {17099, "DESTROY"},   {17100, "DESTROY"},   {17101, "DESTROY"},   {17102, "DESTROY"},
    {17103, "DESTROY"},   {17104, "DESTROY"},   {17105, "DESTROY"},   {17106, "DESTROY"},   {17107, "DESTROY"},
    {17108, "DESTROY"},   {17109, "DESTROY"},   {17110, "DESTROY"},   {17111, "DESTROY"},   {17112, "DESTROY"},
    {17113, "DESTROY"},   {17114, "DESTROY"},   {17115, "DESTROY"},   {17116, "DESTROY"},   {17117, "DESTROY"},
    {17118, "DESTROY"},   {17119, "DESTROY"},   {17120, "DESTROY"},   {17121, "DESTROY"},   {17122, "DESTROY"},
    {17123, "DESTROY"},   {17124, "DESTROY"},   {17125, "DESTROY"},   {17126, "DESTROY"},   {17127, "DESTROY"},
    {17128, "DESTROY"},   {17129, "DESTROY"},   {17130, "DESTROY"},   {17131, "DESTROY"},   {17132, "DESTROY"},
    {17133, "DESTROY"},   {17134, "DESTROY"},   {17135, "DESTROY"},   {17136, "DESTROY"},   {17137, "DESTROY"},
    {17138, "DESTROY"},   {17139, "DESTROY"},   {17140, "DESTROY"},   {17141, "DESTROY"},   {17142, "DESTROY"},
    {17143, "DESTROY"},   {17144, "DESTROY"},   {17145, "DESTROY"},   {17146, "DESTROY"},   {17147, "DESTROY"},
    {17148, "DESTROY"},   {17149, "DESTROY"},   {17150, "DESTROY"},   {17151, "DESTROY"},   {17152, "DESTROY"},
    {17153, "DESTROY"},   {17154, "DESTROY"},   {17155, "DESTROY"},   {17156, "DESTROY"},   {17157, "DESTROY"},
    {17158, "DESTROY"},   {17159, "DESTROY"},   {17160, "DESTROY"},   {17161, "DESTROY"},   {17162, "DESTROY"},
    {17163, "DESTROY"},   {17164, "DESTROY"},   {17165, "DESTROY"},   {17166, "DESTROY"},   {17167, "DESTROY"},
    {17168, "DESTROY"},   {17169, "DESTROY"},   {17170, "DESTROY"},   {17171, "DESTROY"},   {17172, "DESTROY"},
    {17173, "DESTROY"},   {17174, "DESTROY"},   {17175, "DESTROY"},   {17176, "DESTROY"},   {17177, "DESTROY"},
    {17178, "DESTROY"},   {17179, "DESTROY"},   {17180, "DESTROY"},   {17181, "DESTROY"},   {17182, "DESTROY"},
    {17183, "DESTROY"},   {17184, "DESTROY"},   {17185, "DESTROY"},   {17186, "DESTROY"},   {17187, "DESTROY"},
    {17188, "DESTROY"},   {17189, "DESTROY"},   {17190, "DESTROY"},   {17191, "DESTROY"},   {17192, "DESTROY"},
    {17193, "DESTROY"},   {17194, "DESTROY"},   {17195, "DESTROY"},   {17196, "DESTROY"},   {17197, "DESTROY"},
    {17198, "DESTROY"},   {17199, "DESTROY"},   {17200, "DESTROY"},   {17201, "DESTROY"},   {17202, "DESTROY"},
    {17203, "DESTROY"},   {17204, "DESTROY"},   {17205, "DESTROY"},   {17206, "DESTROY"},   {17207, "DESTROY"},
    {17208, "DESTROY"},   {17209, "DESTROY"},   {17210, "DESTROY"},   {17211, "DESTROY"},   {17212, "DESTROY"},
    {17213, "DESTROY"},   {17214, "DESTROY"},   {17215, "DESTROY"},   {17216, "DESTROY"},   {17217, "DESTROY"},
    {17218, "DESTROY"},   {17219, "DESTROY"},   {17220, "DESTROY"},   {17221, "DESTROY"},   {17222, "DESTROY"},
    {17223, "DESTROY"},   {17224, "DESTROY"},   {17225, "DESTROY"},   {17226, "DESTROY"},   {17227, "DESTROY"},
    {17228, "DESTROY"},   {17229, "DESTROY"},   {17230, "DESTROY"},   {17231, "DESTROY"},   {17232, "DESTROY"},
    {17233, "DESTROY"},   {17234, "DESTROY"},   {17235, "DESTROY"},   {17236, "DESTROY"},   {17237, "DESTROY"},
    {17238, "DESTROY"},   {17239, "DESTROY"},   {17240, "DESTROY"},   {17241, "DESTROY"},   {17242, "DESTROY"},
    {17243, "DESTROY"},   {17244, "DESTROY"},   {17245, "DESTROY"},   {17246, "DESTROY"},   {17247, "DESTROY"},
    {17248, "DESTROY"},   {17249, "DESTROY"},   {17250, "DESTROY"},   {17251, "DESTROY"},   {17252, "DESTROY"},
    {17253, "DESTROY"},   {17254, "DESTROY"},   {17255, "DESTROY"},   {17256, "DESTROY"},   {17257, "DESTROY"},
    {17258, "DESTROY"},   {17259, "DESTROY"},   {17260, "DESTROY"},   {17261, "DESTROY"},   {17262, "DESTROY"},
    {17263, "DESTROY"},   {17264, "DESTROY"},   {17265, "DESTROY"},   {17266, "DESTROY"},   {17267, "DESTROY"},
    {17268, "DESTROY"},   {17269, "DESTROY"},   {17270, "DESTROY"},   {17271, "DESTROY"},   {17272, "DESTROY"},
    {17273, "DESTROY"},   {17274, "DESTROY"},   {17275, "DESTROY"},   {17276, "DESTROY"},   {17277, "DESTROY"},
    {17278, "DESTROY"},   {17279, "DESTROY"},   {17280, "DESTROY"},   {17281, "DESTROY"},   {17282, "DESTROY"},
    {17283, "DESTROY"},   {17284, "DESTROY"},   {17285, "DESTROY"},   {17286, "DESTROY"},   {17287, "DESTROY"},
    {17288, "DESTROY"},   {17289, "DESTROY"},   {17290, "DESTROY"},   {17291, "DESTROY"},   {17292, "DESTROY"},
    {17293, "DESTROY"},   {17294, "DESTROY"},   {17295, "DESTROY"},   {17296, "DESTROY"},   {17297, "DESTROY"},
    {17298, "DESTROY"},   {17299, "DESTROY"},   {17300, "DESTROY"},   {17301, "DESTROY"},   {17302, "DESTROY"},
    {17303, "DESTROY"},   {17304, "DESTROY"},   {17305, "DESTROY"},   {17306, "DESTROY"},   {17307, "DESTROY"},
    {17308, "DESTROY"},   {17309, "DESTROY"},   {17310, "DESTROY"},   {17311, "DESTROY"},   {17312, "DESTROY"},
    {17313, "DESTROY"},   {17314, "DESTROY"},   {17315, "DESTROY"},   {17316, "DESTROY"},   {17317, "DESTROY"},
    {17318, "DESTROY"},   {17319, "DESTROY"},   {17320, "DESTROY"},   {17321, "DESTROY"},   {17322, "DESTROY"},
    {17323, "DESTROY"},   {17324, "DESTROY"},   {17325, "DESTROY"},   {17326, "DESTROY"},   {17327, "DESTROY"},
    {17328, "DESTROY"},   {17329, "DESTROY"},   {17330, "DESTROY"},   {17331, "DESTROY"},   {17332, "DESTROY"},
    {17333, "DESTROY"},   {17334, "DESTROY"},   {17335, "DESTROY"},   {17336, "DESTROY"},   {17337, "DESTROY"},
    {17338, "DESTROY"},   {17339, "DESTROY"},   {17340, "DESTROY"},   {17341, "DESTROY"},   {17342, "DESTROY"},
    {17343, "DESTROY"},   {17344, "DESTROY"},   {17345, "DESTROY"},   {17346, "DESTROY"},   {17347, "DESTROY"},
    {17348, "DESTROY"},   {17349, "DESTROY"},   {17350, "DESTROY"},   {17351, "DESTROY"},   {17352, "DESTROY"},
    {17353, "DESTROY"},   {17354, "DESTROY"},   {17355, "DESTROY"},   {17356, "DESTROY"},   {17357, "DESTROY"},
    {17358, "DESTROY"},   {17359, "DESTROY"},   {17360, "DESTROY"},   {17361, "DESTROY"},   {17362, "DESTROY"},
    {17363, "DESTROY"},   {17364, "DESTROY"},   {17365, "DESTROY"},   {17366, "DESTROY"},   {17367, "DESTROY"},
    {17368, "DESTROY"},   {17369, "DESTROY"},   {17370, "DESTROY"},   {17371, "DESTROY"},   {17372, "DESTROY"},
    {17373, "DESTROY"},   {17374, "DESTROY"},   {17375, "DESTROY"},   {17376, "DESTROY"},   {17377, "DESTROY"},
    {17378, "DESTROY"},   {17379, "DESTROY"},   {17380, "DESTROY"},   {17381, "DESTROY"},   {17382, "DESTROY"},
    {17383, "DESTROY"},   {17384, "DESTROY"},   {17385, "DESTROY"},   {17386, "DESTROY"},   {17387, "DESTROY"},
    {17388, "DESTROY"},   {17389, "DESTROY"},   {17390, "DESTROY"},   {17391, "DESTROY"},   {17392, "DESTROY"},
    {17393, "DESTROY"},   {17394, "DESTROY"},   {17395, "DESTROY"},   {17396, "DESTROY"},   {17397, "DESTROY"},
    {17398, "DESTROY"},   {17399, "DESTROY"},   {17400, "DESTROY"},   {17401, "DESTROY"},   {17402, "DESTROY"},
    {17403, "DESTROY"},   {17404, "DESTROY"},   {17405, "DESTROY"},   {17406, "DESTROY"},   {17407, "DESTROY"},
    {17408, "DESTROY"},   {17409, "DESTROY"},   {17410, "DESTROY"},   {17411, "DESTROY"},   {17412, "DESTROY"},
    {17413, "DESTROY"},   {17414, "DESTROY"},   {17415, "DESTROY"},   {17416, "DESTROY"},   {17417, "DESTROY"},
    {17418, "DESTROY"},   {17419, "DESTROY"},   {17420, "DESTROY"},   {17421, "DESTROY"},   {17422, "DESTROY"},
    {17423, "DESTROY"},   {17424, "DESTROY"},   {17425, "DESTROY"},   {17426, "DESTROY"},   {17427, "DESTROY"},
    {17428, "DESTROY"},   {17429, "DESTROY"},   {17430, "DESTROY"},   {17431, "DESTROY"},   {17432, "DESTROY"},
    {17433, "DESTROY"},   {17434, "DESTROY"},   {17435, "DESTROY"},   {17442, "DESTROY"},   {17443, "DESTROY"},
    {17444, "DESTROY"},   {17445, "DESTROY"},   {17446, "DESTROY"},   {17447, "DESTROY"},   {17448, "DESTROY"},
    {17449, "DESTROY"},   {17450, "DESTROY"},   {17451, "DESTROY"},   {17452, "DESTROY"},   {17453, "DESTROY"},
    {17454, "DESTROY"},   {17455, "DESTROY"},   {17456, "DESTROY"},   {17457, "DESTROY"},   {17458, "DESTROY"},
    {17459, "DESTROY"},   {17460, "DESTROY"},   {17461, "DESTROY"},   {17462, "DESTROY"},   {17463, "DESTROY"},
    {17464, "DESTROY"},   {17465, "DESTROY"},   {17466, "DESTROY"},   {17467, "DESTROY"},   {17468, "DESTROY"},
    {17469, "DESTROY"},   {17470, "DESTROY"},   {17471, "DESTROY"},   {17472, "DESTROY"},   {17473, "DESTROY"},
    {17474, "DESTROY"},   {17475, "DESTROY"},   {17476, "DESTROY"},   {17477, "DESTROY"},   {17478, "DESTROY"},
    {17479, "DESTROY"},   {17480, "DESTROY"},   {17481, "DESTROY"},   {17482, "DESTROY"},   {17483, "DESTROY"},
    {17484, "DESTROY"},   {17485, "DESTROY"},   {17486, "DESTROY"},   {17487, "DESTROY"},   {17488, "DESTROY"},
    {17489, "DESTROY"},   {17490, "DESTROY"},   {17491, "DESTROY"},   {17492, "DESTROY"},   {17493, "DESTROY"},
    {17494, "DESTROY"},   {17495, "DESTROY"},   {17496, "DESTROY"},   {17497, "DESTROY"},   {17498, "DESTROY"},
    {17499, "DESTROY"},   {17500, "DESTROY"},   {17501, "DESTROY"},   {17502, "DESTROY"},   {17503, "DESTROY"},
    {17504, "DESTROY"},   {17505, "DESTROY"},   {17506, "DESTROY"},   {17507, "DESTROY"},   {17508, "DESTROY"},
    {17509, "DESTROY"},   {17510, "DESTROY"},   {17511, "DESTROY"},   {17603, "DESTROY"},   {17604, "DESTROY"},
    {17605, "DESTROY"},   {17606, "DESTROY"},   {17607, "DESTROY"},   {17608, "DESTROY"},   {17609, "DESTROY"},
    {17610, "DESTROY"},   {17611, "DESTROY"},   {17612, "DESTROY"},   {17613, "DESTROY"},   {17614, "DESTROY"},
    {17615, "DESTROY"},   {17616, "DESTROY"},   {17617, "DESTROY"},   {17618, "DESTROY"},   {17619, "DESTROY"},
    {17620, "DESTROY"},   {17622, "BLOCK"},     {17651, "DESTROY"},   {17652, "DESTROY"},   {17653, "DESTROY"},
    {17654, "DESTROY"},   {17661, "DESTROY"},   {17674, "DESTROY"},   {17675, "DESTROY"},   {17676, "DESTROY"},
    {17677, "DESTROY"},   {17678, "DESTROY"},   {17679, "DESTROY"},   {17680, "DESTROY"},   {17681, "DESTROY"},
    {17682, "DESTROY"},   {17683, "DESTROY"},   {17684, "DESTROY"},   {17685, "DESTROY"},   {17686, "DESTROY"},
    {17687, "DESTROY"},   {17688, "DESTROY"},   {17689, "DESTROY"},   {17690, "DESTROY"},   {17691, "DESTROY"},
    {17692, "DESTROY"},   {17693, "DESTROY"},   {17694, "DESTROY"},   {17695, "DESTROY"},   {17696, "DESTROY"},
    {17697, "DESTROY"},   {17698, "DESTROY"},   {17699, "DESTROY"},   {17700, "DESTROY"},   {17701, "DESTROY"},
    {17702, "DESTROY"},   {17703, "DESTROY"},   {17704, "DESTROY"},   {17705, "DESTROY"},   {17706, "DESTROY"},
    {17707, "DESTROY"},   {17708, "DESTROY"},   {17709, "DESTROY"},   {17710, "DESTROY"},   {17711, "DESTROY"},
    {17712, "DESTROY"},   {17713, "DESTROY"},   {17714, "DESTROY"},   {17715, "DESTROY"},   {17716, "DESTROY"},
    {17717, "DESTROY"},   {17718, "DESTROY"},   {17719, "DESTROY"},   {17720, "DESTROY"},   {17721, "DESTROY"},
    {17722, "DESTROY"},   {17723, "DESTROY"},   {17724, "DESTROY"},   {17725, "DESTROY"},   {17726, "DESTROY"},
    {17727, "DESTROY"},   {17728, "DESTROY"},   {17729, "DESTROY"},   {17730, "DESTROY"},   {17731, "DESTROY"},
    {17732, "DESTROY"},   {17733, "DESTROY"},   {17734, "DESTROY"},   {17735, "DESTROY"},   {17736, "DESTROY"},
    {17737, "DESTROY"},   {17738, "DESTROY"},   {17739, "DESTROY"},   {17740, "DESTROY"},   {17741, "DESTROY"},
    {17742, "DESTROY"},   {17743, "DESTROY"},   {17744, "DESTROY"},   {17745, "DESTROY"},   {17746, "DESTROY"},
    {17747, "DESTROY"},   {17748, "DESTROY"},   {17749, "DESTROY"},   {17750, "DESTROY"},   {17751, "DESTROY"},
    {17752, "DESTROY"},   {17753, "DESTROY"},   {17754, "DESTROY"},   {17755, "DESTROY"},   {17756, "DESTROY"},
    {17757, "DESTROY"},   {17758, "DESTROY"},   {17759, "DESTROY"},   {17760, "DESTROY"},   {17761, "DESTROY"},
    {17762, "DESTROY"},   {17763, "DESTROY"},   {17764, "DESTROY"},   {17765, "DESTROY"},   {17766, "DESTROY"},
    {17767, "DESTROY"},   {17768, "DESTROY"},   {17769, "DESTROY"},   {17770, "DESTROY"},   {17771, "DESTROY"},
    {17772, "DESTROY"},   {17773, "DESTROY"},   {17774, "DESTROY"},   {17775, "DESTROY"},   {17776, "PUSH_ONLY"},
    {17777, "PUSH_ONLY"}, {17778, "PUSH_ONLY"}, {17779, "PUSH_ONLY"}, {17780, "PUSH_ONLY"}, {17781, "PUSH_ONLY"},
    {17782, "PUSH_ONLY"}, {17783, "PUSH_ONLY"}, {17784, "PUSH_ONLY"}, {17785, "PUSH_ONLY"}, {17786, "PUSH_ONLY"},
    {17787, "PUSH_ONLY"}, {17788, "PUSH_ONLY"}, {17789, "PUSH_ONLY"}, {17790, "PUSH_ONLY"}, {17791, "PUSH_ONLY"},
    {17792, "PUSH_ONLY"}, {17793, "PUSH_ONLY"}, {17794, "PUSH_ONLY"}, {17795, "PUSH_ONLY"}, {17796, "PUSH_ONLY"},
    {17797, "PUSH_ONLY"}, {17798, "PUSH_ONLY"}, {17799, "PUSH_ONLY"}, {17800, "PUSH_ONLY"}, {17801, "PUSH_ONLY"},
    {17802, "PUSH_ONLY"}, {17803, "PUSH_ONLY"}, {17804, "PUSH_ONLY"}, {17805, "PUSH_ONLY"}, {17806, "PUSH_ONLY"},
    {17807, "PUSH_ONLY"}, {17808, "PUSH_ONLY"}, {17809, "PUSH_ONLY"}, {17810, "PUSH_ONLY"}, {17811, "PUSH_ONLY"},
    {17812, "PUSH_ONLY"}, {17813, "PUSH_ONLY"}, {17814, "PUSH_ONLY"}, {17815, "PUSH_ONLY"}, {17816, "PUSH_ONLY"},
    {17817, "PUSH_ONLY"}, {17818, "PUSH_ONLY"}, {17819, "PUSH_ONLY"}, {17820, "PUSH_ONLY"}, {17821, "PUSH_ONLY"},
    {17822, "PUSH_ONLY"}, {17823, "PUSH_ONLY"}, {17824, "PUSH_ONLY"}, {17825, "PUSH_ONLY"}, {17826, "PUSH_ONLY"},
    {17827, "PUSH_ONLY"}, {17828, "PUSH_ONLY"}, {17829, "PUSH_ONLY"}, {17830, "PUSH_ONLY"}, {17831, "PUSH_ONLY"},
    {17832, "PUSH_ONLY"}, {17833, "PUSH_ONLY"}, {17834, "PUSH_ONLY"}, {17835, "PUSH_ONLY"}, {17836, "PUSH_ONLY"},
    {17837, "PUSH_ONLY"}, {17838, "PUSH_ONLY"}, {17839, "PUSH_ONLY"}, {19248, "DESTROY"},   {19249, "DESTROY"},
    {19250, "DESTROY"},   {19251, "DESTROY"},   {19252, "DESTROY"},   {19253, "DESTROY"},   {19254, "DESTROY"},
    {19255, "DESTROY"},   {19256, "DESTROY"},   {19257, "DESTROY"},   {19258, "DESTROY"},   {19259, "DESTROY"},
    {19260, "DESTROY"},   {19261, "DESTROY"},   {19262, "DESTROY"},   {19263, "DESTROY"},   {19264, "DESTROY"},
    {19265, "DESTROY"},   {19266, "DESTROY"},   {19267, "DESTROY"},   {19268, "DESTROY"},   {19269, "DESTROY"},
    {19270, "DESTROY"},   {19271, "DESTROY"},   {19272, "DESTROY"},   {19273, "DESTROY"},   {19274, "DESTROY"},
    {19276, "DESTROY"},   {19277, "DESTROY"},   {19278, "DESTROY"},   {19279, "DESTROY"},   {19280, "DESTROY"},
    {19281, "DESTROY"},   {19282, "DESTROY"},   {19283, "DESTROY"},   {19284, "DESTROY"},   {19285, "DESTROY"},
    {19286, "DESTROY"},   {19287, "DESTROY"},   {19343, "DESTROY"},   {19344, "DESTROY"},   {19345, "DESTROY"},
    {19346, "DESTROY"},   {19347, "DESTROY"},   {19348, "DESTROY"},   {19349, "DESTROY"},   {19350, "DESTROY"},
    {19351, "DESTROY"},   {19352, "DESTROY"},   {19363, "DESTROY"},   {19364, "DESTROY"},   {19365, "DESTROY"},
    {19366, "DESTROY"},   {19367, "DESTROY"},   {19368, "DESTROY"},   {19369, "DESTROY"},   {19370, "DESTROY"},
    {19371, "DESTROY"},   {19372, "DESTROY"},   {19413, "DESTROY"},   {19414, "DESTROY"},   {19415, "DESTROY"},
    {19416, "DESTROY"},   {19417, "DESTROY"},   {19418, "DESTROY"},   {19419, "DESTROY"},   {19420, "DESTROY"},
    {19421, "DESTROY"},   {19422, "DESTROY"},   {19423, "DESTROY"},   {19424, "DESTROY"},   {19425, "DESTROY"},
    {19426, "DESTROY"},   {19427, "DESTROY"},   {19428, "DESTROY"},   {19429, "DESTROY"},   {19430, "DESTROY"},
    {19431, "DESTROY"},   {19432, "DESTROY"},   {19433, "DESTROY"},   {19434, "DESTROY"},   {19435, "DESTROY"},
    {19436, "DESTROY"},   {19437, "DESTROY"},   {19438, "DESTROY"},   {19439, "DESTROY"},   {19440, "DESTROY"},
    {19441, "DESTROY"},   {19442, "DESTROY"},   {19443, "DESTROY"},   {19444, "DESTROY"},   {19445, "DESTROY"},
    {19446, "DESTROY"},   {19447, "DESTROY"},   {19448, "DESTROY"},   {19449, "DESTROY"},   {19450, "DESTROY"},
    {19451, "DESTROY"},   {19452, "DESTROY"},   {19453, "DESTROY"},   {19454, "DESTROY"},   {19455, "DESTROY"},
    {19456, "DESTROY"},   {19457, "DESTROY"},   {19458, "DESTROY"},   {19459, "DESTROY"},   {19460, "DESTROY"},
    {19464, "DESTROY"},   {19465, "DESTROY"},   {19466, "DESTROY"},   {19467, "DESTROY"},   {19468, "DESTROY"},
    {19469, "DESTROY"},   {19470, "DESTROY"},   {19471, "DESTROY"},   {19472, "DESTROY"},   {19473, "DESTROY"},
    {19474, "DESTROY"},   {19475, "DESTROY"},   {19476, "DESTROY"},   {19477, "DESTROY"},   {19480, "DESTROY"},
    {19481, "DESTROY"},   {24892, "DESTROY"},   {24893, "DESTROY"},   {24894, "DESTROY"},   {24895, "DESTROY"},
    {24896, "DESTROY"},   {24897, "DESTROY"},   {24898, "DESTROY"},   {24899, "DESTROY"},   {24900, "DESTROY"},
    {24901, "DESTROY"},   {24902, "DESTROY"},   {24903, "DESTROY"},   {24904, "DESTROY"},   {24905, "DESTROY"},
    {24906, "DESTROY"},   {24907, "DESTROY"},   {24908, "DESTROY"},   {24909, "DESTROY"},   {24910, "DESTROY"},
    {24911, "DESTROY"},   {24912, "DESTROY"},   {24913, "DESTROY"},   {24914, "DESTROY"},   {24915, "DESTROY"},
    {24916, "DESTROY"},   {24917, "DESTROY"},   {24918, "DESTROY"},   {24919, "DESTROY"},   {24920, "DESTROY"},
    {24921, "DESTROY"},   {24922, "DESTROY"},   {24923, "DESTROY"},   {24958, "BLOCK"},     {24959, "BLOCK"},
    {24960, "BLOCK"},     {24961, "BLOCK"},     {24962, "BLOCK"},     {24963, "BLOCK"},     {24964, "BLOCK"},
    {24965, "BLOCK"},     {24966, "BLOCK"},     {24967, "BLOCK"},     {24968, "BLOCK"},     {24969, "BLOCK"},
    {24991, "DESTROY"},   {24992, "DESTROY"},   {24993, "DESTROY"},   {24994, "DESTROY"},   {24995, "DESTROY"},
    {24996, "DESTROY"},   {24997, "DESTROY"},   {24998, "DESTROY"},   {24999, "DESTROY"},   {25000, "DESTROY"},
    {25001, "DESTROY"},   {25002, "DESTROY"},   {25003, "DESTROY"},   {25004, "DESTROY"},   {25005, "DESTROY"},
    {25006, "DESTROY"},   {25007, "DESTROY"},   {25008, "DESTROY"},   {25009, "DESTROY"},   {25010, "DESTROY"},
    {25011, "DESTROY"},   {25012, "DESTROY"},   {25013, "DESTROY"},   {25014, "DESTROY"},   {25015, "DESTROY"},
    {25016, "DESTROY"},   {25017, "DESTROY"},   {25018, "DESTROY"},   {25019, "DESTROY"},   {25020, "DESTROY"},
    {25021, "DESTROY"},   {25022, "DESTROY"},   {25023, "DESTROY"},   {25024, "DESTROY"},   {25025, "DESTROY"},
    {25026, "DESTROY"},   {25027, "DESTROY"},   {25028, "DESTROY"},   {25029, "DESTROY"},   {25030, "DESTROY"},
    {25031, "DESTROY"},   {25032, "DESTROY"},   {25033, "DESTROY"},   {25034, "DESTROY"},   {25035, "DESTROY"},
    {25036, "DESTROY"},   {25037, "DESTROY"},   {25038, "DESTROY"},   {25039, "DESTROY"},   {25040, "DESTROY"},
    {25041, "DESTROY"},   {25042, "DESTROY"},   {25043, "DESTROY"},   {25044, "DESTROY"},   {25045, "DESTROY"},
    {25046, "DESTROY"},   {25047, "DESTROY"},   {25048, "DESTROY"},   {25049, "DESTROY"},   {25050, "DESTROY"},
    {25051, "DESTROY"},   {25052, "DESTROY"},   {25053, "DESTROY"},   {25054, "DESTROY"},   {25055, "DESTROY"},
    {25056, "DESTROY"},   {25057, "DESTROY"},   {25058, "DESTROY"},   {25059, "DESTROY"},   {25060, "DESTROY"},
    {25061, "DESTROY"},   {25062, "DESTROY"},   {25127, "DESTROY"},   {25128, "DESTROY"},   {25129, "DESTROY"},
    {25130, "DESTROY"},   {25144, "DESTROY"},   {25146, "DESTROY"},   {25147, "DESTROY"},   {25161, "DESTROY"},
    {25163, "DESTROY"},   {25164, "DESTROY"},   {25165, "DESTROY"},   {25166, "DESTROY"},   {25167, "DESTROY"},
    {25168, "DESTROY"},   {25169, "DESTROY"},   {25170, "DESTROY"},   {25171, "DESTROY"},   {25172, "DESTROY"},
    {25173, "DESTROY"},   {25174, "DESTROY"},   {25175, "DESTROY"},   {25176, "DESTROY"},   {25177, "DESTROY"},
    {25178, "DESTROY"},   {25179, "DESTROY"},   {25180, "DESTROY"},   {25181, "DESTROY"},   {25182, "DESTROY"},
    {25183, "DESTROY"},   {25184, "DESTROY"},   {25185, "DESTROY"},   {25186, "DESTROY"},   {25187, "DESTROY"},
    {25188, "DESTROY"},   {25189, "DESTROY"},   {25190, "DESTROY"},   {25191, "DESTROY"},   {25192, "DESTROY"},
    {25193, "DESTROY"},   {25194, "DESTROY"},   {25195, "DESTROY"},   {25196, "DESTROY"},   {25197, "DESTROY"},
    {25198, "DESTROY"},   {25199, "DESTROY"},   {25200, "DESTROY"},   {25201, "DESTROY"},   {25202, "DESTROY"},
    {25203, "DESTROY"},   {25204, "DESTROY"},   {25205, "DESTROY"},   {25206, "DESTROY"},   {25207, "DESTROY"},
    {25208, "DESTROY"},   {25209, "DESTROY"},   {25210, "DESTROY"},   {25211, "DESTROY"},   {25212, "DESTROY"},
    {25213, "DESTROY"},   {25214, "DESTROY"},   {25215, "DESTROY"},   {25216, "DESTROY"},   {25217, "DESTROY"},
    {25232, "DESTROY"},   {25233, "DESTROY"},   {25234, "DESTROY"},   {25235, "DESTROY"},   {25652, "DESTROY"},
    {25653, "DESTROY"},   {25654, "DESTROY"},   {25655, "DESTROY"},   {25656, "DESTROY"},   {25657, "DESTROY"},
    {25658, "DESTROY"},   {25659, "DESTROY"},   {25660, "DESTROY"},   {25661, "DESTROY"},   {25662, "DESTROY"},
    {25663, "DESTROY"},   {25664, "DESTROY"},   {25665, "DESTROY"},   {25666, "DESTROY"},   {25667, "DESTROY"},
    {25668, "DESTROY"},   {25669, "DESTROY"},   {25670, "DESTROY"},   {25671, "DESTROY"},   {25672, "DESTROY"},
    {25673, "DESTROY"},   {25674, "DESTROY"},   {25675, "DESTROY"},   {25676, "DESTROY"},   {25677, "DESTROY"},
    {25678, "DESTROY"},   {25679, "DESTROY"},   {25680, "DESTROY"},   {25681, "DESTROY"},   {25682, "DESTROY"},
    {25683, "DESTROY"},   {25684, "DESTROY"},   {25685, "DESTROY"},   {25686, "DESTROY"},   {25687, "DESTROY"},
    {25688, "DESTROY"},   {25689, "DESTROY"},   {25690, "DESTROY"},   {25691, "DESTROY"},   {25692, "DESTROY"},
    {25693, "DESTROY"},   {25694, "DESTROY"},   {25695, "DESTROY"},   {25696, "DESTROY"},   {25697, "DESTROY"},
    {25698, "DESTROY"},   {25699, "DESTROY"},   {25700, "DESTROY"},   {25701, "DESTROY"},   {25702, "DESTROY"},
    {25703, "DESTROY"},   {25704, "DESTROY"},   {25705, "DESTROY"},   {25706, "DESTROY"},   {25707, "DESTROY"},
    {25708, "DESTROY"},   {25709, "DESTROY"},   {25710, "DESTROY"},   {25711, "DESTROY"},   {25712, "DESTROY"},
    {25713, "DESTROY"},   {25714, "DESTROY"},   {25715, "DESTROY"},   {25716, "DESTROY"},   {25717, "DESTROY"},
    {25718, "DESTROY"},   {25719, "DESTROY"},   {25720, "DESTROY"},   {25721, "DESTROY"},   {25722, "DESTROY"},
    {25723, "DESTROY"},   {25724, "DESTROY"},   {25725, "DESTROY"},   {25726, "DESTROY"},   {25727, "DESTROY"},
    {25728, "DESTROY"},   {25729, "DESTROY"},   {25730, "DESTROY"},   {25731, "DESTROY"},   {25732, "DESTROY"},
    {25733, "DESTROY"},   {25734, "DESTROY"},   {25735, "DESTROY"},   {25736, "DESTROY"},   {25737, "DESTROY"},
    {25738, "DESTROY"},   {25739, "DESTROY"},   {25740, "DESTROY"},   {25741, "DESTROY"},   {25742, "DESTROY"},
    {25743, "DESTROY"},   {25744, "DESTROY"},   {25745, "DESTROY"},   {25746, "DESTROY"},   {25747, "DESTROY"},
    {25748, "DESTROY"},   {25749, "DESTROY"},   {25750, "DESTROY"},   {25751, "DESTROY"},   {25752, "DESTROY"},
    {25753, "DESTROY"},   {25754, "DESTROY"},   {25755, "DESTROY"},   {25756, "DESTROY"},   {25757, "DESTROY"},
    {25758, "DESTROY"},   {25759, "DESTROY"},   {25760, "DESTROY"},   {25761, "DESTROY"},   {25762, "DESTROY"},
    {25763, "DESTROY"},   {25764, "DESTROY"},   {25765, "DESTROY"},   {25766, "DESTROY"},   {25767, "DESTROY"},
    {25768, "DESTROY"},   {25769, "DESTROY"},   {25770, "DESTROY"},   {25771, "DESTROY"},   {25772, "DESTROY"},
    {25773, "DESTROY"},   {25774, "DESTROY"},   {25775, "DESTROY"},   {25776, "DESTROY"},   {25777, "DESTROY"},
    {25778, "DESTROY"},   {25779, "DESTROY"},   {25780, "DESTROY"},   {25781, "DESTROY"},   {25782, "DESTROY"},
    {25783, "DESTROY"},   {25784, "DESTROY"},   {25785, "DESTROY"},   {25786, "DESTROY"},   {25787, "DESTROY"},
    {25788, "DESTROY"},   {25789, "DESTROY"},   {25790, "DESTROY"},   {25791, "DESTROY"},   {25792, "DESTROY"},
    {25793, "DESTROY"},   {25794, "DESTROY"},   {25795, "DESTROY"},   {25796, "DESTROY"},   {25797, "DESTROY"},
    {25798, "DESTROY"},   {25799, "DESTROY"},   {25800, "DESTROY"},   {25801, "DESTROY"},   {25802, "DESTROY"},
    {25803, "DESTROY"},   {25804, "DESTROY"},   {25805, "DESTROY"},   {25806, "DESTROY"},   {25807, "DESTROY"},
    {25808, "DESTROY"},   {25809, "DESTROY"},   {25810, "DESTROY"},   {25811, "DESTROY"},   {25812, "DESTROY"},
    {25813, "DESTROY"},   {25814, "DESTROY"},   {25815, "DESTROY"},   {25816, "DESTROY"},   {25817, "DESTROY"},
    {25818, "DESTROY"},   {25819, "DESTROY"},   {25820, "DESTROY"},   {25821, "DESTROY"},   {25822, "DESTROY"},
    {25823, "DESTROY"},   {25824, "DESTROY"},   {25825, "DESTROY"},   {25826, "DESTROY"},   {25827, "DESTROY"},
    {26006, "BLOCK"},     {26007, "BLOCK"},     {26008, "BLOCK"},     {26009, "BLOCK"},     {26010, "BLOCK"},
    {26011, "BLOCK"},     {26012, "DESTROY"},   {26013, "DESTROY"},   {26014, "DESTROY"},   {26015, "DESTROY"},
    {26016, "BLOCK"},     {26929, "DESTROY"},   {26930, "DESTROY"},   {26931, "DESTROY"},   {26932, "DESTROY"},
    {26933, "DESTROY"},   {26934, "DESTROY"},   {26935, "DESTROY"},   {26936, "DESTROY"},   {26937, "DESTROY"},
    {26938, "DESTROY"},   {26939, "DESTROY"},   {26940, "DESTROY"},   {26941, "DESTROY"},   {26942, "DESTROY"},
    {26943, "DESTROY"},   {26944, "DESTROY"},   {26945, "DESTROY"},   {26946, "DESTROY"},   {26947, "DESTROY"},
    {26948, "DESTROY"},   {26949, "DESTROY"},   {26950, "DESTROY"},   {26951, "DESTROY"},   {26952, "DESTROY"},
    {26953, "DESTROY"},   {26954, "DESTROY"},   {27282, "DESTROY"},   {27283, "DESTROY"},   {27284, "DESTROY"},
    {27285, "DESTROY"},   {27286, "DESTROY"},   {27287, "DESTROY"},   {27288, "DESTROY"},   {27289, "DESTROY"},
    {27290, "DESTROY"},   {27291, "DESTROY"},   {27292, "DESTROY"},   {27293, "DESTROY"},   {27294, "DESTROY"},
    {27295, "DESTROY"},   {27296, "DESTROY"},   {27297, "DESTROY"},   {27298, "DESTROY"},   {27299, "DESTROY"},
    {27300, "DESTROY"},   {27301, "DESTROY"},   {27302, "DESTROY"},   {27303, "DESTROY"},   {27304, "DESTROY"},
    {27305, "DESTROY"},   {27306, "DESTROY"},   {27307, "DESTROY"},   {27308, "DESTROY"},   {27309, "DESTROY"},
    {27310, "DESTROY"},   {27311, "DESTROY"},   {27312, "DESTROY"},   {27313, "DESTROY"},   {27314, "DESTROY"},
    {27315, "DESTROY"},   {27316, "DESTROY"},   {27317, "DESTROY"},   {27318, "DESTROY"},   {27319, "DESTROY"},
    {27320, "DESTROY"},   {27321, "DESTROY"},   {27322, "DESTROY"},   {27323, "DESTROY"},   {27324, "DESTROY"},
    {27325, "DESTROY"},   {27326, "DESTROY"},   {27327, "DESTROY"},   {27328, "DESTROY"},   {27329, "DESTROY"},
    {27330, "DESTROY"},   {27331, "DESTROY"},   {27332, "DESTROY"},   {27333, "DESTROY"},   {27334, "DESTROY"},
    {27335, "DESTROY"},   {27336, "DESTROY"},   {27337, "DESTROY"},   {27338, "DESTROY"},   {27339, "DESTROY"},
    {27340, "DESTROY"},   {27341, "DESTROY"},   {27342, "DESTROY"},   {27343, "DESTROY"},   {27344, "DESTROY"},
    {27345, "DESTROY"},   {27346, "DESTROY"},   {27347, "DESTROY"},   {27348, "DESTROY"},   {27349, "DESTROY"},
    {27350, "DESTROY"},   {27351, "DESTROY"},   {27352, "DESTROY"},   {27353, "DESTROY"},   {27354, "DESTROY"},
    {27355, "DESTROY"},   {27356, "DESTROY"},   {27357, "DESTROY"},   {27358, "DESTROY"},   {27359, "DESTROY"},
    {27360, "DESTROY"},   {27361, "DESTROY"},   {27362, "DESTROY"},   {27363, "DESTROY"},   {27364, "DESTROY"},
    {27365, "DESTROY"},   {27366, "DESTROY"},   {27367, "DESTROY"},   {27368, "DESTROY"},   {27369, "DESTROY"},
    {27370, "DESTROY"},   {27371, "DESTROY"},   {27372, "DESTROY"},   {27373, "DESTROY"},   {27374, "DESTROY"},
    {27375, "DESTROY"},   {27376, "DESTROY"},   {27377, "DESTROY"},   {27378, "DESTROY"},   {27379, "DESTROY"},
    {27380, "DESTROY"},   {27381, "DESTROY"},   {27382, "DESTROY"},   {27383, "DESTROY"},   {27384, "DESTROY"},
    {27385, "DESTROY"},   {27386, "DESTROY"},   {27387, "DESTROY"},   {27388, "DESTROY"},   {27389, "DESTROY"},
    {27390, "DESTROY"},   {27391, "DESTROY"},   {27392, "DESTROY"},   {27393, "DESTROY"},   {27394, "DESTROY"},
    {27395, "DESTROY"},   {27396, "DESTROY"},   {27397, "DESTROY"},   {27398, "DESTROY"},   {27399, "DESTROY"},
    {27400, "DESTROY"},   {27401, "DESTROY"},   {27402, "DESTROY"},   {27403, "DESTROY"},   {27404, "DESTROY"},
    {27405, "DESTROY"},   {27406, "DESTROY"},   {27407, "DESTROY"},   {27408, "DESTROY"},   {27409, "DESTROY"},
    {27410, "DESTROY"},   {27411, "DESTROY"},   {27412, "DESTROY"},   {27413, "DESTROY"},   {27414, "DESTROY"},
    {27415, "DESTROY"},   {27416, "DESTROY"},   {27417, "DESTROY"},   {27418, "DESTROY"},   {27419, "DESTROY"},
    {27420, "DESTROY"},   {27421, "DESTROY"},   {27422, "DESTROY"},   {27423, "DESTROY"},   {27424, "DESTROY"},
    {27425, "DESTROY"},   {27426, "DESTROY"},   {27427, "DESTROY"},   {27428, "DESTROY"},   {27429, "DESTROY"},
    {27430, "DESTROY"},   {27431, "DESTROY"},   {27432, "DESTROY"},   {27433, "DESTROY"},   {27434, "DESTROY"},
    {27435, "DESTROY"},   {27436, "DESTROY"},   {27437, "DESTROY"},   {27438, "DESTROY"},   {27439, "DESTROY"},
    {27440, "DESTROY"},   {27441, "DESTROY"},   {27442, "DESTROY"},   {27443, "DESTROY"},   {27444, "DESTROY"},
    {27445, "DESTROY"},   {27446, "DESTROY"},   {27447, "DESTROY"},   {27448, "DESTROY"},   {27449, "DESTROY"},
    {27450, "DESTROY"},   {27451, "DESTROY"},   {27452, "DESTROY"},   {27453, "DESTROY"},   {27454, "DESTROY"},
    {27455, "DESTROY"},   {27456, "DESTROY"},   {27457, "DESTROY"},   {27458, "DESTROY"},   {27459, "DESTROY"},
    {27460, "DESTROY"},   {27461, "DESTROY"},   {27462, "DESTROY"},   {27463, "DESTROY"},   {27464, "DESTROY"},
    {27465, "DESTROY"},   {27466, "DESTROY"},   {27467, "DESTROY"},   {27468, "DESTROY"},   {27469, "DESTROY"},
    {27470, "DESTROY"},   {27471, "DESTROY"},   {27472, "DESTROY"},   {27473, "DESTROY"},   {27474, "DESTROY"},
    {27475, "DESTROY"},   {27476, "DESTROY"},   {27477, "DESTROY"},   {27478, "DESTROY"},   {27479, "DESTROY"},
    {27480, "DESTROY"},   {27481, "DESTROY"},   {27482, "DESTROY"},   {27483, "DESTROY"},   {27484, "DESTROY"},
    {27485, "DESTROY"},   {27486, "DESTROY"},   {27487, "DESTROY"},   {27488, "DESTROY"},   {27489, "DESTROY"},
    {27490, "DESTROY"},   {27491, "DESTROY"},   {27492, "DESTROY"},   {27493, "DESTROY"},   {27494, "DESTROY"},
    {27495, "DESTROY"},   {27496, "DESTROY"},   {27497, "DESTROY"},   {27498, "DESTROY"},   {27499, "DESTROY"},
    {27500, "DESTROY"},   {27501, "DESTROY"},   {27502, "DESTROY"},   {27503, "DESTROY"},   {27504, "DESTROY"},
    {27505, "DESTROY"},   {27506, "DESTROY"},   {27507, "DESTROY"},   {27508, "DESTROY"},   {27509, "DESTROY"},
    {27510, "DESTROY"},   {27511, "DESTROY"},   {27512, "DESTROY"},   {27513, "DESTROY"},   {27514, "DESTROY"},
    {27515, "DESTROY"},   {27516, "DESTROY"},   {27517, "DESTROY"},   {27518, "DESTROY"},   {27519, "DESTROY"},
    {27520, "DESTROY"},   {27521, "DESTROY"},   {27522, "DESTROY"},   {27523, "DESTROY"},   {27524, "DESTROY"},
    {27525, "DESTROY"},   {27526, "DESTROY"},   {27527, "DESTROY"},   {27528, "DESTROY"},   {27529, "DESTROY"},
    {27530, "DESTROY"},   {27531, "DESTROY"},   {27532, "DESTROY"},   {27533, "DESTROY"},   {27534, "DESTROY"},
    {27535, "DESTROY"},   {27536, "DESTROY"},   {27537, "DESTROY"},   {27538, "DESTROY"},   {27539, "DESTROY"},
    {27540, "DESTROY"},   {27541, "DESTROY"},   {27542, "DESTROY"},   {27543, "DESTROY"},   {27544, "DESTROY"},
    {27545, "DESTROY"},   {27546, "DESTROY"},   {27547, "DESTROY"},   {27548, "DESTROY"},   {27549, "DESTROY"},
    {27550, "DESTROY"},   {27551, "DESTROY"},   {27552, "DESTROY"},   {27553, "DESTROY"},   {27554, "DESTROY"},
    {27555, "DESTROY"},   {27556, "DESTROY"},   {27557, "DESTROY"},   {27558, "DESTROY"},   {27559, "DESTROY"},
    {27560, "DESTROY"},   {27561, "DESTROY"},   {27562, "DESTROY"},   {27563, "DESTROY"},   {27564, "DESTROY"},
    {27565, "DESTROY"},   {27566, "DESTROY"},   {27567, "DESTROY"},   {27568, "DESTROY"},   {27569, "DESTROY"},
    {27570, "DESTROY"},   {27571, "DESTROY"},   {27572, "DESTROY"},   {27573, "DESTROY"},   {27574, "DESTROY"},
    {27575, "DESTROY"},   {27576, "DESTROY"},   {27577, "DESTROY"},   {27578, "DESTROY"},   {27579, "DESTROY"},
    {27580, "DESTROY"},   {27581, "DESTROY"},   {27582, "DESTROY"},   {27583, "DESTROY"},   {27584, "DESTROY"},
    {27585, "DESTROY"},   {27586, "DESTROY"},   {27587, "DESTROY"},   {27589, "DESTROY"},   {27590, "DESTROY"},
    {27591, "DESTROY"},   {27592, "DESTROY"},   {27593, "DESTROY"},   {27594, "DESTROY"},   {27595, "DESTROY"},
    {27596, "DESTROY"},   {27597, "DESTROY"},   {27598, "DESTROY"},   {27599, "DESTROY"},   {27600, "DESTROY"},
    {27601, "DESTROY"},   {27602, "DESTROY"},   {27603, "DESTROY"},   {27604, "DESTROY"},   {27605, "DESTROY"},
    {27606, "DESTROY"},   {27607, "DESTROY"},   {27608, "DESTROY"},   {27609, "DESTROY"},   {27610, "DESTROY"},
    {27611, "DESTROY"},   {27612, "DESTROY"},   {27613, "DESTROY"},   {27614, "DESTROY"},   {27615, "DESTROY"},
    {27616, "DESTROY"},   {27617, "DESTROY"},   {27618, "DESTROY"},   {27619, "DESTROY"},   {27620, "DESTROY"},
    {27621, "DESTROY"},   {27622, "DESTROY"},   {27623, "DESTROY"},   {27624, "DESTROY"},   {27625, "DESTROY"},
    {27626, "DESTROY"},   {27627, "DESTROY"},   {27628, "DESTROY"},   {27629, "DESTROY"},   {27630, "DESTROY"},
    {27631, "DESTROY"},   {27632, "DESTROY"},   {27633, "DESTROY"},   {27634, "DESTROY"},   {27635, "DESTROY"},
    {27636, "DESTROY"},   {27637, "DESTROY"},   {27638, "DESTROY"},   {27639, "DESTROY"},   {27640, "DESTROY"},
    {27641, "DESTROY"},   {27642, "DESTROY"},   {27643, "DESTROY"},   {27644, "DESTROY"},   {27645, "DESTROY"},
    {27646, "DESTROY"},   {27647, "DESTROY"},   {27648, "DESTROY"},   {27649, "DESTROY"},   {33077, "DESTROY"},
    {33078, "DESTROY"},   {33079, "DESTROY"},   {33080, "DESTROY"},   {33081, "DESTROY"},   {33082, "DESTROY"},
    {33083, "DESTROY"},   {33084, "DESTROY"},   {33085, "DESTROY"},   {33086, "DESTROY"},   {33087, "DESTROY"},
    {33088, "DESTROY"},   {33089, "DESTROY"},   {33090, "DESTROY"},   {33091, "DESTROY"},   {33092, "DESTROY"},
    {33093, "DESTROY"},   {33094, "DESTROY"},   {33095, "DESTROY"},   {33096, "DESTROY"},   {33097, "DESTROY"},
    {33098, "DESTROY"},   {33099, "DESTROY"},   {33100, "DESTROY"},   {33101, "DESTROY"},   {33102, "DESTROY"},
    {33103, "DESTROY"},   {33104, "DESTROY"},   {33105, "DESTROY"},   {33106, "DESTROY"},   {33107, "DESTROY"},
    {33108, "DESTROY"},   {33109, "DESTROY"},   {33110, "DESTROY"},   {33111, "DESTROY"},   {33112, "DESTROY"},
    {33113, "DESTROY"},   {33114, "DESTROY"},   {33115, "DESTROY"},   {33116, "DESTROY"},   {33117, "DESTROY"},
    {33118, "DESTROY"},   {33119, "DESTROY"},   {33120, "DESTROY"},   {33121, "DESTROY"},   {33122, "DESTROY"},
    {33123, "DESTROY"},   {33124, "DESTROY"},   {33125, "DESTROY"},   {33126, "DESTROY"},   {33127, "DESTROY"},
    {33128, "DESTROY"},   {33129, "DESTROY"},   {33130, "DESTROY"},   {33131, "DESTROY"},   {33132, "DESTROY"},
    {33133, "DESTROY"},   {33134, "DESTROY"},   {33135, "DESTROY"},   {33136, "DESTROY"},   {33137, "DESTROY"},
    {33138, "DESTROY"},   {33139, "DESTROY"},   {33140, "DESTROY"},   {33141, "DESTROY"},   {33142, "DESTROY"},
    {33143, "DESTROY"},   {33144, "DESTROY"},   {33145, "DESTROY"},   {33146, "DESTROY"},   {33147, "DESTROY"},
    {33148, "DESTROY"},   {33149, "DESTROY"},   {33150, "DESTROY"},   {33151, "DESTROY"},   {33152, "DESTROY"},
    {33153, "DESTROY"},   {33154, "DESTROY"},   {33155, "DESTROY"},   {33156, "DESTROY"},   {33157, "DESTROY"},
    {33158, "DESTROY"},   {33159, "DESTROY"},   {33160, "DESTROY"},   {33161, "DESTROY"},   {33162, "DESTROY"},
    {33163, "DESTROY"},   {33164, "DESTROY"},   {33165, "DESTROY"},   {33166, "DESTROY"},   {33167, "DESTROY"},
    {33168, "DESTROY"},   {33169, "DESTROY"},   {33170, "DESTROY"},   {33171, "DESTROY"},   {33172, "DESTROY"},
    {33173, "DESTROY"},   {33174, "DESTROY"},   {33175, "DESTROY"},   {33176, "DESTROY"},   {33177, "DESTROY"},
    {33178, "DESTROY"},   {33179, "DESTROY"},   {33180, "DESTROY"},   {33181, "DESTROY"},   {33182, "DESTROY"},
    {33183, "DESTROY"},   {33184, "DESTROY"},   {33185, "DESTROY"},   {33186, "DESTROY"},   {33187, "DESTROY"},
    {33188, "DESTROY"},   {33189, "DESTROY"},   {33190, "DESTROY"},   {33191, "DESTROY"},   {33192, "DESTROY"},
    {33193, "DESTROY"},   {33194, "DESTROY"},   {33195, "DESTROY"},   {33196, "DESTROY"},   {33197, "DESTROY"},
    {33198, "DESTROY"},   {33199, "DESTROY"},   {33200, "DESTROY"},   {33201, "DESTROY"},   {33202, "DESTROY"},
    {33203, "DESTROY"},   {33204, "DESTROY"},   {33930, "DESTROY"},   {33931, "DESTROY"},   {33932, "DESTROY"},
    {33933, "DESTROY"},   {33934, "DESTROY"},   {33935, "DESTROY"},   {33936, "DESTROY"},   {33937, "DESTROY"},
    {33938, "DESTROY"},   {33939, "DESTROY"},   {33940, "DESTROY"},   {33941, "DESTROY"},   {33942, "DESTROY"},
    {33943, "DESTROY"},   {33944, "DESTROY"},   {33945, "DESTROY"},   {33946, "DESTROY"},   {33947, "DESTROY"},
    {33948, "DESTROY"},   {33949, "DESTROY"},   {33950, "DESTROY"},   {33951, "DESTROY"},   {33952, "DESTROY"},
    {33953, "DESTROY"},   {33954, "DESTROY"},   {33955, "DESTROY"},   {33956, "DESTROY"},   {33957, "DESTROY"},
    {33958, "DESTROY"},   {33959, "DESTROY"},   {33960, "DESTROY"},   {33961, "DESTROY"},   {33962, "DESTROY"},
    {33963, "DESTROY"},   {33964, "DESTROY"},   {33965, "DESTROY"},   {33966, "DESTROY"},   {33967, "DESTROY"},
    {33968, "DESTROY"},   {33969, "DESTROY"},   {33970, "DESTROY"},   {33971, "DESTROY"},   {33972, "DESTROY"},
    {33973, "DESTROY"},   {33974, "DESTROY"},   {33975, "DESTROY"},   {33976, "DESTROY"},   {33977, "DESTROY"},
    {33978, "DESTROY"},   {33979, "DESTROY"},   {33980, "DESTROY"},   {33981, "DESTROY"},   {33982, "DESTROY"},
    {33983, "DESTROY"},   {33984, "DESTROY"},   {33985, "DESTROY"},   {33986, "DESTROY"},   {33987, "DESTROY"},
    {33988, "DESTROY"},   {33989, "DESTROY"},   {33990, "DESTROY"},   {33991, "DESTROY"},   {33992, "DESTROY"},
    {33993, "DESTROY"},   {33994, "DESTROY"},   {33995, "DESTROY"},   {33996, "DESTROY"},   {33997, "DESTROY"},
    {33998, "DESTROY"},   {33999, "DESTROY"},   {34000, "DESTROY"},   {34001, "DESTROY"},   {34002, "DESTROY"},
    {34003, "DESTROY"},   {34004, "DESTROY"},   {34005, "DESTROY"},   {34006, "DESTROY"},   {34007, "DESTROY"},
    {34008, "DESTROY"},   {34009, "DESTROY"},   {34010, "DESTROY"},   {34011, "DESTROY"},   {34012, "DESTROY"},
    {34013, "DESTROY"},   {34014, "DESTROY"},   {34015, "DESTROY"},   {34016, "DESTROY"},   {34017, "DESTROY"},
    {34018, "DESTROY"},   {34019, "DESTROY"},   {34020, "DESTROY"},   {34021, "DESTROY"},   {34022, "DESTROY"},
    {34023, "DESTROY"},   {34024, "DESTROY"},   {34025, "DESTROY"},   {34026, "DESTROY"},   {34027, "DESTROY"},
    {34028, "DESTROY"},   {34029, "DESTROY"},   {34030, "DESTROY"},   {34031, "DESTROY"},   {34032, "DESTROY"},
    {34033, "DESTROY"},   {34034, "DESTROY"},   {34035, "DESTROY"},   {34036, "DESTROY"},   {34037, "DESTROY"},
    {34038, "DESTROY"},   {34039, "DESTROY"},   {34040, "DESTROY"},   {34041, "DESTROY"},   {34042, "DESTROY"},
    {34043, "DESTROY"},   {34044, "DESTROY"},   {34045, "DESTROY"},   {34046, "DESTROY"},   {34047, "DESTROY"},
    {34048, "DESTROY"},   {34049, "DESTROY"},   {34050, "DESTROY"},   {34051, "DESTROY"},   {34052, "DESTROY"},
    {34053, "DESTROY"},   {34054, "DESTROY"},   {34055, "DESTROY"},   {34056, "DESTROY"},   {34057, "DESTROY"},
    {34058, "DESTROY"},   {34059, "DESTROY"},   {34060, "DESTROY"},   {34061, "DESTROY"},   {34062, "DESTROY"},
    {34063, "DESTROY"},   {34064, "DESTROY"},   {34065, "DESTROY"},   {34066, "DESTROY"},   {34067, "DESTROY"},
    {34068, "DESTROY"},   {34069, "DESTROY"},   {34070, "DESTROY"},   {34071, "DESTROY"},   {34072, "DESTROY"},
    {34073, "DESTROY"},   {34074, "DESTROY"},   {34075, "DESTROY"},   {34076, "DESTROY"},   {34077, "DESTROY"},
    {34078, "DESTROY"},   {34079, "DESTROY"},   {34080, "DESTROY"},   {34081, "DESTROY"},   {34082, "DESTROY"},
    {34083, "DESTROY"},   {34084, "DESTROY"},   {34085, "DESTROY"},   {34086, "DESTROY"},   {34087, "DESTROY"},
    {34088, "DESTROY"},   {34089, "DESTROY"},   {34090, "DESTROY"},   {34091, "DESTROY"},   {34092, "DESTROY"},
    {34093, "DESTROY"},   {34094, "DESTROY"},   {34095, "DESTROY"},   {34096, "DESTROY"},   {34097, "DESTROY"},
    {34098, "DESTROY"},   {34099, "DESTROY"},   {34100, "DESTROY"},   {34101, "DESTROY"},   {34102, "DESTROY"},
    {34103, "DESTROY"},   {34104, "DESTROY"},   {34105, "DESTROY"},   {34106, "DESTROY"},   {34107, "DESTROY"},
    {34108, "DESTROY"},   {34109, "DESTROY"},   {34110, "DESTROY"},   {34111, "DESTROY"},   {34112, "DESTROY"},
    {34113, "DESTROY"},   {34114, "DESTROY"},   {34115, "DESTROY"},   {34116, "DESTROY"},   {34117, "DESTROY"},
    {34118, "DESTROY"},   {34119, "DESTROY"},   {34120, "DESTROY"},   {34121, "DESTROY"},   {34122, "DESTROY"},
    {34123, "DESTROY"},   {34124, "DESTROY"},   {34125, "DESTROY"},   {34126, "DESTROY"},   {34127, "DESTROY"},
    {34128, "DESTROY"},   {34129, "DESTROY"},   {34130, "DESTROY"},   {34131, "DESTROY"},   {34132, "DESTROY"},
    {34133, "DESTROY"},   {34134, "DESTROY"},   {34135, "DESTROY"},   {34136, "DESTROY"},   {34137, "DESTROY"},
    {34138, "DESTROY"},   {34139, "DESTROY"},   {34140, "DESTROY"},   {34141, "DESTROY"},   {34142, "DESTROY"},
    {34143, "DESTROY"},   {34144, "DESTROY"},   {34145, "DESTROY"},   {34146, "DESTROY"},   {34147, "DESTROY"},
    {34148, "DESTROY"},   {34149, "DESTROY"},   {34150, "DESTROY"},   {34151, "DESTROY"},   {34152, "DESTROY"},
    {34153, "DESTROY"},   {34154, "DESTROY"},   {34155, "DESTROY"},   {34156, "DESTROY"},   {34157, "DESTROY"},
    {34158, "DESTROY"},   {34159, "DESTROY"},   {34160, "DESTROY"},   {34161, "DESTROY"},   {34162, "DESTROY"},
    {34163, "DESTROY"},   {34164, "DESTROY"},   {34165, "DESTROY"},   {34166, "DESTROY"},   {34167, "DESTROY"},
    {34168, "DESTROY"},   {34169, "DESTROY"},   {34170, "DESTROY"},   {34171, "DESTROY"},   {34172, "DESTROY"},
    {34173, "DESTROY"},   {34174, "DESTROY"},   {34175, "DESTROY"},   {34176, "DESTROY"},   {34177, "DESTROY"},
    {34178, "DESTROY"},   {34179, "DESTROY"},   {34180, "DESTROY"},   {34181, "DESTROY"},   {34182, "DESTROY"},
    {34183, "DESTROY"},   {34184, "DESTROY"},   {34185, "DESTROY"},   {34186, "DESTROY"},   {34187, "DESTROY"},
    {34188, "DESTROY"},   {34189, "DESTROY"},   {34190, "DESTROY"},   {34191, "DESTROY"},   {34192, "DESTROY"},
    {34193, "DESTROY"},   {34194, "DESTROY"},   {34195, "DESTROY"},   {34196, "DESTROY"},   {34197, "DESTROY"},
    {34198, "DESTROY"},   {34199, "DESTROY"},   {34200, "DESTROY"},   {34201, "DESTROY"},   {34202, "DESTROY"},
    {34203, "DESTROY"},   {34204, "DESTROY"},   {34205, "DESTROY"},   {34206, "DESTROY"},   {34207, "DESTROY"},
    {34208, "DESTROY"},   {34209, "DESTROY"},   {34210, "DESTROY"},   {34211, "DESTROY"},   {34212, "DESTROY"},
    {34213, "DESTROY"},   {34214, "DESTROY"},   {34215, "DESTROY"},   {34216, "DESTROY"},   {34217, "DESTROY"},
    {34218, "DESTROY"},   {34219, "DESTROY"},   {34220, "DESTROY"},   {34221, "DESTROY"},   {34222, "DESTROY"},
    {34223, "DESTROY"},   {34224, "DESTROY"},   {34225, "DESTROY"},   {34226, "DESTROY"},   {34227, "DESTROY"},
    {34228, "DESTROY"},   {34229, "DESTROY"},   {34230, "DESTROY"},   {34231, "DESTROY"},   {34232, "DESTROY"},
    {34233, "DESTROY"},   {34234, "DESTROY"},   {34235, "DESTROY"},   {34236, "DESTROY"},   {34237, "DESTROY"},
    {34238, "DESTROY"},   {34239, "DESTROY"},   {34240, "DESTROY"},   {34241, "DESTROY"},   {34242, "DESTROY"},
    {34243, "DESTROY"},   {34244, "DESTROY"},   {34245, "DESTROY"},   {34246, "DESTROY"},   {34247, "DESTROY"},
    {34248, "DESTROY"},   {34249, "DESTROY"},   {34250, "DESTROY"},   {34251, "DESTROY"},   {34252, "DESTROY"},
    {34253, "DESTROY"},   {34254, "DESTROY"},   {34255, "DESTROY"},   {34256, "DESTROY"},   {34257, "DESTROY"},
    {34258, "DESTROY"},   {34259, "DESTROY"},   {34260, "DESTROY"},   {34261, "DESTROY"},   {34262, "DESTROY"},
    {34263, "DESTROY"},   {34264, "DESTROY"},   {34265, "DESTROY"},   {34266, "DESTROY"},   {34267, "DESTROY"},
    {34268, "DESTROY"},   {34269, "DESTROY"},   {34270, "DESTROY"},   {34271, "DESTROY"},   {34272, "DESTROY"},
    {34273, "DESTROY"},   {34274, "DESTROY"},   {34275, "DESTROY"},   {34276, "DESTROY"},   {34277, "DESTROY"},
    {34278, "DESTROY"},   {34279, "DESTROY"},   {34280, "DESTROY"},   {34281, "DESTROY"},   {34282, "DESTROY"},
    {34283, "DESTROY"},   {34284, "DESTROY"},   {34285, "DESTROY"},   {34286, "DESTROY"},   {34287, "DESTROY"},
    {34288, "DESTROY"},   {34289, "DESTROY"},   {34290, "DESTROY"},   {34291, "DESTROY"},   {34292, "DESTROY"},
    {34293, "DESTROY"},   {34294, "DESTROY"},   {34295, "DESTROY"},   {34296, "DESTROY"},   {34297, "DESTROY"},
    {34298, "DESTROY"},   {34299, "DESTROY"},   {34300, "DESTROY"},   {34301, "DESTROY"},   {34302, "DESTROY"},
    {34303, "DESTROY"},   {34304, "DESTROY"},   {34305, "DESTROY"},   {34306, "DESTROY"},   {34307, "DESTROY"},
    {34308, "DESTROY"},   {34309, "DESTROY"},   {34310, "DESTROY"},   {34311, "DESTROY"},   {34312, "DESTROY"},
    {34313, "DESTROY"},   {34314, "DESTROY"},   {34315, "DESTROY"},   {34316, "DESTROY"},   {34317, "DESTROY"},
    {34318, "DESTROY"},   {34319, "DESTROY"},   {34320, "DESTROY"},   {34321, "DESTROY"},   {34322, "DESTROY"},
    {34323, "DESTROY"},   {34324, "DESTROY"},   {34325, "DESTROY"},   {34326, "DESTROY"},   {34327, "DESTROY"},
    {34328, "DESTROY"},   {34329, "DESTROY"},   {34330, "DESTROY"},   {34331, "DESTROY"},   {34332, "DESTROY"},
    {34333, "DESTROY"},   {34334, "DESTROY"},   {34335, "DESTROY"},   {34336, "DESTROY"},   {34337, "DESTROY"},
    {34338, "DESTROY"},   {34339, "DESTROY"},   {34340, "DESTROY"},   {34341, "DESTROY"},   {34342, "DESTROY"},
    {34343, "DESTROY"},   {34344, "DESTROY"},   {34345, "DESTROY"},   {34346, "DESTROY"},   {34347, "DESTROY"},
    {34348, "DESTROY"},   {34349, "DESTROY"},   {34350, "DESTROY"},   {34351, "DESTROY"},   {34352, "DESTROY"},
    {34353, "DESTROY"},   {34354, "DESTROY"},   {34355, "DESTROY"},   {34356, "DESTROY"},   {34357, "DESTROY"},
    {34358, "DESTROY"},   {34359, "DESTROY"},   {34360, "DESTROY"},   {34361, "DESTROY"},   {34362, "DESTROY"},
    {34363, "DESTROY"},   {34364, "DESTROY"},   {34365, "DESTROY"},   {34366, "DESTROY"},   {34367, "DESTROY"},
    {34368, "DESTROY"},   {34369, "DESTROY"},   {34370, "DESTROY"},   {34371, "DESTROY"},   {34372, "DESTROY"},
    {34373, "DESTROY"},   {34374, "DESTROY"},   {34375, "DESTROY"},   {34376, "DESTROY"},   {34377, "DESTROY"},
    {34378, "DESTROY"},   {34379, "DESTROY"},   {34380, "DESTROY"},   {34381, "DESTROY"},   {34382, "DESTROY"},
    {34383, "DESTROY"},   {34384, "DESTROY"},   {34385, "DESTROY"},   {34386, "DESTROY"},   {34387, "DESTROY"},
    {34388, "DESTROY"},   {34389, "DESTROY"},   {34390, "DESTROY"},   {34391, "DESTROY"},   {34392, "DESTROY"},
    {34393, "DESTROY"},   {34394, "DESTROY"},   {34395, "DESTROY"},   {34396, "DESTROY"},   {34397, "DESTROY"},
    {34398, "DESTROY"},   {34399, "DESTROY"},   {34400, "DESTROY"},   {34401, "DESTROY"},   {34402, "DESTROY"},
    {34403, "DESTROY"},   {34404, "DESTROY"},   {34405, "DESTROY"},   {34406, "DESTROY"},   {34407, "DESTROY"},
    {34408, "DESTROY"},   {34409, "DESTROY"},   {34410, "DESTROY"},   {34411, "DESTROY"},   {34412, "DESTROY"},
    {34413, "DESTROY"},   {34414, "DESTROY"},   {34415, "DESTROY"},   {34416, "DESTROY"},   {34417, "DESTROY"},
    {34418, "DESTROY"},   {34419, "DESTROY"},   {34420, "DESTROY"},   {34421, "DESTROY"},   {34422, "DESTROY"},
    {34423, "DESTROY"},   {34424, "DESTROY"},   {34425, "DESTROY"},   {34426, "DESTROY"},   {34427, "DESTROY"},
    {34428, "DESTROY"},   {34429, "DESTROY"},   {34430, "DESTROY"},   {34431, "DESTROY"},   {34432, "DESTROY"},
    {34433, "DESTROY"},   {34434, "DESTROY"},   {34435, "DESTROY"},   {34436, "DESTROY"},   {34437, "DESTROY"},
    {34438, "DESTROY"},   {34439, "DESTROY"},   {34440, "DESTROY"},   {34441, "DESTROY"},   {35194, "DESTROY"},
    {35195, "DESTROY"},   {35196, "DESTROY"},   {35197, "DESTROY"},   {35198, "DESTROY"},   {35199, "DESTROY"},
    {35200, "DESTROY"},   {35201, "DESTROY"},   {35202, "DESTROY"},   {35203, "DESTROY"},   {35204, "DESTROY"},
    {35205, "DESTROY"},   {35206, "DESTROY"},   {35207, "DESTROY"},   {35208, "DESTROY"},   {35209, "DESTROY"},
    {35210, "DESTROY"},   {35211, "DESTROY"},   {35212, "DESTROY"},   {35213, "DESTROY"},   {35214, "DESTROY"},
    {35215, "DESTROY"},   {35216, "DESTROY"},   {35217, "DESTROY"},   {35218, "DESTROY"},   {35219, "DESTROY"},
    {35220, "DESTROY"},   {35221, "DESTROY"},   {35222, "DESTROY"},   {35223, "DESTROY"},   {35224, "DESTROY"},
    {35225, "DESTROY"},   {35226, "DESTROY"},   {35227, "DESTROY"},   {35228, "DESTROY"},   {35229, "DESTROY"},
    {35230, "DESTROY"},   {35231, "DESTROY"},   {35232, "DESTROY"},   {35233, "DESTROY"},   {35234, "DESTROY"},
    {35235, "DESTROY"},   {35236, "DESTROY"},   {35237, "DESTROY"},   {35238, "DESTROY"},   {35239, "DESTROY"},
    {35240, "DESTROY"},   {35241, "DESTROY"},   {35242, "DESTROY"},   {35243, "DESTROY"},   {35244, "DESTROY"},
    {35245, "DESTROY"},   {35246, "DESTROY"},   {35247, "DESTROY"},   {35248, "DESTROY"},   {35249, "DESTROY"},
    {35250, "DESTROY"},   {35251, "DESTROY"},   {35252, "DESTROY"},   {35253, "DESTROY"},   {35254, "DESTROY"},
    {35255, "DESTROY"},   {35256, "DESTROY"},   {35257, "DESTROY"},   {35258, "DESTROY"},   {35259, "DESTROY"},
    {35260, "DESTROY"},   {35261, "DESTROY"},   {35262, "DESTROY"},   {35263, "DESTROY"},   {35264, "DESTROY"},
    {35265, "DESTROY"},   {35266, "DESTROY"},   {35267, "DESTROY"},   {35268, "DESTROY"},   {35269, "DESTROY"},
    {35270, "DESTROY"},   {35271, "DESTROY"},   {35272, "DESTROY"},   {35273, "DESTROY"},   {35274, "DESTROY"},
    {35275, "DESTROY"},   {35276, "DESTROY"},   {35277, "DESTROY"},   {35278, "DESTROY"},   {35279, "DESTROY"},
    {35280, "DESTROY"},   {35281, "DESTROY"},   {35282, "DESTROY"},   {35283, "DESTROY"},   {35284, "DESTROY"},
    {35285, "DESTROY"},   {35286, "DESTROY"},   {35287, "DESTROY"},   {35288, "DESTROY"},   {35289, "DESTROY"},
    {35290, "DESTROY"},   {35291, "DESTROY"},   {35292, "DESTROY"},   {35293, "DESTROY"},   {35294, "DESTROY"},
    {35295, "DESTROY"},   {35296, "DESTROY"},   {35297, "DESTROY"},   {35298, "DESTROY"},   {35299, "DESTROY"},
    {35300, "DESTROY"},   {35301, "DESTROY"},   {35302, "DESTROY"},   {35303, "DESTROY"},   {35304, "DESTROY"},
    {35305, "DESTROY"},   {35306, "DESTROY"},   {35307, "DESTROY"},   {35308, "DESTROY"},   {35309, "DESTROY"},
    {35310, "DESTROY"},   {35311, "DESTROY"},   {35312, "DESTROY"},   {35313, "DESTROY"},   {35314, "DESTROY"},
    {35315, "DESTROY"},   {35316, "DESTROY"},   {35317, "DESTROY"},   {35318, "DESTROY"},   {35319, "DESTROY"},
    {35320, "DESTROY"},   {35321, "DESTROY"},   {35322, "DESTROY"},   {35323, "DESTROY"},   {35324, "DESTROY"},
    {35325, "DESTROY"},   {35326, "DESTROY"},   {35327, "DESTROY"},   {35328, "DESTROY"},   {35329, "DESTROY"},
    {35330, "DESTROY"},   {35331, "DESTROY"},   {35332, "DESTROY"},   {35333, "DESTROY"},   {35334, "DESTROY"},
    {35335, "DESTROY"},   {35336, "DESTROY"},   {35337, "DESTROY"},   {35338, "DESTROY"},   {35339, "DESTROY"},
    {35340, "DESTROY"},   {35341, "DESTROY"},   {35342, "DESTROY"},   {35343, "DESTROY"},   {35344, "DESTROY"},
    {35345, "DESTROY"},   {35346, "DESTROY"},   {35347, "DESTROY"},   {35348, "DESTROY"},   {35349, "DESTROY"},
    {35350, "DESTROY"},   {35351, "DESTROY"},   {35352, "DESTROY"},   {35353, "DESTROY"},   {35354, "DESTROY"},
    {35355, "DESTROY"},   {35356, "DESTROY"},   {35357, "DESTROY"},   {35358, "DESTROY"},   {35359, "DESTROY"},
    {35360, "DESTROY"},   {35361, "DESTROY"},   {35362, "DESTROY"},   {35363, "DESTROY"},   {35364, "DESTROY"},
    {35365, "DESTROY"},   {35366, "DESTROY"},   {35367, "DESTROY"},   {35368, "DESTROY"},   {35369, "DESTROY"},
    {35370, "DESTROY"},   {35371, "DESTROY"},   {35372, "DESTROY"},   {35373, "DESTROY"},   {35374, "DESTROY"},
    {35375, "DESTROY"},   {35376, "DESTROY"},   {35377, "DESTROY"},   {35378, "DESTROY"},   {35379, "DESTROY"},
    {35380, "DESTROY"},   {35381, "DESTROY"},   {35382, "DESTROY"},   {35383, "DESTROY"},   {35384, "DESTROY"},
    {35385, "DESTROY"},   {35386, "DESTROY"},   {35387, "DESTROY"},   {35388, "DESTROY"},   {35389, "DESTROY"},
    {35390, "DESTROY"},   {35391, "DESTROY"},   {35392, "DESTROY"},   {35393, "DESTROY"},   {35394, "DESTROY"},
    {35395, "DESTROY"},   {35396, "DESTROY"},   {35397, "DESTROY"},   {35398, "DESTROY"},   {35399, "DESTROY"},
    {35400, "DESTROY"},   {35401, "DESTROY"},   {35402, "DESTROY"},   {35403, "DESTROY"},   {35404, "DESTROY"},
    {35405, "DESTROY"},   {35406, "DESTROY"},   {35407, "DESTROY"},   {35408, "DESTROY"},   {35409, "DESTROY"},
    {35410, "DESTROY"},   {35411, "DESTROY"},   {35412, "DESTROY"},   {35413, "DESTROY"},   {35414, "DESTROY"},
    {35415, "DESTROY"},   {35416, "DESTROY"},   {35417, "DESTROY"},   {35418, "DESTROY"},   {35419, "DESTROY"},
    {35420, "DESTROY"},   {35421, "DESTROY"},   {35422, "DESTROY"},   {35423, "DESTROY"},   {35424, "DESTROY"},
    {35425, "DESTROY"},   {35426, "DESTROY"},   {35427, "DESTROY"},   {35428, "DESTROY"},   {35429, "DESTROY"},
    {35430, "DESTROY"},   {35431, "DESTROY"},   {35432, "DESTROY"},   {35433, "DESTROY"},   {35434, "DESTROY"},
    {35435, "DESTROY"},   {35436, "DESTROY"},   {35437, "DESTROY"},   {35438, "DESTROY"},   {35439, "DESTROY"},
    {35440, "DESTROY"},   {35441, "DESTROY"},   {35442, "DESTROY"},   {35443, "DESTROY"},   {35444, "DESTROY"},
    {35445, "DESTROY"},   {35446, "DESTROY"},   {35447, "DESTROY"},   {35448, "DESTROY"},   {35449, "DESTROY"},
    {35643, "DESTROY"},   {35644, "DESTROY"},   {35645, "DESTROY"},   {35646, "DESTROY"},   {35647, "DESTROY"},
    {35648, "DESTROY"},   {35649, "DESTROY"},   {35650, "DESTROY"},   {35651, "DESTROY"},   {35652, "DESTROY"},
    {35653, "DESTROY"},   {35654, "DESTROY"},   {35655, "DESTROY"},   {35656, "DESTROY"},   {35657, "DESTROY"},
    {35658, "DESTROY"},   {35659, "DESTROY"},   {35660, "DESTROY"},   {35661, "DESTROY"},   {35662, "DESTROY"},
    {35663, "DESTROY"},   {35664, "DESTROY"},   {35665, "DESTROY"},   {35666, "DESTROY"},   {35667, "DESTROY"},
    {35668, "DESTROY"},   {35669, "DESTROY"},   {35670, "DESTROY"},   {35671, "DESTROY"},   {35672, "DESTROY"},
    {35673, "DESTROY"},   {35674, "DESTROY"},   {35675, "DESTROY"},   {35676, "DESTROY"},   {35677, "DESTROY"},
    {35678, "DESTROY"},   {35679, "DESTROY"},   {35680, "DESTROY"},   {35681, "DESTROY"},   {35682, "DESTROY"},
    {35683, "DESTROY"},   {35684, "DESTROY"},   {35685, "DESTROY"},   {35686, "DESTROY"},   {35687, "DESTROY"},
    {35688, "DESTROY"},   {35689, "DESTROY"},   {35690, "DESTROY"},   {35691, "DESTROY"},   {35692, "DESTROY"},
    {35693, "DESTROY"},   {35694, "DESTROY"},   {35695, "DESTROY"},   {35696, "DESTROY"},   {35697, "DESTROY"},
    {35698, "DESTROY"},   {35699, "DESTROY"},   {35700, "DESTROY"},   {35701, "DESTROY"},   {35702, "DESTROY"},
    {35703, "DESTROY"},   {35704, "DESTROY"},   {35705, "DESTROY"},   {35706, "DESTROY"},   {35707, "DESTROY"},
    {35708, "DESTROY"},   {35709, "DESTROY"},   {35710, "DESTROY"},   {35711, "DESTROY"},   {35712, "DESTROY"},
    {35713, "DESTROY"},   {35714, "DESTROY"},   {35715, "DESTROY"},   {35716, "DESTROY"},   {35717, "DESTROY"},
    {35718, "DESTROY"},   {35719, "DESTROY"},   {35720, "DESTROY"},   {35721, "DESTROY"},   {35722, "DESTROY"},
    {35723, "DESTROY"},   {35724, "DESTROY"},   {35725, "DESTROY"},   {35726, "DESTROY"},   {35727, "DESTROY"},
    {35728, "DESTROY"},   {35729, "DESTROY"},   {35730, "DESTROY"},   {35731, "DESTROY"},   {35732, "DESTROY"},
    {35733, "DESTROY"},   {35734, "DESTROY"},   {35735, "DESTROY"},   {35736, "DESTROY"},   {35737, "DESTROY"},
    {35738, "DESTROY"},   {35739, "DESTROY"},   {35740, "DESTROY"},   {35741, "DESTROY"},   {35742, "DESTROY"},
    {35743, "DESTROY"},   {35744, "DESTROY"},   {35745, "DESTROY"},   {35746, "DESTROY"},   {35747, "DESTROY"},
    {35748, "DESTROY"},   {35749, "DESTROY"},   {35750, "DESTROY"},   {35751, "DESTROY"},   {35752, "DESTROY"},
    {35753, "DESTROY"},   {35754, "DESTROY"},   {35755, "DESTROY"},   {35756, "DESTROY"},   {35757, "DESTROY"},
    {35758, "DESTROY"},   {35759, "DESTROY"},   {35760, "DESTROY"},   {35761, "DESTROY"},   {35762, "DESTROY"},
    {35763, "DESTROY"},   {35764, "DESTROY"},   {35765, "DESTROY"},   {35766, "DESTROY"},   {35767, "DESTROY"},
    {35768, "DESTROY"},   {35769, "DESTROY"},   {35770, "DESTROY"},   {35771, "DESTROY"},   {35772, "DESTROY"},
    {35773, "DESTROY"},   {35774, "DESTROY"},   {35775, "DESTROY"},   {35776, "DESTROY"},   {35777, "DESTROY"},
    {35778, "DESTROY"},   {35779, "DESTROY"},   {35780, "DESTROY"},   {35781, "DESTROY"},   {35782, "DESTROY"},
    {35783, "DESTROY"},   {35784, "DESTROY"},   {35785, "DESTROY"},   {35786, "DESTROY"},   {35787, "DESTROY"},
    {35788, "DESTROY"},   {35789, "DESTROY"},   {35790, "DESTROY"},   {35791, "DESTROY"},   {35792, "DESTROY"},
    {35793, "DESTROY"},   {35794, "DESTROY"},   {35795, "DESTROY"},   {35796, "DESTROY"},   {35797, "DESTROY"},
    {35798, "DESTROY"},   {35799, "DESTROY"},   {35800, "DESTROY"},   {35801, "DESTROY"},   {35802, "DESTROY"},
    {35803, "DESTROY"},   {35804, "DESTROY"},   {35805, "DESTROY"},   {35806, "DESTROY"},   {35807, "DESTROY"},
    {35808, "DESTROY"},   {35809, "DESTROY"},   {35810, "DESTROY"},   {35811, "DESTROY"},   {35812, "DESTROY"},
    {35813, "DESTROY"},   {35814, "DESTROY"},   {35815, "DESTROY"},   {35816, "DESTROY"},   {35817, "DESTROY"},
    {35818, "DESTROY"},   {35819, "DESTROY"},   {35820, "DESTROY"},   {35821, "DESTROY"},   {35822, "DESTROY"},
    {35823, "DESTROY"},   {35824, "DESTROY"},   {35825, "DESTROY"},   {35826, "DESTROY"},   {35827, "DESTROY"},
    {35828, "DESTROY"},   {35829, "DESTROY"},   {35830, "DESTROY"},   {35831, "DESTROY"},   {35832, "DESTROY"},
    {35833, "DESTROY"},   {35834, "DESTROY"},   {35835, "DESTROY"},   {35836, "DESTROY"},   {35837, "DESTROY"},
    {35838, "DESTROY"},   {35839, "DESTROY"},   {35840, "DESTROY"},   {35841, "DESTROY"},   {35842, "DESTROY"},
    {35843, "DESTROY"},   {35844, "DESTROY"},   {35845, "DESTROY"},   {35846, "DESTROY"},   {35847, "DESTROY"},
    {35848, "DESTROY"},   {35849, "DESTROY"},   {35850, "DESTROY"},   {35851, "DESTROY"},   {35852, "DESTROY"},
    {35853, "DESTROY"},   {35854, "DESTROY"},   {35855, "DESTROY"},   {35856, "DESTROY"},   {35857, "DESTROY"},
    {35858, "DESTROY"},   {35859, "DESTROY"},   {35860, "DESTROY"},   {35861, "DESTROY"},   {35862, "DESTROY"},
    {35863, "DESTROY"},   {35864, "DESTROY"},   {35865, "DESTROY"},   {35866, "DESTROY"},   {35867, "DESTROY"},
    {35868, "DESTROY"},   {35869, "DESTROY"},   {35870, "DESTROY"},   {35871, "DESTROY"},   {35872, "DESTROY"},
    {35873, "DESTROY"},   {35874, "DESTROY"},   {35875, "DESTROY"},   {35876, "DESTROY"},   {35877, "DESTROY"},
    {35878, "DESTROY"},   {35879, "DESTROY"},   {35880, "DESTROY"},   {35881, "DESTROY"},   {35882, "DESTROY"},
    {35883, "DESTROY"},   {35884, "DESTROY"},   {35885, "DESTROY"},   {35886, "DESTROY"},   {35887, "DESTROY"},
    {37547, "DESTROY"},   {37548, "DESTROY"},   {37558, "DESTROY"},   {37559, "BLOCK"},     {37560, "DESTROY"},
    {37561, "DESTROY"},   {37562, "DESTROY"},   {37563, "DESTROY"},   {37564, "DESTROY"},   {37565, "DESTROY"},
    {37566, "DESTROY"},   {37567, "DESTROY"},   {37568, "DESTROY"},   {37569, "DESTROY"},   {37570, "DESTROY"},
    {37571, "DESTROY"},   {37572, "DESTROY"},   {37573, "DESTROY"},   {37574, "DESTROY"},   {37575, "DESTROY"},
    {37670, "DESTROY"},   {37671, "DESTROY"},   {37672, "DESTROY"},   {37673, "DESTROY"},   {37674, "DESTROY"},
    {37675, "DESTROY"},   {37676, "DESTROY"},   {37677, "DESTROY"},   {37678, "DESTROY"},   {37679, "DESTROY"},
    {37680, "DESTROY"},   {37681, "DESTROY"},   {37682, "DESTROY"},   {37683, "DESTROY"},   {37684, "DESTROY"},
    {37685, "DESTROY"},   {37686, "DESTROY"},   {37687, "DESTROY"},   {37688, "DESTROY"},   {37689, "DESTROY"},
    {37690, "DESTROY"},   {37691, "DESTROY"},   {37692, "DESTROY"},   {37693, "DESTROY"},   {37694, "DESTROY"},
    {37695, "DESTROY"},   {37696, "DESTROY"},   {37697, "DESTROY"},   {37698, "DESTROY"},   {37699, "DESTROY"},
    {37700, "DESTROY"},   {37701, "DESTROY"},   {37702, "DESTROY"},   {37703, "DESTROY"},   {37704, "DESTROY"},
    {37705, "DESTROY"},   {37706, "DESTROY"},   {37707, "DESTROY"},   {37708, "DESTROY"},   {37709, "DESTROY"},
    {37710, "DESTROY"},   {37711, "DESTROY"},   {37712, "DESTROY"},   {37713, "DESTROY"},   {37714, "DESTROY"},
    {37715, "DESTROY"},   {37716, "DESTROY"},   {37717, "DESTROY"},   {37718, "DESTROY"},   {37719, "DESTROY"},
    {37720, "DESTROY"},   {37721, "DESTROY"},   {37722, "DESTROY"},   {37723, "DESTROY"},   {37724, "DESTROY"},
    {37725, "DESTROY"},   {37726, "DESTROY"},   {37727, "DESTROY"},   {37728, "DESTROY"},   {37729, "DESTROY"},
    {37730, "DESTROY"},   {37731, "DESTROY"},   {37732, "DESTROY"},   {37733, "DESTROY"},   {37734, "DESTROY"},
    {37735, "DESTROY"},   {37736, "DESTROY"},   {37737, "DESTROY"},   {37738, "DESTROY"},   {37739, "DESTROY"},
    {37740, "DESTROY"},   {37741, "DESTROY"},   {37742, "DESTROY"},   {37743, "DESTROY"},   {37744, "DESTROY"},
    {37745, "DESTROY"},   {37746, "DESTROY"},   {37747, "DESTROY"},   {37748, "DESTROY"},   {37749, "DESTROY"},
    {37750, "DESTROY"},   {37751, "DESTROY"},   {37752, "DESTROY"},   {37753, "DESTROY"},   {37754, "DESTROY"},
    {37755, "DESTROY"},   {37756, "DESTROY"},   {37757, "DESTROY"},   {37758, "DESTROY"},   {37759, "DESTROY"},
    {37760, "DESTROY"},   {37761, "DESTROY"},   {37762, "DESTROY"},   {37763, "DESTROY"},   {37764, "DESTROY"},
    {37765, "DESTROY"},   {37766, "DESTROY"},   {37767, "DESTROY"},   {37768, "DESTROY"},   {37769, "DESTROY"},
    {37770, "DESTROY"},   {37771, "DESTROY"},   {37772, "DESTROY"},   {37773, "DESTROY"},   {37774, "DESTROY"},
    {37775, "DESTROY"},   {37776, "DESTROY"},   {37777, "DESTROY"},   {37778, "DESTROY"},   {37779, "DESTROY"},
    {37780, "DESTROY"},   {37781, "DESTROY"},   {37782, "DESTROY"},   {37783, "DESTROY"},   {37784, "DESTROY"},
    {37785, "DESTROY"},   {37786, "DESTROY"},   {37787, "DESTROY"},   {37788, "DESTROY"},   {37789, "DESTROY"},
    {37790, "DESTROY"},   {37791, "DESTROY"},   {37792, "DESTROY"},   {37793, "DESTROY"},   {37794, "DESTROY"},
    {37795, "DESTROY"},   {37796, "DESTROY"},   {37797, "DESTROY"},   {37798, "DESTROY"},   {37799, "DESTROY"},
    {37800, "DESTROY"},   {37801, "DESTROY"},   {37802, "DESTROY"},   {37803, "DESTROY"},   {37804, "DESTROY"},
    {37805, "DESTROY"},   {37806, "DESTROY"},   {37807, "DESTROY"},   {37808, "DESTROY"},   {37809, "DESTROY"},
    {37810, "DESTROY"},   {37811, "DESTROY"},   {37812, "DESTROY"},   {37813, "DESTROY"},   {37814, "DESTROY"},
    {37815, "DESTROY"},   {37816, "DESTROY"},   {37817, "DESTROY"},   {37818, "DESTROY"},   {37819, "DESTROY"},
    {37820, "DESTROY"},   {37821, "DESTROY"},   {37822, "DESTROY"},   {37823, "DESTROY"},   {37824, "DESTROY"},
    {37825, "DESTROY"},   {37826, "DESTROY"},   {37827, "DESTROY"},   {37828, "DESTROY"},   {37829, "DESTROY"},
    {37830, "DESTROY"},   {37831, "DESTROY"},   {37832, "DESTROY"},   {37833, "DESTROY"},   {37834, "DESTROY"},
    {37835, "DESTROY"},   {37836, "DESTROY"},   {37837, "DESTROY"},   {37838, "DESTROY"},   {37839, "DESTROY"},
}};

constexpr std::array<BrewingMix, 68> kBrewingMixesTable = {{
    {"potionMixes", "awkward", "blaze_powder", "strength"},
    {"potionMixes", "awkward", "breeze_rod", "wind_charged"},
    {"potionMixes", "awkward", "cobweb", "weaving"},
    {"potionMixes", "awkward", "ghast_tear", "regeneration"},
    {"potionMixes", "awkward", "glistering_melon_slice", "healing"},
    {"potionMixes", "awkward", "golden_carrot", "night_vision"},
    {"potionMixes", "awkward", "ice_ball", "freezing"},
    {"potionMixes", "awkward", "magma_cream", "fire_resistance"},
    {"potionMixes", "awkward", "phantom_membrane", "slow_falling"},
    {"potionMixes", "awkward", "pufferfish", "water_breathing"},
    {"potionMixes", "awkward", "rabbit_foot", "leaping"},
    {"potionMixes", "awkward", "slime_block", "oozing"},
    {"potionMixes", "awkward", "spider_eye", "poison"},
    {"potionMixes", "awkward", "stone", "infested"},
    {"potionMixes", "awkward", "sugar", "swiftness"},
    {"potionMixes", "awkward", "turtle_helmet", "turtle_master"},
    {"potionMixes", "fire_resistance", "redstone", "long_fire_resistance"},
    {"potionMixes", "freezing", "redstone", "long_freezing"},
    {"potionMixes", "harming", "glowstone_dust", "strong_harming"},
    {"potionMixes", "healing", "fermented_spider_eye", "harming"},
    {"potionMixes", "healing", "glowstone_dust", "strong_healing"},
    {"potionMixes", "invisibility", "redstone", "long_invisibility"},
    {"potionMixes", "leaping", "fermented_spider_eye", "slowness"},
    {"potionMixes", "leaping", "glowstone_dust", "strong_leaping"},
    {"potionMixes", "leaping", "redstone", "long_leaping"},
    {"potionMixes", "long_leaping", "fermented_spider_eye", "long_slowness"},
    {"potionMixes", "long_night_vision", "fermented_spider_eye", "long_invisibility"},
    {"potionMixes", "long_poison", "fermented_spider_eye", "harming"},
    {"potionMixes", "long_swiftness", "fermented_spider_eye", "long_slowness"},
    {"potionMixes", "night_vision", "fermented_spider_eye", "invisibility"},
    {"potionMixes", "night_vision", "redstone", "long_night_vision"},
    {"potionMixes", "poison", "fermented_spider_eye", "harming"},
    {"potionMixes", "poison", "glowstone_dust", "strong_poison"},
    {"potionMixes", "poison", "redstone", "long_poison"},
    {"potionMixes", "regeneration", "glowstone_dust", "strong_regeneration"},
    {"potionMixes", "regeneration", "redstone", "long_regeneration"},
    {"potionMixes", "slow_falling", "redstone", "long_slow_falling"},
    {"potionMixes", "slowness", "glowstone_dust", "strong_slowness"},
    {"potionMixes", "slowness", "redstone", "long_slowness"},
    {"potionMixes", "strength", "glowstone_dust", "strong_strength"},
    {"potionMixes", "strength", "redstone", "long_strength"},
    {"potionMixes", "strong_healing", "fermented_spider_eye", "strong_harming"},
    {"potionMixes", "strong_poison", "fermented_spider_eye", "strong_harming"},
    {"potionMixes", "swiftness", "fermented_spider_eye", "slowness"},
    {"potionMixes", "swiftness", "glowstone_dust", "strong_swiftness"},
    {"potionMixes", "swiftness", "redstone", "long_swiftness"},
    {"potionMixes", "turtle_master", "glowstone_dust", "strong_turtle_master"},
    {"potionMixes", "turtle_master", "redstone", "long_turtle_master"},
    {"potionMixes", "water", "blaze_powder", "mundane"},
    {"potionMixes", "water_breathing", "redstone", "long_water_breathing"},
    {"potionMixes", "water", "breeze_rod", "mundane"},
    {"potionMixes", "water", "cobweb", "mundane"},
    {"potionMixes", "water", "fermented_spider_eye", "weakness"},
    {"potionMixes", "water", "ghast_tear", "mundane"},
    {"potionMixes", "water", "glistering_melon_slice", "mundane"},
    {"potionMixes", "water", "glowstone_dust", "thick"},
    {"potionMixes", "water", "ice_ball", "mundane"},
    {"potionMixes", "water", "magma_cream", "mundane"},
    {"potionMixes", "water", "nether_wart", "awkward"},
    {"potionMixes", "water", "rabbit_foot", "mundane"},
    {"potionMixes", "water", "redstone", "mundane"},
    {"potionMixes", "water", "slime_block", "mundane"},
    {"potionMixes", "water", "spider_eye", "mundane"},
    {"potionMixes", "water", "stone", "mundane"},
    {"potionMixes", "water", "sugar", "mundane"},
    {"potionMixes", "weakness", "redstone", "long_weakness"},
    {"containerMixes", "potion", "gunpowder", "splash_potion"},
    {"containerMixes", "splash_potion", "dragon_breath", "lingering_potion"},
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 45> kWeatheringStepsTable = {{
    {"copper_bars", "exposed_copper_bars"},
    {"exposed_copper_bars", "weathered_copper_bars"},
    {"weathered_copper_bars", "oxidized_copper_bars"},
    {"copper_chain", "exposed_copper_chain"},
    {"exposed_copper_chain", "weathered_copper_chain"},
    {"weathered_copper_chain", "oxidized_copper_chain"},
    {"copper_lantern", "exposed_copper_lantern"},
    {"exposed_copper_lantern", "weathered_copper_lantern"},
    {"weathered_copper_lantern", "oxidized_copper_lantern"},
    {"copper_block", "exposed_copper"},
    {"exposed_copper", "weathered_copper"},
    {"weathered_copper", "oxidized_copper"},
    {"cut_copper", "exposed_cut_copper"},
    {"exposed_cut_copper", "weathered_cut_copper"},
    {"weathered_cut_copper", "oxidized_cut_copper"},
    {"chiseled_copper", "exposed_chiseled_copper"},
    {"exposed_chiseled_copper", "weathered_chiseled_copper"},
    {"weathered_chiseled_copper", "oxidized_chiseled_copper"},
    {"cut_copper_stairs", "exposed_cut_copper_stairs"},
    {"exposed_cut_copper_stairs", "weathered_cut_copper_stairs"},
    {"weathered_cut_copper_stairs", "oxidized_cut_copper_stairs"},
    {"cut_copper_slab", "exposed_cut_copper_slab"},
    {"exposed_cut_copper_slab", "weathered_cut_copper_slab"},
    {"weathered_cut_copper_slab", "oxidized_cut_copper_slab"},
    {"copper_door", "exposed_copper_door"},
    {"exposed_copper_door", "weathered_copper_door"},
    {"weathered_copper_door", "oxidized_copper_door"},
    {"copper_trapdoor", "exposed_copper_trapdoor"},
    {"exposed_copper_trapdoor", "weathered_copper_trapdoor"},
    {"weathered_copper_trapdoor", "oxidized_copper_trapdoor"},
    {"copper_grate", "exposed_copper_grate"},
    {"exposed_copper_grate", "weathered_copper_grate"},
    {"weathered_copper_grate", "oxidized_copper_grate"},
    {"copper_bulb", "exposed_copper_bulb"},
    {"exposed_copper_bulb", "weathered_copper_bulb"},
    {"weathered_copper_bulb", "oxidized_copper_bulb"},
    {"copper_chest", "exposed_copper_chest"},
    {"exposed_copper_chest", "weathered_copper_chest"},
    {"weathered_copper_chest", "oxidized_copper_chest"},
    {"copper_golem_statue", "exposed_copper_golem_statue"},
    {"exposed_copper_golem_statue", "weathered_copper_golem_statue"},
    {"weathered_copper_golem_statue", "oxidized_copper_golem_statue"},
    {"lightning_rod", "exposed_lightning_rod"},
    {"exposed_lightning_rod", "weathered_lightning_rod"},
    {"weathered_lightning_rod", "oxidized_lightning_rod"},
}};

constexpr std::array<std::pair<std::int32_t, std::int32_t>, 1195> kBlockMapColorsTable = {{
    {0, 0},      {1, 11},     {2, 10},     {4, 14},     {6, 11},     {8, 1},      {10, 10},    {12, 34},    {14, 11},
    {15, 13},    {16, 34},    {17, 2},     {18, 10},    {19, 15},    {20, 36},    {21, 26},    {22, 11},    {25, 14},
    {26, 28},    {27, 22},    {28, 18},    {30, 7},     {40, 20},    {42, 7},     {44, 6},     {46, 7},     {86, 6},
    {88, 11},    {89, 12},    {105, 4},    {121, 2},    {126, 15},   {127, 11},   {133, 59},   {134, 11},   {135, 59},
    {136, 11},   {137, 59},   {138, 35},   {139, 34},   {140, 13},   {141, 34},   {142, 26},   {143, 34},   {144, 26},
    {145, 14},   {146, 2},    {147, 14},   {148, 34},   {149, 10},   {150, 34},   {151, 11},   {152, 15},   {153, 11},
    {154, 43},   {155, 36},   {156, 43},   {157, 26},   {160, 11},   {161, 14},   {162, 11},   {163, 34},   {164, 28},
    {165, 34},   {167, 22},   {168, 34},   {174, 7},    {175, 18},   {176, 7},    {177, 34},   {180, 2},    {183, 10},
    {186, 15},   {189, 42},   {190, 36},   {191, 42},   {192, 26},   {195, 14},   {198, 13},   {201, 28},   {204, 22},
    {207, 18},   {210, 13},   {213, 34},   {216, 2},    {219, 10},   {222, 21},   {225, 43},   {228, 26},   {231, 28},
    {234, 34},   {237, 13},   {240, 34},   {243, 2},    {246, 10},   {249, 15},   {252, 42},   {255, 26},   {258, 14},
    {261, 28},   {264, 22},   {267, 7},    {407, 20},   {435, 7},    {463, 6},    {491, 7},    {519, 28},   {547, 15},
    {575, 18},   {603, 7},    {659, 18},   {661, 0},    {662, 11},   {663, 59},   {664, 32},   {665, 11},   {677, 2},
    {680, 13},   {2030, 3},   {2031, 8},   {2032, 3},   {2033, 8},   {2034, 3},   {2035, 8},   {2036, 3},   {2037, 8},
    {2038, 3},   {2039, 8},   {2040, 3},   {2041, 8},   {2042, 3},   {2043, 8},   {2044, 3},   {2045, 8},   {2046, 3},
    {2047, 15},  {2048, 3},   {2049, 15},  {2050, 3},   {2051, 15},  {2052, 3},   {2053, 15},  {2054, 3},   {2055, 15},
    {2056, 3},   {2057, 15},  {2058, 3},   {2059, 15},  {2060, 3},   {2061, 15},  {2062, 3},   {2063, 16},  {2064, 3},
    {2065, 16},  {2066, 3},   {2067, 16},  {2068, 3},   {2069, 16},  {2070, 3},   {2071, 16},  {2072, 3},   {2073, 16},
    {2074, 3},   {2075, 16},  {2076, 3},   {2077, 16},  {2078, 3},   {2079, 17},  {2080, 3},   {2081, 17},  {2082, 3},
    {2083, 17},  {2084, 3},   {2085, 17},  {2086, 3},   {2087, 17},  {2088, 3},   {2089, 17},  {2090, 3},   {2091, 17},
    {2092, 3},   {2093, 17},  {2094, 3},   {2095, 18},  {2096, 3},   {2097, 18},  {2098, 3},   {2099, 18},  {2100, 3},
    {2101, 18},  {2102, 3},   {2103, 18},  {2104, 3},   {2105, 18},  {2106, 3},   {2107, 18},  {2108, 3},   {2109, 18},
    {2110, 3},   {2111, 19},  {2112, 3},   {2113, 19},  {2114, 3},   {2115, 19},  {2116, 3},   {2117, 19},  {2118, 3},
    {2119, 19},  {2120, 3},   {2121, 19},  {2122, 3},   {2123, 19},  {2124, 3},   {2125, 19},  {2126, 3},   {2127, 20},
    {2128, 3},   {2129, 20},  {2130, 3},   {2131, 20},  {2132, 3},   {2133, 20},  {2134, 3},   {2135, 20},  {2136, 3},
    {2137, 20},  {2138, 3},   {2139, 20},  {2140, 3},   {2141, 20},  {2142, 3},   {2143, 21},  {2144, 3},   {2145, 21},
    {2146, 3},   {2147, 21},  {2148, 3},   {2149, 21},  {2150, 3},   {2151, 21},  {2152, 3},   {2153, 21},  {2154, 3},
    {2155, 21},  {2156, 3},   {2157, 21},  {2158, 3},   {2159, 22},  {2160, 3},   {2161, 22},  {2162, 3},   {2163, 22},
    {2164, 3},   {2165, 22},  {2166, 3},   {2167, 22},  {2168, 3},   {2169, 22},  {2170, 3},   {2171, 22},  {2172, 3},
    {2173, 22},  {2174, 3},   {2175, 23},  {2176, 3},   {2177, 23},  {2178, 3},   {2179, 23},  {2180, 3},   {2181, 23},
    {2182, 3},   {2183, 23},  {2184, 3},   {2185, 23},  {2186, 3},   {2187, 23},  {2188, 3},   {2189, 23},  {2190, 3},
    {2191, 24},  {2192, 3},   {2193, 24},  {2194, 3},   {2195, 24},  {2196, 3},   {2197, 24},  {2198, 3},   {2199, 24},
    {2200, 3},   {2201, 24},  {2202, 3},   {2203, 24},  {2204, 3},   {2205, 24},  {2206, 3},   {2207, 25},  {2208, 3},
    {2209, 25},  {2210, 3},   {2211, 25},  {2212, 3},   {2213, 25},  {2214, 3},   {2215, 25},  {2216, 3},   {2217, 25},
    {2218, 3},   {2219, 25},  {2220, 3},   {2221, 25},  {2222, 3},   {2223, 26},  {2224, 3},   {2225, 26},  {2226, 3},
    {2227, 26},  {2228, 3},   {2229, 26},  {2230, 3},   {2231, 26},  {2232, 3},   {2233, 26},  {2234, 3},   {2235, 26},
    {2236, 3},   {2237, 26},  {2238, 3},   {2239, 27},  {2240, 3},   {2241, 27},  {2242, 3},   {2243, 27},  {2244, 3},
    {2245, 27},  {2246, 3},   {2247, 27},  {2248, 3},   {2249, 27},  {2250, 3},   {2251, 27},  {2252, 3},   {2253, 27},
    {2254, 3},   {2255, 28},  {2256, 3},   {2257, 28},  {2258, 3},   {2259, 28},  {2260, 3},   {2261, 28},  {2262, 3},
    {2263, 28},  {2264, 3},   {2265, 28},  {2266, 3},   {2267, 28},  {2268, 3},   {2269, 28},  {2270, 3},   {2271, 29},
    {2272, 3},   {2273, 29},  {2274, 3},   {2275, 29},  {2276, 3},   {2277, 29},  {2278, 3},   {2279, 29},  {2280, 3},
    {2281, 29},  {2282, 3},   {2283, 29},  {2284, 3},   {2285, 29},  {2286, 18},  {2302, 0},   {2350, 11},  {2362, 3},
    {2363, 7},   {2365, 13},  {2366, 7},   {2367, 52},  {2368, 18},  {2370, 12},  {2373, 11},  {2409, 8},   {2410, 15},
    {2411, 16},  {2412, 17},  {2413, 18},  {2414, 19},  {2415, 20},  {2416, 21},  {2417, 22},  {2418, 23},  {2419, 24},
    {2420, 25},  {2421, 26},  {2422, 27},  {2423, 28},  {2424, 29},  {2425, 8},   {2505, 15},  {2585, 16},  {2665, 17},
    {2745, 18},  {2825, 19},  {2905, 20},  {2985, 21},  {3065, 22},  {3145, 23},  {3225, 24},  {3305, 25},  {3385, 26},
    {3465, 27},  {3545, 28},  {3625, 29},  {3705, 8},   {3711, 15},  {3717, 16},  {3723, 17},  {3729, 18},  {3735, 19},
    {3741, 20},  {3747, 21},  {3753, 22},  {3759, 23},  {3765, 24},  {3771, 25},  {3777, 26},  {3783, 27},  {3789, 28},
    {3795, 29},  {3801, 11},  {3813, 7},   {3828, 26},  {3829, 28},  {3830, 30},  {3831, 6},   {3832, 28},  {3833, 4},
    {3835, 13},  {4092, 15},  {4156, 18},  {4220, 2},   {4284, 36},  {4348, 53},  {4412, 26},  {4476, 10},  {4540, 28},
    {4604, 13},  {4668, 14},  {4732, 22},  {4796, 34},  {4860, 56},  {4924, 11},  {4925, 29},  {4926, 0},   {4931, 4},
    {5443, 17},  {5444, 11},  {5445, 15},  {5463, 13},  {5567, 0},   {6863, 11},  {6864, 59},  {6865, 31},  {6866, 13},
    {6867, 7},   {6873, 18},  {6875, 10},  {6883, 11},  {6891, 13},  {6923, 34},  {6955, 2},   {6987, 15},  {7019, 36},
    {7051, 10},  {7083, 26},  {7115, 14},  {7147, 28},  {7179, 22},  {7211, 18},  {7243, 13},  {7307, 0},   {7335, 11},
    {7415, 13},  {7423, 34},  {7431, 2},   {7439, 15},  {7447, 36},  {7455, 10},  {7463, 26},  {7471, 14},  {7479, 28},
    {7487, 22},  {7495, 18},  {7503, 13},  {7567, 34},  {7631, 2},   {7695, 15},  {7759, 42},  {7823, 10},  {7887, 26},
    {7951, 14},  {8015, 53},  {8079, 56},  {8143, 28},  {8207, 22},  {8271, 18},  {8335, 13},  {8343, 34},  {8351, 2},
    {8359, 15},  {8367, 42},  {8375, 10},  {8383, 26},  {8391, 14},  {8399, 28},  {8407, 22},  {8415, 53},  {8423, 56},
    {8431, 18},  {8439, 0},   {8463, 11},  {8465, 6},   {8529, 13},  {8531, 34},  {8533, 2},   {8535, 10},  {8537, 15},
    {8539, 36},  {8541, 26},  {8543, 14},  {8545, 28},  {8547, 22},  {8549, 18},  {8551, 11},  {8553, 59},  {8555, 0},
    {8589, 8},   {8597, 5},   {8598, 8},   {9010, 7},   {9026, 20},  {9027, 9},   {9028, 7},   {9044, 10},  {9048, 13},
    {9080, 35},  {9081, 26},  {9083, 29},  {9089, 0},   {9099, 2},   {9100, 0},   {9102, 15},  {9110, 0},   {9181, 8},
    {9182, 15},  {9183, 16},  {9184, 17},  {9185, 18},  {9186, 19},  {9187, 20},  {9188, 21},  {9189, 22},  {9190, 23},
    {9191, 24},  {9192, 25},  {9193, 26},  {9194, 27},  {9195, 28},  {9196, 29},  {9197, 13},  {9261, 34},  {9325, 2},
    {9389, 10},  {9453, 15},  {9517, 36},  {9581, 26},  {9645, 14},  {9709, 28},  {9773, 22},  {9837, 18},  {9901, 11},
    {9905, 10},  {9906, 44},  {9907, 9},   {9913, 10},  {9977, 28},  {10041, 3},  {10105, 0},  {10479, 15}, {10480, 19},
    {10481, 7},  {10537, 61}, {10665, 37}, {10793, 13}, {10825, 28}, {10905, 11}, {10985, 44}, {11065, 24}, {11067, 7},
    {11068, 37}, {11481, 35}, {11594, 28}, {11599, 6},  {11607, 11}, {11615, 29}, {11616, 27}, {11624, 2},  {11625, 29},
    {11626, 37}, {11628, 7},  {11640, 40}, {11648, 2},  {11728, 11}, {11729, 59}, {11730, 11}, {11738, 0},  {11882, 33},
    {11883, 34}, {11963, 2},  {12043, 10}, {12123, 26}, {12135, 31}, {12136, 11}, {12784, 0},  {12815, 7},  {12831, 0},
    {13375, 6},  {13387, 13}, {13411, 30}, {13427, 6},  {13443, 0},  {13459, 13}, {13491, 4},  {13492, 35}, {13493, 11},
    {13503, 14}, {13588, 0},  {13612, 11}, {13624, 36}, {13625, 37}, {13626, 38}, {13627, 39}, {13628, 40}, {13629, 41},
    {13630, 42}, {13631, 43}, {13632, 44}, {13633, 45}, {13634, 46}, {13635, 47}, {13636, 48}, {13637, 49}, {13638, 50},
    {13639, 51}, {13640, 0},  {14152, 15}, {14232, 36}, {14312, 26}, {14392, 14}, {14472, 28}, {14552, 22}, {14632, 18},
    {14792, 1},  {14793, 12}, {14794, 0},  {14795, 12}, {14796, 0},  {14797, 12}, {14798, 0},  {14799, 12}, {14800, 0},
    {14801, 12}, {14802, 0},  {14803, 12}, {14804, 0},  {14805, 12}, {14806, 0},  {14807, 12}, {14808, 0},  {14809, 12},
    {14810, 0},  {14811, 12}, {14812, 0},  {14813, 12}, {14814, 0},  {14815, 12}, {14816, 0},  {14817, 12}, {14818, 0},
    {14819, 12}, {14820, 0},  {14821, 12}, {14822, 0},  {14823, 12}, {14824, 0},  {14825, 12}, {14826, 0},  {14827, 6},
    {14891, 23}, {14892, 31}, {14894, 23}, {14974, 31}, {15134, 23}, {15140, 31}, {15152, 14}, {15153, 18}, {15156, 8},
    {15157, 15}, {15158, 16}, {15159, 17}, {15160, 18}, {15161, 19}, {15162, 20}, {15163, 21}, {15164, 22}, {15165, 23},
    {15166, 24}, {15167, 25}, {15168, 26}, {15169, 27}, {15170, 28}, {15171, 29}, {15172, 15}, {15173, 29}, {15174, 5},
    {15587, 7},  {15599, 13}, {15919, 15}, {16002, 13}, {16008, 34}, {16014, 2},  {16020, 10}, {16026, 15}, {16032, 36},
    {16038, 26}, {16044, 14}, {16050, 28}, {16056, 22}, {16062, 18}, {16074, 11}, {16080, 2},  {16092, 13}, {16098, 11},
    {16104, 28}, {16110, 11}, {16116, 44}, {16122, 35}, {16128, 14}, {16134, 15}, {16146, 11}, {16153, 2},  {16154, 14},
    {16155, 15}, {16156, 34}, {16188, 2},  {16220, 10}, {16252, 15}, {16284, 36}, {16316, 26}, {16348, 14}, {16380, 28},
    {16412, 22}, {16444, 18}, {16476, 34}, {16508, 2},  {16540, 10}, {16572, 15}, {16604, 36}, {16636, 26}, {16668, 14},
    {16700, 28}, {16732, 22}, {16764, 18}, {16796, 34}, {16860, 2},  {16924, 10}, {16988, 15}, {17052, 36}, {17116, 26},
    {17180, 14}, {17244, 28}, {17308, 22}, {17372, 18}, {17436, 0},  {17442, 24}, {17512, 16}, {17602, 2},  {17603, 7},
    {17621, 10}, {17622, 29}, {17623, 24}, {17635, 27}, {17647, 5},  {17655, 35}, {17656, 28}, {17657, 35}, {17658, 2},
    {17661, 0},  {17662, 11}, {17674, 24}, {17680, 8},  {17686, 15}, {17692, 16}, {17698, 17}, {17704, 18}, {17710, 19},
    {17716, 20}, {17722, 21}, {17728, 22}, {17734, 23}, {17740, 46}, {17746, 25}, {17752, 26}, {17758, 27}, {17764, 28},
    {17770, 29}, {17776, 8},  {17780, 15}, {17784, 16}, {17788, 17}, {17792, 18}, {17796, 19}, {17800, 20}, {17804, 21},
    {17808, 22}, {17812, 23}, {17816, 24}, {17820, 25}, {17824, 26}, {17828, 27}, {17832, 28}, {17836, 29}, {17840, 8},
    {17841, 15}, {17842, 16}, {17843, 17}, {17844, 18}, {17845, 19}, {17846, 20}, {17847, 21}, {17848, 22}, {17849, 23},
    {17850, 24}, {17851, 25}, {17852, 26}, {17853, 27}, {17854, 28}, {17855, 29}, {17856, 8},  {17936, 15}, {18016, 16},
    {18096, 17}, {18176, 18}, {18256, 19}, {18336, 20}, {18416, 21}, {18496, 22}, {18576, 23}, {18656, 24}, {18736, 25},
    {18816, 26}, {18896, 27}, {18976, 28}, {19056, 29}, {19136, 8},  {19142, 15}, {19148, 16}, {19154, 17}, {19160, 18},
    {19166, 19}, {19172, 20}, {19178, 21}, {19184, 22}, {19190, 23}, {19196, 24}, {19202, 25}, {19208, 26}, {19214, 27},
    {19220, 28}, {19226, 29}, {19232, 8},  {19233, 15}, {19234, 16}, {19235, 17}, {19236, 18}, {19237, 19}, {19238, 20},
    {19239, 21}, {19240, 22}, {19241, 23}, {19242, 24}, {19243, 25}, {19244, 26}, {19245, 27}, {19246, 28}, {19247, 29},
    {19248, 12}, {19275, 27}, {19276, 2},  {19288, 28}, {19291, 21}, {19328, 25}, {19329, 20}, {19330, 24}, {19331, 28},
    {19332, 18}, {19333, 21}, {19343, 25}, {19345, 20}, {19347, 24}, {19349, 28}, {19351, 18}, {19353, 21}, {19363, 25},
    {19365, 20}, {19367, 24}, {19369, 28}, {19371, 18}, {19373, 21}, {19413, 25}, {19421, 20}, {19429, 24}, {19437, 28},
    {19445, 18}, {19453, 27}, {19461, 5},  {19462, 31}, {19464, 13}, {19465, 7},  {19477, 0},  {19480, 12}, {19482, 10},
    {19562, 15}, {19642, 11}, {19722, 14}, {19802, 11}, {19882, 2},  {19962, 11}, {20042, 2},  {20122, 14}, {20202, 10},
    {20282, 11}, {20362, 35}, {20442, 11}, {20522, 14}, {20602, 10}, {20608, 15}, {20614, 11}, {20620, 14}, {20626, 11},
    {20632, 2},  {20644, 14}, {20650, 10}, {20656, 11}, {20662, 35}, {20668, 11}, {20674, 14}, {20680, 28}, {21004, 23},
    {21328, 15}, {21652, 11}, {21976, 10}, {22300, 11}, {22624, 44}, {22948, 35}, {23272, 11}, {23596, 35}, {23920, 2},
    {24568, 14}, {24892, 2},  {24924, 13}, {24940, 11}, {24956, 13}, {24958, 6},  {24970, 13}, {24987, 11}, {24991, 30},
    {25023, 6},  {25063, 34}, {25127, 7},  {25131, 56}, {25137, 57}, {25143, 55}, {25144, 23}, {25145, 58}, {25146, 23},
    {25148, 53}, {25154, 54}, {25160, 52}, {25161, 35}, {25162, 28}, {25163, 35}, {25190, 23}, {25217, 35}, {25218, 53},
    {25219, 56}, {25220, 53}, {25226, 56}, {25232, 53}, {25234, 56}, {25236, 53}, {25268, 56}, {25300, 53}, {25364, 56},
    {25428, 53}, {25460, 56}, {25492, 53}, {25572, 56}, {25652, 0},  {25700, 53}, {25764, 56}, {25828, 53}, {25860, 56},
    {25892, 53}, {25900, 56}, {25908, 22}, {25928, 0},  {25929, 13}, {25938, 14}, {25954, 18}, {25978, 13}, {26002, 15},
    {26004, 29}, {26012, 0},  {26016, 6},  {26017, 29}, {26931, 0},  {26955, 29}, {27279, 35}, {27281, 14}, {27282, 2},
    {27298, 3},  {27314, 15}, {27330, 16}, {27346, 17}, {27362, 18}, {27378, 19}, {27394, 20}, {27410, 21}, {27426, 22},
    {27442, 23}, {27458, 24}, {27474, 25}, {27490, 26}, {27506, 27}, {27522, 28}, {27538, 29}, {27554, 0},  {27588, 24},
    {27589, 5},  {27601, 24}, {27650, 43}, {28885, 18}, {28886, 30}, {28891, 18}, {30124, 28}, {31358, 36}, {32594, 21},
    {32595, 8},  {32596, 23}, {33076, 29}, {33215, 56}, {33216, 15}, {33217, 44}, {33218, 56}, {33219, 55}, {33220, 15},
    {33221, 44}, {33222, 56}, {33223, 55}, {33224, 11}, {33225, 59}, {33226, 15}, {33227, 44}, {33228, 56}, {33229, 55},
    {33230, 15}, {33231, 44}, {33232, 56}, {33233, 55}, {33234, 15}, {33235, 44}, {33236, 56}, {33237, 55}, {33238, 15},
    {33239, 44}, {33240, 56}, {33241, 55}, {33242, 15}, {33322, 44}, {33402, 56}, {33482, 55}, {33562, 15}, {33642, 44},
    {33722, 56}, {33802, 55}, {33882, 15}, {33888, 44}, {33894, 56}, {33900, 55}, {33906, 15}, {33912, 44}, {33918, 56},
    {33924, 55}, {33930, 15}, {33994, 44}, {34058, 56}, {34122, 55}, {34186, 15}, {34250, 44}, {34314, 56}, {34378, 55},
    {34442, 15}, {34506, 44}, {34570, 56}, {34634, 55}, {34698, 15}, {34762, 44}, {34826, 56}, {34890, 55}, {34954, 15},
    {34956, 44}, {34958, 56}, {34960, 55}, {34962, 15}, {34964, 44}, {34966, 56}, {34968, 55}, {34970, 15}, {34974, 44},
    {34978, 56}, {34982, 55}, {34986, 15}, {34990, 44}, {34994, 56}, {34998, 55}, {35002, 15}, {35026, 44}, {35050, 56},
    {35074, 55}, {35098, 15}, {35122, 44}, {35146, 56}, {35170, 55}, {35194, 15}, {35226, 44}, {35258, 56}, {35290, 55},
    {35322, 15}, {35354, 44}, {35386, 56}, {35418, 55}, {35450, 15}, {35474, 44}, {35498, 56}, {35522, 55}, {35546, 15},
    {35570, 44}, {35594, 56}, {35618, 55}, {35642, 48}, {35643, 5},  {35683, 48}, {35703, 18}, {35723, 7},  {35780, 27},
    {35781, 7},  {35813, 26}, {35829, 27}, {35830, 7},  {35886, 10}, {35889, 45}, {35890, 59}, {37543, 29}, {37544, 60},
    {37545, 15}, {37546, 30}, {37547, 0},  {37549, 2},  {37552, 61}, {37555, 20}, {37558, 12}, {37559, 59}, {37560, 50},
    {37576, 11}, {37668, 6},  {37670, 22}, {37835, 15}, {37836, 6},  {37837, 0},  {37839, 7},
}};

constexpr std::array<std::int32_t, 64> kMapColorsTable = {{
    0,        8368696, 16247203, 13092807, 16711680, 10526975, 10987431, 31744,    16777215, 10791096, 9923917,
    7368816,  4210943, 9402184,  16776437, 14188339, 11685080, 6724056,  15066419, 8375321,  15892389, 5000268,
    10066329, 5013401, 8339378,  3361970,  6704179,  6717235,  10040115, 1644825,  16445005, 6085589,  4882687,
    55610,    8476209, 7340544,  13742497, 10441252, 9787244,  7367818,  12223780, 6780213,  10505550, 3746083,
    8874850,  5725276, 8014168,  4996700,  4993571,  5001770,  9321518,  2430480,  12398641, 9715553,  6035741,
    1474182,  3837580, 5647422,  1356933,  6579300,  14200723, 8365974,  0,        0,
}};

constexpr std::array<FireOddsEntry, 254> kFireOddsTable = {{
    {13, 5, 20},     {14, 5, 20},     {15, 5, 20},     {16, 5, 20},     {17, 5, 20},     {18, 5, 20},
    {19, 5, 20},     {20, 5, 5},      {21, 5, 20},     {22, 5, 20},     {23, 5, 20},     {24, 5, 20},
    {25, 5, 20},     {51, 5, 5},      {52, 5, 5},      {53, 5, 5},      {54, 5, 5},      {55, 5, 5},
    {56, 5, 5},      {57, 5, 5},      {58, 5, 5},      {59, 5, 5},      {60, 5, 5},      {61, 5, 20},
    {63, 5, 5},      {64, 5, 5},      {65, 5, 5},      {66, 5, 5},      {67, 5, 5},      {68, 5, 5},
    {69, 5, 5},      {70, 5, 5},      {71, 5, 5},      {72, 5, 5},      {73, 5, 5},      {74, 5, 5},
    {75, 5, 5},      {76, 5, 5},      {77, 5, 5},      {78, 5, 5},      {79, 5, 5},      {80, 5, 5},
    {81, 5, 5},      {82, 5, 5},      {83, 5, 5},      {84, 5, 5},      {85, 5, 5},      {86, 5, 5},
    {87, 5, 5},      {88, 5, 5},      {89, 5, 5},      {90, 5, 5},      {91, 5, 5},      {92, 5, 5},
    {93, 5, 5},      {94, 30, 60},    {95, 30, 60},    {96, 30, 60},    {97, 30, 60},    {98, 30, 60},
    {99, 30, 60},    {100, 30, 60},   {101, 30, 60},   {102, 30, 60},   {103, 30, 60},   {104, 30, 60},
    {105, 30, 60},   {106, 30, 60},   {107, 30, 60},   {135, 30, 60},   {140, 60, 100},  {141, 60, 100},
    {142, 60, 100},  {143, 60, 100},  {144, 60, 100},  {145, 60, 100},  {146, 60, 100},  {151, 30, 60},
    {152, 30, 60},   {153, 30, 60},   {154, 30, 60},   {155, 30, 60},   {156, 30, 60},   {157, 30, 60},
    {158, 30, 60},   {159, 30, 60},   {160, 30, 60},   {161, 30, 60},   {162, 30, 60},   {163, 30, 60},
    {164, 30, 60},   {165, 30, 60},   {166, 30, 60},   {167, 30, 60},   {168, 30, 60},   {169, 30, 60},
    {170, 30, 60},   {171, 30, 60},   {172, 30, 60},   {173, 30, 60},   {174, 30, 60},   {175, 30, 60},
    {176, 30, 60},   {177, 30, 60},   {178, 30, 60},   {179, 30, 60},   {180, 30, 60},   {181, 30, 60},
    {182, 30, 60},   {183, 30, 60},   {184, 30, 60},   {185, 30, 60},   {186, 30, 60},   {187, 30, 60},
    {188, 30, 60},   {189, 30, 60},   {190, 30, 60},   {191, 30, 60},   {192, 30, 60},   {193, 30, 60},
    {194, 30, 60},   {195, 30, 60},   {196, 30, 60},   {197, 30, 60},   {198, 30, 60},   {200, 60, 100},
    {201, 60, 100},  {202, 60, 100},  {203, 60, 100},  {204, 60, 100},  {205, 60, 100},  {206, 60, 100},
    {207, 60, 100},  {208, 60, 100},  {209, 60, 100},  {210, 60, 100},  {211, 60, 100},  {212, 60, 100},
    {213, 60, 100},  {214, 60, 100},  {220, 15, 100},  {221, 30, 20},   {223, 30, 20},   {224, 30, 20},
    {225, 30, 20},   {226, 30, 20},   {228, 30, 20},   {229, 30, 20},   {230, 30, 20},   {231, 30, 20},
    {232, 30, 20},   {233, 30, 20},   {234, 30, 20},   {244, 5, 20},    {333, 60, 100},  {337, 5, 20},
    {420, 15, 100},  {421, 15, 100},  {423, 5, 20},    {459, 5, 20},    {460, 5, 20},    {461, 5, 20},
    {573, 5, 20},    {574, 5, 20},    {575, 5, 20},    {576, 5, 20},    {577, 5, 20},    {578, 5, 20},
    {579, 5, 20},    {580, 5, 20},    {595, 60, 20},   {596, 60, 20},   {597, 60, 20},   {598, 60, 20},
    {599, 60, 20},   {600, 60, 20},   {601, 60, 20},   {602, 60, 20},   {603, 60, 20},   {604, 60, 20},
    {605, 60, 20},   {606, 60, 20},   {607, 60, 20},   {608, 60, 20},   {609, 60, 20},   {610, 60, 20},
    {611, 60, 20},   {613, 5, 5},     {620, 60, 100},  {621, 60, 100},  {622, 60, 100},  {623, 60, 100},
    {624, 60, 100},  {625, 60, 100},  {662, 5, 20},    {663, 5, 20},    {664, 5, 20},    {665, 5, 20},
    {666, 5, 20},    {667, 5, 20},    {668, 5, 20},    {669, 5, 20},    {670, 5, 20},    {671, 5, 20},
    {672, 5, 20},    {673, 5, 20},    {691, 5, 20},    {692, 5, 20},    {693, 5, 20},    {694, 5, 20},
    {695, 5, 20},    {696, 5, 20},    {697, 5, 20},    {698, 5, 20},    {699, 5, 20},    {700, 5, 20},
    {701, 5, 20},    {702, 5, 20},    {703, 5, 20},    {704, 5, 20},    {705, 5, 20},    {706, 5, 20},
    {707, 5, 20},    {708, 5, 20},    {709, 5, 20},    {710, 5, 20},    {731, 60, 100},  {844, 30, 60},
    {892, 60, 60},   {937, 60, 60},   {945, 30, 20},   {961, 60, 100},  {1009, 5, 20},   {1010, 15, 20},
    {1011, 30, 20},  {1012, 5, 20},   {1250, 15, 60},  {1251, 15, 60},  {1252, 60, 100}, {1253, 30, 60},
    {1254, 30, 60},  {1256, 60, 100}, {1257, 60, 100}, {1258, 60, 100}, {1260, 60, 100}, {1261, 60, 100},
    {1262, 60, 100}, {1263, 30, 60},  {1303, 5, 100},  {1304, 5, 100},  {1305, 5, 100},  {1306, 60, 100},
    {1307, 60, 100}, {1310, 60, 100},
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 19> kBlockFamiliesTable = {{
    {"prevents_decay", "AAAQAAAA+B//+/8/"
                       "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
                       "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAPHg="},
    {"geyser_continuous", "AAAAAEA="},
    {"supports_cactus", "AAAAAIAD"},
    {"falling",
     "AAAAAIAPAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAABwAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAPz/AwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAw=="},
    {"block_entity",
     "AAAAAAAJAAAAAAAAAAAEAAAAAAAAAAAAgAAAwP8PLOD/4f////8DAAAAAQAAAAAAAAAAAAAAgCGAwAAAAAAAwP+PTBAAAAAAAAAAAAAA/P///"
     "wMAAAAAAAAAAMAB/v8DAAAAAAAAAAAAAAAAAAAABAAAAAAAOBKAAQAAAAD+GQAAAAAAAAAAAAAQAAAAAGAGAAAAAAAAAADA/z8AAAAAAAAAPA=="},
    {"leaves", "AAAAAAAAAAAAAADA/w8="},
    {"exception",
     "AAAAAAAAAAAAAADA/"
     "w8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAGAAAAAAAAAAwAAAAAAAAAAAAAAAAAAAAAAAAAAAQAAAAAAAAAAAAAAAAAAAAAAAAAAA/v8D"},
    {"stairs", "AAAAAAAAAAAAAAAAAAAAAAAAAACA/"
               "38AAAAAAAAAEAAAEAAAAAAAAAAEAAAAAAAAAAAAAACHIAAQOAAAAAAAAAAAAAQAAADgH3AAAAACAAAAACAAAAAAAAAAgAAAAAAAAAAA"
               "/P8DAAAAAAAAAAAAAP5/AAAAAAAAAAAAABgAAAACEgAAAAAAgAhBRIgIIgIAAADAPwAAAAAAAAAAAAAQEQE="},
    {"maintains_farmland", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAQAAAAAAAgAAAAAAAAAAAAAAAAAAAAAAAAAAI8AAAAAAAAAAAAGAAAAAAA"
                           "AAAAAAAAAAAAAAAAAAAAAAAD4HwAAABYAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAY="},
    {"wall",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAgAAAAMAAAAAAAAAAAAAAAAAAAAAAAAEAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAPD/AQAAAAAAAAAAAAAEBAEAAAAAABGCiBARRAQAAAAAAAAAAAAAAAAAAABARAQ="},
    {"walls_tag",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAgAAAAMAAAAAAAAAAAAAAAAAAAAAAAAEAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAPD/AQAAAAAAAAAAAAAEBAEAAAAAABGCiBARRAQAAAAAAAAAAAAAAAAAAABARAQ="},
    {"fence", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
              "AAAAAAAAAAAA4H8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYA=="},
    {"fences_tag", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAA"
                   "AAAAAAAAAAAAAAAAA4H8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYA=="},
    {"wooden_fences_tag", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
                          "AAAAAAAAAAAAAAAAAAAAAAAA4H8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYA=="},
    {"soul_fire_base", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAGA=="},
    {"bars", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAPgPIAAAAAAAAAAAAAAAAAAAAAAA4P8f"},
    {"gate", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
             "AAAAAAAAAD4HwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAY="},
    {"geyser_periodic", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
                        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAI"},
    {"hatch_boost",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg="},
}};

constexpr std::array<std::string_view, 320> kItemStackingTable = {{
    "acacia_boat|1|0",
    "acacia_chest_boat|1|0",
    "acacia_hanging_sign|16|0",
    "acacia_sign|16|0",
    "armor_stand|16|0",
    "axolotl_bucket|1|0",
    "bamboo_chest_raft|1|0",
    "bamboo_hanging_sign|16|0",
    "bamboo_raft|1|0",
    "bamboo_sign|16|0",
    "beetroot_soup|1|0",
    "birch_boat|1|0",
    "birch_chest_boat|1|0",
    "birch_hanging_sign|16|0",
    "birch_sign|16|0",
    "black_banner|16|0",
    "black_bed|1|0",
    "black_bundle|1|0",
    "black_cushion|16|0",
    "black_harness|1|0",
    "black_shulker_box|1|0",
    "blue_banner|16|0",
    "blue_bed|1|0",
    "blue_bundle|1|0",
    "blue_cushion|16|0",
    "blue_egg|16|0",
    "blue_harness|1|0",
    "blue_shulker_box|1|0",
    "bordure_indented_banner_pattern|1|0",
    "bow|1|0",
    "brown_banner|16|0",
    "brown_bed|1|0",
    "brown_bundle|1|0",
    "brown_cushion|16|0",
    "brown_egg|16|0",
    "brown_harness|1|0",
    "brown_shulker_box|1|0",
    "brush|1|0",
    "bucket|16|0",
    "bundle|1|0",
    "cake|1|0",
    "carrot_on_a_stick|1|0",
    "chainmail_boots|1|0",
    "chainmail_chestplate|1|0",
    "chainmail_helmet|1|0",
    "chainmail_leggings|1|0",
    "cherry_boat|1|0",
    "cherry_chest_boat|1|0",
    "cherry_hanging_sign|16|0",
    "cherry_sign|16|0",
    "chest_minecart|1|0",
    "chorus_fruit|64|20",
    "cod_bucket|1|0",
    "command_block_minecart|1|0",
    "copper_axe|1|0",
    "copper_boots|1|0",
    "copper_chestplate|1|0",
    "copper_helmet|1|0",
    "copper_hoe|1|0",
    "copper_horse_armor|1|0",
    "copper_leggings|1|0",
    "copper_nautilus_armor|1|0",
    "copper_pickaxe|1|0",
    "copper_shovel|1|0",
    "copper_spear|1|0",
    "copper_sword|1|0",
    "creeper_banner_pattern|1|0",
    "crimson_hanging_sign|16|0",
    "crimson_sign|16|0",
    "crossbow|1|0",
    "cyan_banner|16|0",
    "cyan_bed|1|0",
    "cyan_bundle|1|0",
    "cyan_cushion|16|0",
    "cyan_harness|1|0",
    "cyan_shulker_box|1|0",
    "dark_oak_boat|1|0",
    "dark_oak_chest_boat|1|0",
    "dark_oak_hanging_sign|16|0",
    "dark_oak_sign|16|0",
    "debug_stick|1|0",
    "diamond_axe|1|0",
    "diamond_boots|1|0",
    "diamond_chestplate|1|0",
    "diamond_helmet|1|0",
    "diamond_hoe|1|0",
    "diamond_horse_armor|1|0",
    "diamond_leggings|1|0",
    "diamond_nautilus_armor|1|0",
    "diamond_pickaxe|1|0",
    "diamond_shovel|1|0",
    "diamond_spear|1|0",
    "diamond_sword|1|0",
    "egg|16|0",
    "elytra|1|0",
    "enchanted_book|1|0",
    "ender_pearl|16|20",
    "field_masoned_banner_pattern|1|0",
    "fishing_rod|1|0",
    "flint_and_steel|1|0",
    "flow_banner_pattern|1|0",
    "flower_banner_pattern|1|0",
    "furnace_minecart|1|0",
    "globe_banner_pattern|1|0",
    "goat_horn|1|0",
    "golden_axe|1|0",
    "golden_boots|1|0",
    "golden_chestplate|1|0",
    "golden_helmet|1|0",
    "golden_hoe|1|0",
    "golden_horse_armor|1|0",
    "golden_leggings|1|0",
    "golden_nautilus_armor|1|0",
    "golden_pickaxe|1|0",
    "golden_shovel|1|0",
    "golden_spear|1|0",
    "golden_sword|1|0",
    "gray_banner|16|0",
    "gray_bed|1|0",
    "gray_bundle|1|0",
    "gray_cushion|16|0",
    "gray_harness|1|0",
    "gray_shulker_box|1|0",
    "green_banner|16|0",
    "green_bed|1|0",
    "green_bundle|1|0",
    "green_cushion|16|0",
    "green_harness|1|0",
    "green_shulker_box|1|0",
    "guster_banner_pattern|1|0",
    "honey_bottle|16|0",
    "hopper_minecart|1|0",
    "ice_ball|16|0",
    "iron_axe|1|0",
    "iron_boots|1|0",
    "iron_chestplate|1|0",
    "iron_helmet|1|0",
    "iron_hoe|1|0",
    "iron_horse_armor|1|0",
    "iron_leggings|1|0",
    "iron_nautilus_armor|1|0",
    "iron_pickaxe|1|0",
    "iron_shovel|1|0",
    "iron_spear|1|0",
    "iron_sword|1|0",
    "jungle_boat|1|0",
    "jungle_chest_boat|1|0",
    "jungle_hanging_sign|16|0",
    "jungle_sign|16|0",
    "knowledge_book|1|0",
    "lava_bucket|1|0",
    "leather_boots|1|0",
    "leather_chestplate|1|0",
    "leather_helmet|1|0",
    "leather_horse_armor|1|0",
    "leather_leggings|1|0",
    "light_blue_banner|16|0",
    "light_blue_bed|1|0",
    "light_blue_bundle|1|0",
    "light_blue_cushion|16|0",
    "light_blue_harness|1|0",
    "light_blue_shulker_box|1|0",
    "light_gray_banner|16|0",
    "light_gray_bed|1|0",
    "light_gray_bundle|1|0",
    "light_gray_cushion|16|0",
    "light_gray_harness|1|0",
    "light_gray_shulker_box|1|0",
    "lime_banner|16|0",
    "lime_bed|1|0",
    "lime_bundle|1|0",
    "lime_cushion|16|0",
    "lime_harness|1|0",
    "lime_shulker_box|1|0",
    "lingering_potion|1|0",
    "mace|1|0",
    "magenta_banner|16|0",
    "magenta_bed|1|0",
    "magenta_bundle|1|0",
    "magenta_cushion|16|0",
    "magenta_harness|1|0",
    "magenta_shulker_box|1|0",
    "mangrove_boat|1|0",
    "mangrove_chest_boat|1|0",
    "mangrove_hanging_sign|16|0",
    "mangrove_sign|16|0",
    "milk_bucket|1|0",
    "minecart|1|0",
    "mojang_banner_pattern|1|0",
    "mushroom_stew|1|0",
    "music_disc_11|1|0",
    "music_disc_13|1|0",
    "music_disc_5|1|0",
    "music_disc_blocks|1|0",
    "music_disc_bounce|1|0",
    "music_disc_cat|1|0",
    "music_disc_chirp|1|0",
    "music_disc_creator|1|0",
    "music_disc_creator_music_box|1|0",
    "music_disc_far|1|0",
    "music_disc_flurry|1|0",
    "music_disc_lava_chicken|1|0",
    "music_disc_mall|1|0",
    "music_disc_mellohi|1|0",
    "music_disc_otherside|1|0",
    "music_disc_pigstep|1|0",
    "music_disc_precipice|1|0",
    "music_disc_relic|1|0",
    "music_disc_stal|1|0",
    "music_disc_strad|1|0",
    "music_disc_tears|1|0",
    "music_disc_wait|1|0",
    "music_disc_ward|1|0",
    "netherite_axe|1|0",
    "netherite_boots|1|0",
    "netherite_chestplate|1|0",
    "netherite_helmet|1|0",
    "netherite_hoe|1|0",
    "netherite_horse_armor|1|0",
    "netherite_leggings|1|0",
    "netherite_nautilus_armor|1|0",
    "netherite_pickaxe|1|0",
    "netherite_shovel|1|0",
    "netherite_spear|1|0",
    "netherite_sword|1|0",
    "oak_boat|1|0",
    "oak_chest_boat|1|0",
    "oak_hanging_sign|16|0",
    "oak_sign|16|0",
    "orange_banner|16|0",
    "orange_bed|1|0",
    "orange_bundle|1|0",
    "orange_cushion|16|0",
    "orange_harness|1|0",
    "orange_shulker_box|1|0",
    "pale_oak_boat|1|0",
    "pale_oak_chest_boat|1|0",
    "pale_oak_hanging_sign|16|0",
    "pale_oak_sign|16|0",
    "piglin_banner_pattern|1|0",
    "pink_banner|16|0",
    "pink_bed|1|0",
    "pink_bundle|1|0",
    "pink_cushion|16|0",
    "pink_harness|1|0",
    "pink_shulker_box|1|0",
    "poplar_boat|1|0",
    "poplar_chest_boat|1|0",
    "poplar_hanging_sign|16|0",
    "poplar_sign|16|0",
    "potion|1|0",
    "powder_snow_bucket|1|0",
    "pufferfish_bucket|1|0",
    "purple_banner|16|0",
    "purple_bed|1|0",
    "purple_bundle|1|0",
    "purple_cushion|16|0",
    "purple_harness|1|0",
    "purple_shulker_box|1|0",
    "rabbit_stew|1|0",
    "red_banner|16|0",
    "red_bed|1|0",
    "red_bundle|1|0",
    "red_cushion|16|0",
    "red_harness|1|0",
    "red_shulker_box|1|0",
    "saddle|1|0",
    "salmon_bucket|1|0",
    "shears|1|0",
    "shield|1|0",
    "shulker_box|1|0",
    "skull_banner_pattern|1|0",
    "snowball|16|0",
    "splash_potion|1|0",
    "spruce_boat|1|0",
    "spruce_chest_boat|1|0",
    "spruce_hanging_sign|16|0",
    "spruce_sign|16|0",
    "spyglass|1|0",
    "stone_axe|1|0",
    "stone_hoe|1|0",
    "stone_pickaxe|1|0",
    "stone_shovel|1|0",
    "stone_spear|1|0",
    "stone_sword|1|0",
    "straw_bed|16|0",
    "sulfur_cube_bucket|1|0",
    "suspicious_stew|1|0",
    "tadpole_bucket|1|0",
    "tnt_minecart|1|0",
    "totem_of_undying|1|0",
    "trident|1|0",
    "tropical_fish_bucket|1|0",
    "turtle_helmet|1|0",
    "warped_fungus_on_a_stick|1|0",
    "warped_hanging_sign|16|0",
    "warped_sign|16|0",
    "water_bucket|1|0",
    "white_banner|16|0",
    "white_bed|1|0",
    "white_bundle|1|0",
    "white_cushion|16|0",
    "white_harness|1|0",
    "white_shulker_box|1|0",
    "wind_charge|64|10",
    "wolf_armor|1|0",
    "wooden_axe|1|0",
    "wooden_hoe|1|0",
    "wooden_pickaxe|1|0",
    "wooden_shovel|1|0",
    "wooden_spear|1|0",
    "wooden_sword|1|0",
    "writable_book|1|0",
    "written_book|16|0",
    "yellow_banner|16|0",
    "yellow_bed|1|0",
    "yellow_bundle|1|0",
    "yellow_cushion|16|0",
    "yellow_harness|1|0",
    "yellow_shulker_box|1|0",
}};

constexpr std::array<std::string_view, 41> kItemArmourTable = {{
    "chainmail_boots|feet|1.0|0.0|0.0",
    "chainmail_chestplate|chest|5.0|0.0|0.0",
    "chainmail_helmet|head|2.0|0.0|0.0",
    "chainmail_leggings|legs|4.0|0.0|0.0",
    "copper_boots|feet|1.0|0.0|0.0",
    "copper_chestplate|chest|4.0|0.0|0.0",
    "copper_helmet|head|2.0|0.0|0.0",
    "copper_horse_armor|body|4.0|0.0|0.0",
    "copper_leggings|legs|3.0|0.0|0.0",
    "copper_nautilus_armor|body|4.0|0.0|0.0",
    "diamond_boots|feet|3.0|2.0|0.0",
    "diamond_chestplate|chest|8.0|2.0|0.0",
    "diamond_helmet|head|3.0|2.0|0.0",
    "diamond_horse_armor|body|11.0|2.0|0.0",
    "diamond_leggings|legs|6.0|2.0|0.0",
    "diamond_nautilus_armor|body|11.0|2.0|0.0",
    "golden_boots|feet|1.0|0.0|0.0",
    "golden_chestplate|chest|5.0|0.0|0.0",
    "golden_helmet|head|2.0|0.0|0.0",
    "golden_horse_armor|body|7.0|0.0|0.0",
    "golden_leggings|legs|3.0|0.0|0.0",
    "golden_nautilus_armor|body|7.0|0.0|0.0",
    "iron_boots|feet|2.0|0.0|0.0",
    "iron_chestplate|chest|6.0|0.0|0.0",
    "iron_helmet|head|2.0|0.0|0.0",
    "iron_horse_armor|body|5.0|0.0|0.0",
    "iron_leggings|legs|5.0|0.0|0.0",
    "iron_nautilus_armor|body|5.0|0.0|0.0",
    "leather_boots|feet|1.0|0.0|0.0",
    "leather_chestplate|chest|3.0|0.0|0.0",
    "leather_helmet|head|1.0|0.0|0.0",
    "leather_horse_armor|body|3.0|0.0|0.0",
    "leather_leggings|legs|2.0|0.0|0.0",
    "netherite_boots|feet|3.0|3.0|0.10000000149011612",
    "netherite_chestplate|chest|8.0|3.0|0.10000000149011612",
    "netherite_helmet|head|3.0|3.0|0.10000000149011612",
    "netherite_horse_armor|body|19.0|3.0|0.10000000149011612",
    "netherite_leggings|legs|6.0|3.0|0.10000000149011612",
    "netherite_nautilus_armor|body|19.0|3.0|0.10000000149011612",
    "turtle_helmet|head|2.0|0.0|0.0",
    "wolf_armor|body|11.0|0.0|0.0",
}};

constexpr std::array<std::string_view, 42> kItemFoodTable = {{
    "apple|4|2.4|false|1.6||",
    "baked_potato|5|6.0|false|1.6||",
    "beef|3|1.8000001|false|1.6||",
    "beetroot|1|1.2|false|1.6||",
    "beetroot_soup|6|7.2000003|false|1.6||bowl",
    "bread|5|6.0|false|1.6||",
    "carrot|3|3.6000001|false|1.6||",
    "chicken|2|1.2|false|1.6|apply:hunger,600,0,0.3|",
    "chorus_fruit|4|2.4|true|1.6|teleport:16.0|",
    "cod|2|0.4|false|1.6||",
    "cooked_beef|8|12.8|false|1.6||",
    "cooked_chicken|6|7.2000003|false|1.6||",
    "cooked_cod|5|6.0|false|1.6||",
    "cooked_mutton|6|9.6|false|1.6||",
    "cooked_porkchop|8|12.8|false|1.6||",
    "cooked_rabbit|5|6.0|false|1.6||",
    "cooked_salmon|6|9.6|false|1.6||",
    "cookie|2|0.4|false|1.6||",
    "dried_kelp|1|0.6|false|0.8||",
    "enchanted_golden_apple|4|9.6|true|1.6|apply:regeneration,400,1,1.0;apply:resistance,6000,0,1.0;apply:fire_"
    "resistance,6000,0,1.0;apply:absorption,2400,3,1.0|",
    "glow_berries|2|0.4|false|1.6||",
    "golden_apple|4|9.6|true|1.6|apply:regeneration,100,1,1.0;apply:absorption,2400,0,1.0|",
    "golden_carrot|6|14.400001|false|1.6||",
    "honey_bottle|6|1.2|true|2.0|remove:poison|glass_bottle",
    "melon_slice|2|1.2|false|1.6||",
    "milk_bucket|0|0.0|false|1.6|clear|bucket",
    "mushroom_stew|6|7.2000003|false|1.6||bowl",
    "mutton|2|1.2|false|1.6||",
    "ominous_bottle|0|0.0|false|1.6||",
    "poisonous_potato|2|1.2|false|1.6|apply:poison,100,0,0.6|",
    "porkchop|3|1.8000001|false|1.6||",
    "potato|1|0.6|false|1.6||",
    "pufferfish|1|0.2|false|1.6|apply:poison,1200,1,1.0;apply:hunger,300,2,1.0;apply:nausea,300,0,1.0|",
    "pumpkin_pie|8|4.8|false|1.6||",
    "rabbit|3|1.8000001|false|1.6||",
    "rabbit_stew|10|12.0|false|1.6||bowl",
    "rotten_flesh|4|0.8|false|1.6|apply:hunger,600,0,0.8|",
    "salmon|2|0.4|false|1.6||",
    "spider_eye|2|3.2|false|1.6|apply:poison,100,0,1.0|",
    "suspicious_stew|6|7.2000003|true|1.6||bowl",
    "sweet_berries|2|0.4|false|1.6||",
    "tropical_fish|1|0.2|false|1.6||",
}};

constexpr std::array<std::string_view, 42> kItemWeaponsTable = {{
    "copper_axe|8.0|-3.200000047683716",
    "copper_hoe|0.0|-2.0",
    "copper_pickaxe|2.0|-2.799999952316284",
    "copper_shovel|2.5|-3.0",
    "copper_spear|1.0|-2.8235294818878174",
    "copper_sword|4.0|-2.4000000953674316",
    "diamond_axe|8.0|-3.0",
    "diamond_pickaxe|4.0|-2.799999952316284",
    "diamond_shovel|4.5|-3.0",
    "diamond_spear|3.0|-3.0476189851760864",
    "diamond_sword|6.0|-2.4000000953674316",
    "golden_axe|6.0|-3.0",
    "golden_hoe|0.0|-3.0",
    "golden_pickaxe|1.0|-2.799999952316284",
    "golden_shovel|1.5|-3.0",
    "golden_spear|0.0|-2.9473683834075928",
    "golden_sword|3.0|-2.4000000953674316",
    "iron_axe|8.0|-3.0999999046325684",
    "iron_hoe|0.0|-1.0",
    "iron_pickaxe|3.0|-2.799999952316284",
    "iron_shovel|3.5|-3.0",
    "iron_spear|2.0|-2.9473683834075928",
    "iron_sword|5.0|-2.4000000953674316",
    "mace|5.0|-3.4000000953674316",
    "netherite_axe|9.0|-3.0",
    "netherite_pickaxe|5.0|-2.799999952316284",
    "netherite_shovel|5.5|-3.0",
    "netherite_spear|4.0|-3.13043475151062",
    "netherite_sword|7.0|-2.4000000953674316",
    "stone_axe|8.0|-3.200000047683716",
    "stone_hoe|0.0|-2.0",
    "stone_pickaxe|2.0|-2.799999952316284",
    "stone_shovel|2.5|-3.0",
    "stone_spear|1.0|-2.666666626930237",
    "stone_sword|4.0|-2.4000000953674316",
    "trident|8.0|-2.9000000953674316",
    "wooden_axe|6.0|-3.200000047683716",
    "wooden_hoe|0.0|-3.0",
    "wooden_pickaxe|1.0|-2.799999952316284",
    "wooden_shovel|1.5|-3.0",
    "wooden_spear|0.0|-2.4615384340286255",
    "wooden_sword|3.0|-2.4000000953674316",
}};

constexpr std::array<std::string_view, 2> kPortalBlockStateSpecsTable = {{
    "9100|nether_portal|axis=x,z",
    "11616|end_portal_frame|eye=true,false;facing=north,south,west,east",
}};

constexpr std::array<std::string_view, 169> kVillageBlockStateSpecsTable = {{
    "0|air|",
    "2|granite|",
    "4|diorite|",
    "8|grass_block|snowy=true,false",
    "10|dirt|",
    "14|cobblestone|",
    "15|oak_planks|",
    "16|spruce_planks|",
    "19|acacia_planks|",
    "38|acacia_sapling|stage=0,1",
    "89|water|level=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15",
    "105|lava|level=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15",
    "121|sand|",
    "127|gravel|",
    "139|oak_log|axis=x,y,z",
    "142|spruce_log|axis=x,y,z",
    "151|acacia_log|axis=x,y,z",
    "177|stripped_spruce_log|axis=x,y,z",
    "186|stripped_acacia_log|axis=x,y,z",
    "198|stripped_oak_log|axis=x,y,z",
    "213|spruce_wood|axis=x,y,z",
    "222|acacia_wood|axis=x,y,z",
    "237|stripped_oak_wood|axis=x,y,z",
    "240|stripped_spruce_wood|axis=x,y,z",
    "267|oak_leaves|distance=1,2,3,4,5,6,7;persistent=true,false;waterlogged=true,false",
    "677|sandstone|",
    "678|chiseled_sandstone|",
    "679|cut_sandstone|",
    "2030|white_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2046|orange_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2094|yellow_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2110|lime_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2174|cyan_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2190|purple_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2206|blue_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2238|green_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2254|red_bed|facing=north,south,west,east;occupied=true,false;part=head,foot",
    "2362|cobweb|",
    "2363|short_grass|",
    "2364|fern|",
    "2365|dead_bush|",
    "2409|white_wool|",
    "2413|yellow_wool|",
    "2417|light_gray_wool|",
    "3813|dandelion|",
    "3816|poppy|",
    "3824|oxeye_daisy|",
    "3832|bricks|",
    "3835|bookshelf|",
    "4924|mossy_cobblestone|",
    "4926|torch|",
    "4927|wall_torch|facing=north,south,west,east",
    "5463|oak_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_left,"
    "outer_right;waterlogged=true,false",
    "5543|chest|facing=north,south,west,east;type=single,left,right;waterlogged=true,false",
    "6866|crafting_table|",
    "6867|wheat|age=0,1,2,3,4,5,6,7",
    "6875|farmland|moisture=0,1,2,3,4,5,6,7",
    "6883|furnace|facing=north,south,west,east;lit=true,false",
    "7243|oak_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,false",
    "7307|ladder|facing=north,south,west,east;waterlogged=true,false",
    "7335|cobblestone_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "7423|spruce_wall_sign|facing=north,south,west,east;waterlogged=true,false",
    "8529|oak_pressure_plate|powered=true,false",
    "8531|spruce_pressure_plate|powered=true,false",
    "8537|acacia_pressure_plate|powered=true,false",
    "8565|stone_button|face=floor,wall,ceiling;facing=north,south,west,east;powered=true,false",
    "8589|snow|layers=1,2,3,4,5,6,7,8",
    "8598|snow_block|",
    "9010|cactus|age=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15",
    "9027|clay|",
    "9048|oak_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "9197|oak_trapdoor|facing=north,south,west,east;half=top,bottom;open=true,false;powered=true,false;waterlogged="
    "true,false",
    "9261|spruce_trapdoor|facing=north,south,west,east;half=top,bottom;open=true,false;powered=true,false;waterlogged="
    "true,false",
    "9389|jungle_trapdoor|facing=north,south,west,east;half=top,bottom;open=true,false;powered=true,false;waterlogged="
    "true,false",
    "9901|stone_bricks|",
    "10105|iron_bars|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "10447|glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "10479|pumpkin|",
    "10480|melon|",
    "10489|pumpkin_stem|age=0,1,2,3,4,5,6,7",
    "10497|melon_stem|age=0,1,2,3,4,5,6,7",
    "10793|oak_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "11599|brewing_stand|has_bottle_0=true,false;has_bottle_1=true,false;has_bottle_2=true,false",
    "11608|water_cauldron|level=1,2,3",
    "11648|sandstone_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "11883|spruce_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_left,"
    "outer_right;waterlogged=true,false",
    "12136|cobblestone_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "12787|potted_spruce_sapling|",
    "12797|potted_dandelion|",
    "12799|potted_poppy|",
    "12813|potted_dead_bush|",
    "12814|potted_cactus|",
    "12815|carrots|age=0,1,2,3,4,5,6,7",
    "12823|potatoes|age=0,1,2,3,4,5,6,7",
    "12903|jungle_button|face=floor,wall,ceiling;facing=north,south,west,east;powered=true,false",
    "13624|white_terracotta|",
    "13625|orange_terracotta|",
    "13628|yellow_terracotta|",
    "13629|lime_terracotta|",
    "13638|red_terracotta|",
    "13640|white_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,"
    "false",
    "13672|orange_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west="
    "true,false",
    "13768|yellow_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west="
    "true,false",
    "14024|brown_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,"
    "false",
    "14152|acacia_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_left,"
    "outer_right;waterlogged=true,false",
    "15153|hay_block|axis=x,y,z",
    "15156|white_carpet|",
    "15157|orange_carpet|",
    "15160|yellow_carpet|",
    "15161|lime_carpet|",
    "15166|purple_carpet|",
    "15167|blue_carpet|",
    "15169|green_carpet|",
    "15170|red_carpet|",
    "15172|terracotta|",
    "15174|packed_ice|",
    "15595|tall_grass|half=upper,lower",
    "15597|large_fern|half=upper,lower",
    "15903|brown_wall_banner|facing=north,south,west,east",
    "16002|oak_slab|type=top,bottom,double;waterlogged=true,false",
    "16008|spruce_slab|type=top,bottom,double;waterlogged=true,false",
    "16026|acacia_slab|type=top,bottom,double;waterlogged=true,false",
    "16080|sandstone_slab|type=top,bottom,double;waterlogged=true,false",
    "16098|cobblestone_slab|type=top,bottom,double;waterlogged=true,false",
    "16146|smooth_stone|",
    "16147|smooth_stone_slab|type=top,bottom,double;waterlogged=true,false",
    "16153|smooth_sandstone|",
    "16156|spruce_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "16220|jungle_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "16252|acacia_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "16476|spruce_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "16540|jungle_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "16572|acacia_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "16796|spruce_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,"
    "false",
    "16924|jungle_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,"
    "false",
    "16988|acacia_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,"
    "false",
    "17617|beetroots|age=0,1,2,3",
    "17621|dirt_path|",
    "17776|white_glazed_terracotta|facing=north,south,west,east",
    "17780|orange_glazed_terracotta|facing=north,south,west,east",
    "17788|light_blue_glazed_terracotta|facing=north,south,west,east",
    "17792|yellow_glazed_terracotta|facing=north,south,west,east",
    "17796|lime_glazed_terracotta|facing=north,south,west,east",
    "19453|sea_pickle|pickles=1,2,3,4;waterlogged=true,false",
    "19461|blue_ice|",
    "19479|cave_air|",
    "20042|smooth_sandstone_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,"
    "outer_left,outer_right;waterlogged=true,false",
    "20202|granite_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "20522|diorite_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "20638|smooth_sandstone_slab|type=top,bottom,double;waterlogged=true,false",
    "20674|diorite_slab|type=top,bottom,double;waterlogged=true,false",
    "21976|granite_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "23920|sandstone_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "24568|diorite_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "24924|loom|facing=north,south,west,east",
    "24928|barrel|facing=north,east,south,west,up,down;open=true,false",
    "24940|smoker|facing=north,south,west,east;lit=true,false",
    "24948|blast_furnace|facing=north,south,west,east;lit=true,false",
    "24956|cartography_table|",
    "24957|fletching_table|",
    "24958|grindstone|face=floor,wall,ceiling;facing=north,south,west,east",
    "24970|lectern|facing=north,south,west,east;has_book=true,false;powered=true,false",
    "24986|smithing_table|",
    "24987|stonecutter|facing=north,south,west,east",
    "24991|bell|attachment=floor,ceiling,single_wall,double_wall;facing=north,south,west,east;powered=true,false",
    "25023|lantern|hanging=true,false;waterlogged=true,false",
    "25063|campfire|facing=north,south,west,east;lit=true,false;signal_fire=true,false;waterlogged=true,false",
    "25912|jigsaw|orientation=down_east,down_north,down_south,down_west,up_east,up_north,up_south,up_west,west_up,east_"
    "up,north_up,south_up",
    "25929|composter|level=0,1,2,3,4,5,6,7,8",
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 816> kBlockInstrumentsTable = {{
    {"acacia_door", "bass"},
    {"acacia_fence", "bass"},
    {"acacia_fence_gate", "bass"},
    {"acacia_hanging_sign", "bass"},
    {"acacia_log", "bass"},
    {"acacia_planks", "bass"},
    {"acacia_pressure_plate", "bass"},
    {"acacia_shelf", "bass"},
    {"acacia_sign", "bass"},
    {"acacia_slab", "bass"},
    {"acacia_stairs", "bass"},
    {"acacia_trapdoor", "bass"},
    {"acacia_wall_hanging_sign", "bass"},
    {"acacia_wall_sign", "bass"},
    {"acacia_wood", "bass"},
    {"andesite", "basedrum"},
    {"andesite_slab", "basedrum"},
    {"andesite_stairs", "basedrum"},
    {"andesite_wall", "basedrum"},
    {"bamboo_block", "bass"},
    {"bamboo_door", "bass"},
    {"bamboo_fence", "bass"},
    {"bamboo_fence_gate", "bass"},
    {"bamboo_hanging_sign", "bass"},
    {"bamboo_mosaic", "bass"},
    {"bamboo_mosaic_slab", "bass"},
    {"bamboo_mosaic_stairs", "bass"},
    {"bamboo_planks", "bass"},
    {"bamboo_pressure_plate", "bass"},
    {"bamboo_shelf", "bass"},
    {"bamboo_sign", "bass"},
    {"bamboo_slab", "bass"},
    {"bamboo_stairs", "bass"},
    {"bamboo_trapdoor", "bass"},
    {"bamboo_wall_hanging_sign", "bass"},
    {"bamboo_wall_sign", "bass"},
    {"barrel", "bass"},
    {"basalt", "basedrum"},
    {"beacon", "hat"},
    {"bedrock", "basedrum"},
    {"bee_nest", "bass"},
    {"beehive", "bass"},
    {"birch_door", "bass"},
    {"birch_fence", "bass"},
    {"birch_fence_gate", "bass"},
    {"birch_hanging_sign", "bass"},
    {"birch_log", "bass"},
    {"birch_planks", "bass"},
    {"birch_pressure_plate", "bass"},
    {"birch_shelf", "bass"},
    {"birch_sign", "bass"},
    {"birch_slab", "bass"},
    {"birch_stairs", "bass"},
    {"birch_trapdoor", "bass"},
    {"birch_wall_hanging_sign", "bass"},
    {"birch_wall_sign", "bass"},
    {"birch_wood", "bass"},
    {"black_banner", "bass"},
    {"black_concrete", "basedrum"},
    {"black_concrete_powder", "snare"},
    {"black_concrete_slab", "basedrum"},
    {"black_concrete_stairs", "basedrum"},
    {"black_glazed_terracotta", "basedrum"},
    {"black_stained_glass", "hat"},
    {"black_stained_glass_pane", "hat"},
    {"black_terracotta", "basedrum"},
    {"black_wall_banner", "bass"},
    {"black_wool", "guitar"},
    {"black_wool_slab", "guitar"},
    {"black_wool_stairs", "guitar"},
    {"blackstone", "basedrum"},
    {"blackstone_slab", "basedrum"},
    {"blackstone_stairs", "basedrum"},
    {"blackstone_wall", "basedrum"},
    {"blast_furnace", "basedrum"},
    {"blue_banner", "bass"},
    {"blue_concrete", "basedrum"},
    {"blue_concrete_powder", "snare"},
    {"blue_concrete_slab", "basedrum"},
    {"blue_concrete_stairs", "basedrum"},
    {"blue_glazed_terracotta", "basedrum"},
    {"blue_stained_glass", "hat"},
    {"blue_stained_glass_pane", "hat"},
    {"blue_terracotta", "basedrum"},
    {"blue_wall_banner", "bass"},
    {"blue_wool", "guitar"},
    {"blue_wool_slab", "guitar"},
    {"blue_wool_stairs", "guitar"},
    {"bone_block", "xylophone"},
    {"bookshelf", "bass"},
    {"brain_coral_block", "basedrum"},
    {"brick_slab", "basedrum"},
    {"brick_stairs", "basedrum"},
    {"brick_wall", "basedrum"},
    {"bricks", "basedrum"},
    {"brittle_ice", "chime"},
    {"brown_banner", "bass"},
    {"brown_concrete", "basedrum"},
    {"brown_concrete_powder", "snare"},
    {"brown_concrete_slab", "basedrum"},
    {"brown_concrete_stairs", "basedrum"},
    {"brown_glazed_terracotta", "basedrum"},
    {"brown_mushroom_block", "bass"},
    {"brown_stained_glass", "hat"},
    {"brown_stained_glass_pane", "hat"},
    {"brown_terracotta", "basedrum"},
    {"brown_wall_banner", "bass"},
    {"brown_wool", "guitar"},
    {"brown_wool_slab", "guitar"},
    {"brown_wool_stairs", "guitar"},
    {"bubble_coral_block", "basedrum"},
    {"calcite", "basedrum"},
    {"calcite_pillar", "basedrum"},
    {"calcite_slab", "basedrum"},
    {"calcite_stairs", "basedrum"},
    {"calcite_wall", "basedrum"},
    {"campfire", "bass"},
    {"cartography_table", "bass"},
    {"cherry_door", "bass"},
    {"cherry_fence", "bass"},
    {"cherry_fence_gate", "bass"},
    {"cherry_hanging_sign", "bass"},
    {"cherry_log", "bass"},
    {"cherry_planks", "bass"},
    {"cherry_pressure_plate", "bass"},
    {"cherry_shelf", "bass"},
    {"cherry_sign", "bass"},
    {"cherry_slab", "bass"},
    {"cherry_stairs", "bass"},
    {"cherry_trapdoor", "bass"},
    {"cherry_wall_hanging_sign", "bass"},
    {"cherry_wall_sign", "bass"},
    {"cherry_wood", "bass"},
    {"chest", "bass"},
    {"chiseled_bookshelf", "bass"},
    {"chiseled_cinnabar", "basedrum"},
    {"chiseled_copper", "trumpet"},
    {"chiseled_deepslate", "basedrum"},
    {"chiseled_nether_bricks", "basedrum"},
    {"chiseled_packed_ice", "chime"},
    {"chiseled_polished_blackstone", "basedrum"},
    {"chiseled_quartz_block", "basedrum"},
    {"chiseled_red_sandstone", "basedrum"},
    {"chiseled_resin_bricks", "basedrum"},
    {"chiseled_sandstone", "basedrum"},
    {"chiseled_stone_bricks", "basedrum"},
    {"chiseled_sulfur", "basedrum"},
    {"chiseled_tuff", "basedrum"},
    {"chiseled_tuff_bricks", "basedrum"},
    {"cinnabar", "basedrum"},
    {"cinnabar_brick_slab", "basedrum"},
    {"cinnabar_brick_stairs", "basedrum"},
    {"cinnabar_brick_wall", "basedrum"},
    {"cinnabar_bricks", "basedrum"},
    {"cinnabar_slab", "basedrum"},
    {"cinnabar_stairs", "basedrum"},
    {"cinnabar_wall", "basedrum"},
    {"clay", "flute"},
    {"coal_block", "basedrum"},
    {"coal_ore", "basedrum"},
    {"cobbled_deepslate", "basedrum"},
    {"cobbled_deepslate_slab", "basedrum"},
    {"cobbled_deepslate_stairs", "basedrum"},
    {"cobbled_deepslate_wall", "basedrum"},
    {"cobblestone", "basedrum"},
    {"cobblestone_slab", "basedrum"},
    {"cobblestone_stairs", "basedrum"},
    {"cobblestone_wall", "basedrum"},
    {"composter", "bass"},
    {"conduit", "hat"},
    {"copper_block", "trumpet"},
    {"copper_ore", "basedrum"},
    {"cracked_deepslate_bricks", "basedrum"},
    {"cracked_deepslate_tiles", "basedrum"},
    {"cracked_nether_bricks", "basedrum"},
    {"cracked_polished_blackstone_bricks", "basedrum"},
    {"cracked_stone_bricks", "basedrum"},
    {"crafting_table", "bass"},
    {"creaking_heart", "basedrum"},
    {"creeper_head", "creeper"},
    {"crimson_door", "bass"},
    {"crimson_fence", "bass"},
    {"crimson_fence_gate", "bass"},
    {"crimson_hanging_sign", "bass"},
    {"crimson_hyphae", "bass"},
    {"crimson_nylium", "basedrum"},
    {"crimson_planks", "bass"},
    {"crimson_pressure_plate", "bass"},
    {"crimson_shelf", "bass"},
    {"crimson_sign", "bass"},
    {"crimson_slab", "bass"},
    {"crimson_stairs", "bass"},
    {"crimson_stem", "bass"},
    {"crimson_trapdoor", "bass"},
    {"crimson_wall_hanging_sign", "bass"},
    {"crimson_wall_sign", "bass"},
    {"crying_obsidian", "basedrum"},
    {"cut_copper", "trumpet"},
    {"cut_copper_slab", "trumpet"},
    {"cut_copper_stairs", "trumpet"},
    {"cut_red_sandstone", "basedrum"},
    {"cut_red_sandstone_slab", "basedrum"},
    {"cut_sandstone", "basedrum"},
    {"cut_sandstone_slab", "basedrum"},
    {"cyan_banner", "bass"},
    {"cyan_concrete", "basedrum"},
    {"cyan_concrete_powder", "snare"},
    {"cyan_concrete_slab", "basedrum"},
    {"cyan_concrete_stairs", "basedrum"},
    {"cyan_glazed_terracotta", "basedrum"},
    {"cyan_stained_glass", "hat"},
    {"cyan_stained_glass_pane", "hat"},
    {"cyan_terracotta", "basedrum"},
    {"cyan_wall_banner", "bass"},
    {"cyan_wool", "guitar"},
    {"cyan_wool_slab", "guitar"},
    {"cyan_wool_stairs", "guitar"},
    {"dark_oak_door", "bass"},
    {"dark_oak_fence", "bass"},
    {"dark_oak_fence_gate", "bass"},
    {"dark_oak_hanging_sign", "bass"},
    {"dark_oak_log", "bass"},
    {"dark_oak_planks", "bass"},
    {"dark_oak_pressure_plate", "bass"},
    {"dark_oak_shelf", "bass"},
    {"dark_oak_sign", "bass"},
    {"dark_oak_slab", "bass"},
    {"dark_oak_stairs", "bass"},
    {"dark_oak_trapdoor", "bass"},
    {"dark_oak_wall_hanging_sign", "bass"},
    {"dark_oak_wall_sign", "bass"},
    {"dark_oak_wood", "bass"},
    {"dark_prismarine", "basedrum"},
    {"dark_prismarine_slab", "basedrum"},
    {"dark_prismarine_stairs", "basedrum"},
    {"daylight_detector", "bass"},
    {"dead_brain_coral", "basedrum"},
    {"dead_brain_coral_block", "basedrum"},
    {"dead_brain_coral_fan", "basedrum"},
    {"dead_brain_coral_wall_fan", "basedrum"},
    {"dead_bubble_coral", "basedrum"},
    {"dead_bubble_coral_block", "basedrum"},
    {"dead_bubble_coral_fan", "basedrum"},
    {"dead_bubble_coral_wall_fan", "basedrum"},
    {"dead_fire_coral", "basedrum"},
    {"dead_fire_coral_block", "basedrum"},
    {"dead_fire_coral_fan", "basedrum"},
    {"dead_fire_coral_wall_fan", "basedrum"},
    {"dead_horn_coral", "basedrum"},
    {"dead_horn_coral_block", "basedrum"},
    {"dead_horn_coral_fan", "basedrum"},
    {"dead_horn_coral_wall_fan", "basedrum"},
    {"dead_tube_coral", "basedrum"},
    {"dead_tube_coral_block", "basedrum"},
    {"dead_tube_coral_fan", "basedrum"},
    {"dead_tube_coral_wall_fan", "basedrum"},
    {"deepslate", "basedrum"},
    {"deepslate_brick_slab", "basedrum"},
    {"deepslate_brick_stairs", "basedrum"},
    {"deepslate_brick_wall", "basedrum"},
    {"deepslate_bricks", "basedrum"},
    {"deepslate_coal_ore", "basedrum"},
    {"deepslate_copper_ore", "basedrum"},
    {"deepslate_diamond_ore", "basedrum"},
    {"deepslate_emerald_ore", "basedrum"},
    {"deepslate_gold_ore", "basedrum"},
    {"deepslate_iron_ore", "basedrum"},
    {"deepslate_lapis_ore", "basedrum"},
    {"deepslate_redstone_ore", "basedrum"},
    {"deepslate_tile_slab", "basedrum"},
    {"deepslate_tile_stairs", "basedrum"},
    {"deepslate_tile_wall", "basedrum"},
    {"deepslate_tiles", "basedrum"},
    {"diamond_ore", "basedrum"},
    {"diorite", "basedrum"},
    {"diorite_slab", "basedrum"},
    {"diorite_stairs", "basedrum"},
    {"diorite_wall", "basedrum"},
    {"dispenser", "basedrum"},
    {"dragon_head", "dragon"},
    {"dripstone_block", "basedrum"},
    {"dropper", "basedrum"},
    {"emerald_block", "bit"},
    {"emerald_ore", "basedrum"},
    {"enchanting_table", "basedrum"},
    {"end_portal_frame", "basedrum"},
    {"end_stone", "basedrum"},
    {"end_stone_brick_slab", "basedrum"},
    {"end_stone_brick_stairs", "basedrum"},
    {"end_stone_brick_wall", "basedrum"},
    {"end_stone_bricks", "basedrum"},
    {"ender_chest", "basedrum"},
    {"exposed_chiseled_copper", "trumpet_exposed"},
    {"exposed_copper", "trumpet_exposed"},
    {"exposed_cut_copper", "trumpet_exposed"},
    {"exposed_cut_copper_slab", "trumpet_exposed"},
    {"exposed_cut_copper_stairs", "trumpet_exposed"},
    {"fire_coral_block", "basedrum"},
    {"fletching_table", "bass"},
    {"furnace", "basedrum"},
    {"gilded_blackstone", "basedrum"},
    {"glass", "hat"},
    {"glass_pane", "hat"},
    {"glowstone", "pling"},
    {"gold_block", "bell"},
    {"gold_ore", "basedrum"},
    {"granite", "basedrum"},
    {"granite_slab", "basedrum"},
    {"granite_stairs", "basedrum"},
    {"granite_wall", "basedrum"},
    {"gravel", "snare"},
    {"gray_banner", "bass"},
    {"gray_concrete", "basedrum"},
    {"gray_concrete_powder", "snare"},
    {"gray_concrete_slab", "basedrum"},
    {"gray_concrete_stairs", "basedrum"},
    {"gray_glazed_terracotta", "basedrum"},
    {"gray_stained_glass", "hat"},
    {"gray_stained_glass_pane", "hat"},
    {"gray_terracotta", "basedrum"},
    {"gray_wall_banner", "bass"},
    {"gray_wool", "guitar"},
    {"gray_wool_slab", "guitar"},
    {"gray_wool_stairs", "guitar"},
    {"green_banner", "bass"},
    {"green_concrete", "basedrum"},
    {"green_concrete_powder", "snare"},
    {"green_concrete_slab", "basedrum"},
    {"green_concrete_stairs", "basedrum"},
    {"green_glazed_terracotta", "basedrum"},
    {"green_stained_glass", "hat"},
    {"green_stained_glass_pane", "hat"},
    {"green_terracotta", "basedrum"},
    {"green_wall_banner", "bass"},
    {"green_wool", "guitar"},
    {"green_wool_slab", "guitar"},
    {"green_wool_stairs", "guitar"},
    {"hay_block", "banjo"},
    {"heavy_core", "snare"},
    {"horn_coral_block", "basedrum"},
    {"ice_crystal", "chime"},
    {"icicle", "chime"},
    {"iron_block", "iron_xylophone"},
    {"iron_ore", "basedrum"},
    {"jukebox", "bass"},
    {"jungle_door", "bass"},
    {"jungle_fence", "bass"},
    {"jungle_fence_gate", "bass"},
    {"jungle_hanging_sign", "bass"},
    {"jungle_log", "bass"},
    {"jungle_planks", "bass"},
    {"jungle_pressure_plate", "bass"},
    {"jungle_shelf", "bass"},
    {"jungle_sign", "bass"},
    {"jungle_slab", "bass"},
    {"jungle_stairs", "bass"},
    {"jungle_trapdoor", "bass"},
    {"jungle_wall_hanging_sign", "bass"},
    {"jungle_wall_sign", "bass"},
    {"jungle_wood", "bass"},
    {"lapis_ore", "basedrum"},
    {"lectern", "bass"},
    {"light_blue_banner", "bass"},
    {"light_blue_concrete", "basedrum"},
    {"light_blue_concrete_powder", "snare"},
    {"light_blue_concrete_slab", "basedrum"},
    {"light_blue_concrete_stairs", "basedrum"},
    {"light_blue_glazed_terracotta", "basedrum"},
    {"light_blue_stained_glass", "hat"},
    {"light_blue_stained_glass_pane", "hat"},
    {"light_blue_terracotta", "basedrum"},
    {"light_blue_wall_banner", "bass"},
    {"light_blue_wool", "guitar"},
    {"light_blue_wool_slab", "guitar"},
    {"light_blue_wool_stairs", "guitar"},
    {"light_gray_banner", "bass"},
    {"light_gray_concrete", "basedrum"},
    {"light_gray_concrete_powder", "snare"},
    {"light_gray_concrete_slab", "basedrum"},
    {"light_gray_concrete_stairs", "basedrum"},
    {"light_gray_glazed_terracotta", "basedrum"},
    {"light_gray_stained_glass", "hat"},
    {"light_gray_stained_glass_pane", "hat"},
    {"light_gray_terracotta", "basedrum"},
    {"light_gray_wall_banner", "bass"},
    {"light_gray_wool", "guitar"},
    {"light_gray_wool_slab", "guitar"},
    {"light_gray_wool_stairs", "guitar"},
    {"lime_banner", "bass"},
    {"lime_concrete", "basedrum"},
    {"lime_concrete_powder", "snare"},
    {"lime_concrete_slab", "basedrum"},
    {"lime_concrete_stairs", "basedrum"},
    {"lime_glazed_terracotta", "basedrum"},
    {"lime_stained_glass", "hat"},
    {"lime_stained_glass_pane", "hat"},
    {"lime_terracotta", "basedrum"},
    {"lime_wall_banner", "bass"},
    {"lime_wool", "guitar"},
    {"lime_wool_slab", "guitar"},
    {"lime_wool_stairs", "guitar"},
    {"loom", "bass"},
    {"magenta_banner", "bass"},
    {"magenta_concrete", "basedrum"},
    {"magenta_concrete_powder", "snare"},
    {"magenta_concrete_slab", "basedrum"},
    {"magenta_concrete_stairs", "basedrum"},
    {"magenta_glazed_terracotta", "basedrum"},
    {"magenta_stained_glass", "hat"},
    {"magenta_stained_glass_pane", "hat"},
    {"magenta_terracotta", "basedrum"},
    {"magenta_wall_banner", "bass"},
    {"magenta_wool", "guitar"},
    {"magenta_wool_slab", "guitar"},
    {"magenta_wool_stairs", "guitar"},
    {"magma_block", "basedrum"},
    {"mangrove_door", "bass"},
    {"mangrove_fence", "bass"},
    {"mangrove_fence_gate", "bass"},
    {"mangrove_hanging_sign", "bass"},
    {"mangrove_log", "bass"},
    {"mangrove_planks", "bass"},
    {"mangrove_pressure_plate", "bass"},
    {"mangrove_roots", "bass"},
    {"mangrove_shelf", "bass"},
    {"mangrove_sign", "bass"},
    {"mangrove_slab", "bass"},
    {"mangrove_stairs", "bass"},
    {"mangrove_trapdoor", "bass"},
    {"mangrove_wall_hanging_sign", "bass"},
    {"mangrove_wall_sign", "bass"},
    {"mangrove_wood", "bass"},
    {"mossy_cobblestone", "basedrum"},
    {"mossy_cobblestone_slab", "basedrum"},
    {"mossy_cobblestone_stairs", "basedrum"},
    {"mossy_cobblestone_wall", "basedrum"},
    {"mossy_stone_brick_slab", "basedrum"},
    {"mossy_stone_brick_stairs", "basedrum"},
    {"mossy_stone_brick_wall", "basedrum"},
    {"mossy_stone_bricks", "basedrum"},
    {"mud_brick_slab", "basedrum"},
    {"mud_brick_stairs", "basedrum"},
    {"mud_brick_wall", "basedrum"},
    {"mud_bricks", "basedrum"},
    {"mushroom_stem", "bass"},
    {"nether_brick_fence", "basedrum"},
    {"nether_brick_slab", "basedrum"},
    {"nether_brick_stairs", "basedrum"},
    {"nether_brick_wall", "basedrum"},
    {"nether_bricks", "basedrum"},
    {"nether_gold_ore", "basedrum"},
    {"nether_quartz_ore", "basedrum"},
    {"netherrack", "basedrum"},
    {"note_block", "bass"},
    {"oak_door", "bass"},
    {"oak_fence", "bass"},
    {"oak_fence_gate", "bass"},
    {"oak_hanging_sign", "bass"},
    {"oak_log", "bass"},
    {"oak_planks", "bass"},
    {"oak_pressure_plate", "bass"},
    {"oak_shelf", "bass"},
    {"oak_sign", "bass"},
    {"oak_slab", "bass"},
    {"oak_stairs", "bass"},
    {"oak_trapdoor", "bass"},
    {"oak_wall_hanging_sign", "bass"},
    {"oak_wall_sign", "bass"},
    {"oak_wood", "bass"},
    {"observer", "basedrum"},
    {"obsidian", "basedrum"},
    {"orange_banner", "bass"},
    {"orange_concrete", "basedrum"},
    {"orange_concrete_powder", "snare"},
    {"orange_concrete_slab", "basedrum"},
    {"orange_concrete_stairs", "basedrum"},
    {"orange_glazed_terracotta", "basedrum"},
    {"orange_stained_glass", "hat"},
    {"orange_stained_glass_pane", "hat"},
    {"orange_terracotta", "basedrum"},
    {"orange_wall_banner", "bass"},
    {"orange_wool", "guitar"},
    {"orange_wool_slab", "guitar"},
    {"orange_wool_stairs", "guitar"},
    {"oxidized_chiseled_copper", "trumpet_oxidized"},
    {"oxidized_copper", "trumpet_oxidized"},
    {"oxidized_cut_copper", "trumpet_oxidized"},
    {"oxidized_cut_copper_slab", "trumpet_oxidized"},
    {"oxidized_cut_copper_stairs", "trumpet_oxidized"},
    {"packed_ice", "chime"},
    {"packed_ice_brick_slab", "chime"},
    {"packed_ice_brick_stairs", "chime"},
    {"packed_ice_brick_wall", "chime"},
    {"packed_ice_bricks", "chime"},
    {"pale_oak_door", "bass"},
    {"pale_oak_fence", "bass"},
    {"pale_oak_fence_gate", "bass"},
    {"pale_oak_hanging_sign", "bass"},
    {"pale_oak_log", "bass"},
    {"pale_oak_planks", "bass"},
    {"pale_oak_pressure_plate", "bass"},
    {"pale_oak_shelf", "bass"},
    {"pale_oak_sign", "bass"},
    {"pale_oak_slab", "bass"},
    {"pale_oak_stairs", "bass"},
    {"pale_oak_trapdoor", "bass"},
    {"pale_oak_wall_hanging_sign", "bass"},
    {"pale_oak_wall_sign", "bass"},
    {"pale_oak_wood", "bass"},
    {"petrified_oak_slab", "basedrum"},
    {"piglin_head", "piglin"},
    {"pink_banner", "bass"},
    {"pink_concrete", "basedrum"},
    {"pink_concrete_powder", "snare"},
    {"pink_concrete_slab", "basedrum"},
    {"pink_concrete_stairs", "basedrum"},
    {"pink_glazed_terracotta", "basedrum"},
    {"pink_stained_glass", "hat"},
    {"pink_stained_glass_pane", "hat"},
    {"pink_terracotta", "basedrum"},
    {"pink_wall_banner", "bass"},
    {"pink_wool", "guitar"},
    {"pink_wool_slab", "guitar"},
    {"pink_wool_stairs", "guitar"},
    {"player_head", "custom_head"},
    {"pointed_dripstone", "basedrum"},
    {"polished_andesite", "basedrum"},
    {"polished_andesite_slab", "basedrum"},
    {"polished_andesite_stairs", "basedrum"},
    {"polished_basalt", "basedrum"},
    {"polished_blackstone", "basedrum"},
    {"polished_blackstone_brick_slab", "basedrum"},
    {"polished_blackstone_brick_stairs", "basedrum"},
    {"polished_blackstone_brick_wall", "basedrum"},
    {"polished_blackstone_bricks", "basedrum"},
    {"polished_blackstone_pressure_plate", "basedrum"},
    {"polished_blackstone_slab", "basedrum"},
    {"polished_blackstone_stairs", "basedrum"},
    {"polished_blackstone_wall", "basedrum"},
    {"polished_calcite", "basedrum"},
    {"polished_calcite_brick_slab", "basedrum"},
    {"polished_calcite_brick_stairs", "basedrum"},
    {"polished_calcite_brick_wall", "basedrum"},
    {"polished_calcite_bricks", "basedrum"},
    {"polished_calcite_slab", "basedrum"},
    {"polished_calcite_stairs", "basedrum"},
    {"polished_calcite_wall", "basedrum"},
    {"polished_cinnabar", "basedrum"},
    {"polished_cinnabar_slab", "basedrum"},
    {"polished_cinnabar_stairs", "basedrum"},
    {"polished_cinnabar_wall", "basedrum"},
    {"polished_deepslate", "basedrum"},
    {"polished_deepslate_slab", "basedrum"},
    {"polished_deepslate_stairs", "basedrum"},
    {"polished_deepslate_wall", "basedrum"},
    {"polished_diorite", "basedrum"},
    {"polished_diorite_slab", "basedrum"},
    {"polished_diorite_stairs", "basedrum"},
    {"polished_granite", "basedrum"},
    {"polished_granite_slab", "basedrum"},
    {"polished_granite_stairs", "basedrum"},
    {"polished_sulfur", "basedrum"},
    {"polished_sulfur_slab", "basedrum"},
    {"polished_sulfur_stairs", "basedrum"},
    {"polished_sulfur_wall", "basedrum"},
    {"polished_tuff", "basedrum"},
    {"polished_tuff_slab", "basedrum"},
    {"polished_tuff_stairs", "basedrum"},
    {"polished_tuff_wall", "basedrum"},
    {"poplar_door", "bass"},
    {"poplar_fence", "bass"},
    {"poplar_fence_gate", "bass"},
    {"poplar_hanging_sign", "bass"},
    {"poplar_log", "bass"},
    {"poplar_planks", "bass"},
    {"poplar_pressure_plate", "bass"},
    {"poplar_shelf", "bass"},
    {"poplar_sign", "bass"},
    {"poplar_slab", "bass"},
    {"poplar_stairs", "bass"},
    {"poplar_trapdoor", "bass"},
    {"poplar_wall_hanging_sign", "bass"},
    {"poplar_wall_sign", "bass"},
    {"poplar_wood", "bass"},
    {"potent_sulfur", "basedrum"},
    {"prismarine", "basedrum"},
    {"prismarine_brick_slab", "basedrum"},
    {"prismarine_brick_stairs", "basedrum"},
    {"prismarine_bricks", "basedrum"},
    {"prismarine_slab", "basedrum"},
    {"prismarine_stairs", "basedrum"},
    {"prismarine_wall", "basedrum"},
    {"pumpkin", "didgeridoo"},
    {"purple_banner", "bass"},
    {"purple_concrete", "basedrum"},
    {"purple_concrete_powder", "snare"},
    {"purple_concrete_slab", "basedrum"},
    {"purple_concrete_stairs", "basedrum"},
    {"purple_glazed_terracotta", "basedrum"},
    {"purple_stained_glass", "hat"},
    {"purple_stained_glass_pane", "hat"},
    {"purple_terracotta", "basedrum"},
    {"purple_wall_banner", "bass"},
    {"purple_wool", "guitar"},
    {"purple_wool_slab", "guitar"},
    {"purple_wool_stairs", "guitar"},
    {"purpur_block", "basedrum"},
    {"purpur_pillar", "basedrum"},
    {"purpur_slab", "basedrum"},
    {"purpur_stairs", "basedrum"},
    {"quartz_block", "basedrum"},
    {"quartz_bricks", "basedrum"},
    {"quartz_pillar", "basedrum"},
    {"quartz_slab", "basedrum"},
    {"quartz_stairs", "basedrum"},
    {"raw_copper_block", "basedrum"},
    {"raw_gold_block", "basedrum"},
    {"raw_iron_block", "basedrum"},
    {"red_banner", "bass"},
    {"red_concrete", "basedrum"},
    {"red_concrete_powder", "snare"},
    {"red_concrete_slab", "basedrum"},
    {"red_concrete_stairs", "basedrum"},
    {"red_glazed_terracotta", "basedrum"},
    {"red_mushroom_block", "bass"},
    {"red_nether_brick_slab", "basedrum"},
    {"red_nether_brick_stairs", "basedrum"},
    {"red_nether_brick_wall", "basedrum"},
    {"red_nether_bricks", "basedrum"},
    {"red_sand", "snare"},
    {"red_sandstone", "basedrum"},
    {"red_sandstone_slab", "basedrum"},
    {"red_sandstone_stairs", "basedrum"},
    {"red_sandstone_wall", "basedrum"},
    {"red_stained_glass", "hat"},
    {"red_stained_glass_pane", "hat"},
    {"red_terracotta", "basedrum"},
    {"red_wall_banner", "bass"},
    {"red_wool", "guitar"},
    {"red_wool_slab", "guitar"},
    {"red_wool_stairs", "guitar"},
    {"redstone_ore", "basedrum"},
    {"reinforced_deepslate", "basedrum"},
    {"resin_block", "basedrum"},
    {"resin_brick_slab", "basedrum"},
    {"resin_brick_stairs", "basedrum"},
    {"resin_brick_wall", "basedrum"},
    {"resin_bricks", "basedrum"},
    {"respawn_anchor", "basedrum"},
    {"sand", "snare"},
    {"sandstone", "basedrum"},
    {"sandstone_slab", "basedrum"},
    {"sandstone_stairs", "basedrum"},
    {"sandstone_wall", "basedrum"},
    {"sea_lantern", "hat"},
    {"skeleton_skull", "skeleton"},
    {"smithing_table", "bass"},
    {"smoker", "basedrum"},
    {"smooth_basalt", "basedrum"},
    {"smooth_quartz", "basedrum"},
    {"smooth_quartz_slab", "basedrum"},
    {"smooth_quartz_stairs", "basedrum"},
    {"smooth_red_sandstone", "basedrum"},
    {"smooth_red_sandstone_slab", "basedrum"},
    {"smooth_red_sandstone_stairs", "basedrum"},
    {"smooth_sandstone", "basedrum"},
    {"smooth_sandstone_slab", "basedrum"},
    {"smooth_sandstone_stairs", "basedrum"},
    {"smooth_stone", "basedrum"},
    {"smooth_stone_slab", "basedrum"},
    {"soul_campfire", "bass"},
    {"soul_sand", "cow_bell"},
    {"spawner", "basedrum"},
    {"spruce_door", "bass"},
    {"spruce_fence", "bass"},
    {"spruce_fence_gate", "bass"},
    {"spruce_hanging_sign", "bass"},
    {"spruce_log", "bass"},
    {"spruce_planks", "bass"},
    {"spruce_pressure_plate", "bass"},
    {"spruce_shelf", "bass"},
    {"spruce_sign", "bass"},
    {"spruce_slab", "bass"},
    {"spruce_stairs", "bass"},
    {"spruce_trapdoor", "bass"},
    {"spruce_wall_hanging_sign", "bass"},
    {"spruce_wall_sign", "bass"},
    {"spruce_wood", "bass"},
    {"stone", "basedrum"},
    {"stone_brick_slab", "basedrum"},
    {"stone_brick_stairs", "basedrum"},
    {"stone_brick_wall", "basedrum"},
    {"stone_bricks", "basedrum"},
    {"stone_pressure_plate", "basedrum"},
    {"stone_slab", "basedrum"},
    {"stone_stairs", "basedrum"},
    {"stonecutter", "basedrum"},
    {"stripped_acacia_log", "bass"},
    {"stripped_acacia_wood", "bass"},
    {"stripped_bamboo_block", "bass"},
    {"stripped_birch_log", "bass"},
    {"stripped_birch_wood", "bass"},
    {"stripped_cherry_log", "bass"},
    {"stripped_cherry_wood", "bass"},
    {"stripped_crimson_hyphae", "bass"},
    {"stripped_crimson_stem", "bass"},
    {"stripped_dark_oak_log", "bass"},
    {"stripped_dark_oak_wood", "bass"},
    {"stripped_jungle_log", "bass"},
    {"stripped_jungle_wood", "bass"},
    {"stripped_mangrove_log", "bass"},
    {"stripped_mangrove_wood", "bass"},
    {"stripped_oak_log", "bass"},
    {"stripped_oak_wood", "bass"},
    {"stripped_pale_oak_log", "bass"},
    {"stripped_pale_oak_wood", "bass"},
    {"stripped_poplar_log", "bass"},
    {"stripped_poplar_wood", "bass"},
    {"stripped_spruce_log", "bass"},
    {"stripped_spruce_wood", "bass"},
    {"stripped_warped_hyphae", "bass"},
    {"stripped_warped_stem", "bass"},
    {"sulfur", "basedrum"},
    {"sulfur_brick_slab", "basedrum"},
    {"sulfur_brick_stairs", "basedrum"},
    {"sulfur_brick_wall", "basedrum"},
    {"sulfur_bricks", "basedrum"},
    {"sulfur_slab", "basedrum"},
    {"sulfur_spike", "basedrum"},
    {"sulfur_stairs", "basedrum"},
    {"sulfur_wall", "basedrum"},
    {"suspicious_gravel", "snare"},
    {"suspicious_sand", "snare"},
    {"terracotta", "basedrum"},
    {"tinted_glass", "hat"},
    {"trapped_chest", "bass"},
    {"trial_spawner", "basedrum"},
    {"tube_coral_block", "basedrum"},
    {"tuff", "basedrum"},
    {"tuff_brick_slab", "basedrum"},
    {"tuff_brick_stairs", "basedrum"},
    {"tuff_brick_wall", "basedrum"},
    {"tuff_bricks", "basedrum"},
    {"tuff_slab", "basedrum"},
    {"tuff_stairs", "basedrum"},
    {"tuff_wall", "basedrum"},
    {"vault", "basedrum"},
    {"warped_door", "bass"},
    {"warped_fence", "bass"},
    {"warped_fence_gate", "bass"},
    {"warped_hanging_sign", "bass"},
    {"warped_hyphae", "bass"},
    {"warped_nylium", "basedrum"},
    {"warped_planks", "bass"},
    {"warped_pressure_plate", "bass"},
    {"warped_shelf", "bass"},
    {"warped_sign", "bass"},
    {"warped_slab", "bass"},
    {"warped_stairs", "bass"},
    {"warped_stem", "bass"},
    {"warped_trapdoor", "bass"},
    {"warped_wall_hanging_sign", "bass"},
    {"warped_wall_sign", "bass"},
    {"waxed_chiseled_copper", "trumpet"},
    {"waxed_copper_block", "trumpet"},
    {"waxed_cut_copper", "trumpet"},
    {"waxed_cut_copper_slab", "trumpet"},
    {"waxed_cut_copper_stairs", "trumpet"},
    {"waxed_exposed_chiseled_copper", "trumpet_exposed"},
    {"waxed_exposed_copper", "trumpet_exposed"},
    {"waxed_exposed_cut_copper", "trumpet_exposed"},
    {"waxed_exposed_cut_copper_slab", "trumpet_exposed"},
    {"waxed_exposed_cut_copper_stairs", "trumpet_exposed"},
    {"waxed_oxidized_chiseled_copper", "trumpet_oxidized"},
    {"waxed_oxidized_copper", "trumpet_oxidized"},
    {"waxed_oxidized_cut_copper", "trumpet_oxidized"},
    {"waxed_oxidized_cut_copper_slab", "trumpet_oxidized"},
    {"waxed_oxidized_cut_copper_stairs", "trumpet_oxidized"},
    {"waxed_weathered_chiseled_copper", "trumpet_weathered"},
    {"waxed_weathered_copper", "trumpet_weathered"},
    {"waxed_weathered_cut_copper", "trumpet_weathered"},
    {"waxed_weathered_cut_copper_slab", "trumpet_weathered"},
    {"waxed_weathered_cut_copper_stairs", "trumpet_weathered"},
    {"weathered_chiseled_copper", "trumpet_weathered"},
    {"weathered_copper", "trumpet_weathered"},
    {"weathered_cut_copper", "trumpet_weathered"},
    {"weathered_cut_copper_slab", "trumpet_weathered"},
    {"weathered_cut_copper_stairs", "trumpet_weathered"},
    {"white_banner", "bass"},
    {"white_concrete", "basedrum"},
    {"white_concrete_powder", "snare"},
    {"white_concrete_slab", "basedrum"},
    {"white_concrete_stairs", "basedrum"},
    {"white_glazed_terracotta", "basedrum"},
    {"white_stained_glass", "hat"},
    {"white_stained_glass_pane", "hat"},
    {"white_terracotta", "basedrum"},
    {"white_wall_banner", "bass"},
    {"white_wool", "guitar"},
    {"white_wool_slab", "guitar"},
    {"white_wool_stairs", "guitar"},
    {"wither_skeleton_skull", "wither_skeleton"},
    {"yellow_banner", "bass"},
    {"yellow_concrete", "basedrum"},
    {"yellow_concrete_powder", "snare"},
    {"yellow_concrete_slab", "basedrum"},
    {"yellow_concrete_stairs", "basedrum"},
    {"yellow_glazed_terracotta", "basedrum"},
    {"yellow_stained_glass", "hat"},
    {"yellow_stained_glass_pane", "hat"},
    {"yellow_terracotta", "basedrum"},
    {"yellow_wall_banner", "bass"},
    {"yellow_wool", "guitar"},
    {"yellow_wool_slab", "guitar"},
    {"yellow_wool_stairs", "guitar"},
    {"zombie_head", "zombie"},
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 5> kCraftingRemaindersTable = {{
    {"dragon_breath", "glass_bottle"},
    {"honey_bottle", "glass_bottle"},
    {"lava_bucket", "bucket"},
    {"milk_bucket", "bucket"},
    {"water_bucket", "bucket"},
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 14> kItemBlocksTable = {{
    {"beetroot_seeds", "beetroots"},
    {"carrot", "carrots"},
    {"cocoa_beans", "cocoa"},
    {"glow_berries", "cave_vines"},
    {"melon_seeds", "melon_stem"},
    {"pitcher_pod", "pitcher_crop"},
    {"potato", "potatoes"},
    {"powder_snow_bucket", "powder_snow"},
    {"pumpkin_seeds", "pumpkin_stem"},
    {"redstone", "redstone_wire"},
    {"string", "tripwire"},
    {"sweet_berries", "sweet_berry_bush"},
    {"torchflower_seeds", "torchflower_crop"},
    {"wheat_seeds", "wheat"},
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 11> kTrimMaterialsTable = {{
    {"amethyst_shard", "amethyst"},
    {"copper_ingot", "copper"},
    {"diamond", "diamond"},
    {"emerald", "emerald"},
    {"gold_ingot", "gold"},
    {"iron_ingot", "iron"},
    {"lapis_lazuli", "lapis"},
    {"netherite_ingot", "netherite"},
    {"quartz", "quartz"},
    {"redstone", "redstone"},
    {"resin_brick", "resin"},
}};

const std::string kBlockSupportIndexTable = join(
    {"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACACACACACACACACACACACACACACACACADADADADAEAEAEAEADADA"
     "DADAEAEAEAEADADADADAEAEAEAEADADADADAEAEAEAEADADADADAEAEAEAEACACAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAFAFAFAFAFAFAFAFAFAFAFAFAFAFA"
     "FAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAAAAAAAAAAAAAAAAAACACAGACACAGAGAHAIAJ"
     "AAAAAAAAAAAAAAAAAAAAAAAAAKAKAKAKABABABABABABABABABABABABABABABABABABABABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACACACACACACACACACACACACACALACAMAMAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAMANAOAPAQARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARAR"
     "ARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARA"
     "RARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARAR"
     "ARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARA"
     "RARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARAR"
     "ARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARA"
     "RARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARAR"
     "ARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARA"
     "RARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARARAR"
     "ARARARARARARARARARARARARARARARARARARARASAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATAT"
     "ATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATATA"
     "TATATATATATATATATATATATATATATATATATATATATATATATATATATAAAAAAAAAUAUAUAUAUAUAUAUAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAWAWAWAWAWAWAWAWAXAXAXAXAXAXAXAXAWAWAWAWAWAWAWAWAXAXAXAXAXAXAXAXAWAWAWAWAWAWAWAWAXAXAXAXAXA"
     "XAXAXAWAWAWAWAWAWAWAWAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZ"
     "AZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc"
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc"
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc"
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc"
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc",
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc"
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAc"
     "AcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcA"
     "cAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAcAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAXAXAXAXAXAXAXAXANANAOAOAP"
     "APAQAQAdAdAdAdAdAdAdAdAeAeAfAfAfAfAfAfAfAfAXAXAXAXAXAXAXAXAfAfAfAfAfAfAfAfAXAXAXAXAXAXAXAXAfAfAfAfAfAfAfAfAXAXAXA"
     "XAXAXAXAXAfAfAfAfAfAfAfAfAXAXAXAXAXAXAXAXAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAAAAAAAAAMAMANANAOAOAPAPAQAQ"
     "AXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAgAgAgAgAgAgAgAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABABABABABABAB"
     "ABABABABABABABABABAhAAAiAiAiAiAiAiAiAiAiAiAiAiAiAiAiAiAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAMANAOAPAQAMANAOAPAQAAAAAAAAAAAAAAAAAAAAAAAVAVAVAVAVAVAVAFAFAFAFAFAFAFAFAFAFAFAFAF"
     "AFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAjAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABBCABBCABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAyABAyABABABABABABABABABABABABABA6"
     "ABA6ABABABABABA+ABA+"
     "ABBDABBDBBABBBABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABBCABBCABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAyABAyABABABABABABABABAB"
     "ABABABABA6ABA6ABABABABABA+ABA+"
     "ABBDABBDBBABBBABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB"
     "EAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABFBFBFBFAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABGBHBIBJB"
     "GBHBIBJBGBHBIBJANAOAPAQANAOAPAQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAANANAOAOAPAPAQA"
     "QANANAOAOAPAPAQAQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdA"
     "dAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAX"
     "AXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPA"
     "PAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAd"
     "AdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeAeA"
     "eAeAeAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAF"
     "AFAFAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB"
     "LACBMACBNACBOACBPACBQACAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAYAZAaAbAYAZAaAbAYAZAaAbAYAZAa"
     "AbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAYAZAaAbAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAABRBRBRBRBRBRBRBRAXAXAXAXAXAXAXAXBRBRBRBRBRBRBRBRAXAXAXAXAXAXAXAXBRBRBRBRBRBRBRBRAXAXAXAXAXAXAXAXBRBRBRB"
     "RBRBRBRBRAXAXAXAXAXAXAXAXBSBSBSBSBSBSBSBSAXAXAXAXAXAXAXAXBSBSBSBSBSBSBSBSAXAXAXAXAXAXAXAXBSBSBSBSBSBSBSBSAXAXAXAX"
     "AXAXAXAXBSBSBSBSBSBSBSBSAXAXAXAXAXAXAXAXBTBTBTBTBTBTBTBTAXAXAXAXAXAXAXAXBTBTBTBTBTBTBTBTAXAXAXAXAXAXAXAXBTBTBTBTB"
     "TBTBTBTAXAXAXAXAXAXAXAXBTBTBTBTBTBTBTBTAXAXAXAXAXAXAXAXBUBUBUBUBUBUBUBUAXAXAXAXAXAXAXAXBUBUBUBUBUBUBUBUAXAXAXAXAX"
     "AXAXAXBUBUBUBUBUBUBUBUAXAXAXAXAXAXAXAXBUBUBUBUBUBUBUBUAXAXAXAXAXAXAXAXBVBVBVBVBVBVBVBVAXAXAXAXAXAXAXAXBVBVBVBVBVB"
     "VBVBVAXAXAXAXAXAXAXAXBVBVBVBVBVBVBVBVAXAXAXAXAXAXAXAXBVBVBVBVBVBVBVBVAXAXAXAXAXAXAXAXBWBWBWBWBWBWBWBWAXAXAXAXAXAX"
     "AXAXBWBWBWBWBWBWBWBWAXAXAXAXAXAXAXAXBWBWBWBWBWBWBWBWAXAXAXAXAXAXAXAXBWBWBWBWBWBWBWBWAXAXAXAXAXAXAXAXBXBXBXBXBXBXB"
     "XBXAXAXAXAXAXAXAXAXBXBXBXBXBXBXBXBXAXAXAXAXAXAXAXAXBXBXBXBXBXBXBXBXAXAXAXAXAXAXAXAXBXBXBXBXBXBXBXBXAXAXAXAXAXAXAX"
     "AXBYBYBYBYBYBYBYBYAXAXAXAXAXAXAXAXBYBYBYBYBYBYBYBYAXAXAXAXAXAXAXAXBYBYBYBYBYBYBYBYAXAXAXAXAXAXAXAXBYBYBYBYBYBYBYB"
     "YAXAXAXAXAXAXAXAXBZBZBZBZBZBZBZBZAXAXAXAXAXAXAXAXBZBZBZBZBZBZBZBZAXAXAXAXAXAXAXAXBZBZBZBZBZBZBZBZAXAXAXAXAXAXAXAX"
     "BZBZBZBZBZBZBZBZAXAXAXAXAXAXAXAXBaBaBaBaBaBaBaBaAXAXAXAXAXAXAXAXBaBaBaBaBaBaBaBaAXAXAXAXAXAXAXAXBaBaBaBaBaBaBaBaA"
     "XAXAXAXAXAXAXAXBaBaBaBaBaBaBaBaAXAXAXAXAXAXAXAXAAAAAAAAAAAABbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBb"
     "BbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbBbABABABABABABAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAUAUBcAUBcAUBcAUBcAUBcAUBdACAUAUAUAUAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeBeAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "XAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQANANAOAOAPAPAQAQAN"
     "ANAOAOAPAPAQAQANANAOAOAPAPAQAQANANAOAOAPAPAQAQANANAOAOAPAPAQAQANANAOAOAPAPAQAQANANAOAOAPAPAQAQANANAOAOAPAPAQAQANA"
     "NAOAOAPAPAQAQBfBfBfBfBfBfBfBfAAAAAABgBgBgBgBgBgBgBgBgBgBgBgBgAAAAAABhBhAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABiBiBiBiBiBiBiBiBiBiBiBi"
     "BiBiBiBiBiBiBiBiBiBiBiBiBiBiBiBiBiBiBiBiAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAXAXAXAXAXAXAXAXAcAcAcAcAcAcAcAcAOAOANANAQAQAPAPAOAO"
     "ANANAQAQAPAPAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAcAcAMAMAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACACAC"
     "ACAAAAAAAAAAAAAAAAAAAAAAAAAABjAABjBjAAAAAAAAAAAAAAAAAAAAAAAAAABjAABkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkBkB"
     "kBkBkBkBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBjAAAAAAAAAAAAAAAAAAAAAAAAAAAAAeAeAeAeAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAXAXAXAXAXAXAXAXANANAOAOAPAPAQAQAdAdAd"
     "AdAdAdAdAdBmBmBmBmBmBmBmBmAXAXAXAXAXAXAXAXBmBmBmBmBmBmBmBmAXAXAXAXAXAXAXAXBmBmBmBmBmBmBmBmAXAXAXAXAXAXAXAXBmBmBmB"
     "mBmBmBmBmAXAXAXAXAXAXAXAXBnBnBnBnBnBnBnBnAXAXAXAXAXAXAXAXBnBnBnBnBnBnBnBnAXAXAXAXAXAXAXAXBnBnBnBnBnBnBnBnAXAXAXAX"
     "AXAXAXAXBnBnBnBnBnBnBnBnAXAXAXAXAXAXAXAXAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAYAYAZAZAaAaAbAbAYAYAZAZAaAaAbAbAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAeAeAXAXAXAXAXAXAX"
     "AXANANAOAOAPAPAQAQAdAdAdAdAdAdAdAdAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMA"
     "MAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAM"
     "AMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMA"
     "MAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAM"
     "AMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAMAVAVAVAVAVA"
     "VAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAAANANAQAQAOAOAPAPAXAXAdAdAAANANAQAQAOAOAPAPAXAXAdAdANAN"
     "AQAQAOAOAPAPAXAXAdAdANANAQAQAOAOAPAPAXAXAdAdANANAQAQAOAOAPAPAXAXAdAdAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABBCABBCABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAyABAyABABABABABABABABABABABABABA"
     "6ABA6ABABABABABA+ABA+"
     "ABBDABBDBBABBBABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABoB"
     "oBoBoBoBoBoBoAXAXAXAXAXAXAXAXBoBoBoBoBoBoBoBoAXAXAXAXAXAXAXAXBoBoBoBoBoBoBoBoAXAXAXAXAXAXAXAXBoBoBoBoBoBoBoBoAXAX"
     "AXAXAXAXAXAXBpBpBpBpBpBpBpBpAXAXAXAXAXAXAXAXBpBpBpBpBpBpBpBpAXAXAXAXAXAXAXAXBpBpBpBpBpBpBpBpAXAXAXAXAXAXAXAXBpBpB"
     "pBpBpBpBpBpAXAXAXAXAXAXAXAXBqBqBqBqBqBqBqBqAXAXAXAXAXAXAXAXBqBqBqBqBqBqBqBqAXAXAXAXAXAXAXAXBqBqBqBqBqBqBqBqAXAXAX"
     "AXAXAXAXAXBqBqBqBqBqBqBqBqAXAXAXAXAXAXAXAXBrBrBrBrBrBrBrBrAXAXAXAXAXAXAXAXBrBrBrBrBrBrBrBrAXAXAXAXAXAXAXAXBrBrBrB"
     "rBrBrBrBrAXAXAXAXAXAXAXAXBrBrBrBrBrBrBrBrAXAXAXAXAXAXAXAXBsBsBsBsBsBsBsBsAXAXAXAXAXAXAXAXBsBsBsBsBsBsBsBsAXAXAXAX"
     "AXAXAXAXBsBsBsBsBsBsBsBsAXAXAXAXAXAXAXAXBsBsBsBsBsBsBsBsAXAXAXAXAXAXAXAXBtBtBtBtBtBtBtBtAXAXAXAXAXAXAXAXBtBtBtBtB"
     "tBtBtBtAXAXAXAXAXAXAXAXBtBtBtBtBtBtBtBtAXAXAXAXAXAXAXAXBtBtBtBtBtBtBtBtAXAXAXAXAXAXAXAXBuBuBuBuBuBuBuBuAXAXAXAXAX"
     "AXAXAXBuBuBuBuBuBuBuBuAXAXAXAXAXAXAXAXBuBuBuBuBuBuBuBuAXAXAXAXAXAXAXAXBuBuBuBuBuBuBuBuAXAXAXAXAXAXAXAXBvBvBvBvBvB"
     "vBvBvAXAXAXAXAXAXAXAXBvBvBvBvBvBvBvBvAXAXAXAXAXAXAXAXBvBvBvBvBvBvBvBvAXAXAXAXAXAXAXAXBvBvBvBvBvBvBvBvAXAXAXAXAXAX"
     "AXAXAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAdBwBwAdAd"
     "BxBxAdAdBxBxAdAdBxBxAdAdBxBxAdAdBxBxAdAdByByAdAdByByAdAdByByAdAdByByAdAdByByAdAdBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzB"
     "zBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzAcAEAEBKACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAXAAB0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B"
     "0B0B0B0B0B0B0B0B0B0ABABABABABABABABB1B1B2B2B1B1B2B2B1B1B2B2B1B1B2B2AdAdAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAB3AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAABKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBK"
     "BKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKBKB4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B"
     "4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4"
     "B4B4B4B5B5ACACAAAAAC"});

} // namespace

std::span<const std::pair<std::int32_t, std::string_view>> itemIdsTable() { return kItemIdsTable; }

std::span<const std::pair<std::int32_t, std::string_view>> entityTypeIdsTable() { return kEntityTypeIdsTable; }

std::span<const std::pair<std::int32_t, std::string_view>> particleTypeIdsTable() { return kParticleTypeIdsTable; }

std::span<const std::pair<std::int32_t, std::string_view>> dataComponentIdsTable() { return kDataComponentIdsTable; }

std::span<const std::string_view> blockEntityTypeNamesTable() { return kBlockEntityTypeNamesTable; }

std::span<const std::pair<std::string_view, std::string_view>> blockEntityOwnersTable() {
    return kBlockEntityOwnersTable;
}

std::span<const std::string_view> blockShapeSpecsTable() { return kBlockShapes; }

std::string_view blockShapeIndexTable() { return kBlockShapeIndexTable; }

std::span<const std::string_view> blockOutlineSpecsTable() { return kBlockOutlines; }

std::string_view blockOutlineIndexTable() { return kBlockOutlineIndexTable; }

std::span<const std::string_view> supportRulesTable() { return kSupportRulesTable; }

std::span<const std::string_view> supportSetsTable() { return kSupportSetsTable; }

std::span<const std::int32_t> randomTickingStatesTable() { return kRandomTickingStatesTable; }

std::span<const std::pair<std::string_view, std::int32_t>> fuelValuesTable() { return kFuelValuesTable; }

std::span<const std::int32_t> redstoneConductorStatesTable() { return kRedstoneConductorStatesTable; }

std::span<const std::pair<std::int32_t, std::string_view>> pushReactionsTable() { return kPushReactionsTable; }

std::span<const BrewingMix> brewingMixesTable() { return kBrewingMixesTable; }

std::span<const std::pair<std::string_view, std::string_view>> weatheringStepsTable() { return kWeatheringStepsTable; }

std::span<const FireOddsEntry> fireOddsTable() { return kFireOddsTable; }

std::span<const std::pair<std::int32_t, std::int32_t>> blockMapColorsTable() { return kBlockMapColorsTable; }

std::span<const std::int32_t> mapColorsTable() { return kMapColorsTable; }

std::span<const std::pair<std::string_view, std::string_view>> blockFamiliesTable() { return kBlockFamiliesTable; }

std::span<const std::string_view> itemStackingTable() { return kItemStackingTable; }

std::span<const std::string_view> itemArmourTable() { return kItemArmourTable; }

std::span<const std::string_view> itemFoodTable() { return kItemFoodTable; }

std::span<const std::string_view> itemWeaponsTable() { return kItemWeaponsTable; }

std::span<const std::string_view> portalBlockStateSpecsTable() { return kPortalBlockStateSpecsTable; }

std::span<const std::string_view> villageBlockStateSpecsTable() { return kVillageBlockStateSpecsTable; }

std::span<const std::pair<std::string_view, std::string_view>> blockInstrumentsTable() {
    return kBlockInstrumentsTable;
}

std::span<const std::pair<std::string_view, std::string_view>> craftingRemaindersTable() {
    return kCraftingRemaindersTable;
}

std::span<const std::pair<std::string_view, std::string_view>> itemBlocksTable() { return kItemBlocksTable; }

std::span<const std::pair<std::string_view, std::string_view>> trimMaterialsTable() { return kTrimMaterialsTable; }

std::string_view blockSupportIndexTable() { return kBlockSupportIndexTable; }

} // namespace basalt::server::registry
