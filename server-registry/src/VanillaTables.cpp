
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

constexpr std::array<std::pair<std::int32_t, std::string_view>, 1658> kItemIdsTable = {{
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
    {12, "tuff"},
    {13, "tuff_slab"},
    {14, "tuff_stairs"},
    {15, "tuff_wall"},
    {16, "chiseled_tuff"},
    {17, "polished_tuff"},
    {18, "polished_tuff_slab"},
    {19, "polished_tuff_stairs"},
    {20, "polished_tuff_wall"},
    {21, "tuff_bricks"},
    {22, "tuff_brick_slab"},
    {23, "tuff_brick_stairs"},
    {24, "tuff_brick_wall"},
    {25, "chiseled_tuff_bricks"},
    {26, "sulfur"},
    {27, "potent_sulfur"},
    {28, "sulfur_slab"},
    {29, "sulfur_stairs"},
    {30, "sulfur_wall"},
    {31, "polished_sulfur"},
    {32, "polished_sulfur_slab"},
    {33, "polished_sulfur_stairs"},
    {34, "polished_sulfur_wall"},
    {35, "sulfur_bricks"},
    {36, "sulfur_brick_slab"},
    {37, "sulfur_brick_stairs"},
    {38, "sulfur_brick_wall"},
    {39, "chiseled_sulfur"},
    {40, "cinnabar"},
    {41, "cinnabar_slab"},
    {42, "cinnabar_stairs"},
    {43, "cinnabar_wall"},
    {44, "polished_cinnabar"},
    {45, "polished_cinnabar_slab"},
    {46, "polished_cinnabar_stairs"},
    {47, "polished_cinnabar_wall"},
    {48, "cinnabar_bricks"},
    {49, "cinnabar_brick_slab"},
    {50, "cinnabar_brick_stairs"},
    {51, "cinnabar_brick_wall"},
    {52, "chiseled_cinnabar"},
    {53, "dripstone_block"},
    {54, "grass_block"},
    {55, "dirt"},
    {56, "coarse_dirt"},
    {57, "podzol"},
    {58, "rooted_dirt"},
    {59, "mud"},
    {60, "crimson_nylium"},
    {61, "warped_nylium"},
    {62, "cobblestone"},
    {63, "oak_planks"},
    {64, "spruce_planks"},
    {65, "birch_planks"},
    {66, "jungle_planks"},
    {67, "acacia_planks"},
    {68, "cherry_planks"},
    {69, "dark_oak_planks"},
    {70, "pale_oak_planks"},
    {71, "mangrove_planks"},
    {72, "poplar_planks"},
    {73, "bamboo_planks"},
    {74, "crimson_planks"},
    {75, "warped_planks"},
    {76, "bamboo_mosaic"},
    {77, "oak_sapling"},
    {78, "spruce_sapling"},
    {79, "birch_sapling"},
    {80, "jungle_sapling"},
    {81, "acacia_sapling"},
    {82, "cherry_sapling"},
    {83, "dark_oak_sapling"},
    {84, "pale_oak_sapling"},
    {85, "mangrove_propagule"},
    {86, "poplar_sapling"},
    {87, "bedrock"},
    {88, "sand"},
    {89, "suspicious_sand"},
    {90, "suspicious_gravel"},
    {91, "red_sand"},
    {92, "gravel"},
    {93, "coal_ore"},
    {94, "deepslate_coal_ore"},
    {95, "iron_ore"},
    {96, "deepslate_iron_ore"},
    {97, "copper_ore"},
    {98, "deepslate_copper_ore"},
    {99, "gold_ore"},
    {100, "deepslate_gold_ore"},
    {101, "redstone_ore"},
    {102, "deepslate_redstone_ore"},
    {103, "emerald_ore"},
    {104, "deepslate_emerald_ore"},
    {105, "lapis_ore"},
    {106, "deepslate_lapis_ore"},
    {107, "diamond_ore"},
    {108, "deepslate_diamond_ore"},
    {109, "nether_gold_ore"},
    {110, "nether_quartz_ore"},
    {111, "ancient_debris"},
    {112, "coal_block"},
    {113, "raw_iron_block"},
    {114, "raw_copper_block"},
    {115, "raw_gold_block"},
    {116, "heavy_core"},
    {117, "amethyst_block"},
    {118, "budding_amethyst"},
    {119, "iron_block"},
    {120, "copper_block"},
    {121, "exposed_copper"},
    {122, "weathered_copper"},
    {123, "oxidized_copper"},
    {124, "waxed_copper_block"},
    {125, "waxed_exposed_copper"},
    {126, "waxed_weathered_copper"},
    {127, "waxed_oxidized_copper"},
    {128, "gold_block"},
    {129, "diamond_block"},
    {130, "netherite_block"},
    {131, "chiseled_copper"},
    {132, "exposed_chiseled_copper"},
    {133, "weathered_chiseled_copper"},
    {134, "oxidized_chiseled_copper"},
    {135, "waxed_chiseled_copper"},
    {136, "waxed_exposed_chiseled_copper"},
    {137, "waxed_weathered_chiseled_copper"},
    {138, "waxed_oxidized_chiseled_copper"},
    {139, "cut_copper"},
    {140, "exposed_cut_copper"},
    {141, "weathered_cut_copper"},
    {142, "oxidized_cut_copper"},
    {143, "waxed_cut_copper"},
    {144, "waxed_exposed_cut_copper"},
    {145, "waxed_weathered_cut_copper"},
    {146, "waxed_oxidized_cut_copper"},
    {147, "cut_copper_stairs"},
    {148, "exposed_cut_copper_stairs"},
    {149, "weathered_cut_copper_stairs"},
    {150, "oxidized_cut_copper_stairs"},
    {151, "waxed_cut_copper_stairs"},
    {152, "waxed_exposed_cut_copper_stairs"},
    {153, "waxed_weathered_cut_copper_stairs"},
    {154, "waxed_oxidized_cut_copper_stairs"},
    {155, "cut_copper_slab"},
    {156, "exposed_cut_copper_slab"},
    {157, "weathered_cut_copper_slab"},
    {158, "oxidized_cut_copper_slab"},
    {159, "waxed_cut_copper_slab"},
    {160, "waxed_exposed_cut_copper_slab"},
    {161, "waxed_weathered_cut_copper_slab"},
    {162, "waxed_oxidized_cut_copper_slab"},
    {163, "oak_log"},
    {164, "spruce_log"},
    {165, "birch_log"},
    {166, "jungle_log"},
    {167, "acacia_log"},
    {168, "cherry_log"},
    {169, "pale_oak_log"},
    {170, "dark_oak_log"},
    {171, "mangrove_log"},
    {172, "poplar_log"},
    {173, "mangrove_roots"},
    {174, "muddy_mangrove_roots"},
    {175, "crimson_stem"},
    {176, "warped_stem"},
    {177, "bamboo_block"},
    {178, "stripped_oak_log"},
    {179, "stripped_spruce_log"},
    {180, "stripped_birch_log"},
    {181, "stripped_jungle_log"},
    {182, "stripped_acacia_log"},
    {183, "stripped_cherry_log"},
    {184, "stripped_dark_oak_log"},
    {185, "stripped_pale_oak_log"},
    {186, "stripped_mangrove_log"},
    {187, "stripped_poplar_log"},
    {188, "stripped_crimson_stem"},
    {189, "stripped_warped_stem"},
    {190, "stripped_oak_wood"},
    {191, "stripped_spruce_wood"},
    {192, "stripped_birch_wood"},
    {193, "stripped_jungle_wood"},
    {194, "stripped_acacia_wood"},
    {195, "stripped_cherry_wood"},
    {196, "stripped_dark_oak_wood"},
    {197, "stripped_pale_oak_wood"},
    {198, "stripped_mangrove_wood"},
    {199, "stripped_poplar_wood"},
    {200, "stripped_crimson_hyphae"},
    {201, "stripped_warped_hyphae"},
    {202, "stripped_bamboo_block"},
    {203, "oak_wood"},
    {204, "spruce_wood"},
    {205, "birch_wood"},
    {206, "jungle_wood"},
    {207, "acacia_wood"},
    {208, "cherry_wood"},
    {209, "pale_oak_wood"},
    {210, "dark_oak_wood"},
    {211, "mangrove_wood"},
    {212, "poplar_wood"},
    {213, "crimson_hyphae"},
    {214, "warped_hyphae"},
    {215, "oak_leaves"},
    {216, "spruce_leaves"},
    {217, "birch_leaves"},
    {218, "jungle_leaves"},
    {219, "acacia_leaves"},
    {220, "cherry_leaves"},
    {221, "dark_oak_leaves"},
    {222, "pale_oak_leaves"},
    {223, "mangrove_leaves"},
    {224, "red_poplar_leaves"},
    {225, "orange_poplar_leaves"},
    {226, "yellow_poplar_leaves"},
    {227, "azalea_leaves"},
    {228, "flowering_azalea_leaves"},
    {229, "sponge"},
    {230, "wet_sponge"},
    {231, "glass"},
    {232, "tinted_glass"},
    {233, "lapis_block"},
    {234, "sandstone"},
    {235, "chiseled_sandstone"},
    {236, "cut_sandstone"},
    {237, "cobweb"},
    {238, "short_grass"},
    {239, "fern"},
    {240, "bush"},
    {241, "red_shrub"},
    {242, "azalea"},
    {243, "flowering_azalea"},
    {244, "dead_bush"},
    {245, "firefly_bush"},
    {246, "short_dry_grass"},
    {247, "tall_dry_grass"},
    {248, "seagrass"},
    {249, "sea_pickle"},
    {250, "white_wool"},
    {251, "orange_wool"},
    {252, "magenta_wool"},
    {253, "light_blue_wool"},
    {254, "yellow_wool"},
    {255, "lime_wool"},
    {256, "pink_wool"},
    {257, "gray_wool"},
    {258, "light_gray_wool"},
    {259, "cyan_wool"},
    {260, "purple_wool"},
    {261, "blue_wool"},
    {262, "brown_wool"},
    {263, "green_wool"},
    {264, "red_wool"},
    {265, "black_wool"},
    {266, "white_wool_stairs"},
    {267, "orange_wool_stairs"},
    {268, "magenta_wool_stairs"},
    {269, "light_blue_wool_stairs"},
    {270, "yellow_wool_stairs"},
    {271, "lime_wool_stairs"},
    {272, "pink_wool_stairs"},
    {273, "gray_wool_stairs"},
    {274, "light_gray_wool_stairs"},
    {275, "cyan_wool_stairs"},
    {276, "purple_wool_stairs"},
    {277, "blue_wool_stairs"},
    {278, "brown_wool_stairs"},
    {279, "green_wool_stairs"},
    {280, "red_wool_stairs"},
    {281, "black_wool_stairs"},
    {282, "white_wool_slab"},
    {283, "orange_wool_slab"},
    {284, "magenta_wool_slab"},
    {285, "light_blue_wool_slab"},
    {286, "yellow_wool_slab"},
    {287, "lime_wool_slab"},
    {288, "pink_wool_slab"},
    {289, "gray_wool_slab"},
    {290, "light_gray_wool_slab"},
    {291, "cyan_wool_slab"},
    {292, "purple_wool_slab"},
    {293, "blue_wool_slab"},
    {294, "brown_wool_slab"},
    {295, "green_wool_slab"},
    {296, "red_wool_slab"},
    {297, "black_wool_slab"},
    {298, "dandelion"},
    {299, "golden_dandelion"},
    {300, "open_eyeblossom"},
    {301, "closed_eyeblossom"},
    {302, "poppy"},
    {303, "blue_orchid"},
    {304, "allium"},
    {305, "azure_bluet"},
    {306, "red_tulip"},
    {307, "orange_tulip"},
    {308, "white_tulip"},
    {309, "pink_tulip"},
    {310, "oxeye_daisy"},
    {311, "cornflower"},
    {312, "lily_of_the_valley"},
    {313, "wither_rose"},
    {314, "torchflower"},
    {315, "pitcher_plant"},
    {316, "spore_blossom"},
    {317, "brown_mushroom"},
    {318, "red_mushroom"},
    {319, "shelf_mushroom"},
    {320, "crimson_fungus"},
    {321, "warped_fungus"},
    {322, "crimson_roots"},
    {323, "warped_roots"},
    {324, "nether_sprouts"},
    {325, "weeping_vines"},
    {326, "twisting_vines"},
    {327, "sugar_cane"},
    {328, "kelp"},
    {329, "pink_petals"},
    {330, "wildflowers"},
    {331, "leaf_litter"},
    {332, "moss_carpet"},
    {333, "moss_block"},
    {334, "pale_moss_carpet"},
    {335, "pale_hanging_moss"},
    {336, "pale_moss_block"},
    {337, "hanging_roots"},
    {338, "big_dripleaf"},
    {339, "small_dripleaf"},
    {340, "bamboo"},
    {341, "oak_slab"},
    {342, "spruce_slab"},
    {343, "birch_slab"},
    {344, "jungle_slab"},
    {345, "acacia_slab"},
    {346, "cherry_slab"},
    {347, "dark_oak_slab"},
    {348, "pale_oak_slab"},
    {349, "mangrove_slab"},
    {350, "poplar_slab"},
    {351, "bamboo_slab"},
    {352, "bamboo_mosaic_slab"},
    {353, "crimson_slab"},
    {354, "warped_slab"},
    {355, "stone_slab"},
    {356, "smooth_stone_slab"},
    {357, "sandstone_slab"},
    {358, "cut_sandstone_slab"},
    {359, "petrified_oak_slab"},
    {360, "cobblestone_slab"},
    {361, "brick_slab"},
    {362, "stone_brick_slab"},
    {363, "mud_brick_slab"},
    {364, "nether_brick_slab"},
    {365, "quartz_slab"},
    {366, "red_sandstone_slab"},
    {367, "cut_red_sandstone_slab"},
    {368, "purpur_slab"},
    {369, "prismarine_slab"},
    {370, "prismarine_brick_slab"},
    {371, "dark_prismarine_slab"},
    {372, "smooth_quartz"},
    {373, "smooth_red_sandstone"},
    {374, "smooth_sandstone"},
    {375, "smooth_stone"},
    {376, "bricks"},
    {377, "acacia_shelf"},
    {378, "bamboo_shelf"},
    {379, "birch_shelf"},
    {380, "cherry_shelf"},
    {381, "crimson_shelf"},
    {382, "dark_oak_shelf"},
    {383, "jungle_shelf"},
    {384, "mangrove_shelf"},
    {385, "poplar_shelf"},
    {386, "oak_shelf"},
    {387, "pale_oak_shelf"},
    {388, "spruce_shelf"},
    {389, "warped_shelf"},
    {390, "bookshelf"},
    {391, "chiseled_bookshelf"},
    {392, "decorated_pot"},
    {393, "mossy_cobblestone"},
    {394, "obsidian"},
    {395, "torch"},
    {396, "end_rod"},
    {397, "chorus_plant"},
    {398, "chorus_flower"},
    {399, "purpur_block"},
    {400, "purpur_pillar"},
    {401, "purpur_stairs"},
    {402, "spawner"},
    {403, "creaking_heart"},
    {404, "chest"},
    {405, "crafting_table"},
    {406, "farmland"},
    {407, "furnace"},
    {408, "ladder"},
    {409, "cobblestone_stairs"},
    {410, "snow"},
    {411, "ice"},
    {412, "snow_block"},
    {413, "cactus"},
    {414, "cactus_flower"},
    {415, "clay"},
    {416, "jukebox"},
    {417, "oak_fence"},
    {418, "spruce_fence"},
    {419, "birch_fence"},
    {420, "jungle_fence"},
    {421, "acacia_fence"},
    {422, "cherry_fence"},
    {423, "dark_oak_fence"},
    {424, "pale_oak_fence"},
    {425, "mangrove_fence"},
    {426, "poplar_fence"},
    {427, "bamboo_fence"},
    {428, "crimson_fence"},
    {429, "warped_fence"},
    {430, "pumpkin"},
    {431, "carved_pumpkin"},
    {432, "jack_o_lantern"},
    {433, "netherrack"},
    {434, "soul_sand"},
    {435, "soul_soil"},
    {436, "basalt"},
    {437, "polished_basalt"},
    {438, "smooth_basalt"},
    {439, "soul_torch"},
    {440, "copper_torch"},
    {441, "glowstone"},
    {442, "infested_stone"},
    {443, "infested_cobblestone"},
    {444, "infested_stone_bricks"},
    {445, "infested_mossy_stone_bricks"},
    {446, "infested_cracked_stone_bricks"},
    {447, "infested_chiseled_stone_bricks"},
    {448, "infested_deepslate"},
    {449, "stone_bricks"},
    {450, "mossy_stone_bricks"},
    {451, "cracked_stone_bricks"},
    {452, "chiseled_stone_bricks"},
    {453, "packed_mud"},
    {454, "mud_bricks"},
    {455, "deepslate_bricks"},
    {456, "cracked_deepslate_bricks"},
    {457, "deepslate_tiles"},
    {458, "cracked_deepslate_tiles"},
    {459, "chiseled_deepslate"},
    {460, "reinforced_deepslate"},
    {461, "brown_mushroom_block"},
    {462, "red_mushroom_block"},
    {463, "mushroom_stem"},
    {464, "iron_bars"},
    {465, "copper_bars"},
    {466, "exposed_copper_bars"},
    {467, "weathered_copper_bars"},
    {468, "oxidized_copper_bars"},
    {469, "waxed_copper_bars"},
    {470, "waxed_exposed_copper_bars"},
    {471, "waxed_weathered_copper_bars"},
    {472, "waxed_oxidized_copper_bars"},
    {473, "iron_chain"},
    {474, "copper_chain"},
    {475, "exposed_copper_chain"},
    {476, "weathered_copper_chain"},
    {477, "oxidized_copper_chain"},
    {478, "waxed_copper_chain"},
    {479, "waxed_exposed_copper_chain"},
    {480, "waxed_weathered_copper_chain"},
    {481, "waxed_oxidized_copper_chain"},
    {482, "glass_pane"},
    {483, "melon"},
    {484, "vine"},
    {485, "glow_lichen"},
    {486, "resin_clump"},
    {487, "resin_block"},
    {488, "resin_bricks"},
    {489, "resin_brick_stairs"},
    {490, "resin_brick_slab"},
    {491, "resin_brick_wall"},
    {492, "chiseled_resin_bricks"},
    {493, "brick_stairs"},
    {494, "stone_brick_stairs"},
    {495, "mud_brick_stairs"},
    {496, "mycelium"},
    {497, "lily_pad"},
    {498, "nether_bricks"},
    {499, "cracked_nether_bricks"},
    {500, "chiseled_nether_bricks"},
    {501, "nether_brick_fence"},
    {502, "nether_brick_stairs"},
    {503, "sculk"},
    {504, "sculk_vein"},
    {505, "sculk_catalyst"},
    {506, "sculk_shrieker"},
    {507, "enchanting_table"},
    {508, "end_portal_frame"},
    {509, "end_stone"},
    {510, "end_stone_bricks"},
    {511, "dragon_egg"},
    {512, "sandstone_stairs"},
    {513, "ender_chest"},
    {514, "emerald_block"},
    {515, "oak_stairs"},
    {516, "spruce_stairs"},
    {517, "birch_stairs"},
    {518, "jungle_stairs"},
    {519, "acacia_stairs"},
    {520, "cherry_stairs"},
    {521, "dark_oak_stairs"},
    {522, "pale_oak_stairs"},
    {523, "mangrove_stairs"},
    {524, "poplar_stairs"},
    {525, "bamboo_stairs"},
    {526, "bamboo_mosaic_stairs"},
    {527, "crimson_stairs"},
    {528, "warped_stairs"},
    {529, "command_block"},
    {530, "beacon"},
    {531, "cobblestone_wall"},
    {532, "mossy_cobblestone_wall"},
    {533, "brick_wall"},
    {534, "prismarine_wall"},
    {535, "red_sandstone_wall"},
    {536, "mossy_stone_brick_wall"},
    {537, "granite_wall"},
    {538, "stone_brick_wall"},
    {539, "mud_brick_wall"},
    {540, "nether_brick_wall"},
    {541, "andesite_wall"},
    {542, "red_nether_brick_wall"},
    {543, "sandstone_wall"},
    {544, "end_stone_brick_wall"},
    {545, "diorite_wall"},
    {546, "blackstone_wall"},
    {547, "polished_blackstone_wall"},
    {548, "polished_blackstone_brick_wall"},
    {549, "cobbled_deepslate_wall"},
    {550, "polished_deepslate_wall"},
    {551, "deepslate_brick_wall"},
    {552, "deepslate_tile_wall"},
    {553, "anvil"},
    {554, "chipped_anvil"},
    {555, "damaged_anvil"},
    {556, "chiseled_quartz_block"},
    {557, "quartz_block"},
    {558, "quartz_bricks"},
    {559, "quartz_pillar"},
    {560, "quartz_stairs"},
    {561, "white_terracotta"},
    {562, "orange_terracotta"},
    {563, "magenta_terracotta"},
    {564, "light_blue_terracotta"},
    {565, "yellow_terracotta"},
    {566, "lime_terracotta"},
    {567, "pink_terracotta"},
    {568, "gray_terracotta"},
    {569, "light_gray_terracotta"},
    {570, "cyan_terracotta"},
    {571, "purple_terracotta"},
    {572, "blue_terracotta"},
    {573, "brown_terracotta"},
    {574, "green_terracotta"},
    {575, "red_terracotta"},
    {576, "black_terracotta"},
    {577, "barrier"},
    {578, "light"},
    {579, "hay_block"},
    {580, "white_carpet"},
    {581, "orange_carpet"},
    {582, "magenta_carpet"},
    {583, "light_blue_carpet"},
    {584, "yellow_carpet"},
    {585, "lime_carpet"},
    {586, "pink_carpet"},
    {587, "gray_carpet"},
    {588, "light_gray_carpet"},
    {589, "cyan_carpet"},
    {590, "purple_carpet"},
    {591, "blue_carpet"},
    {592, "brown_carpet"},
    {593, "green_carpet"},
    {594, "red_carpet"},
    {595, "black_carpet"},
    {596, "terracotta"},
    {597, "packed_ice"},
    {598, "dirt_path"},
    {599, "sunflower"},
    {600, "lilac"},
    {601, "rose_bush"},
    {602, "peony"},
    {603, "tall_grass"},
    {604, "large_fern"},
    {605, "white_stained_glass"},
    {606, "orange_stained_glass"},
    {607, "magenta_stained_glass"},
    {608, "light_blue_stained_glass"},
    {609, "yellow_stained_glass"},
    {610, "lime_stained_glass"},
    {611, "pink_stained_glass"},
    {612, "gray_stained_glass"},
    {613, "light_gray_stained_glass"},
    {614, "cyan_stained_glass"},
    {615, "purple_stained_glass"},
    {616, "blue_stained_glass"},
    {617, "brown_stained_glass"},
    {618, "green_stained_glass"},
    {619, "red_stained_glass"},
    {620, "black_stained_glass"},
    {621, "white_stained_glass_pane"},
    {622, "orange_stained_glass_pane"},
    {623, "magenta_stained_glass_pane"},
    {624, "light_blue_stained_glass_pane"},
    {625, "yellow_stained_glass_pane"},
    {626, "lime_stained_glass_pane"},
    {627, "pink_stained_glass_pane"},
    {628, "gray_stained_glass_pane"},
    {629, "light_gray_stained_glass_pane"},
    {630, "cyan_stained_glass_pane"},
    {631, "purple_stained_glass_pane"},
    {632, "blue_stained_glass_pane"},
    {633, "brown_stained_glass_pane"},
    {634, "green_stained_glass_pane"},
    {635, "red_stained_glass_pane"},
    {636, "black_stained_glass_pane"},
    {637, "prismarine"},
    {638, "prismarine_bricks"},
    {639, "dark_prismarine"},
    {640, "prismarine_stairs"},
    {641, "prismarine_brick_stairs"},
    {642, "dark_prismarine_stairs"},
    {643, "sea_lantern"},
    {644, "red_sandstone"},
    {645, "chiseled_red_sandstone"},
    {646, "cut_red_sandstone"},
    {647, "red_sandstone_stairs"},
    {648, "repeating_command_block"},
    {649, "chain_command_block"},
    {650, "magma_block"},
    {651, "nether_wart_block"},
    {652, "warped_wart_block"},
    {653, "red_nether_bricks"},
    {654, "bone_block"},
    {655, "structure_void"},
    {656, "shulker_box"},
    {657, "white_shulker_box"},
    {658, "orange_shulker_box"},
    {659, "magenta_shulker_box"},
    {660, "light_blue_shulker_box"},
    {661, "yellow_shulker_box"},
    {662, "lime_shulker_box"},
    {663, "pink_shulker_box"},
    {664, "gray_shulker_box"},
    {665, "light_gray_shulker_box"},
    {666, "cyan_shulker_box"},
    {667, "purple_shulker_box"},
    {668, "blue_shulker_box"},
    {669, "brown_shulker_box"},
    {670, "green_shulker_box"},
    {671, "red_shulker_box"},
    {672, "black_shulker_box"},
    {673, "white_glazed_terracotta"},
    {674, "orange_glazed_terracotta"},
    {675, "magenta_glazed_terracotta"},
    {676, "light_blue_glazed_terracotta"},
    {677, "yellow_glazed_terracotta"},
    {678, "lime_glazed_terracotta"},
    {679, "pink_glazed_terracotta"},
    {680, "gray_glazed_terracotta"},
    {681, "light_gray_glazed_terracotta"},
    {682, "cyan_glazed_terracotta"},
    {683, "purple_glazed_terracotta"},
    {684, "blue_glazed_terracotta"},
    {685, "brown_glazed_terracotta"},
    {686, "green_glazed_terracotta"},
    {687, "red_glazed_terracotta"},
    {688, "black_glazed_terracotta"},
    {689, "white_concrete"},
    {690, "orange_concrete"},
    {691, "magenta_concrete"},
    {692, "light_blue_concrete"},
    {693, "yellow_concrete"},
    {694, "lime_concrete"},
    {695, "pink_concrete"},
    {696, "gray_concrete"},
    {697, "light_gray_concrete"},
    {698, "cyan_concrete"},
    {699, "purple_concrete"},
    {700, "blue_concrete"},
    {701, "brown_concrete"},
    {702, "green_concrete"},
    {703, "red_concrete"},
    {704, "black_concrete"},
    {705, "white_concrete_stairs"},
    {706, "orange_concrete_stairs"},
    {707, "magenta_concrete_stairs"},
    {708, "light_blue_concrete_stairs"},
    {709, "yellow_concrete_stairs"},
    {710, "lime_concrete_stairs"},
    {711, "pink_concrete_stairs"},
    {712, "gray_concrete_stairs"},
    {713, "light_gray_concrete_stairs"},
    {714, "cyan_concrete_stairs"},
    {715, "purple_concrete_stairs"},
    {716, "blue_concrete_stairs"},
    {717, "brown_concrete_stairs"},
    {718, "green_concrete_stairs"},
    {719, "red_concrete_stairs"},
    {720, "black_concrete_stairs"},
    {721, "white_concrete_slab"},
    {722, "orange_concrete_slab"},
    {723, "magenta_concrete_slab"},
    {724, "light_blue_concrete_slab"},
    {725, "yellow_concrete_slab"},
    {726, "lime_concrete_slab"},
    {727, "pink_concrete_slab"},
    {728, "gray_concrete_slab"},
    {729, "light_gray_concrete_slab"},
    {730, "cyan_concrete_slab"},
    {731, "purple_concrete_slab"},
    {732, "blue_concrete_slab"},
    {733, "brown_concrete_slab"},
    {734, "green_concrete_slab"},
    {735, "red_concrete_slab"},
    {736, "black_concrete_slab"},
    {737, "white_concrete_powder"},
    {738, "orange_concrete_powder"},
    {739, "magenta_concrete_powder"},
    {740, "light_blue_concrete_powder"},
    {741, "yellow_concrete_powder"},
    {742, "lime_concrete_powder"},
    {743, "pink_concrete_powder"},
    {744, "gray_concrete_powder"},
    {745, "light_gray_concrete_powder"},
    {746, "cyan_concrete_powder"},
    {747, "purple_concrete_powder"},
    {748, "blue_concrete_powder"},
    {749, "brown_concrete_powder"},
    {750, "green_concrete_powder"},
    {751, "red_concrete_powder"},
    {752, "black_concrete_powder"},
    {753, "turtle_egg"},
    {754, "sniffer_egg"},
    {755, "dried_ghast"},
    {756, "dead_tube_coral_block"},
    {757, "dead_brain_coral_block"},
    {758, "dead_bubble_coral_block"},
    {759, "dead_fire_coral_block"},
    {760, "dead_horn_coral_block"},
    {761, "tube_coral_block"},
    {762, "brain_coral_block"},
    {763, "bubble_coral_block"},
    {764, "fire_coral_block"},
    {765, "horn_coral_block"},
    {766, "tube_coral"},
    {767, "brain_coral"},
    {768, "bubble_coral"},
    {769, "fire_coral"},
    {770, "horn_coral"},
    {771, "dead_brain_coral"},
    {772, "dead_bubble_coral"},
    {773, "dead_fire_coral"},
    {774, "dead_horn_coral"},
    {775, "dead_tube_coral"},
    {776, "tube_coral_fan"},
    {777, "brain_coral_fan"},
    {778, "bubble_coral_fan"},
    {779, "fire_coral_fan"},
    {780, "horn_coral_fan"},
    {781, "dead_tube_coral_fan"},
    {782, "dead_brain_coral_fan"},
    {783, "dead_bubble_coral_fan"},
    {784, "dead_fire_coral_fan"},
    {785, "dead_horn_coral_fan"},
    {786, "blue_ice"},
    {787, "conduit"},
    {788, "polished_granite_stairs"},
    {789, "smooth_red_sandstone_stairs"},
    {790, "mossy_stone_brick_stairs"},
    {791, "polished_diorite_stairs"},
    {792, "mossy_cobblestone_stairs"},
    {793, "end_stone_brick_stairs"},
    {794, "stone_stairs"},
    {795, "smooth_sandstone_stairs"},
    {796, "smooth_quartz_stairs"},
    {797, "granite_stairs"},
    {798, "andesite_stairs"},
    {799, "red_nether_brick_stairs"},
    {800, "polished_andesite_stairs"},
    {801, "diorite_stairs"},
    {802, "cobbled_deepslate_stairs"},
    {803, "polished_deepslate_stairs"},
    {804, "deepslate_brick_stairs"},
    {805, "deepslate_tile_stairs"},
    {806, "polished_granite_slab"},
    {807, "smooth_red_sandstone_slab"},
    {808, "mossy_stone_brick_slab"},
    {809, "polished_diorite_slab"},
    {810, "mossy_cobblestone_slab"},
    {811, "end_stone_brick_slab"},
    {812, "smooth_sandstone_slab"},
    {813, "smooth_quartz_slab"},
    {814, "granite_slab"},
    {815, "andesite_slab"},
    {816, "red_nether_brick_slab"},
    {817, "polished_andesite_slab"},
    {818, "diorite_slab"},
    {819, "cobbled_deepslate_slab"},
    {820, "polished_deepslate_slab"},
    {821, "deepslate_brick_slab"},
    {822, "deepslate_tile_slab"},
    {823, "scaffolding"},
    {824, "redstone"},
    {825, "redstone_torch"},
    {826, "redstone_block"},
    {827, "repeater"},
    {828, "comparator"},
    {829, "piston"},
    {830, "sticky_piston"},
    {831, "slime_block"},
    {832, "honey_block"},
    {833, "observer"},
    {834, "hopper"},
    {835, "dispenser"},
    {836, "dropper"},
    {837, "lectern"},
    {838, "target"},
    {839, "lever"},
    {840, "lightning_rod"},
    {841, "exposed_lightning_rod"},
    {842, "weathered_lightning_rod"},
    {843, "oxidized_lightning_rod"},
    {844, "waxed_lightning_rod"},
    {845, "waxed_exposed_lightning_rod"},
    {846, "waxed_weathered_lightning_rod"},
    {847, "waxed_oxidized_lightning_rod"},
    {848, "daylight_detector"},
    {849, "sculk_sensor"},
    {850, "calibrated_sculk_sensor"},
    {851, "tripwire_hook"},
    {852, "trapped_chest"},
    {853, "tnt"},
    {854, "redstone_lamp"},
    {855, "note_block"},
    {856, "stone_button"},
    {857, "polished_blackstone_button"},
    {858, "oak_button"},
    {859, "spruce_button"},
    {860, "birch_button"},
    {861, "jungle_button"},
    {862, "acacia_button"},
    {863, "cherry_button"},
    {864, "dark_oak_button"},
    {865, "pale_oak_button"},
    {866, "mangrove_button"},
    {867, "poplar_button"},
    {868, "bamboo_button"},
    {869, "crimson_button"},
    {870, "warped_button"},
    {871, "stone_pressure_plate"},
    {872, "polished_blackstone_pressure_plate"},
    {873, "light_weighted_pressure_plate"},
    {874, "heavy_weighted_pressure_plate"},
    {875, "oak_pressure_plate"},
    {876, "spruce_pressure_plate"},
    {877, "birch_pressure_plate"},
    {878, "jungle_pressure_plate"},
    {879, "acacia_pressure_plate"},
    {880, "cherry_pressure_plate"},
    {881, "dark_oak_pressure_plate"},
    {882, "pale_oak_pressure_plate"},
    {883, "mangrove_pressure_plate"},
    {884, "poplar_pressure_plate"},
    {885, "bamboo_pressure_plate"},
    {886, "crimson_pressure_plate"},
    {887, "warped_pressure_plate"},
    {888, "iron_door"},
    {889, "oak_door"},
    {890, "spruce_door"},
    {891, "birch_door"},
    {892, "jungle_door"},
    {893, "acacia_door"},
    {894, "cherry_door"},
    {895, "dark_oak_door"},
    {896, "pale_oak_door"},
    {897, "mangrove_door"},
    {898, "poplar_door"},
    {899, "bamboo_door"},
    {900, "crimson_door"},
    {901, "warped_door"},
    {902, "copper_door"},
    {903, "exposed_copper_door"},
    {904, "weathered_copper_door"},
    {905, "oxidized_copper_door"},
    {906, "waxed_copper_door"},
    {907, "waxed_exposed_copper_door"},
    {908, "waxed_weathered_copper_door"},
    {909, "waxed_oxidized_copper_door"},
    {910, "iron_trapdoor"},
    {911, "oak_trapdoor"},
    {912, "spruce_trapdoor"},
    {913, "birch_trapdoor"},
    {914, "jungle_trapdoor"},
    {915, "acacia_trapdoor"},
    {916, "cherry_trapdoor"},
    {917, "dark_oak_trapdoor"},
    {918, "pale_oak_trapdoor"},
    {919, "mangrove_trapdoor"},
    {920, "poplar_trapdoor"},
    {921, "bamboo_trapdoor"},
    {922, "crimson_trapdoor"},
    {923, "warped_trapdoor"},
    {924, "copper_trapdoor"},
    {925, "exposed_copper_trapdoor"},
    {926, "weathered_copper_trapdoor"},
    {927, "oxidized_copper_trapdoor"},
    {928, "waxed_copper_trapdoor"},
    {929, "waxed_exposed_copper_trapdoor"},
    {930, "waxed_weathered_copper_trapdoor"},
    {931, "waxed_oxidized_copper_trapdoor"},
    {932, "oak_fence_gate"},
    {933, "spruce_fence_gate"},
    {934, "birch_fence_gate"},
    {935, "jungle_fence_gate"},
    {936, "acacia_fence_gate"},
    {937, "cherry_fence_gate"},
    {938, "dark_oak_fence_gate"},
    {939, "pale_oak_fence_gate"},
    {940, "mangrove_fence_gate"},
    {941, "poplar_fence_gate"},
    {942, "bamboo_fence_gate"},
    {943, "crimson_fence_gate"},
    {944, "warped_fence_gate"},
    {945, "powered_rail"},
    {946, "detector_rail"},
    {947, "rail"},
    {948, "activator_rail"},
    {949, "saddle"},
    {950, "white_harness"},
    {951, "orange_harness"},
    {952, "magenta_harness"},
    {953, "light_blue_harness"},
    {954, "yellow_harness"},
    {955, "lime_harness"},
    {956, "pink_harness"},
    {957, "gray_harness"},
    {958, "light_gray_harness"},
    {959, "cyan_harness"},
    {960, "purple_harness"},
    {961, "blue_harness"},
    {962, "brown_harness"},
    {963, "green_harness"},
    {964, "red_harness"},
    {965, "black_harness"},
    {966, "minecart"},
    {967, "chest_minecart"},
    {968, "furnace_minecart"},
    {969, "tnt_minecart"},
    {970, "hopper_minecart"},
    {971, "carrot_on_a_stick"},
    {972, "warped_fungus_on_a_stick"},
    {973, "phantom_membrane"},
    {974, "elytra"},
    {975, "oak_boat"},
    {976, "oak_chest_boat"},
    {977, "spruce_boat"},
    {978, "spruce_chest_boat"},
    {979, "birch_boat"},
    {980, "birch_chest_boat"},
    {981, "jungle_boat"},
    {982, "jungle_chest_boat"},
    {983, "acacia_boat"},
    {984, "acacia_chest_boat"},
    {985, "cherry_boat"},
    {986, "cherry_chest_boat"},
    {987, "dark_oak_boat"},
    {988, "dark_oak_chest_boat"},
    {989, "pale_oak_boat"},
    {990, "pale_oak_chest_boat"},
    {991, "mangrove_boat"},
    {992, "mangrove_chest_boat"},
    {993, "poplar_boat"},
    {994, "poplar_chest_boat"},
    {995, "bamboo_raft"},
    {996, "bamboo_chest_raft"},
    {997, "structure_block"},
    {998, "jigsaw"},
    {999, "test_block"},
    {1000, "test_instance_block"},
    {1001, "turtle_helmet"},
    {1002, "turtle_scute"},
    {1003, "armadillo_scute"},
    {1004, "wolf_armor"},
    {1005, "flint_and_steel"},
    {1006, "bowl"},
    {1007, "apple"},
    {1008, "bow"},
    {1009, "arrow"},
    {1010, "coal"},
    {1011, "charcoal"},
    {1012, "diamond"},
    {1013, "emerald"},
    {1014, "lapis_lazuli"},
    {1015, "quartz"},
    {1016, "amethyst_shard"},
    {1017, "raw_iron"},
    {1018, "iron_ingot"},
    {1019, "raw_copper"},
    {1020, "copper_ingot"},
    {1021, "raw_gold"},
    {1022, "gold_ingot"},
    {1023, "netherite_ingot"},
    {1024, "netherite_scrap"},
    {1025, "wooden_sword"},
    {1026, "wooden_shovel"},
    {1027, "wooden_pickaxe"},
    {1028, "wooden_axe"},
    {1029, "wooden_hoe"},
    {1030, "copper_sword"},
    {1031, "copper_shovel"},
    {1032, "copper_pickaxe"},
    {1033, "copper_axe"},
    {1034, "copper_hoe"},
    {1035, "stone_sword"},
    {1036, "stone_shovel"},
    {1037, "stone_pickaxe"},
    {1038, "stone_axe"},
    {1039, "stone_hoe"},
    {1040, "golden_sword"},
    {1041, "golden_shovel"},
    {1042, "golden_pickaxe"},
    {1043, "golden_axe"},
    {1044, "golden_hoe"},
    {1045, "iron_sword"},
    {1046, "iron_shovel"},
    {1047, "iron_pickaxe"},
    {1048, "iron_axe"},
    {1049, "iron_hoe"},
    {1050, "diamond_sword"},
    {1051, "diamond_shovel"},
    {1052, "diamond_pickaxe"},
    {1053, "diamond_axe"},
    {1054, "diamond_hoe"},
    {1055, "netherite_sword"},
    {1056, "netherite_shovel"},
    {1057, "netherite_pickaxe"},
    {1058, "netherite_axe"},
    {1059, "netherite_hoe"},
    {1060, "stick"},
    {1061, "mushroom_stew"},
    {1062, "string"},
    {1063, "feather"},
    {1064, "gunpowder"},
    {1065, "wheat_seeds"},
    {1066, "wheat"},
    {1067, "bread"},
    {1068, "leather_helmet"},
    {1069, "leather_chestplate"},
    {1070, "leather_leggings"},
    {1071, "leather_boots"},
    {1072, "copper_helmet"},
    {1073, "copper_chestplate"},
    {1074, "copper_leggings"},
    {1075, "copper_boots"},
    {1076, "chainmail_helmet"},
    {1077, "chainmail_chestplate"},
    {1078, "chainmail_leggings"},
    {1079, "chainmail_boots"},
    {1080, "iron_helmet"},
    {1081, "iron_chestplate"},
    {1082, "iron_leggings"},
    {1083, "iron_boots"},
    {1084, "diamond_helmet"},
    {1085, "diamond_chestplate"},
    {1086, "diamond_leggings"},
    {1087, "diamond_boots"},
    {1088, "golden_helmet"},
    {1089, "golden_chestplate"},
    {1090, "golden_leggings"},
    {1091, "golden_boots"},
    {1092, "netherite_helmet"},
    {1093, "netherite_chestplate"},
    {1094, "netherite_leggings"},
    {1095, "netherite_boots"},
    {1096, "flint"},
    {1097, "porkchop"},
    {1098, "cooked_porkchop"},
    {1099, "painting"},
    {1100, "golden_apple"},
    {1101, "enchanted_golden_apple"},
    {1102, "oak_sign"},
    {1103, "spruce_sign"},
    {1104, "birch_sign"},
    {1105, "jungle_sign"},
    {1106, "acacia_sign"},
    {1107, "cherry_sign"},
    {1108, "dark_oak_sign"},
    {1109, "pale_oak_sign"},
    {1110, "mangrove_sign"},
    {1111, "poplar_sign"},
    {1112, "bamboo_sign"},
    {1113, "crimson_sign"},
    {1114, "warped_sign"},
    {1115, "oak_hanging_sign"},
    {1116, "spruce_hanging_sign"},
    {1117, "birch_hanging_sign"},
    {1118, "jungle_hanging_sign"},
    {1119, "acacia_hanging_sign"},
    {1120, "cherry_hanging_sign"},
    {1121, "dark_oak_hanging_sign"},
    {1122, "pale_oak_hanging_sign"},
    {1123, "mangrove_hanging_sign"},
    {1124, "poplar_hanging_sign"},
    {1125, "bamboo_hanging_sign"},
    {1126, "crimson_hanging_sign"},
    {1127, "warped_hanging_sign"},
    {1128, "bucket"},
    {1129, "water_bucket"},
    {1130, "lava_bucket"},
    {1131, "powder_snow_bucket"},
    {1132, "snowball"},
    {1133, "leather"},
    {1134, "milk_bucket"},
    {1135, "pufferfish_bucket"},
    {1136, "salmon_bucket"},
    {1137, "cod_bucket"},
    {1138, "tropical_fish_bucket"},
    {1139, "axolotl_bucket"},
    {1140, "sulfur_cube_bucket"},
    {1141, "tadpole_bucket"},
    {1142, "brick"},
    {1143, "clay_ball"},
    {1144, "dried_kelp_block"},
    {1145, "paper"},
    {1146, "book"},
    {1147, "slime_ball"},
    {1148, "egg"},
    {1149, "blue_egg"},
    {1150, "brown_egg"},
    {1151, "compass"},
    {1152, "recovery_compass"},
    {1153, "bundle"},
    {1154, "white_bundle"},
    {1155, "orange_bundle"},
    {1156, "magenta_bundle"},
    {1157, "light_blue_bundle"},
    {1158, "yellow_bundle"},
    {1159, "lime_bundle"},
    {1160, "pink_bundle"},
    {1161, "gray_bundle"},
    {1162, "light_gray_bundle"},
    {1163, "cyan_bundle"},
    {1164, "purple_bundle"},
    {1165, "blue_bundle"},
    {1166, "brown_bundle"},
    {1167, "green_bundle"},
    {1168, "red_bundle"},
    {1169, "black_bundle"},
    {1170, "white_cushion"},
    {1171, "orange_cushion"},
    {1172, "magenta_cushion"},
    {1173, "light_blue_cushion"},
    {1174, "yellow_cushion"},
    {1175, "lime_cushion"},
    {1176, "pink_cushion"},
    {1177, "gray_cushion"},
    {1178, "light_gray_cushion"},
    {1179, "cyan_cushion"},
    {1180, "purple_cushion"},
    {1181, "blue_cushion"},
    {1182, "brown_cushion"},
    {1183, "green_cushion"},
    {1184, "red_cushion"},
    {1185, "black_cushion"},
    {1186, "fishing_rod"},
    {1187, "clock"},
    {1188, "spyglass"},
    {1189, "glowstone_dust"},
    {1190, "cod"},
    {1191, "salmon"},
    {1192, "tropical_fish"},
    {1193, "pufferfish"},
    {1194, "cooked_cod"},
    {1195, "cooked_salmon"},
    {1196, "ink_sac"},
    {1197, "glow_ink_sac"},
    {1198, "cocoa_beans"},
    {1199, "white_dye"},
    {1200, "orange_dye"},
    {1201, "magenta_dye"},
    {1202, "light_blue_dye"},
    {1203, "yellow_dye"},
    {1204, "lime_dye"},
    {1205, "pink_dye"},
    {1206, "gray_dye"},
    {1207, "light_gray_dye"},
    {1208, "cyan_dye"},
    {1209, "purple_dye"},
    {1210, "blue_dye"},
    {1211, "brown_dye"},
    {1212, "green_dye"},
    {1213, "red_dye"},
    {1214, "black_dye"},
    {1215, "bone_meal"},
    {1216, "bone"},
    {1217, "sugar"},
    {1218, "cake"},
    {1219, "white_bed"},
    {1220, "orange_bed"},
    {1221, "magenta_bed"},
    {1222, "light_blue_bed"},
    {1223, "yellow_bed"},
    {1224, "lime_bed"},
    {1225, "pink_bed"},
    {1226, "gray_bed"},
    {1227, "light_gray_bed"},
    {1228, "cyan_bed"},
    {1229, "purple_bed"},
    {1230, "blue_bed"},
    {1231, "brown_bed"},
    {1232, "green_bed"},
    {1233, "red_bed"},
    {1234, "black_bed"},
    {1235, "straw_bed"},
    {1236, "cookie"},
    {1237, "crafter"},
    {1238, "filled_map"},
    {1239, "ocean_monument_map"},
    {1240, "woodland_mansion_map"},
    {1241, "buried_trial_chambers_map"},
    {1242, "jungle_pyramid_map"},
    {1243, "swamp_hut_map"},
    {1244, "desert_village_map"},
    {1245, "plains_village_map"},
    {1246, "savanna_village_map"},
    {1247, "snowy_village_map"},
    {1248, "taiga_village_map"},
    {1249, "buried_treasure_map"},
    {1250, "buried_ancient_city_map"},
    {1251, "buried_mineshaft_map"},
    {1252, "desert_pyramid_map"},
    {1253, "abandoned_camp_map"},
    {1254, "warm_ocean_ruins_map"},
    {1255, "shears"},
    {1256, "melon_slice"},
    {1257, "dried_kelp"},
    {1258, "pumpkin_seeds"},
    {1259, "melon_seeds"},
    {1260, "beef"},
    {1261, "cooked_beef"},
    {1262, "chicken"},
    {1263, "cooked_chicken"},
    {1264, "rotten_flesh"},
    {1265, "ender_pearl"},
    {1266, "blaze_rod"},
    {1267, "ghast_tear"},
    {1268, "gold_nugget"},
    {1269, "nether_wart"},
    {1270, "glass_bottle"},
    {1271, "potion"},
    {1272, "spider_eye"},
    {1273, "fermented_spider_eye"},
    {1274, "blaze_powder"},
    {1275, "magma_cream"},
    {1276, "brewing_stand"},
    {1277, "cauldron"},
    {1278, "ender_eye"},
    {1279, "glistering_melon_slice"},
    {1280, "chicken_spawn_egg"},
    {1281, "cow_spawn_egg"},
    {1282, "pig_spawn_egg"},
    {1283, "sheep_spawn_egg"},
    {1284, "camel_spawn_egg"},
    {1285, "donkey_spawn_egg"},
    {1286, "horse_spawn_egg"},
    {1287, "mule_spawn_egg"},
    {1288, "cat_spawn_egg"},
    {1289, "parrot_spawn_egg"},
    {1290, "wolf_spawn_egg"},
    {1291, "armadillo_spawn_egg"},
    {1292, "bat_spawn_egg"},
    {1293, "bee_spawn_egg"},
    {1294, "fox_spawn_egg"},
    {1295, "goat_spawn_egg"},
    {1296, "llama_spawn_egg"},
    {1297, "ocelot_spawn_egg"},
    {1298, "panda_spawn_egg"},
    {1299, "polar_bear_spawn_egg"},
    {1300, "rabbit_spawn_egg"},
    {1301, "axolotl_spawn_egg"},
    {1302, "cod_spawn_egg"},
    {1303, "dolphin_spawn_egg"},
    {1304, "frog_spawn_egg"},
    {1305, "glow_squid_spawn_egg"},
    {1306, "nautilus_spawn_egg"},
    {1307, "pufferfish_spawn_egg"},
    {1308, "salmon_spawn_egg"},
    {1309, "squid_spawn_egg"},
    {1310, "tadpole_spawn_egg"},
    {1311, "tropical_fish_spawn_egg"},
    {1312, "turtle_spawn_egg"},
    {1313, "allay_spawn_egg"},
    {1314, "mooshroom_spawn_egg"},
    {1315, "sniffer_spawn_egg"},
    {1316, "sulfur_cube_spawn_egg"},
    {1317, "copper_golem_spawn_egg"},
    {1318, "iron_golem_spawn_egg"},
    {1319, "snow_golem_spawn_egg"},
    {1320, "trader_llama_spawn_egg"},
    {1321, "villager_spawn_egg"},
    {1322, "wandering_trader_spawn_egg"},
    {1323, "bogged_spawn_egg"},
    {1324, "camel_husk_spawn_egg"},
    {1325, "drowned_spawn_egg"},
    {1326, "husk_spawn_egg"},
    {1327, "parched_spawn_egg"},
    {1328, "skeleton_spawn_egg"},
    {1329, "skeleton_horse_spawn_egg"},
    {1330, "stray_spawn_egg"},
    {1331, "wither_spawn_egg"},
    {1332, "wither_skeleton_spawn_egg"},
    {1333, "zombie_spawn_egg"},
    {1334, "zombie_horse_spawn_egg"},
    {1335, "zombie_nautilus_spawn_egg"},
    {1336, "zombie_villager_spawn_egg"},
    {1337, "cave_spider_spawn_egg"},
    {1338, "spider_spawn_egg"},
    {1339, "breeze_spawn_egg"},
    {1340, "creaking_spawn_egg"},
    {1341, "creeper_spawn_egg"},
    {1342, "elder_guardian_spawn_egg"},
    {1343, "guardian_spawn_egg"},
    {1344, "phantom_spawn_egg"},
    {1345, "silverfish_spawn_egg"},
    {1346, "slime_spawn_egg"},
    {1347, "warden_spawn_egg"},
    {1348, "witch_spawn_egg"},
    {1349, "evoker_spawn_egg"},
    {1350, "pillager_spawn_egg"},
    {1351, "ravager_spawn_egg"},
    {1352, "vindicator_spawn_egg"},
    {1353, "vex_spawn_egg"},
    {1354, "blaze_spawn_egg"},
    {1355, "ghast_spawn_egg"},
    {1356, "happy_ghast_spawn_egg"},
    {1357, "hoglin_spawn_egg"},
    {1358, "magma_cube_spawn_egg"},
    {1359, "piglin_spawn_egg"},
    {1360, "piglin_brute_spawn_egg"},
    {1361, "strider_spawn_egg"},
    {1362, "zoglin_spawn_egg"},
    {1363, "zombified_piglin_spawn_egg"},
    {1364, "ender_dragon_spawn_egg"},
    {1365, "enderman_spawn_egg"},
    {1366, "endermite_spawn_egg"},
    {1367, "shulker_spawn_egg"},
    {1368, "experience_bottle"},
    {1369, "fire_charge"},
    {1370, "wind_charge"},
    {1371, "writable_book"},
    {1372, "written_book"},
    {1373, "breeze_rod"},
    {1374, "mace"},
    {1375, "item_frame"},
    {1376, "glow_item_frame"},
    {1377, "flower_pot"},
    {1378, "carrot"},
    {1379, "potato"},
    {1380, "baked_potato"},
    {1381, "poisonous_potato"},
    {1382, "map"},
    {1383, "golden_carrot"},
    {1384, "skeleton_skull"},
    {1385, "wither_skeleton_skull"},
    {1386, "player_head"},
    {1387, "zombie_head"},
    {1388, "creeper_head"},
    {1389, "dragon_head"},
    {1390, "piglin_head"},
    {1391, "nether_star"},
    {1392, "pumpkin_pie"},
    {1393, "firework_rocket"},
    {1394, "firework_star"},
    {1395, "enchanted_book"},
    {1396, "nether_brick"},
    {1397, "resin_brick"},
    {1398, "prismarine_shard"},
    {1399, "prismarine_crystals"},
    {1400, "rabbit"},
    {1401, "cooked_rabbit"},
    {1402, "rabbit_stew"},
    {1403, "rabbit_foot"},
    {1404, "rabbit_hide"},
    {1405, "armor_stand"},
    {1406, "copper_horse_armor"},
    {1407, "iron_horse_armor"},
    {1408, "golden_horse_armor"},
    {1409, "diamond_horse_armor"},
    {1410, "netherite_horse_armor"},
    {1411, "leather_horse_armor"},
    {1412, "lead"},
    {1413, "name_tag"},
    {1414, "command_block_minecart"},
    {1415, "mutton"},
    {1416, "cooked_mutton"},
    {1417, "white_banner"},
    {1418, "orange_banner"},
    {1419, "magenta_banner"},
    {1420, "light_blue_banner"},
    {1421, "yellow_banner"},
    {1422, "lime_banner"},
    {1423, "pink_banner"},
    {1424, "gray_banner"},
    {1425, "light_gray_banner"},
    {1426, "cyan_banner"},
    {1427, "purple_banner"},
    {1428, "blue_banner"},
    {1429, "brown_banner"},
    {1430, "green_banner"},
    {1431, "red_banner"},
    {1432, "black_banner"},
    {1433, "end_crystal"},
    {1434, "chorus_fruit"},
    {1435, "popped_chorus_fruit"},
    {1436, "torchflower_seeds"},
    {1437, "pitcher_pod"},
    {1438, "beetroot"},
    {1439, "beetroot_seeds"},
    {1440, "beetroot_soup"},
    {1441, "dragon_breath"},
    {1442, "splash_potion"},
    {1443, "spectral_arrow"},
    {1444, "tipped_arrow"},
    {1445, "lingering_potion"},
    {1446, "shield"},
    {1447, "wooden_spear"},
    {1448, "stone_spear"},
    {1449, "copper_spear"},
    {1450, "iron_spear"},
    {1451, "golden_spear"},
    {1452, "diamond_spear"},
    {1453, "netherite_spear"},
    {1454, "totem_of_undying"},
    {1455, "shulker_shell"},
    {1456, "iron_nugget"},
    {1457, "copper_nugget"},
    {1458, "knowledge_book"},
    {1459, "debug_stick"},
    {1460, "music_disc_13"},
    {1461, "music_disc_cat"},
    {1462, "music_disc_blocks"},
    {1463, "music_disc_bounce"},
    {1464, "music_disc_chirp"},
    {1465, "music_disc_creator"},
    {1466, "music_disc_creator_music_box"},
    {1467, "music_disc_far"},
    {1468, "music_disc_lava_chicken"},
    {1469, "music_disc_mall"},
    {1470, "music_disc_mellohi"},
    {1471, "music_disc_stal"},
    {1472, "music_disc_strad"},
    {1473, "music_disc_ward"},
    {1474, "music_disc_11"},
    {1475, "music_disc_wait"},
    {1476, "music_disc_otherside"},
    {1477, "music_disc_relic"},
    {1478, "music_disc_5"},
    {1479, "music_disc_pigstep"},
    {1480, "music_disc_precipice"},
    {1481, "music_disc_tears"},
    {1482, "disc_fragment_5"},
    {1483, "trident"},
    {1484, "nautilus_shell"},
    {1485, "iron_nautilus_armor"},
    {1486, "golden_nautilus_armor"},
    {1487, "diamond_nautilus_armor"},
    {1488, "netherite_nautilus_armor"},
    {1489, "copper_nautilus_armor"},
    {1490, "heart_of_the_sea"},
    {1491, "crossbow"},
    {1492, "suspicious_stew"},
    {1493, "loom"},
    {1494, "flower_banner_pattern"},
    {1495, "creeper_banner_pattern"},
    {1496, "skull_banner_pattern"},
    {1497, "mojang_banner_pattern"},
    {1498, "globe_banner_pattern"},
    {1499, "piglin_banner_pattern"},
    {1500, "flow_banner_pattern"},
    {1501, "guster_banner_pattern"},
    {1502, "field_masoned_banner_pattern"},
    {1503, "bordure_indented_banner_pattern"},
    {1504, "goat_horn"},
    {1505, "composter"},
    {1506, "barrel"},
    {1507, "smoker"},
    {1508, "blast_furnace"},
    {1509, "cartography_table"},
    {1510, "fletching_table"},
    {1511, "grindstone"},
    {1512, "smithing_table"},
    {1513, "stonecutter"},
    {1514, "bell"},
    {1515, "lantern"},
    {1516, "soul_lantern"},
    {1517, "copper_lantern"},
    {1518, "exposed_copper_lantern"},
    {1519, "weathered_copper_lantern"},
    {1520, "oxidized_copper_lantern"},
    {1521, "waxed_copper_lantern"},
    {1522, "waxed_exposed_copper_lantern"},
    {1523, "waxed_weathered_copper_lantern"},
    {1524, "waxed_oxidized_copper_lantern"},
    {1525, "sweet_berries"},
    {1526, "glow_berries"},
    {1527, "campfire"},
    {1528, "soul_campfire"},
    {1529, "shroomlight"},
    {1530, "honeycomb"},
    {1531, "bee_nest"},
    {1532, "beehive"},
    {1533, "honey_bottle"},
    {1534, "honeycomb_block"},
    {1535, "lodestone"},
    {1536, "crying_obsidian"},
    {1537, "blackstone"},
    {1538, "blackstone_slab"},
    {1539, "blackstone_stairs"},
    {1540, "gilded_blackstone"},
    {1541, "polished_blackstone"},
    {1542, "polished_blackstone_slab"},
    {1543, "polished_blackstone_stairs"},
    {1544, "chiseled_polished_blackstone"},
    {1545, "polished_blackstone_bricks"},
    {1546, "polished_blackstone_brick_slab"},
    {1547, "polished_blackstone_brick_stairs"},
    {1548, "cracked_polished_blackstone_bricks"},
    {1549, "respawn_anchor"},
    {1550, "candle"},
    {1551, "white_candle"},
    {1552, "orange_candle"},
    {1553, "magenta_candle"},
    {1554, "light_blue_candle"},
    {1555, "yellow_candle"},
    {1556, "lime_candle"},
    {1557, "pink_candle"},
    {1558, "gray_candle"},
    {1559, "light_gray_candle"},
    {1560, "cyan_candle"},
    {1561, "purple_candle"},
    {1562, "blue_candle"},
    {1563, "brown_candle"},
    {1564, "green_candle"},
    {1565, "red_candle"},
    {1566, "black_candle"},
    {1567, "small_amethyst_bud"},
    {1568, "medium_amethyst_bud"},
    {1569, "large_amethyst_bud"},
    {1570, "amethyst_cluster"},
    {1571, "pointed_dripstone"},
    {1572, "sulfur_spike"},
    {1573, "ochre_froglight"},
    {1574, "verdant_froglight"},
    {1575, "pearlescent_froglight"},
    {1576, "frogspawn"},
    {1577, "echo_shard"},
    {1578, "brush"},
    {1579, "netherite_upgrade_smithing_template"},
    {1580, "sentry_armor_trim_smithing_template"},
    {1581, "dune_armor_trim_smithing_template"},
    {1582, "coast_armor_trim_smithing_template"},
    {1583, "wild_armor_trim_smithing_template"},
    {1584, "ward_armor_trim_smithing_template"},
    {1585, "eye_armor_trim_smithing_template"},
    {1586, "vex_armor_trim_smithing_template"},
    {1587, "tide_armor_trim_smithing_template"},
    {1588, "snout_armor_trim_smithing_template"},
    {1589, "rib_armor_trim_smithing_template"},
    {1590, "spire_armor_trim_smithing_template"},
    {1591, "wayfinder_armor_trim_smithing_template"},
    {1592, "shaper_armor_trim_smithing_template"},
    {1593, "silence_armor_trim_smithing_template"},
    {1594, "raiser_armor_trim_smithing_template"},
    {1595, "host_armor_trim_smithing_template"},
    {1596, "flow_armor_trim_smithing_template"},
    {1597, "bolt_armor_trim_smithing_template"},
    {1598, "angler_pottery_sherd"},
    {1599, "archer_pottery_sherd"},
    {1600, "arms_up_pottery_sherd"},
    {1601, "blade_pottery_sherd"},
    {1602, "brewer_pottery_sherd"},
    {1603, "burn_pottery_sherd"},
    {1604, "danger_pottery_sherd"},
    {1605, "explorer_pottery_sherd"},
    {1606, "flow_pottery_sherd"},
    {1607, "friend_pottery_sherd"},
    {1608, "guster_pottery_sherd"},
    {1609, "heart_pottery_sherd"},
    {1610, "heartbreak_pottery_sherd"},
    {1611, "howl_pottery_sherd"},
    {1612, "miner_pottery_sherd"},
    {1613, "mourner_pottery_sherd"},
    {1614, "plenty_pottery_sherd"},
    {1615, "prize_pottery_sherd"},
    {1616, "scrape_pottery_sherd"},
    {1617, "sheaf_pottery_sherd"},
    {1618, "shelter_pottery_sherd"},
    {1619, "skull_pottery_sherd"},
    {1620, "snort_pottery_sherd"},
    {1621, "copper_grate"},
    {1622, "exposed_copper_grate"},
    {1623, "weathered_copper_grate"},
    {1624, "oxidized_copper_grate"},
    {1625, "waxed_copper_grate"},
    {1626, "waxed_exposed_copper_grate"},
    {1627, "waxed_weathered_copper_grate"},
    {1628, "waxed_oxidized_copper_grate"},
    {1629, "copper_bulb"},
    {1630, "exposed_copper_bulb"},
    {1631, "weathered_copper_bulb"},
    {1632, "oxidized_copper_bulb"},
    {1633, "waxed_copper_bulb"},
    {1634, "waxed_exposed_copper_bulb"},
    {1635, "waxed_weathered_copper_bulb"},
    {1636, "waxed_oxidized_copper_bulb"},
    {1637, "copper_chest"},
    {1638, "exposed_copper_chest"},
    {1639, "weathered_copper_chest"},
    {1640, "oxidized_copper_chest"},
    {1641, "waxed_copper_chest"},
    {1642, "waxed_exposed_copper_chest"},
    {1643, "waxed_weathered_copper_chest"},
    {1644, "waxed_oxidized_copper_chest"},
    {1645, "copper_golem_statue"},
    {1646, "exposed_copper_golem_statue"},
    {1647, "weathered_copper_golem_statue"},
    {1648, "oxidized_copper_golem_statue"},
    {1649, "waxed_copper_golem_statue"},
    {1650, "waxed_exposed_copper_golem_statue"},
    {1651, "waxed_weathered_copper_golem_statue"},
    {1652, "waxed_oxidized_copper_golem_statue"},
    {1653, "trial_spawner"},
    {1654, "trial_key"},
    {1655, "ominous_trial_key"},
    {1656, "vault"},
    {1657, "ominous_bottle"},
}};

constexpr std::array<std::pair<std::int32_t, std::string_view>, 161> kEntityTypeIdsTable = {{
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
    {57, "furnace_minecart"},
    {58, "ghast"},
    {59, "happy_ghast"},
    {60, "giant"},
    {61, "glow_item_frame"},
    {62, "glow_squid"},
    {63, "goat"},
    {64, "guardian"},
    {65, "hoglin"},
    {66, "hopper_minecart"},
    {67, "horse"},
    {68, "husk"},
    {69, "illusioner"},
    {70, "interaction"},
    {71, "iron_golem"},
    {72, "item"},
    {73, "item_display"},
    {74, "item_frame"},
    {75, "jungle_boat"},
    {76, "jungle_chest_boat"},
    {77, "leash_knot"},
    {78, "lightning_bolt"},
    {79, "llama"},
    {80, "llama_spit"},
    {81, "magma_cube"},
    {82, "mangrove_boat"},
    {83, "mangrove_chest_boat"},
    {84, "mannequin"},
    {85, "marker"},
    {86, "minecart"},
    {87, "mooshroom"},
    {88, "mule"},
    {89, "nautilus"},
    {90, "oak_boat"},
    {91, "oak_chest_boat"},
    {92, "ocelot"},
    {93, "ominous_item_spawner"},
    {94, "painting"},
    {95, "pale_oak_boat"},
    {96, "pale_oak_chest_boat"},
    {97, "panda"},
    {98, "parched"},
    {99, "parrot"},
    {100, "phantom"},
    {101, "pig"},
    {102, "piglin"},
    {103, "piglin_brute"},
    {104, "pillager"},
    {105, "polar_bear"},
    {106, "poplar_boat"},
    {107, "poplar_chest_boat"},
    {108, "splash_potion"},
    {109, "lingering_potion"},
    {110, "pufferfish"},
    {111, "rabbit"},
    {112, "ravager"},
    {113, "salmon"},
    {114, "sheep"},
    {115, "shulker"},
    {116, "shulker_bullet"},
    {117, "silverfish"},
    {118, "skeleton"},
    {119, "skeleton_horse"},
    {120, "slime"},
    {121, "small_fireball"},
    {122, "sniffer"},
    {123, "snowball"},
    {124, "snow_golem"},
    {125, "spawner_minecart"},
    {126, "spectral_arrow"},
    {127, "spider"},
    {128, "spruce_boat"},
    {129, "spruce_chest_boat"},
    {130, "squid"},
    {131, "stray"},
    {132, "strider"},
    {133, "sulfur_cube"},
    {134, "tadpole"},
    {135, "text_display"},
    {136, "tnt"},
    {137, "tnt_minecart"},
    {138, "trader_llama"},
    {139, "trident"},
    {140, "tropical_fish"},
    {141, "turtle"},
    {142, "vex"},
    {143, "villager"},
    {144, "vindicator"},
    {145, "wandering_trader"},
    {146, "warden"},
    {147, "wind_charge"},
    {148, "witch"},
    {149, "wither"},
    {150, "wither_skeleton"},
    {151, "wither_skull"},
    {152, "wolf"},
    {153, "zoglin"},
    {154, "zombie"},
    {155, "zombie_horse"},
    {156, "zombie_nautilus"},
    {157, "zombie_villager"},
    {158, "zombified_piglin"},
    {159, "player"},
    {160, "fishing_bobber"},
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
    {31, "gust"},
    {32, "small_gust"},
    {33, "gust_emitter_large"},
    {34, "gust_emitter_small"},
    {35, "sonic_boom"},
    {36, "falling_dust"},
    {37, "firework"},
    {38, "fishing"},
    {39, "flame"},
    {40, "infested"},
    {41, "cherry_leaves"},
    {42, "pale_oak_leaves"},
    {43, "red_poplar_leaves"},
    {44, "orange_poplar_leaves"},
    {45, "yellow_poplar_leaves"},
    {46, "tinted_leaves"},
    {47, "sculk_soul"},
    {48, "sculk_charge"},
    {49, "sculk_charge_pop"},
    {50, "soul_fire_flame"},
    {51, "soul"},
    {52, "flash"},
    {53, "happy_villager"},
    {54, "composter"},
    {55, "heart"},
    {56, "instant_effect"},
    {57, "item"},
    {58, "vibration"},
    {59, "trail"},
    {60, "pause_mob_growth"},
    {61, "reset_mob_growth"},
    {62, "item_slime"},
    {63, "item_cobweb"},
    {64, "item_snowball"},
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

constexpr std::array<std::pair<std::int32_t, std::string_view>, 122> kDataComponentIdsTable = {{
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
    {45, "stored_enchantments"},
    {46, "dye"},
    {47, "dyed_color"},
    {48, "map_id"},
    {49, "map_decorations"},
    {50, "map_post_processing"},
    {51, "charged_projectiles"},
    {52, "bundle_contents"},
    {53, "potion_contents"},
    {54, "potion_duration_scale"},
    {55, "suspicious_stew_effects"},
    {56, "writable_book_content"},
    {57, "written_book_content"},
    {58, "trim"},
    {59, "debug_stick_state"},
    {60, "entity_data"},
    {61, "bucket_entity_data"},
    {62, "block_entity_data"},
    {63, "instrument"},
    {64, "provides_trim_material"},
    {65, "ominous_bottle_amplifier"},
    {66, "jukebox_playable"},
    {67, "provides_banner_patterns"},
    {68, "recipes"},
    {69, "lodestone_tracker"},
    {70, "firework_explosion"},
    {71, "fireworks"},
    {72, "profile"},
    {73, "note_block_sound"},
    {74, "banner_patterns"},
    {75, "base_color"},
    {76, "pot_decorations"},
    {77, "container"},
    {78, "block_state"},
    {79, "bees"},
    {80, "sulfur_cube_content"},
    {81, "lock"},
    {82, "container_loot"},
    {83, "break_sound"},
    {84, "compostable"},
    {85, "cooking_fuel"},
    {86, "brewing_fuel"},
    {87, "mob_visibility"},
    {88, "villager/variant"},
    {89, "wolf/variant"},
    {90, "wolf/sound_variant"},
    {91, "wolf/collar"},
    {92, "fox/variant"},
    {93, "salmon/size"},
    {94, "parrot/variant"},
    {95, "tropical_fish/pattern"},
    {96, "tropical_fish/base_color"},
    {97, "tropical_fish/pattern_color"},
    {98, "mooshroom/variant"},
    {99, "rabbit/variant"},
    {100, "pig/variant"},
    {101, "pig/sound_variant"},
    {102, "cow/variant"},
    {103, "cow/sound_variant"},
    {104, "chicken/variant"},
    {105, "chicken/sound_variant"},
    {106, "zombie_nautilus/variant"},
    {107, "frog/variant"},
    {108, "horse/variant"},
    {109, "painting/variant"},
    {110, "llama/variant"},
    {111, "axolotl/variant"},
    {112, "cat/variant"},
    {113, "cat/sound_variant"},
    {114, "cat/collar"},
    {115, "sheep/color"},
    {116, "shulker/color"},
    {117, "provides_pottery_pattern"},
    {118, "sign_text_front"},
    {119, "sign_text_back"},
    {120, "waxed"},
    {121, "cushion/color"},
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

constexpr std::array<std::string_view, 537> kBlockShapes = {{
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
    "1|1|0|1|0|000000|100000|000000|000000|2,0,2,30,30,30|",
    "1|0|0|0|0|000000|100000|000000|000000|14,0,14,18,12,18|",
    "0|0|0|0|0|000000|100000|000000|000000|14,0,14,18,12,18|",
    "1|0|0|0|0|000000|100000|000000|000000|10,0,12,22,12,18|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,12,22,12,18|",
    "1|0|0|0|0|000000|100000|000000|000000|10,0,12,20,12,22|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,12,20,12,22|",
    "1|0|0|0|0|000000|100000|000000|000000|10,0,10,22,12,20|",
    "0|0|0|0|0|000000|100000|000000|000000|10,0,10,22,12,20|",
    "0|1|0|1|0|000000|100000|000000|000000|2,0,2,30,16,30;14,16,14,18,28,18|",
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
     "ABABABABACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACCBCCCDCECFCGCHCIAFABCJCJCJCJCJCJCJCJC"
     "JCJCJCJCJCJCJCJACABACACACACACACACACACACACACACACACACABABCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCm"
     "CnCoCpABCqABABABABABABABACACACACACACACACACACABACACABABABABABABABABCrCsCtCuCvCwCxCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyC"
     "yCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyCyAHAHAHAHAHAHAHAHAH"
     "AHAHAHAHAHAHAHCzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6B"
     "tC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5Bv"
     "C5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC"
     "5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4"
     "BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4B"
     "wC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBu"
     "C2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC"
     "0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2"
     "C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C"
     "1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3"
     "C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C"
     "0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2"
     "C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3ABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABC7C8C9C+C/DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaDbDcDdDeDfDgDbDcDdDeDfDgDbDcDdDeDfDgDbDcDdDeDfDgDbDcDdDeDfD"
     "gDbDcDdDeDfDgDbDcDdDeDfDgDbDcDdDeDfDgDbDcDdDeDfDgC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaABABACACACACACACACACACACACACACACACACACACACACACACACACAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAA"
     "AEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAA"
     "EAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAE"
     "AEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEA"
     "EAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAEAAAAAEAE"
     "AAAEBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A"
     "6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJABABDjABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D"
     "2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABCKCLCM"
     "CNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+"
     "A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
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
     "BSBTAyAzBEBFA2A3BIBJABABABABABABABABABABABABAFDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwD"
     "xDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiE8E8E8E8E8"
     "E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8E8ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+"
     "E+E/E/FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBE9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E9E+E+E/E/"
     "FAFAFBFBFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFCFDFDFEFEFFFFFGFGFHFHFIFIFHFHFIFIFHFHFIFIB"
     "hBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYCy"
     "CyCyCyCyCyCyCyCyCyCyCyCyCyCyCyFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJFJABABFKFLFMFNFOFKFLF"
     "MFNFOABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJADACADACADACADACADACADACADACADACADACADACADACADACABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABC7C8C9C+C/DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaC7C8C9C+C/"
     "DADBDCDDDEDFDGDHDIDJDKDLDMDNDODPDQDRDSDTDUDVDWDXDYDZDaAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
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
     "BSBTAyAzBEBFA2A3BIBJAFAFAHAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAAAEAACzBuCzBuC0C1C0C1CzBuCzB"
     "uC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3ABABABAk"
     "AlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABABABABABFPFPFPFPFPFPFPFPFPFPFPFPFPFPFPFPABABABACACACACACA"
     "CACACAAAAAAAABYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "BYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYB"
     "YBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "BYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYB"
     "YBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBY"
     "BYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYBYABABABAkAlAmAnAoApAqArAsA"
     "tAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXA"
     "BABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBU"
     "BVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABABBUBVBWBXABABABABABBYBYDhDhBYB"
     "YDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBY"
     "DiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYD"
     "iDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDh"
     "DhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhD"
     "hBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDi"
     "BYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChC"
     "iCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCa"
     "CbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSC"
     "TCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCL"
     "CMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjC"
     "kClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCc"
     "CdCeCfCgChCiCjCkClCmCnCoCpBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBt",
     "BtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtB"
     "tBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBv"
     "BuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvB"
     "uBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBt"
     "BtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtB"
     "tBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBv"
     "BwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvB"
     "uBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBu"
     "BuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvB"
     "vBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBv"
     "BwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtFQFRFQFRFSFSFTFUFVFWF"
     "XFYFZFaFbFcFdFeFfFgFhFiFjFkFlFmFnFoFpFqFrFsFtFuFvFwFxFyFzF0F1F2F3F4F5F6F7F8F9F+F/"
     "GAGBGCGDGEGFGGGHGIGJGKGLGMGNGOGPGQGRGSGTGTGTGTGTGTABBUBVBWBXABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A"
     "5A6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJABACACACGUACGVACGVACGVACGVACACACACACACBrADABABABABABABABABABABABABABABABABABABABABABABABABAFA"
     "FAFAFABABABABABABAAABABABABABABABABABABABABAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAF"
     "AFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFA"
     "FAFAFAFAFAFAFAFAFAFAFABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A"
     "6A7A8A9A+A/BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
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
     "ZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaGZGaABABABABABABABABABABDoBYDoBYDoBYDoBYDoBYADACADACADACADACAD"
     "ACDoBYDoBYDoBYDoBYDoBYADACADACADACADACADACDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoBYDoB"
     "YDoBYDoBYADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACADACGbGcGdGeGfGgGhGiABGjGkBs"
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
     "BABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABBUBVBWBXABABDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDr"
     "DsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiDkDlDlDmDn"
     "DnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEY",
     "EZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeE"
     "eEfEgEgEhEiEiGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnGmGnABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABGoGoGpGpGqGrGsGtGuGuGvGvGwGwGwGwGwGwGwGwGwGwGwGwGwGwGwGwABGxGxGxGxGyGyGyGyGzGzGzG"
     "zG0G0G0G0G0G0G0G0G1G1G2G2G3G3G4G4G5G5G5G5G6G6G6G6G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+G7G8G9G+"
     "G7G8G9G+G7G8G9G+G/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/"
     "HAG/HAG/HAG/HAG/HAG/HAG/HAG/HAG/"
     "HAACACACACABABABABABABABABABABABABABACABAAAAABABABABABABABABABABABABABACABACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAAABABBUBVBWBXABABBUBVBWBXABABBYBYBYBYCKCLCM"
     "CNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkClCmCnCoCpCKCLCMCNCOCPCQCRCSCTCUCVCWCXCYCZCaCbCcCdCeCfCgChCiCjCkC"
     "lCmCnCoCpCzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6Bt"
     "C0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC"
     "2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3BYBYDhDhBYBYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiBYBYDhDhBY"
     "BYDhDhBYBYDhDhBYBYDhDhBYBYDiDiBYBYDiDiBYBYDiDiBYBYDiDiAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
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
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiBUBVBWBXAB"
     "ABABABABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABAkAlAmAn"
     "AoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABBYBYACACACACACACACACACACACACACACACACACACACACACACACACDkDlDlDmDnDnDoDpDpBYDqDqDrDsD"
     "sDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABABHDHE"
     "HDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIH"
     "HHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHD"
     "HEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHH"
     "IHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHE"
     "HFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHDHEHDHEHFHGHFHGHHHIHHHIHJHKHJHKHLHLHLHLHLHLHLHLHLHLHLHLH"
     "LHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLHLABABHMHNHOHPHQHRHSHTHUHVHWHXHYHZHaHbHcHdHeHfHgHhHiHjHkHlHmHnHoHpHqHrHs"
     "HtHuHvHwHxHyHzH0H1H2H3H4H5H6H7ABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABBUBVBWBX"
     "ABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABBUBVBW"
     "BXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABABABAB"
     "ABABBUBVBWBXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABBUBVBWBX"
     "ABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABBUBVBWBX"
     "ABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABBUBVBW"
     "BXABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABBUBVBWBX"
     "ABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABBUBVBWBX"
     "ABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D2D2D3D4D4D5D"
     "6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABH8ADBW"
     "BXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWB"
     "XBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBX"
     "BWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXB"
     "WBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBW"
     "BXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWB"
     "XBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBX"
     "BWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXB"
     "WBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBW"
     "BXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXBWBXABDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYD"
     "oDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDo"
     "DoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYBYDoDoBYDoABABBWBWBWBWBWBWBWBWABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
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
     "vBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBw",
     "BwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuB"
     "uBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBu"
     "BvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtB"
     "uBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwBwBvBvBwBwBtBtBu"
     "BuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBwBvBvBuBuBvBvBwB"
     "wBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtBtBtBuBuBvBvBuBuBtBtBuBuBvBvBuBuBvBvBwBwBtBtBwBwBvBvBwBwBtBtBwBwBuBuBvBvBwBw"
     "BvBvBuBuBvBvBwBwBvBvBwBwBtBtBuBuBtBtBwBwBtBtBuBuBtBtCzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C"
     "2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0"
     "C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C"
     "3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1"
     "CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3C"
     "zBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6"
     "BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5BvC5BvC2C3C2C3C6B"
     "tC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC5BvC0C1C0C1C5Bv"
     "C5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3CzBuCzBuC0C1C0C1CzBuCzBuC2C3C2C3C4BwC4BwC0C1C0C1C4BwC4BwC2C3C2C3C5BvC"
     "5BvC0C1C0C1C5BvC5BvC2C3C2C3C6BtC6BtC0C1C0C1C6BtC6BtC2C3C2C3AHAHAHAHAHAHAHAHAHAHAHAHAHAHAHAHABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjB"
     "kBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBi"
     "BpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkB"
     "lBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoBhBiBjBkBlBmBhBiBlBmBjBkBhBiBnBoBpBqBhBiBpBqBnBoH9H+H9H+H9H+H9H+H9H+H9H+"
     "H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+"
     "H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+"
     "H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+"
     "H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+"
     "H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H9H+H/IAH/IAIBICIBICH/IAH/IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/"
     "IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/"
     "IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/"
     "IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/IAIBICIBICIDIEIDIEIDIEIDIEH/IAH/IAIBICIBICH/IAH/"
     "IAIBICIBICIDIEIDIEIDIEIDIEABIFIGIFIGIHIIIJIKILIMILIMINIOINIOIPIQIPIQIFIGIFIGIHIIIJIKILIMILIMINIOINIOIPIQIPIQACACA"
     "CACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACIRIRFPAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABISITISITIUIVADACI"
     "SITISITIUIVADACISITISITIUIVADACISITISITIUIVADACADACADACADACADACADACADACADACADACADACADACADACADACAEAAABCqABABABABAk"
     "AlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D"
     "2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABAkAlAmAn"
     "AoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D"
     "2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABAkAlAmAn"
     "AoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D"
     "2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABAkAlAmAn"
     "AoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCBDBEBFBGBHBIBJBKBLBMBNA8A9AmAnBABBAqArBOBPBGBHAwAxBKBLA0A1BQBRAoApA6A7AsAtA+A/"
     "BSBTAyAzBEBFA2A3BIBJBUBVBWBXABABDkDlDlDmDnDnDoDpDpBYDqDqDrDsDsDtDuDuDvDwDwDxDyDyDrDsDsDtDuDuDvDwDwDxDyDyDzD0D0D1D"
     "2D2D3D4D4D5D6D6D7D8D8D9D+D+D/EAEAEBECECD7D8D8D9D+D+D/EAEAEBECECDzD0D0D1D2D2D3D4D4D5D6D6D7D8D8D9D+D+D/"
     "EAEAEBECECD7D8D8D9D+D+D/"
     "EAEAEBECECEDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcE"
     "dEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEi"
     "EDEEEEEFEGEGEHEIEIEJEKEKELEMEMENEOEOEPEQEQERESESELEMEMENEOEOEPEQEQERESESETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgE"
     "gEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiETEUEUEVEWEWEXEYEYEZEaEaEbEcEcEdEeEeEfEgEgEhEiEiEbEcEcEdEeEeEfEgEgEhEiEiABABABABAB"
     "ABABABABABE8E8ABABABABABABABABABACABIWEnIWEnIWEnIWEnIWEnIWEnIWEnIWEnABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAF"
     "AFAFAFAFAFAFAFAFAFAFAFAFAFIXE9ABIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYI"
     "YIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYIYACACACACACACACACACACACACACACACAC"
     "ACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACA"
     "CACACACACACACACACACACACACE8E8AC"});

constexpr std::array<std::string_view, 918> kBlockOutlines = {{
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
     "DkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzD0AOD1BED2AYD3ABABABD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D5ABAeAeAeAeA"
     "eAeAeAeAeAeAeAeAeAeAeAeABABD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJABABABABABABABABABBLBMBNBOBPBLBMBNBOBPABEKELABABABABABABABABEMENEOEPEQERE"
     "SD0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0"
     "D0D0D0D0D0D0D0D0AIAIAIAIAIAIAIAIAIAIAIAIAIAIAIAIDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUD"
     "PDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQ"
     "DQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQD"
     "QDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODO"
     "DODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODOD"
     "ODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDN"
     "DNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDND"
     "NETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDP"
     "EUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPE"
     "TETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEU"
     "EUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETE"
     "TETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEU"
     "EUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiE"
     "jEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEf"
     "EgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbE"
     "cEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEY"
     "EXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkE"
     "jEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkElElEmEmEnEnElElEmEmEnEnElElEmEmEnEnElElEmEmEn"
     "EnElElEmEmEnEnElElEmEmEnEnElElEmEmEnEnElElEmEmEnEnElElEmEmEnEnEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhE"
     "iEhEiEjEkEjEkABABEoEpEqErEoEpEqErEsEtEuEvEwExEyEkEsEtEuEvEwExEyEkBQBRBSBTBUBVBWBXBYBZBaBbBcBdBeBfBgBhBiBjBkBlBmBn"
     "BoBpBqBrBsBtBuAIEzE0EzE0E1E2E1E2E3E4E3E4E5E6E5E6E7E8E7E8E9E+E9E+E/FAE/"
     "FAFBFCFBFCFDFEFDFEFFFGFFFGFHFIFHFIFJFKFJFKFLFMFLFMFNFOFNFOFPFQFPFQFRBvFRBvBQBRBQBRBSBTBSBTBUBVBUBVBWBXBWBXBYBZBYB"
     "ZBaBbBaBbBcBdBcBdBeBfBeBfBgBhBgBhBiBjBiBjBkBlBkBlBmBnBmBnBoBpBoBpBqBrBqBrBsBtBsBtBuAIBuAIEzE0EzE0E1E2E1E2E3E4E3E4"
     "E5E6E5E6E7E8E7E8E9E+E9E+E/FAE/"
     "FAFBFCFBFCFDFEFDFEFFFGFFFGFHFIFHFIFJFKFJFKFLFMFLFMFNFOFNFOFPFQFPFQFRBvFRBvBQBRBQBRBSBTBSBTBUBVBUBVBWBXBWBXBYBZBYB"
     "ZBaBbBaBbBcBdBcBdBeBfBeBfBgBhBgBhBiBjBiBjBkBlBkBlBmBnBmBnBoBpBoBpBqBrBqBrBsBtBsBtBuAIBuAIFSFSFTFTEKEKFUFUFSFSFTFT"
     "EKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A"
     "9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABABFYABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A"
     "5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABFZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkF"
     "lFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A"
     "9A9A+A+A/A/"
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
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABABABABABABABABABABABABABFZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjF"
     "hFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+"
     "F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5IbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbIbASIcDGH6DHIdATIeASIcDGH6DHIdATIeDkDlDkDlDmDnDmD"
     "nDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDv"
     "DwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzD"
     "kDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDo"
     "DpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwD"
     "xDwDxDyDzDyDzDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIf"
     "IfIfIfIfIfIfIgIgIhIhIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhIhIiIiIjIjIfIfI"
     "fIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhIhIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIf"
     "IfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhIhIiIiIjIjIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIfIgIgIhI"
     "hIiIiIjIjIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIkIgIgIhIhIiIiIjIjIlIlIlIlIlIlIlIlIlIlIlIl"
     "IlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlIlImImInInIoIoIpIpIqIqIrIrIqIqIrIrIqIqIrIrBwBwBxBxByByBwBwByByBxBxBwBwBzBzB"
     "0B0BwBwB0B0BzBzDjDiDiDiDiDiDiDiDiDiDiDiDiDiDiDiDjDiDiDiDiDiDiDiDiDiDiDiDiDiDiDiD0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D0D1"
     "D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1D1ABABIsItIuIvIwIsItIuIvIwABABABABABArArAsAsAtAtAuAuA"
     "vAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ASASASASATATATATATATATATASASASASATATATATATATATATABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEX"
     "EYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjE"
     "kEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEg"
     "EhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcE"
     "dEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZ"
     "EaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVE"
     "WEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEi"
     "EhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeE"
     "dEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZEaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkEVEWEVEWEXEYEXEYEZEaEZ"
     "EaEbEcEbEcEdEeEdEeEfEgEfEgEhEiEhEiEjEkEjEkArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A"
     "8A9A9A+A+A/A/"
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
     "ADODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETET"
     "DNDNDNDNEUEUEUEUABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A"
     "8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABABABABABIxIxIxIxIxIxIxIxIxIxIxIxI"
     "xIxIxIxABABABAIAIAIAIAIAIAIAIAIAIAIAIDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDM"
     "DMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMD"
     "MDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMDMIyIzI0I1IyIzI0I1"
     "IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1IyIzI0I1A"
     "BABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEA"
     "BABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBD"
     "BDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABABBDBDB"
     "EBEABABABABABFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFV"
     "FWFWELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSF"
     "TFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXFSFSFT"
     "FTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWF"
     "WELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFW"
     "ELELFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDN",
     "DNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDND"
     "NDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDP"
     "DODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPD"
     "ODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODN"
     "DNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODND"
     "NDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDP"
     "DQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPD"
     "ODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDO"
     "DODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPD"
     "PDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDP"
     "DQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNI2I3I2I3EJEJI4I5I6I7I"
     "8I9I+I/"
     "JAJBJCJDJEJFJGJHJIJJJKJLJMJNJOJPJQJRJSJTJUJVJWJXJYJZJaJbJcJdJeJfJgJhJiJjJkJlJmJnJoJpJqJrJsJtJuJvJwJxJyJzJ0J1J2J3A"
     "BABABABABABABBDBDBEBEABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/"
     "A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9ABBGJ4AAJ5AAJ6AAJ7J8J7J9J7AIAIASDGDHATDLAIABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABJ+"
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
     "BABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABBDBDBEBEABABFZFaFbFZFaFbAAFcFdAAFcFdFe"
     "FfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F"
     "5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyF"
     "zF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHb",
     "HZHaHbHcHdHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H"
     "2H3H4H5H3H4H5KRKRKRKRKRKRKRKRKRKRKRKRKRKRKRKRKSKSKSKSKSKSKSKSKSKSKSKSKSKSKSKSABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABKTKTKUKUKVKWKXKYKZKZKaKaKbKbKbKbKcKcKcKcKdKdKdKdKeKeKeKeABKfKfKfKfKgKgKgKgKhKhKhK"
     "hKiKiKiKiKiKiKiKiKjKjKkKkKlKlKmKmKnKnKnKnKoKoKoKoKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKqKpKpKqKq"
     "KpKpKqKqKpKpKqKqKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrK"
     "rKrKrKrKrKrKrKrKrKrKrKrKrKrKrKrKsAdAdAIABABABABABABABABABABABABABKtABAaKuABABABABABABABABABABABABABKtABKvKvKvKvKv"
     "KvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvKvAdKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwKwDMAaABABBDBDBEBEA"
     "BABBDBDBEBEABABDiDjDiDjD6D7D6D7D8D9D8D9D+D/D+D/EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJD6D7D6D7D8D9D8D9D+D/D+D/"
     "EAEBEAEBECEDECEDEEEFEEEFEGEHEGEHEIEJEIEJDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPE"
     "TETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEU"
     "EUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELE"
     "LFXFXFVFVFWFWELELFXFXFSFSFTFTEKEKFUFUFSFSFTFTEKEKFUFUFVFVFWFWELELFXFXFVFVFWFWELELFXFXArArAsAsAtAtAuAuAvAvAwAwAxAx"
     "AyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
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
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5BDBDBEBEABABABABABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A"
     "+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABDiDjDkDlDkDlDmDnDmDnDoDpDqDrDsDtDuDvDwDxDwDxDyDzDyDzFZFaF"
     "bFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0"
     "F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABABK6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K"
     "6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8"
     "K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K"
     "7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9"
     "K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K6K6K6K6K7K7K7K7K8K8K8K8K9K9K9K9K+K+K+K+K+"
     "K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+K+ABABK/K/"
     "LALALBLBLCLCLDLDLELELFLFLGLGLHLHLILILJLJLKLKLLLLLMLMLNLNLOLOLPLPLQLQLRLRLSLSLTLTLULULVLVLWLWABBDBDBEBEABABArArAsA"
     "sAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABABABABABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/"
     "A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABBDBDBEBEABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9FZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkFlFmFnFoFpFnF"
     "oFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABAIAIBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEB"
     "EBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBE"
     "BEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEBEABEzE0EzE0E1E2E1E2E3E4E3E4E5E6E5E6E7E8E7E8E9E"
     "+E9E+E/FAE/"
     "FAFBFCFBFCFDFEFDFEFFFGFFFGFHFIFHFIFJFKFJFKFLFMFLFMFNFOFNFOFPFQFPFQFRBvFRBvBQBRBQBRBSBTBSBTBUBVBUBVBWBXBWBXBYBZBYB"
     "ZBaBbBaBbBcBdBcBdBeBfBeBfBgBhBgBhBiBjBiBjBkBlBkBlBmBnBmBnBoBpBoBpBqBrBqBrBsBtBsBtBuAIBuAIABABLXLXLXLXLXLXLXLXABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A"
     "7A7A8A8A9A9A+A+A/A/"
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
     "PDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQ",
     "DQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDOD"
     "ODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODO"
     "DPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDND"
     "ODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQDQDPDPDQDQDNDNDO"
     "DODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQDPDPDODODPDPDQD"
     "QDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDNDNDODODPDPDODODNDNDODODPDPDODODPDPDQDQDNDNDQDQDPDPDQDQDNDNDQDQDODODPDPDQDQ"
     "DPDPDODODPDPDQDQDPDPDQDQDNDNDODODNDNDQDQDNDNDODODNDNDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUE"
     "UEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETET"
     "ETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUE"
     "UDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETET"
     "DODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUD"
     "ODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDN"
     "DNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDPDPDPEUEUEUEUDND"
     "NDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPDPDPETETETETDPDP"
     "DPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUDODODODOETETETETDODODODOEUEUEUEUDQDQDQDQETETETETDQDQDQDQEUEUEUEUDPDPD"
     "PDPETETETETDPDPDPDPEUEUEUEUDNDNDNDNETETETETDNDNDNDNEUEUEUEUAIAIAIAIAIAIAIAIAIAIAIAIAIAIAIAIABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxB"
     "xBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBw"
     "B0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxB"
     "yByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzBwBwBxBxByByBwBwByByBxBxBwBwBzBzB0B0BwBwB0B0BzBzLYLYLYLYLYLYLYLYLYLYLYLYLY"
     "LYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYL"
     "YLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLY"
     "LYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYL"
     "YLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLY"
     "LYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYLYI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I"
     "3EJEJEJEJEJEJEJEJI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJ"
     "I2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJI2I2I2I2I3I3I3I3I"
     "2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJI2I2I2I2I3I3I3I3I2I2I2I2I3I3I3I3EJEJEJEJEJEJEJEJABLZLZLZLZLaLaLbLbLcLcLcLcLdLdLdLd"
     "LeLeLeLeLZLZLZLZLaLaLbLbLcLcLcLcLdLdLdLdLeLeLeLeAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdLfLgLgIxLhLiIcIcLjLkIcIcLlLmIcIcLnLoIcIcLhLiIcIcLjLkIcIcLlLmIcIcLnLoIc"
     "IcLpLqBvBvLrLsBvBvLtLuBvBvLvLwBvBvABLxLxLxLxLyLyLzLzL0L0L0L0L1L1L2L2L3L3L3L3L4L4L5L5L6L6L6L6L7L7L8L8L9L9L+L+L/L/"
     "MAMAMBMBMBMBMBMBMBMBMBMBMBMBMBMBMBMBMCMCABABABABABABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A"
     "6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABFZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkF"
     "lFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABFZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkF"
     "lFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABFZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkF"
     "lFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABArArAsAsAtAtAuAuAvAvAwAwAxAxAyAyAzAzA0A0A1A1A2A2A3A3A4A4A5A5A6A6A7A7A8A8A9A9A+A+A/A/"
     "A3A3AsAsA5A5AuAuBABAA8A8AxAxA+A+"
     "AzAzBBBBAtAtA2A2AvAvA4A4BCBCAyAyA7A7A0A0A9A9BDBDBEBEABABFZFaFbFZFaFbAAFcFdAAFcFdFeFfFgFeFfFgFhFiFjFhFiFjFkFlFmFkF"
     "lFmFnFoFpFnFoFpFqFrFsFqFrFsFtFuFvFtFuFvFwFxFyFwFxFyFzF0F1FzF0F1F2F3F4F2F3F4F5F6F7F5F6F7F8F9F+F8F9F+F/GAGBF/"
     "GAGBGCGDGEGCGDGEGFGGGHGFGGGHGIGJGKGIGJGKGLGMGNGLGMGNGOGPGQGOGPGQGRGSGTGRGSGTGUGVGWGUGVGWGXGYGZGXGYGZGaGbGcGaGbGcG"
     "dGeGfGdGeGfGgGhGiGgGhGiGjGkGlGjGkGlGmGnGoGmGnGoGpGqGrGpGqGrGsGtGuGsGtGuGvGwGxGvGwGxGyGzG0GyGzG0G1G2G3G1G2G3G4G5G6"
     "G4G5G6G7G8G9G7G8G9G+G/HAG+G/"
     "HAHBHCHDHBHCHDHEHFHGHEHFHGHHHIHJHHHIHJHKHLHMHKHLHMHNHOHPHNHOHPHQHRHSHQHRHSHTHUHVHTHUHVHWHXHYHWHXHYHZHaHbHZHaHbHcH"
     "dHeHcHdHeHfHgHhHfHgHhHiHjHkHiHjHkHlHmHnHlHmHnHoHpHqHoHpHqHrHsHtHrHsHtHuHvHwHuHvHwHxHyHzHxHyHzH0H1H2H0H1H2H3H4H5H3"
     "H4H5ABABABABABABABABABABIbIbABABABABABABABABABMDABIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBIBABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABIfIfABIxMEMFMGMHMIMJMKMLMMMNMOMPMQMRMSMTMUMVMWMXMYMZMaMbMcMdMeMfMgMhMiMjM"
     "kMlMmMnMoMpMqMrMsMtMuMvMwMxMyMzM0M1M2M3M4M5M6M7M8M9M+M/"
     "NANBNCNDNENFNGNHNINJNKNLNMNNNONPNQNRNSNTAINUBuNVNWNXBrNYBqNZNaNbNcNdNeNfNgNhBnNiBmNjNkNlBjNmBiNnNoNpNqNrNsNtNuNvN"
     "wNxNyNzN0N1N2N3N4N5N6N7N8N9N+N/OAOBBfOCBeODOEOFBbOGBaOHOIOJOKOLOMONOOOPBXOQBWOROSOTBTOUBSOVAdBFBFIbIbAI"});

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
    "#8|||||||||||",
    "c|||||||||||",
    "|||*||||||||",
    "||*|||||||||",
    "|||||*||||||",
    "||||*|||||||",
    "#9|#10|#10|#10|#10|#10||||||",
    "#11|||||||||||",
    "#12|||||||||||",
    "#13|||||||||||",
    "#14|||||||||||",
    "#15|||||||||||",
    "*|||||||||||",
    "|||#14||||||||",
    "||#14|||||||||",
    "|||||#14||||||",
    "||||#14|||||||",
    "|c||||||||||",
    "|*||||||||||",
    "#16|||||||||||",
    "#17|||||||||||",
    "#18|||||||||||",
    "#19|||||||||||",
    "#20||||||#21|||||",
    "|#22|#23|#24|#25|#25||||||",
    "|#22|#23|#24||#25||||||",
    "||#23|#24|#25|#25||||||",
    "||#23|#24||#25||||||",
    "|#22|#23||#25|#25||||||",
    "|#22|#23|||#25||||||",
    "||#23||#25|#25||||||",
    "||#23|||#25||||||",
    "|#22||#24|#25|#25||||||",
    "|#22||#24||#25||||||",
    "|||#24|#25|#25||||||",
    "|||#24||#25||||||",
    "|#22|||#25|#25||||||",
    "|#22||||#25||||||",
    "||||#25|#25||||||",
    "|||||#25||||||",
    "|#22|#23|#24|#25|||||||",
    "|#22|#23|#24||||||||",
    "||#23|#24|#25|||||||",
    "||#23|#24||||||||",
    "|#22|#23||#25|||||||",
    "|#22|#23|||||||||",
    "||#23||#25|||||||",
    "||#23|||||||||",
    "|#22||#24|#25|||||||",
    "|#22||#24||||||||",
    "|||#24|#25|||||||",
    "|||#24||||||||",
    "|#22|||#25|||||||",
    "|#22||||||||||",
    "||||#25|||||||",
    "#22|||||||||||",
    "|#26||||||||||",
    "#27|||||||||||",
    "#28|||||||||||",
    "||#29|||||||||",
    "|||#29||||||||",
    "||||#29|||||||",
    "|||||#29||||||",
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
    "#55|||||||||||",
    "|#56||||||||||",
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
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIQBAAAAQA==",
    "AAAAAAAAAAAAAAAAQA==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAEAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIQBAAAAQA==",
    "AA8AAIADAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAP7/"
    "AQAAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAI"
    "QBAAAAQA==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN3///////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "AAAAAAAAAAAAAAAAAAAAAAAAEA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgA==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAADAAQAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIQBAAAAQA==",
    "AAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQIA==",
    "/v//A5D///////////9/AID0p///////f/9//vc3nCcAAAAAAAAAAMP2h+b/HwD/fwAADIvGACjGDwAAAAAAAAAAO///AQD+58D///"
    "8BAAAA7v8BoP//PwCoxN////////8AAAAA///E/wAAAIAEAAAAAIC/AYBfvmAAAPj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAvv9HRPxz3Sc=",
    "AOD/AwAA+L///////w8AAIDwh///////f/9/sPcHEAAAAAAAAAAAAAAiAAAAAAAAAAAAAAsAAACAAwAAAAAAAAAAAAAAAAD+AYD///"
    "oBAAAA4P8BAPz/"
    "PwAABAAAAAAAAAAAAAAAAAAEAAAAAAAEAAAAAICAAIAAAAAAAIAHAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAvnsAAAAAwCc=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAQ==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAP///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN////////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABA=",
    "/v//A5D///////////////8M4P///////wAA/v8/vPf/8//////7/8P1h+7/////////D/j++z3PPwAAAAAAAAC/f///////9/8AAAf+//////////"
    "/////40N/////////////////8/x988IGH/////3///39fvuD/5///4f/fAwD4/////////9//////////////P8D/AYT///9zXw==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAA4P8DAMP0h+b/HwD/////D4jm4TlGPAAAAAAAAAAHP/////"
    "8B5sAAAAcAAAAADgAAoP//PwCpwN////////8AAAAA///U/wAAAIAAAAAA/P8/BQBfvmCYAfj3YT3DAwAAADBkzjNzZh71//8/AAAAwP8/AMB/"
    "MIRnZv5zXw==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAIPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA4sAAAAMAAAAADgAAoAMAAACswN////////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmAAAHj/YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjDcAAAAA4P8DAMP1h+b/HwD/////D4jmAThGPAAAAAAAAAAHO/////"
    "8B5sAAAAcAAAAADgAAoP//PwCpwN////////8AAAAA///U/wAAAIAAAAAA/P8/BQBfvmCYAXj3YT3DAwAAADBkzjNzZh71//8/AAAAwP8/AMB/"
    "MIRnZv5zXw==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAI",
    "AA8AAIADAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIQBAAAAQA==",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACswN////////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAA/v8/jCcABgAAAAAQAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAwP+swN////////8AAAAA///E/wAAAIAAAAAAAAA/AQBfvmAAYPj3YTyCAwAAADBEjCNiRBz1//8/AMA/wP8/"
    "AABAAIRHRPxzXQ==",
    "/v//A5D///////////9/AAAE4P///38AAAAAfgAwnCcAEAAAAAAAAMPUh+b/HwD/fwAADPDOAijHDwAAAAAAAAAAe///"
    "AQD+58cAAAcAAAAAHgAAoAMAAADswN///////////wAA///E/wAAAICA/x8AAAA/AQBfvmAABvj34byGAwAAADBUratqVR31////PwAAwP8/"
    "AABAAITPzPxzXQ==",
    "/v//A5D///////////9/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACswN////////8AAAAA///E/wAAAIAAAAAAAAA/AQBfvmAAAPj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAAIRHRPxzXQ==",
    "/v//A5D///////////9/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAOPUh/b/////fwAADPDeCizHDwAAAAAAAADAe///AQD+9////wcAAAAA/v///"
    "wMAAAD80N/////////////////E/wAAAICA////AwC/A2BfvuBhBvj34f6OAwAAADDcve/u3d39/////z/A//8/AABAQITf3f1z3Q==",
    "AAAAACAAAAAAAAAAAAAAAAAAGAAAAAAAAAAAAAAAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAEAAAAAAAAAAAAAAAADAP///39B",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACA",
    "AAAAAAAAQAAEQIA=",
    "/v////////////////////////////////////////////////////////////////////////////////////////////////////////////////"
    "/////////////////////////////////P/////////////////////////////////////////////////////////////////z8=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAQA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAgA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAE=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAI=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAQ=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAg=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAABA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAACA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAEA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAIA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAC",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAg==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAABA==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN3///////8AAAAA///H/wAAAIAAAAAAAIA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "/v//A5D///////////9/AAAE4P///38AAAAA/v8/nCcAFgAA4P8TAMP0h+b/HwD/////D/ju4znHPwAAAAAAAAAHf///////"
    "58cAAAcAAAAAHgAAoP/////twN///////////wAA///U/wAAAICE/x8A/P8/BQBfvmCYZ/j34b3HAwAAADB077t7dx/1////P8A/wP8/AMB/"
    "MITv7v5zXw==",
    "AA8AAIAPAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAGAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIQBAAAAQA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAABA",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN////////8AAAAA///E/wAAAIAAAAAAAAA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAQAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIQBAAAAQA==",
    "/v//A5D///////8/APB/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAOPUh/b/////fwAADPDeCizHDwAAAAAAAADAe///AQD+9////wcAAAAA/v///"
    "wMAAAD40N/////////////////E/wAAAICA////AwC/A2BfvuNhBvj34f6OAwAAADDcve/u3d39/////z/A//8/AABAQITf3f1z3Q==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN////////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmwAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMIRHRPxzXQ==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQA==",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAC",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAE",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAI",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAg",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN////////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AADAMIRHRPxzXQ==",
    "/v//A5D///////8/APB/AAAEoP9/AAAAAAAAfgAwjCcAAAAAAAAAAMPUh+b/HwD/fwAADIDGAChGDAAAAAAAAAAAO///"
    "AQAA5sAAAAcAAAAADgAAoAMAAACowN////////8AAAAA///E/wAAAIAAAAAAAIA/AQBfvmAAAHj3YTyCAwAAADBEjCNiRBz1//8/AAAAwP8/"
    "AABAMYRHRPxzXQ==",
    "/v//A5D///////8/APB/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAOPUh/b/////fwAADPDeCizHDwAAAAAAAADAe///AQD+9////wcAAAAA/v///"
    "wMAAAD40N/////////////////E/wAAAICA////AwC/A2BfvuBhBvj34f6OAwAAADDcve/u3d39/////z/A//8/AABARoTf3f1z3Q==",
    "AA8AAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAEAAAAAAAAAAAAAIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAJwB",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACA=",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ=",
    "AAAAACAAAAAAAAAAAAAAAAAAGAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAADAP///39B",
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgA==",
    "/v//A5D///////////9/AIAEoP//////fwAAfgAwnDcAEAAAAAAAAOPUh/b/////fwAADPDeCizHDwAAAAAAAADAe///AQD+9////wcAAAAA/v///"
    "wMAAAD80N/////////////////E/wAAAICA////AwC/A2BfvuBhBvj34f6OAwAAADDcve/u3d39/////z/A//8/AABAQITf3f1z3QE=",
}};

constexpr std::array<std::int32_t, 1516> kRandomTickingStatesTable = {{
    8,     9,     30,    31,    32,    33,    34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
    44,    45,    46,    47,    48,    49,    50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
    60,    61,    62,    63,    64,    65,    66,    67,    68,    69,    70,    71,    72,    73,    74,    75,
    76,    77,    78,    79,    80,    81,    82,    83,    84,    85,    86,    87,    105,   106,   107,   108,
    109,   110,   111,   112,   113,   114,   115,   116,   117,   118,   119,   120,   293,   294,   321,   322,
    349,   350,   377,   378,   405,   406,   433,   434,   461,   462,   489,   490,   517,   518,   545,   546,
    573,   574,   601,   602,   629,   630,   657,   658,   3828,  3829,  6867,  6868,  6869,  6870,  6871,  6872,
    6873,  6875,  6876,  6877,  6878,  6879,  6880,  6881,  6882,  8551,  8553,  8589,  8590,  8591,  8592,  8593,
    8594,  8595,  8596,  8597,  8599,  8600,  8601,  8602,  8603,  8604,  8605,  8606,  8607,  8608,  8609,  8610,
    8611,  8612,  8613,  8614,  8617,  8618,  8619,  8620,  8621,  8622,  8623,  8624,  8625,  8626,  8627,  8628,
    8629,  8630,  8631,  8632,  8687,  8688,  9724,  9725,  9726,  9727,  9728,  9729,  9730,  9731,  9732,  9733,
    9734,  9735,  9736,  9737,  9738,  9739,  9740,  9741,  9742,  9743,  9744,  9745,  9746,  9747,  9748,  9749,
    9750,  9751,  9752,  9753,  9754,  9755,  9756,  9757,  9758,  9759,  9760,  9761,  9762,  9763,  9764,  9765,
    9766,  9767,  9768,  9769,  9770,  9771,  9772,  9773,  9774,  9775,  9776,  9777,  9778,  9779,  9780,  9781,
    9782,  9783,  9784,  9785,  9786,  9787,  9788,  9789,  9790,  9791,  9792,  9793,  9794,  9795,  9796,  9797,
    9798,  9799,  9800,  9801,  9802,  9803,  9804,  9805,  9806,  9807,  9808,  9809,  9810,  9811,  9812,  9813,
    9814,  9815,  9816,  9817,  9818,  9819,  9986,  9987,  9988,  9989,  9990,  9991,  9992,  9993,  9994,  9995,
    9996,  9997,  9998,  9999,  10000, 10001, 10002, 10003, 10076, 10077, 10078, 10079, 10080, 10081, 10082, 10083,
    10084, 10085, 10086, 10087, 10088, 10089, 10090, 10091, 10092, 10093, 10094, 10095, 10096, 10097, 10098, 10099,
    10100, 10101, 10102, 10103, 10104, 10105, 10106, 10107, 10108, 10109, 10110, 10111, 10112, 10113, 10114, 10115,
    10116, 10117, 10118, 10119, 10120, 10121, 10122, 10123, 10652, 10653, 11181, 11182, 11183, 11215, 11216, 11217,
    11218, 11219, 11220, 11221, 11222, 12402, 12403, 12404, 12405, 12406, 12407, 12408, 12410, 12411, 12412, 12413,
    12414, 12415, 12416, 16681, 16682, 16683, 16684, 16685, 16778, 16779, 16781, 16783, 16785, 16787, 16792, 16793,
    16794, 18419, 18420, 18421, 18422, 18423, 18424, 18425, 18426, 18427, 18428, 18429, 18430, 18431, 18432, 18433,
    18434, 18435, 18436, 18437, 18438, 18439, 18440, 18441, 18442, 18443, 18447, 18448, 18449, 18450, 18451, 18452,
    18453, 18454, 18455, 18456, 18457, 18458, 18462, 18463, 18464, 18465, 18466, 18467, 18468, 18469, 18470, 18471,
    18472, 18473, 18474, 18475, 18476, 18477, 18478, 18479, 18480, 18481, 18482, 18483, 18484, 18485, 18486, 18487,
    18488, 18489, 18490, 18491, 18492, 18493, 18635, 18636, 18638, 18640, 18642, 18644, 18646, 24202, 24203, 24204,
    24205, 24206, 24207, 24208, 24209, 24210, 24211, 24212, 24213, 24298, 24299, 24300, 24314, 24331, 24334, 24335,
    24336, 24337, 24338, 24339, 24340, 24341, 24342, 24343, 24344, 24345, 24346, 24347, 24348, 24349, 24350, 24351,
    24352, 24353, 24354, 24355, 24356, 24357, 24358, 24361, 24362, 24363, 24364, 24365, 24366, 24367, 24368, 24369,
    24370, 24371, 24372, 24373, 24374, 24375, 24376, 24377, 24378, 24379, 24380, 24381, 24382, 24383, 24384, 24385,
    26760, 31139, 31140, 31141, 31149, 31150, 31151, 31157, 31158, 31159, 31165, 31166, 31167, 31168, 31169, 31170,
    31171, 31172, 31173, 31174, 31175, 31176, 31177, 31178, 31179, 31180, 31181, 31182, 31183, 31184, 31185, 31186,
    31187, 31188, 31189, 31190, 31191, 31192, 31193, 31194, 31195, 31196, 31197, 31198, 31199, 31200, 31201, 31202,
    31203, 31204, 31205, 31206, 31207, 31208, 31209, 31210, 31211, 31212, 31213, 31214, 31215, 31216, 31217, 31218,
    31219, 31220, 31221, 31222, 31223, 31224, 31225, 31226, 31227, 31228, 31229, 31230, 31231, 31232, 31233, 31234,
    31235, 31236, 31237, 31238, 31239, 31240, 31241, 31242, 31243, 31244, 31245, 31246, 31247, 31248, 31249, 31250,
    31251, 31252, 31253, 31254, 31255, 31256, 31257, 31258, 31259, 31260, 31261, 31262, 31263, 31264, 31265, 31266,
    31267, 31268, 31269, 31270, 31271, 31272, 31273, 31274, 31275, 31276, 31277, 31278, 31279, 31280, 31281, 31282,
    31283, 31284, 31285, 31286, 31287, 31288, 31289, 31290, 31291, 31292, 31293, 31294, 31295, 31296, 31297, 31298,
    31299, 31300, 31301, 31302, 31303, 31304, 31305, 31306, 31307, 31308, 31309, 31310, 31311, 31312, 31313, 31314,
    31315, 31316, 31317, 31318, 31319, 31320, 31321, 31322, 31323, 31324, 31325, 31326, 31327, 31328, 31329, 31330,
    31331, 31332, 31333, 31334, 31335, 31336, 31337, 31338, 31339, 31340, 31341, 31342, 31343, 31344, 31345, 31346,
    31347, 31348, 31349, 31350, 31351, 31352, 31353, 31354, 31355, 31356, 31357, 31358, 31359, 31360, 31361, 31362,
    31363, 31364, 31365, 31366, 31367, 31368, 31369, 31370, 31371, 31372, 31373, 31374, 31375, 31376, 31377, 31378,
    31379, 31380, 31381, 31382, 31383, 31384, 31385, 31386, 31387, 31388, 31389, 31390, 31391, 31392, 31393, 31394,
    31395, 31396, 31397, 31398, 31399, 31400, 31401, 31402, 31403, 31404, 31805, 31806, 31807, 31808, 31809, 31810,
    31811, 31812, 31813, 31814, 31815, 31816, 31817, 31818, 31819, 31820, 31821, 31822, 31853, 31854, 31855, 31856,
    31857, 31858, 31859, 31860, 31861, 31862, 31863, 31864, 31865, 31866, 31867, 31868, 31869, 31870, 31871, 31872,
    31873, 31874, 31875, 31876, 31877, 31878, 31879, 31880, 31881, 31882, 31883, 31884, 31885, 31886, 31887, 31888,
    31889, 31890, 31891, 31892, 31893, 31894, 31895, 31896, 31897, 31898, 31899, 31900, 31901, 31902, 31903, 31904,
    31905, 31906, 31907, 31908, 31909, 31910, 31911, 31912, 31913, 31914, 31915, 31916, 31917, 31918, 31919, 31920,
    31921, 31922, 31923, 31924, 31925, 31926, 31927, 31928, 31929, 31930, 31931, 31932, 31933, 31934, 31935, 31936,
    31937, 31938, 31939, 31940, 31941, 31942, 31943, 31944, 31945, 31946, 31947, 31948, 31949, 31950, 31951, 31952,
    31953, 31954, 31955, 31956, 31957, 31958, 31959, 31960, 31961, 31962, 31963, 31964, 31965, 31966, 31967, 31968,
    31969, 31970, 31971, 31972, 31973, 31974, 31975, 31976, 31977, 31978, 31979, 31980, 31981, 31982, 31983, 31984,
    31985, 31986, 31987, 31988, 31989, 31990, 31991, 31992, 31993, 31994, 31995, 31996, 31997, 31998, 31999, 32000,
    32001, 32002, 32003, 32004, 32005, 32006, 32007, 32008, 32009, 32010, 32011, 32012, 32013, 32014, 32015, 32016,
    32017, 32018, 32019, 32020, 32021, 32022, 32023, 32024, 32025, 32026, 32027, 32028, 32029, 32030, 32031, 32032,
    32033, 32034, 32035, 32036, 32037, 32038, 32039, 32040, 32041, 32042, 32043, 32044, 32365, 32366, 32367, 32368,
    32369, 32370, 32371, 32372, 32373, 32374, 32375, 32376, 32377, 32378, 32379, 32380, 32381, 32382, 32383, 32384,
    32385, 32386, 32387, 32388, 32389, 32390, 32391, 32392, 32393, 32394, 32395, 32396, 32397, 32398, 32399, 32400,
    32401, 32402, 32403, 32404, 32405, 32406, 32407, 32408, 32409, 32410, 32411, 32412, 32413, 32414, 32415, 32416,
    32417, 32418, 32419, 32420, 32421, 32422, 32423, 32424, 32425, 32426, 32427, 32428, 32429, 32430, 32431, 32432,
    32433, 32434, 32435, 32436, 32437, 32438, 32439, 32440, 32441, 32442, 32443, 32444, 32445, 32446, 32447, 32448,
    32449, 32450, 32451, 32452, 32453, 32454, 32455, 32456, 32457, 32458, 32459, 32460, 32461, 32462, 32463, 32464,
    32465, 32466, 32467, 32468, 32469, 32470, 32471, 32472, 32473, 32474, 32475, 32476, 32477, 32478, 32479, 32480,
    32481, 32482, 32483, 32484, 32485, 32486, 32487, 32488, 32489, 32490, 32491, 32492, 32493, 32494, 32495, 32496,
    32497, 32498, 32499, 32500, 32501, 32502, 32503, 32504, 32505, 32506, 32507, 32508, 32509, 32510, 32511, 32512,
    32513, 32514, 32515, 32516, 32517, 32518, 32519, 32520, 32521, 32522, 32523, 32524, 32525, 32526, 32527, 32528,
    32529, 32530, 32531, 32532, 32533, 32534, 32535, 32536, 32537, 32538, 32539, 32540, 32541, 32542, 32543, 32544,
    32545, 32546, 32547, 32548, 32549, 32550, 32551, 32552, 32553, 32554, 32555, 32556, 32877, 32878, 32879, 32880,
    32881, 32882, 32893, 32894, 32895, 32896, 32897, 32898, 32899, 32900, 32901, 32902, 32903, 32904, 32925, 32926,
    32927, 32928, 32929, 32930, 32931, 32932, 32933, 32934, 32935, 32936, 32937, 32938, 32939, 32940, 32941, 32942,
    32943, 32944, 32945, 32946, 32947, 32948, 32949, 32950, 32951, 32952, 32953, 32954, 32955, 32956, 32957, 32958,
    32959, 32960, 32961, 32962, 32963, 32964, 32965, 32966, 32967, 32968, 32969, 32970, 32971, 32972, 32973, 32974,
    32975, 32976, 32977, 32978, 32979, 32980, 32981, 32982, 32983, 32984, 32985, 32986, 32987, 32988, 32989, 32990,
    32991, 32992, 32993, 32994, 32995, 32996, 33117, 33118, 33119, 33120, 33121, 33122, 33123, 33124, 33125, 33126,
    33127, 33128, 33129, 33130, 33131, 33132, 33133, 33134, 33135, 33136, 33137, 33138, 33139, 33140, 33141, 33142,
    33143, 33144, 33145, 33146, 33147, 33148, 33149, 33150, 33151, 33152, 33153, 33154, 33155, 33156, 33157, 33158,
    33159, 33160, 33161, 33162, 33163, 33164, 33165, 33166, 33167, 33168, 33169, 33170, 33171, 33172, 33173, 33174,
    33175, 33176, 33177, 33178, 33179, 33180, 33181, 33182, 33183, 33184, 33185, 33186, 33187, 33188, 33189, 33190,
    33191, 33192, 33193, 33194, 33195, 33196, 33197, 33198, 33199, 33200, 33201, 33202, 33203, 33204, 33205, 33206,
    33207, 33208, 33209, 33210, 33211, 33212, 33373, 33374, 33375, 33376, 33377, 33378, 33379, 33380, 33381, 33382,
    33383, 33384, 33385, 33386, 33387, 33388, 33389, 33390, 33391, 33392, 33393, 33394, 33395, 33396, 33397, 33398,
    33399, 33400, 33401, 33402, 33403, 33404, 33405, 33406, 33407, 33408, 33409, 33410, 33411, 33412, 33413, 33414,
    33415, 33416, 33417, 33418, 33419, 33420, 33421, 33422, 33423, 33424, 33425, 33426, 33427, 33428, 33429, 33430,
    33431, 33432, 33433, 33434, 33435, 33436, 33437, 33438, 33439, 33440, 33441, 33442, 33443, 33444, 33566, 33567,
    33568, 33569, 33570, 33571, 33572, 33573, 33574, 33575, 33576, 33577, 33578, 33579, 33580, 33581, 33582, 33583,
    33584, 33585, 33586, 33587, 33588, 33589, 33590, 33591, 33592, 33593, 33594, 33595, 33596, 33597, 33598, 33599,
    33600, 33601, 33602, 33603, 33604, 33605, 33606, 33607, 33608, 33609, 33610, 33611, 33612, 33613, 33614, 33615,
    33616, 33617, 33618, 33619, 33620, 33621, 33622, 33623, 33624, 33625, 33626, 33627, 33628, 33629, 33630, 33631,
    33632, 33633, 33634, 33635, 33636, 33637, 33638, 33639, 33640, 33641, 33642, 33643, 33644, 33645, 33646, 33647,
    33648, 33649, 33650, 33651, 33652, 33653, 33654, 33655, 35718, 35719, 35720, 35721,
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

constexpr std::array<std::int32_t, 2953> kRedstoneConductorStatesTable = {{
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
    8552,  8553,  8554,  8598,  8616,  8633,  8634,  8667,  8668,  8669,  8670,  8671,  8672,  8673,  8674,  8675,
    8689,  8690,  8691,  8692,  8693,  8694,  8695,  8696,  9488,  9489,  9490,  9491,  9492,  9493,  9494,  9495,
    9496,  9497,  9498,  9499,  9500,  9501,  9502,  9503,  9504,  9505,  9506,  9507,  9508,  9509,  9510,  9511,
    9512,  9513,  9514,  9515,  9516,  9517,  9518,  9519,  9520,  9521,  9522,  9523,  9524,  9525,  9526,  9527,
    9528,  9529,  9530,  9531,  9532,  9533,  9534,  9535,  9536,  9537,  9538,  9539,  9540,  9541,  9542,  9543,
    9544,  9545,  9546,  9547,  9548,  9549,  9550,  9551,  9552,  9553,  9554,  9555,  9556,  9557,  9558,  9559,
    9560,  9561,  9562,  9563,  9564,  9565,  9566,  9567,  9568,  9569,  9570,  9571,  9572,  9573,  9574,  9575,
    9576,  9577,  9578,  9579,  9580,  9581,  9582,  9583,  9584,  9585,  9586,  9587,  9588,  9589,  9590,  9591,
    9592,  9593,  9594,  9595,  9596,  9597,  9598,  9599,  9600,  9601,  9602,  9603,  9604,  9605,  9606,  9607,
    9608,  9609,  9610,  9611,  9612,  9613,  9614,  9615,  9616,  9617,  9618,  9619,  9620,  9621,  9622,  9623,
    9624,  9625,  9626,  9627,  9628,  9629,  9630,  9631,  9632,  9633,  9634,  9635,  9636,  9637,  9638,  9639,
    9640,  9641,  9642,  9643,  9644,  9645,  9646,  9647,  9648,  9649,  9650,  9651,  9652,  9653,  9654,  9655,
    9656,  9657,  9658,  9659,  9660,  9661,  9662,  9663,  9664,  9665,  9666,  9667,  9668,  9669,  9670,  9671,
    9672,  9673,  9674,  9675,  9676,  9677,  9678,  9679,  9680,  9681,  9682,  9683,  9684,  9685,  9686,  9687,
    9688,  9689,  9690,  9691,  10066, 10067, 10652, 10653, 10655, 10656, 10741, 10742, 11067, 11068, 11211, 11213,
    11214, 11315, 11316, 11469, 11710, 11711, 11712, 11713, 11714, 11715, 11716, 11717, 11718, 11719, 11720, 11721,
    13079, 13090, 13091, 13092, 13093, 13094, 13199, 13200, 13201, 13202, 13203, 13204, 13205, 13206, 13207, 13208,
    13209, 13210, 13211, 13212, 13213, 13214, 13215, 13216, 13217, 13218, 13219, 13220, 13221, 13222, 13223, 13224,
    13225, 13226, 14379, 14380, 14381, 14478, 14479, 14480, 14725, 14726, 14731, 14732, 14737, 14738, 14740, 14741,
    14742, 14759, 14760, 14761, 15094, 15095, 15096, 15181, 15182, 15187, 15188, 15193, 15194, 15199, 15200, 15205,
    15206, 15211, 15212, 15217, 15218, 15223, 15224, 15229, 15230, 15235, 15236, 15241, 15242, 15247, 15248, 15253,
    15254, 15259, 15260, 15265, 15266, 15271, 15272, 15277, 15278, 15283, 15284, 15289, 15290, 15295, 15296, 15301,
    15302, 15307, 15308, 15313, 15314, 15319, 15320, 15321, 15326, 15327, 15328, 15329, 15330, 16687, 16692, 16693,
    16694, 16695, 16696, 16777, 16798, 16799, 16800, 16801, 16802, 16803, 16804, 16805, 16806, 16807, 16808, 16809,
    16810, 16811, 16812, 16813, 16814, 16815, 16816, 16817, 16818, 16819, 16820, 16821, 16826, 16827, 16828, 16829,
    16830, 16831, 16845, 16846, 16847, 16848, 16849, 16850, 16851, 16852, 16853, 16854, 16855, 16856, 16857, 16858,
    16859, 16860, 16861, 16862, 16863, 16864, 16865, 16866, 16867, 16868, 16869, 16870, 16871, 16872, 16873, 16874,
    16875, 16876, 16877, 16878, 16879, 16880, 16881, 16882, 16883, 16884, 16885, 16886, 16887, 16888, 16889, 16890,
    16891, 16892, 16893, 16894, 16895, 16896, 16897, 16898, 16899, 16900, 16901, 16902, 16903, 16904, 16905, 16906,
    16907, 16908, 16909, 16910, 16911, 16912, 16913, 16914, 16915, 16916, 16917, 16918, 16919, 16920, 16921, 16922,
    16923, 16924, 16925, 16926, 16927, 16928, 16929, 16930, 16931, 16932, 16933, 16934, 16935, 16936, 16937, 16938,
    16939, 16940, 16941, 16942, 16943, 16944, 16945, 16946, 16947, 16948, 16949, 16950, 16951, 16952, 16953, 16954,
    16955, 16956, 16957, 16958, 16959, 16960, 16961, 16962, 16963, 16964, 16965, 16966, 16967, 16968, 16969, 16970,
    16971, 16972, 16973, 16974, 16975, 16976, 16977, 16978, 16979, 16980, 16981, 16982, 16983, 16984, 16985, 16986,
    16987, 16988, 16989, 16990, 16991, 16992, 16993, 16994, 16995, 16996, 16997, 16998, 16999, 17000, 17001, 17002,
    17003, 17004, 17005, 17006, 17007, 17008, 17009, 17010, 17011, 17012, 17013, 17014, 17015, 17016, 17017, 17018,
    17019, 17020, 17021, 17022, 17023, 17024, 17025, 17026, 18311, 18312, 18317, 18318, 18323, 18324, 18329, 18330,
    18335, 18336, 18341, 18342, 18347, 18348, 18353, 18354, 18359, 18360, 18365, 18366, 18371, 18372, 18377, 18378,
    18383, 18384, 18389, 18390, 18395, 18396, 18401, 18402, 18403, 18404, 18405, 18406, 18407, 18408, 18409, 18410,
    18411, 18412, 18413, 18414, 18415, 18416, 18417, 18418, 18446, 18494, 18495, 18496, 18497, 18498, 18499, 18500,
    18501, 18502, 18503, 18632, 19777, 19778, 19783, 19784, 19789, 19790, 19795, 19796, 19801, 19802, 19807, 19808,
    19813, 19814, 19819, 19820, 19825, 19826, 19831, 19832, 19837, 19838, 19843, 19844, 19849, 19850, 24095, 24096,
    24097, 24098, 24099, 24100, 24101, 24102, 24103, 24104, 24105, 24106, 24107, 24108, 24109, 24110, 24111, 24112,
    24113, 24114, 24115, 24116, 24117, 24118, 24119, 24120, 24121, 24122, 24123, 24124, 24125, 24126, 24127, 24128,
    24157, 24302, 24303, 24304, 24305, 24306, 24307, 24308, 24309, 24310, 24311, 24312, 24313, 24314, 24316, 24319,
    24320, 24321, 24322, 24323, 24324, 24325, 24326, 24327, 24328, 24329, 24330, 24331, 24333, 24389, 24390, 24395,
    24396, 24401, 24402, 25079, 25080, 25081, 25082, 25083, 25084, 25085, 25086, 25087, 25088, 25089, 25090, 25091,
    25092, 25093, 25094, 25095, 25096, 25097, 25098, 25099, 25109, 25110, 25111, 25112, 25113, 25114, 25115, 25116,
    25117, 25118, 25119, 25120, 25121, 25122, 25123, 25124, 25125, 25126, 25127, 25128, 25129, 25130, 25131, 25132,
    25133, 25134, 25135, 25136, 25137, 25138, 25139, 25140, 25141, 25142, 25143, 25144, 25145, 25146, 25147, 25148,
    25149, 25150, 25151, 25152, 25153, 25154, 25155, 25156, 25157, 25158, 25159, 25160, 25161, 25162, 25163, 25164,
    25165, 25166, 25167, 25168, 25169, 25170, 25171, 25172, 25174, 25175, 25176, 25177, 25178, 25179, 25180, 25181,
    25182, 25187, 25188, 25597, 25598, 25599, 25600, 25601, 25602, 25607, 25608, 26013, 26098, 26099, 26450, 26451,
    26452, 26759, 26760, 26809, 26814, 26815, 27220, 27225, 27226, 27631, 27632, 27637, 27638, 28043, 28044, 28045,
    28046, 28047, 28048, 28049, 28054, 28055, 28460, 28465, 28466, 28871, 28876, 28877, 29282, 29283, 29288, 29289,
    29694, 29699, 29700, 30105, 30110, 30111, 30516, 30517, 31000, 31129, 31130, 31139, 31140, 31141, 31142, 31143,
    31144, 31145, 31146, 31147, 31148, 31149, 31150, 31151, 31152, 31153, 31154, 31155, 31156, 31157, 31158, 31159,
    31160, 31161, 31162, 31163, 31164, 31809, 31810, 31815, 31816, 31821, 31822, 31827, 31828, 31833, 31834, 31839,
    31840, 31845, 31846, 31851, 31852, 33565, 33712, 33771, 33772, 33773, 33774, 33775, 33776, 33861, 33862, 34187,
    34272, 34273, 34598, 34683, 34684, 35009, 35094, 35095, 35420, 35421, 35422, 35423, 35424, 35425, 35426, 35427,
    35428, 35429, 35432, 35433, 35434, 35435, 35436, 35437, 35438, 35439, 35440, 35442, 35459, 35460, 35461, 35462,
    35463, 35464, 35465, 35466, 35467, 35468, 35469, 35470, 35471, 35472, 35473, 35474, 35475, 35476, 35477, 35478,
    35479, 35480, 35481, 35482, 35483, 35484, 35485, 35486, 35487, 35488, 35489, 35490, 35491, 35492, 35493, 35494,
    35495, 35496, 35497, 35498, 35499, 35500, 35501, 35502, 35503, 35504, 35505, 35506, 35507, 35508, 35509, 35510,
    35511, 35512, 35513, 35514, 35515, 35516, 35517, 35518, 35519, 35520, 35521, 35522, 35523, 35524, 35525, 35526,
    35527, 35528, 35529, 35530, 35531, 35532, 35533, 35534, 35535, 35536, 35537, 35538, 35539, 35540, 35541, 35542,
    35543, 35544, 35545, 35546, 35547, 35548, 35549, 35550, 35553,
}};

constexpr std::array<std::pair<std::int32_t, std::string_view>, 7234> kPushReactionsTable = {{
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
    {8593, "DESTROY"},    {8594, "DESTROY"},    {8595, "DESTROY"},    {8596, "DESTROY"},    {8599, "DESTROY"},
    {8600, "DESTROY"},    {8601, "DESTROY"},    {8602, "DESTROY"},    {8603, "DESTROY"},    {8604, "DESTROY"},
    {8605, "DESTROY"},    {8606, "DESTROY"},    {8607, "DESTROY"},    {8608, "DESTROY"},    {8609, "DESTROY"},
    {8610, "DESTROY"},    {8611, "DESTROY"},    {8612, "DESTROY"},    {8613, "DESTROY"},    {8614, "DESTROY"},
    {8615, "DESTROY"},    {8617, "DESTROY"},    {8618, "DESTROY"},    {8619, "DESTROY"},    {8620, "DESTROY"},
    {8621, "DESTROY"},    {8622, "DESTROY"},    {8623, "DESTROY"},    {8624, "DESTROY"},    {8625, "DESTROY"},
    {8626, "DESTROY"},    {8627, "DESTROY"},    {8628, "DESTROY"},    {8629, "DESTROY"},    {8630, "DESTROY"},
    {8631, "DESTROY"},    {8632, "DESTROY"},    {8676, "DESTROY"},    {8677, "DESTROY"},    {8678, "DESTROY"},
    {8679, "DESTROY"},    {8680, "DESTROY"},    {8681, "DESTROY"},    {8682, "DESTROY"},    {8683, "DESTROY"},
    {8684, "DESTROY"},    {8685, "DESTROY"},    {8687, "BLOCK"},      {8688, "BLOCK"},      {8689, "DESTROY"},
    {8690, "DESTROY"},    {8691, "DESTROY"},    {8692, "DESTROY"},    {8693, "DESTROY"},    {8694, "DESTROY"},
    {8695, "DESTROY"},    {8696, "DESTROY"},    {8697, "DESTROY"},    {8698, "DESTROY"},    {8699, "DESTROY"},
    {8700, "DESTROY"},    {8701, "DESTROY"},    {8702, "DESTROY"},    {8703, "DESTROY"},    {8704, "DESTROY"},
    {8705, "DESTROY"},    {8706, "DESTROY"},    {8707, "DESTROY"},    {8708, "DESTROY"},    {8709, "DESTROY"},
    {8710, "DESTROY"},    {8711, "DESTROY"},    {8712, "DESTROY"},    {8713, "DESTROY"},    {8714, "DESTROY"},
    {8715, "DESTROY"},    {8716, "DESTROY"},    {8717, "DESTROY"},    {8718, "DESTROY"},    {8719, "DESTROY"},
    {8720, "DESTROY"},    {8721, "DESTROY"},    {8722, "DESTROY"},    {8723, "DESTROY"},    {8724, "DESTROY"},
    {8725, "DESTROY"},    {8726, "DESTROY"},    {8727, "DESTROY"},    {8728, "DESTROY"},    {8729, "DESTROY"},
    {8730, "DESTROY"},    {8731, "DESTROY"},    {8732, "DESTROY"},    {8733, "DESTROY"},    {8734, "DESTROY"},
    {8735, "DESTROY"},    {8736, "DESTROY"},    {8737, "DESTROY"},    {8738, "DESTROY"},    {8739, "DESTROY"},
    {8740, "DESTROY"},    {8741, "DESTROY"},    {8742, "DESTROY"},    {8743, "DESTROY"},    {8744, "DESTROY"},
    {8745, "DESTROY"},    {8746, "DESTROY"},    {8747, "DESTROY"},    {8748, "DESTROY"},    {8749, "DESTROY"},
    {8750, "DESTROY"},    {8751, "DESTROY"},    {8752, "DESTROY"},    {8753, "DESTROY"},    {8754, "DESTROY"},
    {8755, "DESTROY"},    {8756, "DESTROY"},    {8757, "DESTROY"},    {8758, "DESTROY"},    {8759, "DESTROY"},
    {8760, "DESTROY"},    {8761, "DESTROY"},    {8762, "DESTROY"},    {8763, "DESTROY"},    {8764, "DESTROY"},
    {8765, "DESTROY"},    {8766, "DESTROY"},    {8767, "DESTROY"},    {10066, "DESTROY"},   {10067, "DESTROY"},
    {10068, "DESTROY"},   {10069, "DESTROY"},   {10070, "DESTROY"},   {10071, "DESTROY"},   {10072, "DESTROY"},
    {10073, "DESTROY"},   {10074, "DESTROY"},   {10075, "DESTROY"},   {10076, "DESTROY"},   {10077, "DESTROY"},
    {10078, "DESTROY"},   {10079, "DESTROY"},   {10080, "DESTROY"},   {10081, "DESTROY"},   {10082, "DESTROY"},
    {10083, "DESTROY"},   {10084, "DESTROY"},   {10085, "DESTROY"},   {10086, "DESTROY"},   {10087, "DESTROY"},
    {10088, "DESTROY"},   {10089, "DESTROY"},   {10090, "DESTROY"},   {10091, "DESTROY"},   {10092, "DESTROY"},
    {10093, "DESTROY"},   {10094, "DESTROY"},   {10095, "DESTROY"},   {10096, "DESTROY"},   {10097, "DESTROY"},
    {10098, "DESTROY"},   {10099, "DESTROY"},   {10100, "DESTROY"},   {10101, "DESTROY"},   {10102, "DESTROY"},
    {10103, "DESTROY"},   {10104, "DESTROY"},   {10105, "DESTROY"},   {10106, "DESTROY"},   {10107, "DESTROY"},
    {10108, "DESTROY"},   {10109, "DESTROY"},   {10110, "DESTROY"},   {10111, "DESTROY"},   {10112, "DESTROY"},
    {10113, "DESTROY"},   {10114, "DESTROY"},   {10115, "DESTROY"},   {10116, "DESTROY"},   {10117, "DESTROY"},
    {10118, "DESTROY"},   {10119, "DESTROY"},   {10120, "DESTROY"},   {10121, "DESTROY"},   {10122, "DESTROY"},
    {10123, "DESTROY"},   {10124, "DESTROY"},   {10125, "DESTROY"},   {10126, "DESTROY"},   {10127, "DESTROY"},
    {10128, "DESTROY"},   {10129, "DESTROY"},   {10130, "DESTROY"},   {10131, "DESTROY"},   {10132, "DESTROY"},
    {10133, "DESTROY"},   {10134, "DESTROY"},   {10135, "DESTROY"},   {10136, "DESTROY"},   {10137, "DESTROY"},
    {10138, "DESTROY"},   {10139, "DESTROY"},   {10140, "DESTROY"},   {10141, "DESTROY"},   {10142, "DESTROY"},
    {10143, "DESTROY"},   {10144, "DESTROY"},   {10145, "DESTROY"},   {10146, "DESTROY"},   {10147, "DESTROY"},
    {10148, "DESTROY"},   {10149, "DESTROY"},   {10150, "DESTROY"},   {10151, "DESTROY"},   {10152, "DESTROY"},
    {10153, "DESTROY"},   {10154, "DESTROY"},   {10155, "DESTROY"},   {10156, "DESTROY"},   {10157, "DESTROY"},
    {10158, "DESTROY"},   {10159, "DESTROY"},   {10160, "DESTROY"},   {10161, "DESTROY"},   {10162, "DESTROY"},
    {10163, "DESTROY"},   {10164, "DESTROY"},   {10165, "DESTROY"},   {10166, "DESTROY"},   {10167, "DESTROY"},
    {10168, "DESTROY"},   {10169, "DESTROY"},   {10170, "DESTROY"},   {10171, "DESTROY"},   {10172, "DESTROY"},
    {10173, "DESTROY"},   {10174, "DESTROY"},   {10175, "DESTROY"},   {10176, "DESTROY"},   {10177, "DESTROY"},
    {10178, "DESTROY"},   {10179, "DESTROY"},   {10180, "DESTROY"},   {10181, "DESTROY"},   {10182, "DESTROY"},
    {10183, "DESTROY"},   {10184, "DESTROY"},   {10185, "DESTROY"},   {10186, "DESTROY"},   {10187, "DESTROY"},
    {10188, "DESTROY"},   {10189, "DESTROY"},   {10190, "DESTROY"},   {10191, "DESTROY"},   {10192, "DESTROY"},
    {10193, "DESTROY"},   {10194, "DESTROY"},   {10195, "DESTROY"},   {10196, "DESTROY"},   {10197, "DESTROY"},
    {10198, "DESTROY"},   {10199, "DESTROY"},   {10200, "DESTROY"},   {10201, "DESTROY"},   {10202, "DESTROY"},
    {10203, "DESTROY"},   {10204, "DESTROY"},   {10205, "DESTROY"},   {10206, "DESTROY"},   {10207, "DESTROY"},
    {10208, "DESTROY"},   {10209, "DESTROY"},   {10210, "DESTROY"},   {10211, "DESTROY"},   {10212, "DESTROY"},
    {10213, "DESTROY"},   {10214, "DESTROY"},   {10215, "DESTROY"},   {10216, "DESTROY"},   {10217, "DESTROY"},
    {10218, "DESTROY"},   {10219, "DESTROY"},   {10220, "DESTROY"},   {10221, "DESTROY"},   {10222, "DESTROY"},
    {10223, "DESTROY"},   {10224, "DESTROY"},   {10225, "DESTROY"},   {10226, "DESTROY"},   {10227, "DESTROY"},
    {10228, "DESTROY"},   {10229, "DESTROY"},   {10230, "DESTROY"},   {10231, "DESTROY"},   {10232, "DESTROY"},
    {10233, "DESTROY"},   {10234, "DESTROY"},   {10235, "DESTROY"},   {10236, "DESTROY"},   {10237, "DESTROY"},
    {10238, "DESTROY"},   {10239, "DESTROY"},   {10240, "DESTROY"},   {10241, "DESTROY"},   {10242, "DESTROY"},
    {10243, "DESTROY"},   {10244, "DESTROY"},   {10245, "DESTROY"},   {10246, "DESTROY"},   {10247, "DESTROY"},
    {10248, "DESTROY"},   {10249, "DESTROY"},   {10250, "DESTROY"},   {10251, "DESTROY"},   {10252, "DESTROY"},
    {10253, "DESTROY"},   {10254, "DESTROY"},   {10255, "DESTROY"},   {10256, "DESTROY"},   {10257, "DESTROY"},
    {10258, "DESTROY"},   {10259, "DESTROY"},   {10260, "DESTROY"},   {10261, "DESTROY"},   {10262, "DESTROY"},
    {10263, "DESTROY"},   {10264, "DESTROY"},   {10265, "DESTROY"},   {10266, "DESTROY"},   {10267, "DESTROY"},
    {10268, "DESTROY"},   {10269, "DESTROY"},   {10270, "DESTROY"},   {10271, "DESTROY"},   {10272, "DESTROY"},
    {10273, "DESTROY"},   {10274, "DESTROY"},   {10275, "DESTROY"},   {10276, "DESTROY"},   {10277, "DESTROY"},
    {10278, "DESTROY"},   {10279, "DESTROY"},   {10280, "DESTROY"},   {10281, "DESTROY"},   {10282, "DESTROY"},
    {10283, "DESTROY"},   {10284, "DESTROY"},   {10285, "DESTROY"},   {10286, "DESTROY"},   {10287, "DESTROY"},
    {10288, "DESTROY"},   {10289, "DESTROY"},   {10290, "DESTROY"},   {10291, "DESTROY"},   {10292, "DESTROY"},
    {10293, "DESTROY"},   {10294, "DESTROY"},   {10295, "DESTROY"},   {10296, "DESTROY"},   {10297, "DESTROY"},
    {10298, "DESTROY"},   {10299, "DESTROY"},   {10300, "DESTROY"},   {10301, "DESTROY"},   {10302, "DESTROY"},
    {10303, "DESTROY"},   {10304, "DESTROY"},   {10305, "DESTROY"},   {10306, "DESTROY"},   {10307, "DESTROY"},
    {10308, "DESTROY"},   {10309, "DESTROY"},   {10310, "DESTROY"},   {10311, "DESTROY"},   {10312, "DESTROY"},
    {10313, "DESTROY"},   {10314, "DESTROY"},   {10315, "DESTROY"},   {10316, "DESTROY"},   {10317, "DESTROY"},
    {10318, "DESTROY"},   {10319, "DESTROY"},   {10320, "DESTROY"},   {10321, "DESTROY"},   {10322, "DESTROY"},
    {10323, "DESTROY"},   {10324, "DESTROY"},   {10325, "DESTROY"},   {10326, "DESTROY"},   {10327, "DESTROY"},
    {10328, "DESTROY"},   {10329, "DESTROY"},   {10330, "DESTROY"},   {10331, "DESTROY"},   {10332, "DESTROY"},
    {10333, "DESTROY"},   {10334, "DESTROY"},   {10335, "DESTROY"},   {10336, "DESTROY"},   {10337, "DESTROY"},
    {10338, "DESTROY"},   {10339, "DESTROY"},   {10340, "DESTROY"},   {10341, "DESTROY"},   {10342, "DESTROY"},
    {10343, "DESTROY"},   {10344, "DESTROY"},   {10345, "DESTROY"},   {10346, "DESTROY"},   {10347, "DESTROY"},
    {10348, "DESTROY"},   {10349, "DESTROY"},   {10350, "DESTROY"},   {10351, "DESTROY"},   {10352, "DESTROY"},
    {10353, "DESTROY"},   {10354, "DESTROY"},   {10355, "DESTROY"},   {10356, "DESTROY"},   {10357, "DESTROY"},
    {10358, "DESTROY"},   {10359, "DESTROY"},   {10360, "DESTROY"},   {10361, "DESTROY"},   {10362, "DESTROY"},
    {10363, "DESTROY"},   {10364, "DESTROY"},   {10365, "DESTROY"},   {10366, "DESTROY"},   {10367, "DESTROY"},
    {10368, "DESTROY"},   {10369, "DESTROY"},   {10370, "DESTROY"},   {10371, "DESTROY"},   {10372, "DESTROY"},
    {10373, "DESTROY"},   {10374, "DESTROY"},   {10375, "DESTROY"},   {10376, "DESTROY"},   {10377, "DESTROY"},
    {10378, "DESTROY"},   {10379, "DESTROY"},   {10654, "DESTROY"},   {11181, "DESTROY"},   {11182, "DESTROY"},
    {11183, "DESTROY"},   {11184, "DESTROY"},   {11202, "BLOCK"},     {11212, "DESTROY"},   {11215, "DESTROY"},
    {11216, "DESTROY"},   {11217, "DESTROY"},   {11218, "DESTROY"},   {11219, "DESTROY"},   {11220, "DESTROY"},
    {11221, "DESTROY"},   {11222, "DESTROY"},   {11223, "DESTROY"},   {11224, "DESTROY"},   {11225, "DESTROY"},
    {11226, "DESTROY"},   {11227, "DESTROY"},   {11228, "DESTROY"},   {11229, "DESTROY"},   {11230, "DESTROY"},
    {11231, "DESTROY"},   {11232, "DESTROY"},   {11233, "DESTROY"},   {11234, "DESTROY"},   {11325, "DESTROY"},
    {11326, "DESTROY"},   {11327, "DESTROY"},   {11328, "DESTROY"},   {11329, "DESTROY"},   {11330, "DESTROY"},
    {11331, "DESTROY"},   {11332, "DESTROY"},   {11333, "DESTROY"},   {11334, "DESTROY"},   {11335, "DESTROY"},
    {11336, "DESTROY"},   {11337, "DESTROY"},   {11338, "DESTROY"},   {11339, "DESTROY"},   {11340, "DESTROY"},
    {11341, "DESTROY"},   {11342, "DESTROY"},   {11343, "DESTROY"},   {11344, "DESTROY"},   {11345, "DESTROY"},
    {11346, "DESTROY"},   {11347, "DESTROY"},   {11348, "DESTROY"},   {11349, "DESTROY"},   {11350, "DESTROY"},
    {11351, "DESTROY"},   {11352, "DESTROY"},   {11353, "DESTROY"},   {11354, "DESTROY"},   {11355, "DESTROY"},
    {11356, "DESTROY"},   {11357, "DESTROY"},   {11358, "DESTROY"},   {11359, "DESTROY"},   {11360, "DESTROY"},
    {11361, "DESTROY"},   {11362, "DESTROY"},   {11363, "DESTROY"},   {11364, "DESTROY"},   {11365, "DESTROY"},
    {11366, "DESTROY"},   {11367, "DESTROY"},   {11368, "DESTROY"},   {11369, "DESTROY"},   {11370, "DESTROY"},
    {11371, "DESTROY"},   {11372, "DESTROY"},   {11373, "DESTROY"},   {11374, "DESTROY"},   {11375, "DESTROY"},
    {11376, "DESTROY"},   {11377, "DESTROY"},   {11378, "DESTROY"},   {11379, "DESTROY"},   {11380, "DESTROY"},
    {11381, "DESTROY"},   {11382, "DESTROY"},   {11383, "DESTROY"},   {11384, "DESTROY"},   {11385, "DESTROY"},
    {11386, "DESTROY"},   {11387, "DESTROY"},   {11388, "DESTROY"},   {11389, "DESTROY"},   {11390, "DESTROY"},
    {11391, "DESTROY"},   {11392, "DESTROY"},   {11393, "DESTROY"},   {11394, "DESTROY"},   {11395, "DESTROY"},
    {11396, "DESTROY"},   {11397, "DESTROY"},   {11398, "DESTROY"},   {11399, "DESTROY"},   {11400, "DESTROY"},
    {11401, "DESTROY"},   {11402, "DESTROY"},   {11403, "DESTROY"},   {11404, "DESTROY"},   {11405, "DESTROY"},
    {11406, "DESTROY"},   {11407, "DESTROY"},   {11408, "DESTROY"},   {11409, "DESTROY"},   {11410, "DESTROY"},
    {11411, "DESTROY"},   {11412, "DESTROY"},   {11413, "DESTROY"},   {11414, "DESTROY"},   {11415, "DESTROY"},
    {11416, "DESTROY"},   {11417, "DESTROY"},   {11418, "DESTROY"},   {11419, "DESTROY"},   {11420, "DESTROY"},
    {11421, "DESTROY"},   {11422, "DESTROY"},   {11423, "DESTROY"},   {11424, "DESTROY"},   {11425, "DESTROY"},
    {11426, "DESTROY"},   {11427, "DESTROY"},   {11428, "DESTROY"},   {11429, "DESTROY"},   {11430, "DESTROY"},
    {11431, "DESTROY"},   {11432, "DESTROY"},   {11433, "DESTROY"},   {11434, "DESTROY"},   {11435, "DESTROY"},
    {11436, "DESTROY"},   {11437, "DESTROY"},   {11438, "DESTROY"},   {11439, "DESTROY"},   {11440, "DESTROY"},
    {11441, "DESTROY"},   {11442, "DESTROY"},   {11443, "DESTROY"},   {11444, "DESTROY"},   {11445, "DESTROY"},
    {11446, "DESTROY"},   {11447, "DESTROY"},   {11448, "DESTROY"},   {11449, "DESTROY"},   {11450, "DESTROY"},
    {11451, "DESTROY"},   {11452, "DESTROY"},   {11453, "DESTROY"},   {11454, "DESTROY"},   {11455, "DESTROY"},
    {11456, "DESTROY"},   {11457, "DESTROY"},   {11458, "DESTROY"},   {11459, "DESTROY"},   {11460, "DESTROY"},
    {11461, "DESTROY"},   {11462, "DESTROY"},   {11463, "DESTROY"},   {11464, "DESTROY"},   {11465, "DESTROY"},
    {11466, "DESTROY"},   {11467, "DESTROY"},   {11468, "DESTROY"},   {12371, "DESTROY"},   {12372, "DESTROY"},
    {12373, "DESTROY"},   {12374, "DESTROY"},   {12375, "DESTROY"},   {12376, "DESTROY"},   {12377, "DESTROY"},
    {12378, "DESTROY"},   {12379, "DESTROY"},   {12380, "DESTROY"},   {12381, "DESTROY"},   {12382, "DESTROY"},
    {12383, "DESTROY"},   {12384, "DESTROY"},   {12385, "DESTROY"},   {12386, "DESTROY"},   {12387, "DESTROY"},
    {12388, "DESTROY"},   {12389, "DESTROY"},   {12390, "DESTROY"},   {12391, "DESTROY"},   {12392, "DESTROY"},
    {12393, "DESTROY"},   {12394, "DESTROY"},   {12395, "DESTROY"},   {12396, "DESTROY"},   {12397, "DESTROY"},
    {12398, "DESTROY"},   {12399, "DESTROY"},   {12400, "DESTROY"},   {12401, "DESTROY"},   {12402, "DESTROY"},
    {12403, "DESTROY"},   {12404, "DESTROY"},   {12405, "DESTROY"},   {12406, "DESTROY"},   {12407, "DESTROY"},
    {12408, "DESTROY"},   {12409, "DESTROY"},   {12410, "DESTROY"},   {12411, "DESTROY"},   {12412, "DESTROY"},
    {12413, "DESTROY"},   {12414, "DESTROY"},   {12415, "DESTROY"},   {12416, "DESTROY"},   {12417, "DESTROY"},
    {12418, "DESTROY"},   {12419, "DESTROY"},   {12420, "DESTROY"},   {12421, "DESTROY"},   {12422, "DESTROY"},
    {12423, "DESTROY"},   {12424, "DESTROY"},   {12425, "DESTROY"},   {12426, "DESTROY"},   {12427, "DESTROY"},
    {12428, "DESTROY"},   {12429, "DESTROY"},   {12430, "DESTROY"},   {12431, "DESTROY"},   {12432, "DESTROY"},
    {12433, "DESTROY"},   {12434, "DESTROY"},   {12435, "DESTROY"},   {12436, "DESTROY"},   {12437, "DESTROY"},
    {12438, "DESTROY"},   {12439, "DESTROY"},   {12440, "DESTROY"},   {12441, "DESTROY"},   {12442, "DESTROY"},
    {12443, "DESTROY"},   {12444, "DESTROY"},   {12445, "DESTROY"},   {12446, "DESTROY"},   {12447, "DESTROY"},
    {12448, "DESTROY"},   {12449, "DESTROY"},   {12450, "DESTROY"},   {12451, "DESTROY"},   {12452, "DESTROY"},
    {12453, "DESTROY"},   {12454, "DESTROY"},   {12455, "DESTROY"},   {12456, "DESTROY"},   {12457, "DESTROY"},
    {12458, "DESTROY"},   {12459, "DESTROY"},   {12460, "DESTROY"},   {12461, "DESTROY"},   {12462, "DESTROY"},
    {12463, "DESTROY"},   {12464, "DESTROY"},   {12465, "DESTROY"},   {12466, "DESTROY"},   {12467, "DESTROY"},
    {12468, "DESTROY"},   {12469, "DESTROY"},   {12470, "DESTROY"},   {12471, "DESTROY"},   {12472, "DESTROY"},
    {12473, "DESTROY"},   {12474, "DESTROY"},   {12475, "DESTROY"},   {12476, "DESTROY"},   {12477, "DESTROY"},
    {12478, "DESTROY"},   {12479, "DESTROY"},   {12480, "DESTROY"},   {12481, "DESTROY"},   {12482, "DESTROY"},
    {12483, "DESTROY"},   {12484, "DESTROY"},   {12485, "DESTROY"},   {12486, "DESTROY"},   {12487, "DESTROY"},
    {12488, "DESTROY"},   {12489, "DESTROY"},   {12490, "DESTROY"},   {12491, "DESTROY"},   {12492, "DESTROY"},
    {12493, "DESTROY"},   {12494, "DESTROY"},   {12495, "DESTROY"},   {12496, "DESTROY"},   {12497, "DESTROY"},
    {12498, "DESTROY"},   {12499, "DESTROY"},   {12500, "DESTROY"},   {12501, "DESTROY"},   {12502, "DESTROY"},
    {12503, "DESTROY"},   {12504, "DESTROY"},   {12505, "DESTROY"},   {12506, "DESTROY"},   {12507, "DESTROY"},
    {12508, "DESTROY"},   {12509, "DESTROY"},   {12510, "DESTROY"},   {12511, "DESTROY"},   {12512, "DESTROY"},
    {12513, "DESTROY"},   {12514, "DESTROY"},   {12515, "DESTROY"},   {12516, "DESTROY"},   {12517, "DESTROY"},
    {12518, "DESTROY"},   {12519, "DESTROY"},   {12520, "DESTROY"},   {12521, "DESTROY"},   {12522, "DESTROY"},
    {12523, "DESTROY"},   {12524, "DESTROY"},   {12525, "DESTROY"},   {12526, "DESTROY"},   {12527, "DESTROY"},
    {12528, "DESTROY"},   {12529, "DESTROY"},   {12530, "DESTROY"},   {12531, "DESTROY"},   {12532, "DESTROY"},
    {12533, "DESTROY"},   {12534, "DESTROY"},   {12535, "DESTROY"},   {12536, "DESTROY"},   {12537, "DESTROY"},
    {12538, "DESTROY"},   {12539, "DESTROY"},   {12540, "DESTROY"},   {12541, "DESTROY"},   {12542, "DESTROY"},
    {12543, "DESTROY"},   {12544, "DESTROY"},   {12545, "DESTROY"},   {12546, "DESTROY"},   {12547, "DESTROY"},
    {12548, "DESTROY"},   {12549, "DESTROY"},   {12550, "DESTROY"},   {12551, "DESTROY"},   {12552, "DESTROY"},
    {12553, "DESTROY"},   {12554, "DESTROY"},   {12555, "DESTROY"},   {12556, "DESTROY"},   {12557, "DESTROY"},
    {12558, "DESTROY"},   {12559, "DESTROY"},   {12560, "DESTROY"},   {12561, "DESTROY"},   {12562, "DESTROY"},
    {12563, "DESTROY"},   {12564, "DESTROY"},   {12565, "DESTROY"},   {12566, "DESTROY"},   {12567, "DESTROY"},
    {12568, "DESTROY"},   {12569, "DESTROY"},   {12570, "DESTROY"},   {12571, "DESTROY"},   {12572, "DESTROY"},
    {12573, "DESTROY"},   {12574, "DESTROY"},   {12575, "DESTROY"},   {12576, "DESTROY"},   {12577, "DESTROY"},
    {12578, "DESTROY"},   {12579, "DESTROY"},   {12580, "DESTROY"},   {12581, "DESTROY"},   {12582, "DESTROY"},
    {12583, "DESTROY"},   {12584, "DESTROY"},   {12585, "DESTROY"},   {12586, "DESTROY"},   {12587, "DESTROY"},
    {12588, "DESTROY"},   {12589, "DESTROY"},   {12590, "DESTROY"},   {12591, "DESTROY"},   {12592, "DESTROY"},
    {12593, "DESTROY"},   {12594, "DESTROY"},   {12595, "DESTROY"},   {12596, "DESTROY"},   {12597, "DESTROY"},
    {12598, "DESTROY"},   {12599, "DESTROY"},   {12600, "DESTROY"},   {12601, "DESTROY"},   {12602, "DESTROY"},
    {12603, "DESTROY"},   {12604, "DESTROY"},   {12605, "DESTROY"},   {12606, "DESTROY"},   {12607, "DESTROY"},
    {12608, "DESTROY"},   {12609, "DESTROY"},   {12610, "DESTROY"},   {12611, "DESTROY"},   {12612, "DESTROY"},
    {12613, "DESTROY"},   {12614, "DESTROY"},   {12615, "DESTROY"},   {12616, "DESTROY"},   {12617, "DESTROY"},
    {12618, "DESTROY"},   {12619, "DESTROY"},   {12620, "DESTROY"},   {12621, "DESTROY"},   {12622, "DESTROY"},
    {12623, "DESTROY"},   {12624, "DESTROY"},   {12625, "DESTROY"},   {12626, "DESTROY"},   {12627, "DESTROY"},
    {12628, "DESTROY"},   {12629, "DESTROY"},   {12630, "DESTROY"},   {12631, "DESTROY"},   {12632, "DESTROY"},
    {12633, "DESTROY"},   {12634, "DESTROY"},   {12635, "DESTROY"},   {12636, "DESTROY"},   {12637, "DESTROY"},
    {12638, "DESTROY"},   {12639, "DESTROY"},   {12640, "DESTROY"},   {12641, "DESTROY"},   {12642, "DESTROY"},
    {12643, "DESTROY"},   {12644, "DESTROY"},   {12645, "DESTROY"},   {12646, "DESTROY"},   {12647, "DESTROY"},
    {12648, "DESTROY"},   {12649, "DESTROY"},   {12650, "DESTROY"},   {12651, "DESTROY"},   {12652, "DESTROY"},
    {12653, "DESTROY"},   {12654, "DESTROY"},   {12655, "DESTROY"},   {12656, "DESTROY"},   {12657, "DESTROY"},
    {12658, "DESTROY"},   {12659, "DESTROY"},   {12660, "DESTROY"},   {12661, "DESTROY"},   {12662, "DESTROY"},
    {12663, "DESTROY"},   {12664, "DESTROY"},   {12665, "DESTROY"},   {12666, "DESTROY"},   {12667, "DESTROY"},
    {12668, "DESTROY"},   {12669, "DESTROY"},   {12670, "DESTROY"},   {12671, "DESTROY"},   {12672, "DESTROY"},
    {12673, "DESTROY"},   {12674, "DESTROY"},   {12675, "DESTROY"},   {12676, "DESTROY"},   {12677, "DESTROY"},
    {12678, "DESTROY"},   {12679, "DESTROY"},   {12680, "DESTROY"},   {12681, "DESTROY"},   {12682, "DESTROY"},
    {12683, "DESTROY"},   {12684, "DESTROY"},   {12685, "DESTROY"},   {12686, "DESTROY"},   {12687, "DESTROY"},
    {12688, "DESTROY"},   {12689, "DESTROY"},   {12690, "DESTROY"},   {12691, "DESTROY"},   {12692, "DESTROY"},
    {12693, "DESTROY"},   {12694, "DESTROY"},   {12695, "DESTROY"},   {12696, "DESTROY"},   {12697, "DESTROY"},
    {12698, "DESTROY"},   {12699, "DESTROY"},   {12700, "DESTROY"},   {12701, "DESTROY"},   {12702, "DESTROY"},
    {12703, "DESTROY"},   {12704, "DESTROY"},   {12705, "DESTROY"},   {12706, "DESTROY"},   {12707, "DESTROY"},
    {12708, "DESTROY"},   {12709, "DESTROY"},   {12710, "DESTROY"},   {12711, "DESTROY"},   {12712, "DESTROY"},
    {12713, "DESTROY"},   {12714, "DESTROY"},   {12715, "DESTROY"},   {12716, "DESTROY"},   {12717, "DESTROY"},
    {12718, "DESTROY"},   {12719, "DESTROY"},   {12720, "DESTROY"},   {12721, "DESTROY"},   {12722, "DESTROY"},
    {12723, "DESTROY"},   {12724, "DESTROY"},   {12725, "DESTROY"},   {12726, "DESTROY"},   {12727, "DESTROY"},
    {12728, "DESTROY"},   {12729, "DESTROY"},   {12730, "DESTROY"},   {12731, "DESTROY"},   {12732, "DESTROY"},
    {12733, "DESTROY"},   {12734, "DESTROY"},   {12735, "DESTROY"},   {12736, "DESTROY"},   {12737, "DESTROY"},
    {12738, "DESTROY"},   {12739, "DESTROY"},   {12740, "DESTROY"},   {12741, "DESTROY"},   {12742, "DESTROY"},
    {12743, "DESTROY"},   {12744, "DESTROY"},   {12745, "DESTROY"},   {12746, "DESTROY"},   {12747, "DESTROY"},
    {12748, "DESTROY"},   {12749, "DESTROY"},   {12750, "DESTROY"},   {12751, "DESTROY"},   {12752, "DESTROY"},
    {12753, "DESTROY"},   {12754, "DESTROY"},   {12755, "DESTROY"},   {12756, "DESTROY"},   {12757, "DESTROY"},
    {12758, "DESTROY"},   {12759, "DESTROY"},   {12760, "DESTROY"},   {12761, "DESTROY"},   {12762, "DESTROY"},
    {12763, "DESTROY"},   {12764, "DESTROY"},   {12765, "DESTROY"},   {12766, "DESTROY"},   {12767, "DESTROY"},
    {12768, "DESTROY"},   {12769, "DESTROY"},   {12770, "DESTROY"},   {12771, "DESTROY"},   {12772, "DESTROY"},
    {12773, "DESTROY"},   {12774, "DESTROY"},   {12775, "DESTROY"},   {12776, "DESTROY"},   {12777, "DESTROY"},
    {12778, "DESTROY"},   {12779, "DESTROY"},   {12780, "DESTROY"},   {12781, "DESTROY"},   {12782, "DESTROY"},
    {12783, "DESTROY"},   {12784, "DESTROY"},   {12785, "DESTROY"},   {12786, "DESTROY"},   {12787, "DESTROY"},
    {12788, "DESTROY"},   {12789, "DESTROY"},   {12790, "DESTROY"},   {12791, "DESTROY"},   {12792, "DESTROY"},
    {12793, "DESTROY"},   {12794, "DESTROY"},   {12795, "DESTROY"},   {12796, "DESTROY"},   {12797, "DESTROY"},
    {12798, "DESTROY"},   {12799, "DESTROY"},   {12800, "DESTROY"},   {12801, "DESTROY"},   {12802, "DESTROY"},
    {12803, "DESTROY"},   {12804, "DESTROY"},   {12805, "DESTROY"},   {12806, "DESTROY"},   {12807, "DESTROY"},
    {12808, "DESTROY"},   {12809, "DESTROY"},   {12810, "DESTROY"},   {12811, "DESTROY"},   {12812, "DESTROY"},
    {12813, "DESTROY"},   {12814, "DESTROY"},   {12815, "DESTROY"},   {12816, "DESTROY"},   {12817, "DESTROY"},
    {12818, "DESTROY"},   {12819, "DESTROY"},   {12820, "DESTROY"},   {12821, "DESTROY"},   {12822, "DESTROY"},
    {12823, "DESTROY"},   {12824, "DESTROY"},   {12825, "DESTROY"},   {12826, "DESTROY"},   {12827, "DESTROY"},
    {12828, "DESTROY"},   {12829, "DESTROY"},   {12830, "DESTROY"},   {12831, "DESTROY"},   {12832, "DESTROY"},
    {12833, "DESTROY"},   {12834, "DESTROY"},   {12835, "DESTROY"},   {12836, "DESTROY"},   {12837, "DESTROY"},
    {12838, "DESTROY"},   {12839, "DESTROY"},   {12840, "DESTROY"},   {12841, "DESTROY"},   {12842, "DESTROY"},
    {12843, "DESTROY"},   {12844, "DESTROY"},   {12845, "DESTROY"},   {12846, "DESTROY"},   {12847, "DESTROY"},
    {12848, "DESTROY"},   {12849, "DESTROY"},   {12850, "DESTROY"},   {12851, "DESTROY"},   {12852, "DESTROY"},
    {12853, "DESTROY"},   {12854, "DESTROY"},   {12855, "DESTROY"},   {12856, "DESTROY"},   {12857, "DESTROY"},
    {12858, "DESTROY"},   {12859, "DESTROY"},   {12860, "DESTROY"},   {12861, "DESTROY"},   {12862, "DESTROY"},
    {12863, "DESTROY"},   {12864, "DESTROY"},   {12865, "DESTROY"},   {12866, "DESTROY"},   {12867, "DESTROY"},
    {12868, "DESTROY"},   {12869, "DESTROY"},   {12870, "DESTROY"},   {12871, "DESTROY"},   {12872, "DESTROY"},
    {12873, "DESTROY"},   {12874, "DESTROY"},   {12875, "DESTROY"},   {12876, "DESTROY"},   {12877, "DESTROY"},
    {12878, "DESTROY"},   {12879, "DESTROY"},   {12880, "DESTROY"},   {12881, "DESTROY"},   {12882, "DESTROY"},
    {12883, "DESTROY"},   {12884, "DESTROY"},   {12885, "DESTROY"},   {12886, "DESTROY"},   {12887, "DESTROY"},
    {12888, "DESTROY"},   {12889, "DESTROY"},   {12890, "DESTROY"},   {12891, "DESTROY"},   {12892, "DESTROY"},
    {12893, "DESTROY"},   {12894, "DESTROY"},   {12895, "DESTROY"},   {12896, "DESTROY"},   {12897, "DESTROY"},
    {12898, "DESTROY"},   {12899, "DESTROY"},   {12900, "DESTROY"},   {12901, "DESTROY"},   {12902, "DESTROY"},
    {12903, "DESTROY"},   {12904, "DESTROY"},   {12905, "DESTROY"},   {12906, "DESTROY"},   {12907, "DESTROY"},
    {12908, "DESTROY"},   {12909, "DESTROY"},   {12910, "DESTROY"},   {12911, "DESTROY"},   {12912, "DESTROY"},
    {12913, "DESTROY"},   {12914, "DESTROY"},   {12915, "DESTROY"},   {12916, "DESTROY"},   {12917, "DESTROY"},
    {12918, "DESTROY"},   {12919, "DESTROY"},   {12920, "DESTROY"},   {12921, "DESTROY"},   {12922, "DESTROY"},
    {12923, "DESTROY"},   {12924, "DESTROY"},   {12925, "DESTROY"},   {12926, "DESTROY"},   {12927, "DESTROY"},
    {12928, "DESTROY"},   {12929, "DESTROY"},   {12930, "DESTROY"},   {12931, "DESTROY"},   {12932, "DESTROY"},
    {12933, "DESTROY"},   {12934, "DESTROY"},   {12935, "DESTROY"},   {12936, "DESTROY"},   {12937, "DESTROY"},
    {12938, "DESTROY"},   {12939, "DESTROY"},   {12940, "DESTROY"},   {12941, "DESTROY"},   {12942, "DESTROY"},
    {12943, "DESTROY"},   {12944, "DESTROY"},   {12945, "DESTROY"},   {12946, "DESTROY"},   {12947, "DESTROY"},
    {12948, "DESTROY"},   {12949, "DESTROY"},   {12950, "DESTROY"},   {12951, "DESTROY"},   {12952, "DESTROY"},
    {12953, "DESTROY"},   {12954, "DESTROY"},   {12955, "DESTROY"},   {12956, "DESTROY"},   {12957, "DESTROY"},
    {12958, "DESTROY"},   {12959, "DESTROY"},   {12960, "DESTROY"},   {12961, "DESTROY"},   {12962, "BLOCK"},
    {12963, "BLOCK"},     {12964, "BLOCK"},     {12965, "BLOCK"},     {12966, "BLOCK"},     {12967, "BLOCK"},
    {12968, "BLOCK"},     {12969, "BLOCK"},     {12970, "BLOCK"},     {12971, "BLOCK"},     {12972, "BLOCK"},
    {12973, "BLOCK"},     {12998, "DESTROY"},   {12999, "DESTROY"},   {13000, "DESTROY"},   {13001, "DESTROY"},
    {13002, "DESTROY"},   {13003, "DESTROY"},   {13004, "DESTROY"},   {13005, "DESTROY"},   {13006, "DESTROY"},
    {13007, "DESTROY"},   {13008, "DESTROY"},   {13009, "DESTROY"},   {13010, "DESTROY"},   {13011, "DESTROY"},
    {13012, "DESTROY"},   {13013, "DESTROY"},   {13014, "DESTROY"},   {13015, "DESTROY"},   {13016, "DESTROY"},
    {13017, "DESTROY"},   {13018, "DESTROY"},   {13019, "DESTROY"},   {13020, "DESTROY"},   {13021, "DESTROY"},
    {13022, "DESTROY"},   {13023, "DESTROY"},   {13024, "DESTROY"},   {13025, "DESTROY"},   {13026, "DESTROY"},
    {13027, "DESTROY"},   {13028, "DESTROY"},   {13029, "DESTROY"},   {13030, "DESTROY"},   {13031, "DESTROY"},
    {13032, "DESTROY"},   {13033, "DESTROY"},   {13034, "DESTROY"},   {13035, "DESTROY"},   {13036, "DESTROY"},
    {13037, "DESTROY"},   {13038, "DESTROY"},   {13039, "DESTROY"},   {13040, "DESTROY"},   {13041, "DESTROY"},
    {13042, "DESTROY"},   {13043, "DESTROY"},   {13044, "DESTROY"},   {13045, "DESTROY"},   {14380, "BLOCK"},
    {14381, "BLOCK"},     {14762, "DESTROY"},   {14763, "DESTROY"},   {14764, "DESTROY"},   {14765, "DESTROY"},
    {14766, "DESTROY"},   {14767, "DESTROY"},   {14768, "DESTROY"},   {14769, "DESTROY"},   {14770, "DESTROY"},
    {14771, "DESTROY"},   {14772, "DESTROY"},   {14773, "DESTROY"},   {15971, "DESTROY"},   {15972, "DESTROY"},
    {15973, "DESTROY"},   {15974, "DESTROY"},   {15975, "DESTROY"},   {15976, "DESTROY"},   {15977, "DESTROY"},
    {15978, "DESTROY"},   {15979, "DESTROY"},   {15980, "DESTROY"},   {15981, "DESTROY"},   {15982, "DESTROY"},
    {15983, "DESTROY"},   {15984, "DESTROY"},   {15985, "DESTROY"},   {15986, "DESTROY"},   {15987, "DESTROY"},
    {15988, "DESTROY"},   {15989, "DESTROY"},   {15990, "DESTROY"},   {15991, "DESTROY"},   {15992, "DESTROY"},
    {15993, "DESTROY"},   {15994, "DESTROY"},   {15995, "DESTROY"},   {15996, "DESTROY"},   {15997, "DESTROY"},
    {15998, "DESTROY"},   {15999, "DESTROY"},   {16000, "DESTROY"},   {16001, "DESTROY"},   {16002, "DESTROY"},
    {16003, "DESTROY"},   {16004, "DESTROY"},   {16005, "DESTROY"},   {16006, "DESTROY"},   {16007, "DESTROY"},
    {16008, "DESTROY"},   {16009, "DESTROY"},   {16010, "DESTROY"},   {16011, "DESTROY"},   {16012, "DESTROY"},
    {16013, "DESTROY"},   {16014, "DESTROY"},   {16015, "DESTROY"},   {16016, "DESTROY"},   {16017, "DESTROY"},
    {16018, "DESTROY"},   {16019, "DESTROY"},   {16020, "DESTROY"},   {16021, "DESTROY"},   {16022, "DESTROY"},
    {16023, "DESTROY"},   {16024, "DESTROY"},   {16025, "DESTROY"},   {16026, "DESTROY"},   {16027, "DESTROY"},
    {16028, "DESTROY"},   {16029, "DESTROY"},   {16030, "DESTROY"},   {16031, "DESTROY"},   {16032, "DESTROY"},
    {16033, "DESTROY"},   {16034, "DESTROY"},   {16035, "DESTROY"},   {16036, "DESTROY"},   {16037, "DESTROY"},
    {16038, "DESTROY"},   {16039, "DESTROY"},   {16040, "DESTROY"},   {16041, "DESTROY"},   {16042, "DESTROY"},
    {16043, "DESTROY"},   {16044, "DESTROY"},   {16045, "DESTROY"},   {16046, "DESTROY"},   {16047, "DESTROY"},
    {16048, "DESTROY"},   {16049, "DESTROY"},   {16050, "DESTROY"},   {16051, "DESTROY"},   {16052, "DESTROY"},
    {16053, "DESTROY"},   {16054, "DESTROY"},   {16055, "DESTROY"},   {16056, "DESTROY"},   {16057, "DESTROY"},
    {16058, "DESTROY"},   {16059, "DESTROY"},   {16060, "DESTROY"},   {16061, "DESTROY"},   {16062, "DESTROY"},
    {16063, "DESTROY"},   {16064, "DESTROY"},   {16065, "DESTROY"},   {16066, "DESTROY"},   {16067, "DESTROY"},
    {16068, "DESTROY"},   {16069, "DESTROY"},   {16070, "DESTROY"},   {16071, "DESTROY"},   {16072, "DESTROY"},
    {16073, "DESTROY"},   {16074, "DESTROY"},   {16075, "DESTROY"},   {16076, "DESTROY"},   {16077, "DESTROY"},
    {16078, "DESTROY"},   {16079, "DESTROY"},   {16080, "DESTROY"},   {16081, "DESTROY"},   {16082, "DESTROY"},
    {16083, "DESTROY"},   {16084, "DESTROY"},   {16085, "DESTROY"},   {16086, "DESTROY"},   {16087, "DESTROY"},
    {16088, "DESTROY"},   {16089, "DESTROY"},   {16090, "DESTROY"},   {16091, "DESTROY"},   {16092, "DESTROY"},
    {16093, "DESTROY"},   {16094, "DESTROY"},   {16095, "DESTROY"},   {16096, "DESTROY"},   {16097, "DESTROY"},
    {16098, "DESTROY"},   {16099, "DESTROY"},   {16100, "DESTROY"},   {16101, "DESTROY"},   {16102, "DESTROY"},
    {16103, "DESTROY"},   {16104, "DESTROY"},   {16105, "DESTROY"},   {16106, "DESTROY"},   {16107, "DESTROY"},
    {16108, "DESTROY"},   {16109, "DESTROY"},   {16110, "DESTROY"},   {16111, "DESTROY"},   {16112, "DESTROY"},
    {16113, "DESTROY"},   {16114, "DESTROY"},   {16115, "DESTROY"},   {16116, "DESTROY"},   {16117, "DESTROY"},
    {16118, "DESTROY"},   {16119, "DESTROY"},   {16120, "DESTROY"},   {16121, "DESTROY"},   {16122, "DESTROY"},
    {16123, "DESTROY"},   {16124, "DESTROY"},   {16125, "DESTROY"},   {16126, "DESTROY"},   {16127, "DESTROY"},
    {16128, "DESTROY"},   {16129, "DESTROY"},   {16130, "DESTROY"},   {16131, "DESTROY"},   {16132, "DESTROY"},
    {16133, "DESTROY"},   {16134, "DESTROY"},   {16135, "DESTROY"},   {16136, "DESTROY"},   {16137, "DESTROY"},
    {16138, "DESTROY"},   {16139, "DESTROY"},   {16140, "DESTROY"},   {16141, "DESTROY"},   {16142, "DESTROY"},
    {16143, "DESTROY"},   {16144, "DESTROY"},   {16145, "DESTROY"},   {16146, "DESTROY"},   {16147, "DESTROY"},
    {16148, "DESTROY"},   {16149, "DESTROY"},   {16150, "DESTROY"},   {16151, "DESTROY"},   {16152, "DESTROY"},
    {16153, "DESTROY"},   {16154, "DESTROY"},   {16155, "DESTROY"},   {16156, "DESTROY"},   {16157, "DESTROY"},
    {16158, "DESTROY"},   {16159, "DESTROY"},   {16160, "DESTROY"},   {16161, "DESTROY"},   {16162, "DESTROY"},
    {16163, "DESTROY"},   {16164, "DESTROY"},   {16165, "DESTROY"},   {16166, "DESTROY"},   {16167, "DESTROY"},
    {16168, "DESTROY"},   {16169, "DESTROY"},   {16170, "DESTROY"},   {16171, "DESTROY"},   {16172, "DESTROY"},
    {16173, "DESTROY"},   {16174, "DESTROY"},   {16175, "DESTROY"},   {16176, "DESTROY"},   {16177, "DESTROY"},
    {16178, "DESTROY"},   {16179, "DESTROY"},   {16180, "DESTROY"},   {16181, "DESTROY"},   {16182, "DESTROY"},
    {16183, "DESTROY"},   {16184, "DESTROY"},   {16185, "DESTROY"},   {16186, "DESTROY"},   {16187, "DESTROY"},
    {16188, "DESTROY"},   {16189, "DESTROY"},   {16190, "DESTROY"},   {16191, "DESTROY"},   {16192, "DESTROY"},
    {16193, "DESTROY"},   {16194, "DESTROY"},   {16195, "DESTROY"},   {16196, "DESTROY"},   {16197, "DESTROY"},
    {16198, "DESTROY"},   {16199, "DESTROY"},   {16200, "DESTROY"},   {16201, "DESTROY"},   {16202, "DESTROY"},
    {16203, "DESTROY"},   {16204, "DESTROY"},   {16205, "DESTROY"},   {16206, "DESTROY"},   {16207, "DESTROY"},
    {16208, "DESTROY"},   {16209, "DESTROY"},   {16210, "DESTROY"},   {16211, "DESTROY"},   {16212, "DESTROY"},
    {16213, "DESTROY"},   {16214, "DESTROY"},   {16215, "DESTROY"},   {16216, "DESTROY"},   {16217, "DESTROY"},
    {16218, "DESTROY"},   {16219, "DESTROY"},   {16220, "DESTROY"},   {16221, "DESTROY"},   {16222, "DESTROY"},
    {16223, "DESTROY"},   {16224, "DESTROY"},   {16225, "DESTROY"},   {16226, "DESTROY"},   {16227, "DESTROY"},
    {16228, "DESTROY"},   {16229, "DESTROY"},   {16230, "DESTROY"},   {16231, "DESTROY"},   {16232, "DESTROY"},
    {16233, "DESTROY"},   {16234, "DESTROY"},   {16235, "DESTROY"},   {16236, "DESTROY"},   {16237, "DESTROY"},
    {16238, "DESTROY"},   {16239, "DESTROY"},   {16240, "DESTROY"},   {16241, "DESTROY"},   {16242, "DESTROY"},
    {16243, "DESTROY"},   {16244, "DESTROY"},   {16245, "DESTROY"},   {16246, "DESTROY"},   {16247, "DESTROY"},
    {16248, "DESTROY"},   {16249, "DESTROY"},   {16250, "DESTROY"},   {16251, "DESTROY"},   {16252, "DESTROY"},
    {16253, "DESTROY"},   {16254, "DESTROY"},   {16255, "DESTROY"},   {16256, "DESTROY"},   {16257, "DESTROY"},
    {16258, "DESTROY"},   {16259, "DESTROY"},   {16260, "DESTROY"},   {16261, "DESTROY"},   {16262, "DESTROY"},
    {16263, "DESTROY"},   {16264, "DESTROY"},   {16265, "DESTROY"},   {16266, "DESTROY"},   {16267, "DESTROY"},
    {16268, "DESTROY"},   {16269, "DESTROY"},   {16270, "DESTROY"},   {16271, "DESTROY"},   {16272, "DESTROY"},
    {16273, "DESTROY"},   {16274, "DESTROY"},   {16275, "DESTROY"},   {16276, "DESTROY"},   {16277, "DESTROY"},
    {16278, "DESTROY"},   {16279, "DESTROY"},   {16280, "DESTROY"},   {16281, "DESTROY"},   {16282, "DESTROY"},
    {16283, "DESTROY"},   {16284, "DESTROY"},   {16285, "DESTROY"},   {16286, "DESTROY"},   {16287, "DESTROY"},
    {16288, "DESTROY"},   {16289, "DESTROY"},   {16290, "DESTROY"},   {16291, "DESTROY"},   {16292, "DESTROY"},
    {16293, "DESTROY"},   {16294, "DESTROY"},   {16295, "DESTROY"},   {16296, "DESTROY"},   {16297, "DESTROY"},
    {16298, "DESTROY"},   {16299, "DESTROY"},   {16300, "DESTROY"},   {16301, "DESTROY"},   {16302, "DESTROY"},
    {16303, "DESTROY"},   {16304, "DESTROY"},   {16305, "DESTROY"},   {16306, "DESTROY"},   {16307, "DESTROY"},
    {16308, "DESTROY"},   {16309, "DESTROY"},   {16310, "DESTROY"},   {16311, "DESTROY"},   {16312, "DESTROY"},
    {16313, "DESTROY"},   {16314, "DESTROY"},   {16315, "DESTROY"},   {16316, "DESTROY"},   {16317, "DESTROY"},
    {16318, "DESTROY"},   {16319, "DESTROY"},   {16320, "DESTROY"},   {16321, "DESTROY"},   {16322, "DESTROY"},
    {16323, "DESTROY"},   {16324, "DESTROY"},   {16325, "DESTROY"},   {16326, "DESTROY"},   {16327, "DESTROY"},
    {16328, "DESTROY"},   {16329, "DESTROY"},   {16330, "DESTROY"},   {16331, "DESTROY"},   {16332, "DESTROY"},
    {16333, "DESTROY"},   {16334, "DESTROY"},   {16335, "DESTROY"},   {16336, "DESTROY"},   {16337, "DESTROY"},
    {16338, "DESTROY"},   {16339, "DESTROY"},   {16340, "DESTROY"},   {16341, "DESTROY"},   {16342, "DESTROY"},
    {16343, "DESTROY"},   {16344, "DESTROY"},   {16345, "DESTROY"},   {16346, "DESTROY"},   {16347, "DESTROY"},
    {16348, "DESTROY"},   {16349, "DESTROY"},   {16350, "DESTROY"},   {16351, "DESTROY"},   {16352, "DESTROY"},
    {16353, "DESTROY"},   {16354, "DESTROY"},   {16355, "DESTROY"},   {16356, "DESTROY"},   {16357, "DESTROY"},
    {16358, "DESTROY"},   {16359, "DESTROY"},   {16360, "DESTROY"},   {16361, "DESTROY"},   {16362, "DESTROY"},
    {16363, "DESTROY"},   {16364, "DESTROY"},   {16365, "DESTROY"},   {16366, "DESTROY"},   {16367, "DESTROY"},
    {16368, "DESTROY"},   {16369, "DESTROY"},   {16370, "DESTROY"},   {16371, "DESTROY"},   {16372, "DESTROY"},
    {16373, "DESTROY"},   {16374, "DESTROY"},   {16375, "DESTROY"},   {16376, "DESTROY"},   {16377, "DESTROY"},
    {16378, "DESTROY"},   {16379, "DESTROY"},   {16380, "DESTROY"},   {16381, "DESTROY"},   {16382, "DESTROY"},
    {16383, "DESTROY"},   {16384, "DESTROY"},   {16385, "DESTROY"},   {16386, "DESTROY"},   {16387, "DESTROY"},
    {16388, "DESTROY"},   {16389, "DESTROY"},   {16390, "DESTROY"},   {16391, "DESTROY"},   {16392, "DESTROY"},
    {16393, "DESTROY"},   {16394, "DESTROY"},   {16395, "DESTROY"},   {16396, "DESTROY"},   {16397, "DESTROY"},
    {16398, "DESTROY"},   {16399, "DESTROY"},   {16400, "DESTROY"},   {16401, "DESTROY"},   {16402, "DESTROY"},
    {16403, "DESTROY"},   {16404, "DESTROY"},   {16405, "DESTROY"},   {16406, "DESTROY"},   {16407, "DESTROY"},
    {16408, "DESTROY"},   {16409, "DESTROY"},   {16410, "DESTROY"},   {16411, "DESTROY"},   {16412, "DESTROY"},
    {16413, "DESTROY"},   {16414, "DESTROY"},   {16415, "DESTROY"},   {16416, "DESTROY"},   {16417, "DESTROY"},
    {16418, "DESTROY"},   {16419, "DESTROY"},   {16420, "DESTROY"},   {16421, "DESTROY"},   {16422, "DESTROY"},
    {16423, "DESTROY"},   {16424, "DESTROY"},   {16425, "DESTROY"},   {16426, "DESTROY"},   {16427, "DESTROY"},
    {16428, "DESTROY"},   {16429, "DESTROY"},   {16430, "DESTROY"},   {16431, "DESTROY"},   {16432, "DESTROY"},
    {16433, "DESTROY"},   {16434, "DESTROY"},   {16435, "DESTROY"},   {16436, "DESTROY"},   {16437, "DESTROY"},
    {16438, "DESTROY"},   {16439, "DESTROY"},   {16440, "DESTROY"},   {16441, "DESTROY"},   {16442, "DESTROY"},
    {16443, "DESTROY"},   {16444, "DESTROY"},   {16445, "DESTROY"},   {16446, "DESTROY"},   {16447, "DESTROY"},
    {16448, "DESTROY"},   {16449, "DESTROY"},   {16450, "DESTROY"},   {16451, "DESTROY"},   {16452, "DESTROY"},
    {16453, "DESTROY"},   {16454, "DESTROY"},   {16455, "DESTROY"},   {16456, "DESTROY"},   {16457, "DESTROY"},
    {16458, "DESTROY"},   {16459, "DESTROY"},   {16460, "DESTROY"},   {16461, "DESTROY"},   {16462, "DESTROY"},
    {16463, "DESTROY"},   {16464, "DESTROY"},   {16465, "DESTROY"},   {16466, "DESTROY"},   {16467, "DESTROY"},
    {16468, "DESTROY"},   {16469, "DESTROY"},   {16470, "DESTROY"},   {16471, "DESTROY"},   {16472, "DESTROY"},
    {16473, "DESTROY"},   {16474, "DESTROY"},   {16475, "DESTROY"},   {16476, "DESTROY"},   {16477, "DESTROY"},
    {16478, "DESTROY"},   {16479, "DESTROY"},   {16480, "DESTROY"},   {16481, "DESTROY"},   {16482, "DESTROY"},
    {16483, "DESTROY"},   {16484, "DESTROY"},   {16485, "DESTROY"},   {16486, "DESTROY"},   {16487, "DESTROY"},
    {16488, "DESTROY"},   {16489, "DESTROY"},   {16490, "DESTROY"},   {16491, "DESTROY"},   {16492, "DESTROY"},
    {16493, "DESTROY"},   {16494, "DESTROY"},   {16495, "DESTROY"},   {16496, "DESTROY"},   {16497, "DESTROY"},
    {16498, "DESTROY"},   {16499, "DESTROY"},   {16500, "DESTROY"},   {16501, "DESTROY"},   {16502, "DESTROY"},
    {16503, "DESTROY"},   {16504, "DESTROY"},   {16505, "DESTROY"},   {16506, "DESTROY"},   {16507, "DESTROY"},
    {16508, "DESTROY"},   {16509, "DESTROY"},   {16510, "DESTROY"},   {16511, "DESTROY"},   {16512, "DESTROY"},
    {16513, "DESTROY"},   {16514, "DESTROY"},   {16515, "DESTROY"},   {16516, "DESTROY"},   {16517, "DESTROY"},
    {16518, "DESTROY"},   {16519, "DESTROY"},   {16520, "DESTROY"},   {16521, "DESTROY"},   {16522, "DESTROY"},
    {16523, "DESTROY"},   {16524, "DESTROY"},   {16525, "DESTROY"},   {16526, "DESTROY"},   {16527, "DESTROY"},
    {16528, "DESTROY"},   {16529, "DESTROY"},   {16530, "DESTROY"},   {16531, "DESTROY"},   {16532, "DESTROY"},
    {16533, "DESTROY"},   {16534, "DESTROY"},   {16535, "DESTROY"},   {16536, "DESTROY"},   {16537, "DESTROY"},
    {16538, "DESTROY"},   {16539, "DESTROY"},   {16540, "DESTROY"},   {16541, "DESTROY"},   {16542, "DESTROY"},
    {16543, "DESTROY"},   {16544, "DESTROY"},   {16545, "DESTROY"},   {16546, "DESTROY"},   {16547, "DESTROY"},
    {16548, "DESTROY"},   {16549, "DESTROY"},   {16550, "DESTROY"},   {16551, "DESTROY"},   {16552, "DESTROY"},
    {16553, "DESTROY"},   {16554, "DESTROY"},   {16555, "DESTROY"},   {16556, "DESTROY"},   {16557, "DESTROY"},
    {16558, "DESTROY"},   {16559, "DESTROY"},   {16560, "DESTROY"},   {16561, "DESTROY"},   {16562, "DESTROY"},
    {16563, "DESTROY"},   {16564, "DESTROY"},   {16565, "DESTROY"},   {16566, "DESTROY"},   {16567, "DESTROY"},
    {16568, "DESTROY"},   {16569, "DESTROY"},   {16570, "DESTROY"},   {16571, "DESTROY"},   {16572, "DESTROY"},
    {16573, "DESTROY"},   {16574, "DESTROY"},   {16575, "DESTROY"},   {16576, "DESTROY"},   {16577, "DESTROY"},
    {16578, "DESTROY"},   {16579, "DESTROY"},   {16580, "DESTROY"},   {16581, "DESTROY"},   {16582, "DESTROY"},
    {16583, "DESTROY"},   {16584, "DESTROY"},   {16585, "DESTROY"},   {16586, "DESTROY"},   {16587, "DESTROY"},
    {16588, "DESTROY"},   {16589, "DESTROY"},   {16590, "DESTROY"},   {16591, "DESTROY"},   {16592, "DESTROY"},
    {16593, "DESTROY"},   {16594, "DESTROY"},   {16595, "DESTROY"},   {16596, "DESTROY"},   {16597, "DESTROY"},
    {16598, "DESTROY"},   {16599, "DESTROY"},   {16600, "DESTROY"},   {16601, "DESTROY"},   {16602, "DESTROY"},
    {16603, "DESTROY"},   {16604, "DESTROY"},   {16605, "DESTROY"},   {16606, "DESTROY"},   {16607, "DESTROY"},
    {16608, "DESTROY"},   {16609, "DESTROY"},   {16610, "DESTROY"},   {16617, "DESTROY"},   {16618, "DESTROY"},
    {16619, "DESTROY"},   {16620, "DESTROY"},   {16621, "DESTROY"},   {16622, "DESTROY"},   {16623, "DESTROY"},
    {16624, "DESTROY"},   {16625, "DESTROY"},   {16626, "DESTROY"},   {16627, "DESTROY"},   {16628, "DESTROY"},
    {16629, "DESTROY"},   {16630, "DESTROY"},   {16631, "DESTROY"},   {16632, "DESTROY"},   {16633, "DESTROY"},
    {16634, "DESTROY"},   {16635, "DESTROY"},   {16636, "DESTROY"},   {16637, "DESTROY"},   {16638, "DESTROY"},
    {16639, "DESTROY"},   {16640, "DESTROY"},   {16641, "DESTROY"},   {16642, "DESTROY"},   {16643, "DESTROY"},
    {16644, "DESTROY"},   {16645, "DESTROY"},   {16646, "DESTROY"},   {16647, "DESTROY"},   {16648, "DESTROY"},
    {16649, "DESTROY"},   {16650, "DESTROY"},   {16651, "DESTROY"},   {16652, "DESTROY"},   {16653, "DESTROY"},
    {16654, "DESTROY"},   {16655, "DESTROY"},   {16656, "DESTROY"},   {16657, "DESTROY"},   {16658, "DESTROY"},
    {16659, "DESTROY"},   {16660, "DESTROY"},   {16661, "DESTROY"},   {16662, "DESTROY"},   {16663, "DESTROY"},
    {16664, "DESTROY"},   {16665, "DESTROY"},   {16666, "DESTROY"},   {16667, "DESTROY"},   {16668, "DESTROY"},
    {16669, "DESTROY"},   {16670, "DESTROY"},   {16671, "DESTROY"},   {16672, "DESTROY"},   {16673, "DESTROY"},
    {16674, "DESTROY"},   {16675, "DESTROY"},   {16676, "DESTROY"},   {16677, "DESTROY"},   {16678, "DESTROY"},
    {16679, "DESTROY"},   {16680, "DESTROY"},   {16681, "DESTROY"},   {16682, "DESTROY"},   {16683, "DESTROY"},
    {16684, "DESTROY"},   {16685, "DESTROY"},   {16686, "DESTROY"},   {16778, "DESTROY"},   {16779, "DESTROY"},
    {16780, "DESTROY"},   {16781, "DESTROY"},   {16782, "DESTROY"},   {16783, "DESTROY"},   {16784, "DESTROY"},
    {16785, "DESTROY"},   {16786, "DESTROY"},   {16787, "DESTROY"},   {16788, "DESTROY"},   {16789, "DESTROY"},
    {16790, "DESTROY"},   {16791, "DESTROY"},   {16792, "DESTROY"},   {16793, "DESTROY"},   {16794, "DESTROY"},
    {16795, "DESTROY"},   {16797, "BLOCK"},     {16832, "DESTROY"},   {16845, "DESTROY"},   {16846, "DESTROY"},
    {16847, "DESTROY"},   {16848, "DESTROY"},   {16849, "DESTROY"},   {16850, "DESTROY"},   {16851, "DESTROY"},
    {16852, "DESTROY"},   {16853, "DESTROY"},   {16854, "DESTROY"},   {16855, "DESTROY"},   {16856, "DESTROY"},
    {16857, "DESTROY"},   {16858, "DESTROY"},   {16859, "DESTROY"},   {16860, "DESTROY"},   {16861, "DESTROY"},
    {16862, "DESTROY"},   {16863, "DESTROY"},   {16864, "DESTROY"},   {16865, "DESTROY"},   {16866, "DESTROY"},
    {16867, "DESTROY"},   {16868, "DESTROY"},   {16869, "DESTROY"},   {16870, "DESTROY"},   {16871, "DESTROY"},
    {16872, "DESTROY"},   {16873, "DESTROY"},   {16874, "DESTROY"},   {16875, "DESTROY"},   {16876, "DESTROY"},
    {16877, "DESTROY"},   {16878, "DESTROY"},   {16879, "DESTROY"},   {16880, "DESTROY"},   {16881, "DESTROY"},
    {16882, "DESTROY"},   {16883, "DESTROY"},   {16884, "DESTROY"},   {16885, "DESTROY"},   {16886, "DESTROY"},
    {16887, "DESTROY"},   {16888, "DESTROY"},   {16889, "DESTROY"},   {16890, "DESTROY"},   {16891, "DESTROY"},
    {16892, "DESTROY"},   {16893, "DESTROY"},   {16894, "DESTROY"},   {16895, "DESTROY"},   {16896, "DESTROY"},
    {16897, "DESTROY"},   {16898, "DESTROY"},   {16899, "DESTROY"},   {16900, "DESTROY"},   {16901, "DESTROY"},
    {16902, "DESTROY"},   {16903, "DESTROY"},   {16904, "DESTROY"},   {16905, "DESTROY"},   {16906, "DESTROY"},
    {16907, "DESTROY"},   {16908, "DESTROY"},   {16909, "DESTROY"},   {16910, "DESTROY"},   {16911, "DESTROY"},
    {16912, "DESTROY"},   {16913, "DESTROY"},   {16914, "DESTROY"},   {16915, "DESTROY"},   {16916, "DESTROY"},
    {16917, "DESTROY"},   {16918, "DESTROY"},   {16919, "DESTROY"},   {16920, "DESTROY"},   {16921, "DESTROY"},
    {16922, "DESTROY"},   {16923, "DESTROY"},   {16924, "DESTROY"},   {16925, "DESTROY"},   {16926, "DESTROY"},
    {16927, "DESTROY"},   {16928, "DESTROY"},   {16929, "DESTROY"},   {16930, "DESTROY"},   {16931, "DESTROY"},
    {16932, "DESTROY"},   {16933, "DESTROY"},   {16934, "DESTROY"},   {16935, "DESTROY"},   {16936, "DESTROY"},
    {16937, "DESTROY"},   {16938, "DESTROY"},   {16939, "DESTROY"},   {16940, "DESTROY"},   {16941, "DESTROY"},
    {16942, "DESTROY"},   {16943, "DESTROY"},   {16944, "DESTROY"},   {16945, "DESTROY"},   {16946, "DESTROY"},
    {16947, "PUSH_ONLY"}, {16948, "PUSH_ONLY"}, {16949, "PUSH_ONLY"}, {16950, "PUSH_ONLY"}, {16951, "PUSH_ONLY"},
    {16952, "PUSH_ONLY"}, {16953, "PUSH_ONLY"}, {16954, "PUSH_ONLY"}, {16955, "PUSH_ONLY"}, {16956, "PUSH_ONLY"},
    {16957, "PUSH_ONLY"}, {16958, "PUSH_ONLY"}, {16959, "PUSH_ONLY"}, {16960, "PUSH_ONLY"}, {16961, "PUSH_ONLY"},
    {16962, "PUSH_ONLY"}, {16963, "PUSH_ONLY"}, {16964, "PUSH_ONLY"}, {16965, "PUSH_ONLY"}, {16966, "PUSH_ONLY"},
    {16967, "PUSH_ONLY"}, {16968, "PUSH_ONLY"}, {16969, "PUSH_ONLY"}, {16970, "PUSH_ONLY"}, {16971, "PUSH_ONLY"},
    {16972, "PUSH_ONLY"}, {16973, "PUSH_ONLY"}, {16974, "PUSH_ONLY"}, {16975, "PUSH_ONLY"}, {16976, "PUSH_ONLY"},
    {16977, "PUSH_ONLY"}, {16978, "PUSH_ONLY"}, {16979, "PUSH_ONLY"}, {16980, "PUSH_ONLY"}, {16981, "PUSH_ONLY"},
    {16982, "PUSH_ONLY"}, {16983, "PUSH_ONLY"}, {16984, "PUSH_ONLY"}, {16985, "PUSH_ONLY"}, {16986, "PUSH_ONLY"},
    {16987, "PUSH_ONLY"}, {16988, "PUSH_ONLY"}, {16989, "PUSH_ONLY"}, {16990, "PUSH_ONLY"}, {16991, "PUSH_ONLY"},
    {16992, "PUSH_ONLY"}, {16993, "PUSH_ONLY"}, {16994, "PUSH_ONLY"}, {16995, "PUSH_ONLY"}, {16996, "PUSH_ONLY"},
    {16997, "PUSH_ONLY"}, {16998, "PUSH_ONLY"}, {16999, "PUSH_ONLY"}, {17000, "PUSH_ONLY"}, {17001, "PUSH_ONLY"},
    {17002, "PUSH_ONLY"}, {17003, "PUSH_ONLY"}, {17004, "PUSH_ONLY"}, {17005, "PUSH_ONLY"}, {17006, "PUSH_ONLY"},
    {17007, "PUSH_ONLY"}, {17008, "PUSH_ONLY"}, {17009, "PUSH_ONLY"}, {17010, "PUSH_ONLY"}, {18419, "DESTROY"},
    {18420, "DESTROY"},   {18421, "DESTROY"},   {18422, "DESTROY"},   {18423, "DESTROY"},   {18424, "DESTROY"},
    {18425, "DESTROY"},   {18426, "DESTROY"},   {18427, "DESTROY"},   {18428, "DESTROY"},   {18429, "DESTROY"},
    {18430, "DESTROY"},   {18431, "DESTROY"},   {18432, "DESTROY"},   {18433, "DESTROY"},   {18434, "DESTROY"},
    {18435, "DESTROY"},   {18436, "DESTROY"},   {18437, "DESTROY"},   {18438, "DESTROY"},   {18439, "DESTROY"},
    {18440, "DESTROY"},   {18441, "DESTROY"},   {18442, "DESTROY"},   {18443, "DESTROY"},   {18444, "DESTROY"},
    {18445, "DESTROY"},   {18447, "DESTROY"},   {18448, "DESTROY"},   {18449, "DESTROY"},   {18450, "DESTROY"},
    {18451, "DESTROY"},   {18452, "DESTROY"},   {18453, "DESTROY"},   {18454, "DESTROY"},   {18455, "DESTROY"},
    {18456, "DESTROY"},   {18457, "DESTROY"},   {18458, "DESTROY"},   {18514, "DESTROY"},   {18515, "DESTROY"},
    {18516, "DESTROY"},   {18517, "DESTROY"},   {18518, "DESTROY"},   {18519, "DESTROY"},   {18520, "DESTROY"},
    {18521, "DESTROY"},   {18522, "DESTROY"},   {18523, "DESTROY"},   {18534, "DESTROY"},   {18535, "DESTROY"},
    {18536, "DESTROY"},   {18537, "DESTROY"},   {18538, "DESTROY"},   {18539, "DESTROY"},   {18540, "DESTROY"},
    {18541, "DESTROY"},   {18542, "DESTROY"},   {18543, "DESTROY"},   {18584, "DESTROY"},   {18585, "DESTROY"},
    {18586, "DESTROY"},   {18587, "DESTROY"},   {18588, "DESTROY"},   {18589, "DESTROY"},   {18590, "DESTROY"},
    {18591, "DESTROY"},   {18592, "DESTROY"},   {18593, "DESTROY"},   {18594, "DESTROY"},   {18595, "DESTROY"},
    {18596, "DESTROY"},   {18597, "DESTROY"},   {18598, "DESTROY"},   {18599, "DESTROY"},   {18600, "DESTROY"},
    {18601, "DESTROY"},   {18602, "DESTROY"},   {18603, "DESTROY"},   {18604, "DESTROY"},   {18605, "DESTROY"},
    {18606, "DESTROY"},   {18607, "DESTROY"},   {18608, "DESTROY"},   {18609, "DESTROY"},   {18610, "DESTROY"},
    {18611, "DESTROY"},   {18612, "DESTROY"},   {18613, "DESTROY"},   {18614, "DESTROY"},   {18615, "DESTROY"},
    {18616, "DESTROY"},   {18617, "DESTROY"},   {18618, "DESTROY"},   {18619, "DESTROY"},   {18620, "DESTROY"},
    {18621, "DESTROY"},   {18622, "DESTROY"},   {18623, "DESTROY"},   {18624, "DESTROY"},   {18625, "DESTROY"},
    {18626, "DESTROY"},   {18627, "DESTROY"},   {18628, "DESTROY"},   {18629, "DESTROY"},   {18630, "DESTROY"},
    {18631, "DESTROY"},   {18635, "DESTROY"},   {18636, "DESTROY"},   {18637, "DESTROY"},   {18638, "DESTROY"},
    {18639, "DESTROY"},   {18640, "DESTROY"},   {18641, "DESTROY"},   {18642, "DESTROY"},   {18643, "DESTROY"},
    {18644, "DESTROY"},   {18645, "DESTROY"},   {18646, "DESTROY"},   {18647, "DESTROY"},   {18648, "DESTROY"},
    {18651, "DESTROY"},   {18652, "DESTROY"},   {24063, "DESTROY"},   {24064, "DESTROY"},   {24065, "DESTROY"},
    {24066, "DESTROY"},   {24067, "DESTROY"},   {24068, "DESTROY"},   {24069, "DESTROY"},   {24070, "DESTROY"},
    {24071, "DESTROY"},   {24072, "DESTROY"},   {24073, "DESTROY"},   {24074, "DESTROY"},   {24075, "DESTROY"},
    {24076, "DESTROY"},   {24077, "DESTROY"},   {24078, "DESTROY"},   {24079, "DESTROY"},   {24080, "DESTROY"},
    {24081, "DESTROY"},   {24082, "DESTROY"},   {24083, "DESTROY"},   {24084, "DESTROY"},   {24085, "DESTROY"},
    {24086, "DESTROY"},   {24087, "DESTROY"},   {24088, "DESTROY"},   {24089, "DESTROY"},   {24090, "DESTROY"},
    {24091, "DESTROY"},   {24092, "DESTROY"},   {24093, "DESTROY"},   {24094, "DESTROY"},   {24129, "BLOCK"},
    {24130, "BLOCK"},     {24131, "BLOCK"},     {24132, "BLOCK"},     {24133, "BLOCK"},     {24134, "BLOCK"},
    {24135, "BLOCK"},     {24136, "BLOCK"},     {24137, "BLOCK"},     {24138, "BLOCK"},     {24139, "BLOCK"},
    {24140, "BLOCK"},     {24162, "DESTROY"},   {24163, "DESTROY"},   {24164, "DESTROY"},   {24165, "DESTROY"},
    {24166, "DESTROY"},   {24167, "DESTROY"},   {24168, "DESTROY"},   {24169, "DESTROY"},   {24170, "DESTROY"},
    {24171, "DESTROY"},   {24172, "DESTROY"},   {24173, "DESTROY"},   {24174, "DESTROY"},   {24175, "DESTROY"},
    {24176, "DESTROY"},   {24177, "DESTROY"},   {24178, "DESTROY"},   {24179, "DESTROY"},   {24180, "DESTROY"},
    {24181, "DESTROY"},   {24182, "DESTROY"},   {24183, "DESTROY"},   {24184, "DESTROY"},   {24185, "DESTROY"},
    {24186, "DESTROY"},   {24187, "DESTROY"},   {24188, "DESTROY"},   {24189, "DESTROY"},   {24190, "DESTROY"},
    {24191, "DESTROY"},   {24192, "DESTROY"},   {24193, "DESTROY"},   {24194, "DESTROY"},   {24195, "DESTROY"},
    {24196, "DESTROY"},   {24197, "DESTROY"},   {24198, "DESTROY"},   {24199, "DESTROY"},   {24200, "DESTROY"},
    {24201, "DESTROY"},   {24202, "DESTROY"},   {24203, "DESTROY"},   {24204, "DESTROY"},   {24205, "DESTROY"},
    {24206, "DESTROY"},   {24207, "DESTROY"},   {24208, "DESTROY"},   {24209, "DESTROY"},   {24210, "DESTROY"},
    {24211, "DESTROY"},   {24212, "DESTROY"},   {24213, "DESTROY"},   {24214, "DESTROY"},   {24215, "DESTROY"},
    {24216, "DESTROY"},   {24217, "DESTROY"},   {24218, "DESTROY"},   {24219, "DESTROY"},   {24220, "DESTROY"},
    {24221, "DESTROY"},   {24222, "DESTROY"},   {24223, "DESTROY"},   {24224, "DESTROY"},   {24225, "DESTROY"},
    {24226, "DESTROY"},   {24227, "DESTROY"},   {24228, "DESTROY"},   {24229, "DESTROY"},   {24230, "DESTROY"},
    {24231, "DESTROY"},   {24232, "DESTROY"},   {24233, "DESTROY"},   {24298, "DESTROY"},   {24299, "DESTROY"},
    {24300, "DESTROY"},   {24301, "DESTROY"},   {24315, "DESTROY"},   {24317, "DESTROY"},   {24318, "DESTROY"},
    {24332, "DESTROY"},   {24334, "DESTROY"},   {24335, "DESTROY"},   {24336, "DESTROY"},   {24337, "DESTROY"},
    {24338, "DESTROY"},   {24339, "DESTROY"},   {24340, "DESTROY"},   {24341, "DESTROY"},   {24342, "DESTROY"},
    {24343, "DESTROY"},   {24344, "DESTROY"},   {24345, "DESTROY"},   {24346, "DESTROY"},   {24347, "DESTROY"},
    {24348, "DESTROY"},   {24349, "DESTROY"},   {24350, "DESTROY"},   {24351, "DESTROY"},   {24352, "DESTROY"},
    {24353, "DESTROY"},   {24354, "DESTROY"},   {24355, "DESTROY"},   {24356, "DESTROY"},   {24357, "DESTROY"},
    {24358, "DESTROY"},   {24359, "DESTROY"},   {24360, "DESTROY"},   {24361, "DESTROY"},   {24362, "DESTROY"},
    {24363, "DESTROY"},   {24364, "DESTROY"},   {24365, "DESTROY"},   {24366, "DESTROY"},   {24367, "DESTROY"},
    {24368, "DESTROY"},   {24369, "DESTROY"},   {24370, "DESTROY"},   {24371, "DESTROY"},   {24372, "DESTROY"},
    {24373, "DESTROY"},   {24374, "DESTROY"},   {24375, "DESTROY"},   {24376, "DESTROY"},   {24377, "DESTROY"},
    {24378, "DESTROY"},   {24379, "DESTROY"},   {24380, "DESTROY"},   {24381, "DESTROY"},   {24382, "DESTROY"},
    {24383, "DESTROY"},   {24384, "DESTROY"},   {24385, "DESTROY"},   {24386, "DESTROY"},   {24387, "DESTROY"},
    {24388, "DESTROY"},   {24403, "DESTROY"},   {24404, "DESTROY"},   {24405, "DESTROY"},   {24406, "DESTROY"},
    {24823, "DESTROY"},   {24824, "DESTROY"},   {24825, "DESTROY"},   {24826, "DESTROY"},   {24827, "DESTROY"},
    {24828, "DESTROY"},   {24829, "DESTROY"},   {24830, "DESTROY"},   {24831, "DESTROY"},   {24832, "DESTROY"},
    {24833, "DESTROY"},   {24834, "DESTROY"},   {24835, "DESTROY"},   {24836, "DESTROY"},   {24837, "DESTROY"},
    {24838, "DESTROY"},   {24839, "DESTROY"},   {24840, "DESTROY"},   {24841, "DESTROY"},   {24842, "DESTROY"},
    {24843, "DESTROY"},   {24844, "DESTROY"},   {24845, "DESTROY"},   {24846, "DESTROY"},   {24847, "DESTROY"},
    {24848, "DESTROY"},   {24849, "DESTROY"},   {24850, "DESTROY"},   {24851, "DESTROY"},   {24852, "DESTROY"},
    {24853, "DESTROY"},   {24854, "DESTROY"},   {24855, "DESTROY"},   {24856, "DESTROY"},   {24857, "DESTROY"},
    {24858, "DESTROY"},   {24859, "DESTROY"},   {24860, "DESTROY"},   {24861, "DESTROY"},   {24862, "DESTROY"},
    {24863, "DESTROY"},   {24864, "DESTROY"},   {24865, "DESTROY"},   {24866, "DESTROY"},   {24867, "DESTROY"},
    {24868, "DESTROY"},   {24869, "DESTROY"},   {24870, "DESTROY"},   {24871, "DESTROY"},   {24872, "DESTROY"},
    {24873, "DESTROY"},   {24874, "DESTROY"},   {24875, "DESTROY"},   {24876, "DESTROY"},   {24877, "DESTROY"},
    {24878, "DESTROY"},   {24879, "DESTROY"},   {24880, "DESTROY"},   {24881, "DESTROY"},   {24882, "DESTROY"},
    {24883, "DESTROY"},   {24884, "DESTROY"},   {24885, "DESTROY"},   {24886, "DESTROY"},   {24887, "DESTROY"},
    {24888, "DESTROY"},   {24889, "DESTROY"},   {24890, "DESTROY"},   {24891, "DESTROY"},   {24892, "DESTROY"},
    {24893, "DESTROY"},   {24894, "DESTROY"},   {24895, "DESTROY"},   {24896, "DESTROY"},   {24897, "DESTROY"},
    {24898, "DESTROY"},   {24899, "DESTROY"},   {24900, "DESTROY"},   {24901, "DESTROY"},   {24902, "DESTROY"},
    {24903, "DESTROY"},   {24904, "DESTROY"},   {24905, "DESTROY"},   {24906, "DESTROY"},   {24907, "DESTROY"},
    {24908, "DESTROY"},   {24909, "DESTROY"},   {24910, "DESTROY"},   {24911, "DESTROY"},   {24912, "DESTROY"},
    {24913, "DESTROY"},   {24914, "DESTROY"},   {24915, "DESTROY"},   {24916, "DESTROY"},   {24917, "DESTROY"},
    {24918, "DESTROY"},   {24919, "DESTROY"},   {24920, "DESTROY"},   {24921, "DESTROY"},   {24922, "DESTROY"},
    {24923, "DESTROY"},   {24924, "DESTROY"},   {24925, "DESTROY"},   {24926, "DESTROY"},   {24927, "DESTROY"},
    {24928, "DESTROY"},   {24929, "DESTROY"},   {24930, "DESTROY"},   {24931, "DESTROY"},   {24932, "DESTROY"},
    {24933, "DESTROY"},   {24934, "DESTROY"},   {24935, "DESTROY"},   {24936, "DESTROY"},   {24937, "DESTROY"},
    {24938, "DESTROY"},   {24939, "DESTROY"},   {24940, "DESTROY"},   {24941, "DESTROY"},   {24942, "DESTROY"},
    {24943, "DESTROY"},   {24944, "DESTROY"},   {24945, "DESTROY"},   {24946, "DESTROY"},   {24947, "DESTROY"},
    {24948, "DESTROY"},   {24949, "DESTROY"},   {24950, "DESTROY"},   {24951, "DESTROY"},   {24952, "DESTROY"},
    {24953, "DESTROY"},   {24954, "DESTROY"},   {24955, "DESTROY"},   {24956, "DESTROY"},   {24957, "DESTROY"},
    {24958, "DESTROY"},   {24959, "DESTROY"},   {24960, "DESTROY"},   {24961, "DESTROY"},   {24962, "DESTROY"},
    {24963, "DESTROY"},   {24964, "DESTROY"},   {24965, "DESTROY"},   {24966, "DESTROY"},   {24967, "DESTROY"},
    {24968, "DESTROY"},   {24969, "DESTROY"},   {24970, "DESTROY"},   {24971, "DESTROY"},   {24972, "DESTROY"},
    {24973, "DESTROY"},   {24974, "DESTROY"},   {24975, "DESTROY"},   {24976, "DESTROY"},   {24977, "DESTROY"},
    {24978, "DESTROY"},   {24979, "DESTROY"},   {24980, "DESTROY"},   {24981, "DESTROY"},   {24982, "DESTROY"},
    {24983, "DESTROY"},   {24984, "DESTROY"},   {24985, "DESTROY"},   {24986, "DESTROY"},   {24987, "DESTROY"},
    {24988, "DESTROY"},   {24989, "DESTROY"},   {24990, "DESTROY"},   {24991, "DESTROY"},   {24992, "DESTROY"},
    {24993, "DESTROY"},   {24994, "DESTROY"},   {24995, "DESTROY"},   {24996, "DESTROY"},   {24997, "DESTROY"},
    {24998, "DESTROY"},   {25177, "BLOCK"},     {25178, "BLOCK"},     {25179, "BLOCK"},     {25180, "BLOCK"},
    {25181, "BLOCK"},     {25182, "BLOCK"},     {25183, "DESTROY"},   {25184, "DESTROY"},   {25185, "DESTROY"},
    {25186, "DESTROY"},   {25187, "BLOCK"},     {26100, "DESTROY"},   {26101, "DESTROY"},   {26102, "DESTROY"},
    {26103, "DESTROY"},   {26104, "DESTROY"},   {26105, "DESTROY"},   {26106, "DESTROY"},   {26107, "DESTROY"},
    {26108, "DESTROY"},   {26109, "DESTROY"},   {26110, "DESTROY"},   {26111, "DESTROY"},   {26112, "DESTROY"},
    {26113, "DESTROY"},   {26114, "DESTROY"},   {26115, "DESTROY"},   {26116, "DESTROY"},   {26117, "DESTROY"},
    {26118, "DESTROY"},   {26119, "DESTROY"},   {26120, "DESTROY"},   {26121, "DESTROY"},   {26122, "DESTROY"},
    {26123, "DESTROY"},   {26124, "DESTROY"},   {26125, "DESTROY"},   {26453, "DESTROY"},   {26454, "DESTROY"},
    {26455, "DESTROY"},   {26456, "DESTROY"},   {26457, "DESTROY"},   {26458, "DESTROY"},   {26459, "DESTROY"},
    {26460, "DESTROY"},   {26461, "DESTROY"},   {26462, "DESTROY"},   {26463, "DESTROY"},   {26464, "DESTROY"},
    {26465, "DESTROY"},   {26466, "DESTROY"},   {26467, "DESTROY"},   {26468, "DESTROY"},   {26469, "DESTROY"},
    {26470, "DESTROY"},   {26471, "DESTROY"},   {26472, "DESTROY"},   {26473, "DESTROY"},   {26474, "DESTROY"},
    {26475, "DESTROY"},   {26476, "DESTROY"},   {26477, "DESTROY"},   {26478, "DESTROY"},   {26479, "DESTROY"},
    {26480, "DESTROY"},   {26481, "DESTROY"},   {26482, "DESTROY"},   {26483, "DESTROY"},   {26484, "DESTROY"},
    {26485, "DESTROY"},   {26486, "DESTROY"},   {26487, "DESTROY"},   {26488, "DESTROY"},   {26489, "DESTROY"},
    {26490, "DESTROY"},   {26491, "DESTROY"},   {26492, "DESTROY"},   {26493, "DESTROY"},   {26494, "DESTROY"},
    {26495, "DESTROY"},   {26496, "DESTROY"},   {26497, "DESTROY"},   {26498, "DESTROY"},   {26499, "DESTROY"},
    {26500, "DESTROY"},   {26501, "DESTROY"},   {26502, "DESTROY"},   {26503, "DESTROY"},   {26504, "DESTROY"},
    {26505, "DESTROY"},   {26506, "DESTROY"},   {26507, "DESTROY"},   {26508, "DESTROY"},   {26509, "DESTROY"},
    {26510, "DESTROY"},   {26511, "DESTROY"},   {26512, "DESTROY"},   {26513, "DESTROY"},   {26514, "DESTROY"},
    {26515, "DESTROY"},   {26516, "DESTROY"},   {26517, "DESTROY"},   {26518, "DESTROY"},   {26519, "DESTROY"},
    {26520, "DESTROY"},   {26521, "DESTROY"},   {26522, "DESTROY"},   {26523, "DESTROY"},   {26524, "DESTROY"},
    {26525, "DESTROY"},   {26526, "DESTROY"},   {26527, "DESTROY"},   {26528, "DESTROY"},   {26529, "DESTROY"},
    {26530, "DESTROY"},   {26531, "DESTROY"},   {26532, "DESTROY"},   {26533, "DESTROY"},   {26534, "DESTROY"},
    {26535, "DESTROY"},   {26536, "DESTROY"},   {26537, "DESTROY"},   {26538, "DESTROY"},   {26539, "DESTROY"},
    {26540, "DESTROY"},   {26541, "DESTROY"},   {26542, "DESTROY"},   {26543, "DESTROY"},   {26544, "DESTROY"},
    {26545, "DESTROY"},   {26546, "DESTROY"},   {26547, "DESTROY"},   {26548, "DESTROY"},   {26549, "DESTROY"},
    {26550, "DESTROY"},   {26551, "DESTROY"},   {26552, "DESTROY"},   {26553, "DESTROY"},   {26554, "DESTROY"},
    {26555, "DESTROY"},   {26556, "DESTROY"},   {26557, "DESTROY"},   {26558, "DESTROY"},   {26559, "DESTROY"},
    {26560, "DESTROY"},   {26561, "DESTROY"},   {26562, "DESTROY"},   {26563, "DESTROY"},   {26564, "DESTROY"},
    {26565, "DESTROY"},   {26566, "DESTROY"},   {26567, "DESTROY"},   {26568, "DESTROY"},   {26569, "DESTROY"},
    {26570, "DESTROY"},   {26571, "DESTROY"},   {26572, "DESTROY"},   {26573, "DESTROY"},   {26574, "DESTROY"},
    {26575, "DESTROY"},   {26576, "DESTROY"},   {26577, "DESTROY"},   {26578, "DESTROY"},   {26579, "DESTROY"},
    {26580, "DESTROY"},   {26581, "DESTROY"},   {26582, "DESTROY"},   {26583, "DESTROY"},   {26584, "DESTROY"},
    {26585, "DESTROY"},   {26586, "DESTROY"},   {26587, "DESTROY"},   {26588, "DESTROY"},   {26589, "DESTROY"},
    {26590, "DESTROY"},   {26591, "DESTROY"},   {26592, "DESTROY"},   {26593, "DESTROY"},   {26594, "DESTROY"},
    {26595, "DESTROY"},   {26596, "DESTROY"},   {26597, "DESTROY"},   {26598, "DESTROY"},   {26599, "DESTROY"},
    {26600, "DESTROY"},   {26601, "DESTROY"},   {26602, "DESTROY"},   {26603, "DESTROY"},   {26604, "DESTROY"},
    {26605, "DESTROY"},   {26606, "DESTROY"},   {26607, "DESTROY"},   {26608, "DESTROY"},   {26609, "DESTROY"},
    {26610, "DESTROY"},   {26611, "DESTROY"},   {26612, "DESTROY"},   {26613, "DESTROY"},   {26614, "DESTROY"},
    {26615, "DESTROY"},   {26616, "DESTROY"},   {26617, "DESTROY"},   {26618, "DESTROY"},   {26619, "DESTROY"},
    {26620, "DESTROY"},   {26621, "DESTROY"},   {26622, "DESTROY"},   {26623, "DESTROY"},   {26624, "DESTROY"},
    {26625, "DESTROY"},   {26626, "DESTROY"},   {26627, "DESTROY"},   {26628, "DESTROY"},   {26629, "DESTROY"},
    {26630, "DESTROY"},   {26631, "DESTROY"},   {26632, "DESTROY"},   {26633, "DESTROY"},   {26634, "DESTROY"},
    {26635, "DESTROY"},   {26636, "DESTROY"},   {26637, "DESTROY"},   {26638, "DESTROY"},   {26639, "DESTROY"},
    {26640, "DESTROY"},   {26641, "DESTROY"},   {26642, "DESTROY"},   {26643, "DESTROY"},   {26644, "DESTROY"},
    {26645, "DESTROY"},   {26646, "DESTROY"},   {26647, "DESTROY"},   {26648, "DESTROY"},   {26649, "DESTROY"},
    {26650, "DESTROY"},   {26651, "DESTROY"},   {26652, "DESTROY"},   {26653, "DESTROY"},   {26654, "DESTROY"},
    {26655, "DESTROY"},   {26656, "DESTROY"},   {26657, "DESTROY"},   {26658, "DESTROY"},   {26659, "DESTROY"},
    {26660, "DESTROY"},   {26661, "DESTROY"},   {26662, "DESTROY"},   {26663, "DESTROY"},   {26664, "DESTROY"},
    {26665, "DESTROY"},   {26666, "DESTROY"},   {26667, "DESTROY"},   {26668, "DESTROY"},   {26669, "DESTROY"},
    {26670, "DESTROY"},   {26671, "DESTROY"},   {26672, "DESTROY"},   {26673, "DESTROY"},   {26674, "DESTROY"},
    {26675, "DESTROY"},   {26676, "DESTROY"},   {26677, "DESTROY"},   {26678, "DESTROY"},   {26679, "DESTROY"},
    {26680, "DESTROY"},   {26681, "DESTROY"},   {26682, "DESTROY"},   {26683, "DESTROY"},   {26684, "DESTROY"},
    {26685, "DESTROY"},   {26686, "DESTROY"},   {26687, "DESTROY"},   {26688, "DESTROY"},   {26689, "DESTROY"},
    {26690, "DESTROY"},   {26691, "DESTROY"},   {26692, "DESTROY"},   {26693, "DESTROY"},   {26694, "DESTROY"},
    {26695, "DESTROY"},   {26696, "DESTROY"},   {26697, "DESTROY"},   {26698, "DESTROY"},   {26699, "DESTROY"},
    {26700, "DESTROY"},   {26701, "DESTROY"},   {26702, "DESTROY"},   {26703, "DESTROY"},   {26704, "DESTROY"},
    {26705, "DESTROY"},   {26706, "DESTROY"},   {26707, "DESTROY"},   {26708, "DESTROY"},   {26709, "DESTROY"},
    {26710, "DESTROY"},   {26711, "DESTROY"},   {26712, "DESTROY"},   {26713, "DESTROY"},   {26714, "DESTROY"},
    {26715, "DESTROY"},   {26716, "DESTROY"},   {26717, "DESTROY"},   {26718, "DESTROY"},   {26719, "DESTROY"},
    {26720, "DESTROY"},   {26721, "DESTROY"},   {26722, "DESTROY"},   {26723, "DESTROY"},   {26724, "DESTROY"},
    {26725, "DESTROY"},   {26726, "DESTROY"},   {26727, "DESTROY"},   {26728, "DESTROY"},   {26729, "DESTROY"},
    {26730, "DESTROY"},   {26731, "DESTROY"},   {26732, "DESTROY"},   {26733, "DESTROY"},   {26734, "DESTROY"},
    {26735, "DESTROY"},   {26736, "DESTROY"},   {26737, "DESTROY"},   {26738, "DESTROY"},   {26739, "DESTROY"},
    {26740, "DESTROY"},   {26741, "DESTROY"},   {26742, "DESTROY"},   {26743, "DESTROY"},   {26744, "DESTROY"},
    {26745, "DESTROY"},   {26746, "DESTROY"},   {26747, "DESTROY"},   {26748, "DESTROY"},   {26749, "DESTROY"},
    {26750, "DESTROY"},   {26751, "DESTROY"},   {26752, "DESTROY"},   {26753, "DESTROY"},   {26754, "DESTROY"},
    {26755, "DESTROY"},   {26756, "DESTROY"},   {26757, "DESTROY"},   {26758, "DESTROY"},   {26760, "DESTROY"},
    {26761, "DESTROY"},   {26762, "DESTROY"},   {26763, "DESTROY"},   {26764, "DESTROY"},   {26765, "DESTROY"},
    {26766, "DESTROY"},   {26767, "DESTROY"},   {26768, "DESTROY"},   {26769, "DESTROY"},   {26770, "DESTROY"},
    {26771, "DESTROY"},   {26772, "DESTROY"},   {26773, "DESTROY"},   {26774, "DESTROY"},   {26775, "DESTROY"},
    {26776, "DESTROY"},   {26777, "DESTROY"},   {26778, "DESTROY"},   {26779, "DESTROY"},   {26780, "DESTROY"},
    {26781, "DESTROY"},   {26782, "DESTROY"},   {26783, "DESTROY"},   {26784, "DESTROY"},   {26785, "DESTROY"},
    {26786, "DESTROY"},   {26787, "DESTROY"},   {26788, "DESTROY"},   {26789, "DESTROY"},   {26790, "DESTROY"},
    {26791, "DESTROY"},   {26792, "DESTROY"},   {26793, "DESTROY"},   {26794, "DESTROY"},   {26795, "DESTROY"},
    {26796, "DESTROY"},   {26797, "DESTROY"},   {26798, "DESTROY"},   {26799, "DESTROY"},   {26800, "DESTROY"},
    {26801, "DESTROY"},   {26802, "DESTROY"},   {26803, "DESTROY"},   {26804, "DESTROY"},   {26805, "DESTROY"},
    {26806, "DESTROY"},   {26807, "DESTROY"},   {26808, "DESTROY"},   {31001, "DESTROY"},   {31002, "DESTROY"},
    {31003, "DESTROY"},   {31004, "DESTROY"},   {31005, "DESTROY"},   {31006, "DESTROY"},   {31007, "DESTROY"},
    {31008, "DESTROY"},   {31009, "DESTROY"},   {31010, "DESTROY"},   {31011, "DESTROY"},   {31012, "DESTROY"},
    {31013, "DESTROY"},   {31014, "DESTROY"},   {31015, "DESTROY"},   {31016, "DESTROY"},   {31017, "DESTROY"},
    {31018, "DESTROY"},   {31019, "DESTROY"},   {31020, "DESTROY"},   {31021, "DESTROY"},   {31022, "DESTROY"},
    {31023, "DESTROY"},   {31024, "DESTROY"},   {31025, "DESTROY"},   {31026, "DESTROY"},   {31027, "DESTROY"},
    {31028, "DESTROY"},   {31029, "DESTROY"},   {31030, "DESTROY"},   {31031, "DESTROY"},   {31032, "DESTROY"},
    {31033, "DESTROY"},   {31034, "DESTROY"},   {31035, "DESTROY"},   {31036, "DESTROY"},   {31037, "DESTROY"},
    {31038, "DESTROY"},   {31039, "DESTROY"},   {31040, "DESTROY"},   {31041, "DESTROY"},   {31042, "DESTROY"},
    {31043, "DESTROY"},   {31044, "DESTROY"},   {31045, "DESTROY"},   {31046, "DESTROY"},   {31047, "DESTROY"},
    {31048, "DESTROY"},   {31049, "DESTROY"},   {31050, "DESTROY"},   {31051, "DESTROY"},   {31052, "DESTROY"},
    {31053, "DESTROY"},   {31054, "DESTROY"},   {31055, "DESTROY"},   {31056, "DESTROY"},   {31057, "DESTROY"},
    {31058, "DESTROY"},   {31059, "DESTROY"},   {31060, "DESTROY"},   {31061, "DESTROY"},   {31062, "DESTROY"},
    {31063, "DESTROY"},   {31064, "DESTROY"},   {31065, "DESTROY"},   {31066, "DESTROY"},   {31067, "DESTROY"},
    {31068, "DESTROY"},   {31069, "DESTROY"},   {31070, "DESTROY"},   {31071, "DESTROY"},   {31072, "DESTROY"},
    {31073, "DESTROY"},   {31074, "DESTROY"},   {31075, "DESTROY"},   {31076, "DESTROY"},   {31077, "DESTROY"},
    {31078, "DESTROY"},   {31079, "DESTROY"},   {31080, "DESTROY"},   {31081, "DESTROY"},   {31082, "DESTROY"},
    {31083, "DESTROY"},   {31084, "DESTROY"},   {31085, "DESTROY"},   {31086, "DESTROY"},   {31087, "DESTROY"},
    {31088, "DESTROY"},   {31089, "DESTROY"},   {31090, "DESTROY"},   {31091, "DESTROY"},   {31092, "DESTROY"},
    {31093, "DESTROY"},   {31094, "DESTROY"},   {31095, "DESTROY"},   {31096, "DESTROY"},   {31097, "DESTROY"},
    {31098, "DESTROY"},   {31099, "DESTROY"},   {31100, "DESTROY"},   {31101, "DESTROY"},   {31102, "DESTROY"},
    {31103, "DESTROY"},   {31104, "DESTROY"},   {31105, "DESTROY"},   {31106, "DESTROY"},   {31107, "DESTROY"},
    {31108, "DESTROY"},   {31109, "DESTROY"},   {31110, "DESTROY"},   {31111, "DESTROY"},   {31112, "DESTROY"},
    {31113, "DESTROY"},   {31114, "DESTROY"},   {31115, "DESTROY"},   {31116, "DESTROY"},   {31117, "DESTROY"},
    {31118, "DESTROY"},   {31119, "DESTROY"},   {31120, "DESTROY"},   {31121, "DESTROY"},   {31122, "DESTROY"},
    {31123, "DESTROY"},   {31124, "DESTROY"},   {31125, "DESTROY"},   {31126, "DESTROY"},   {31127, "DESTROY"},
    {31128, "DESTROY"},   {31853, "DESTROY"},   {31854, "DESTROY"},   {31855, "DESTROY"},   {31856, "DESTROY"},
    {31857, "DESTROY"},   {31858, "DESTROY"},   {31859, "DESTROY"},   {31860, "DESTROY"},   {31861, "DESTROY"},
    {31862, "DESTROY"},   {31863, "DESTROY"},   {31864, "DESTROY"},   {31865, "DESTROY"},   {31866, "DESTROY"},
    {31867, "DESTROY"},   {31868, "DESTROY"},   {31869, "DESTROY"},   {31870, "DESTROY"},   {31871, "DESTROY"},
    {31872, "DESTROY"},   {31873, "DESTROY"},   {31874, "DESTROY"},   {31875, "DESTROY"},   {31876, "DESTROY"},
    {31877, "DESTROY"},   {31878, "DESTROY"},   {31879, "DESTROY"},   {31880, "DESTROY"},   {31881, "DESTROY"},
    {31882, "DESTROY"},   {31883, "DESTROY"},   {31884, "DESTROY"},   {31885, "DESTROY"},   {31886, "DESTROY"},
    {31887, "DESTROY"},   {31888, "DESTROY"},   {31889, "DESTROY"},   {31890, "DESTROY"},   {31891, "DESTROY"},
    {31892, "DESTROY"},   {31893, "DESTROY"},   {31894, "DESTROY"},   {31895, "DESTROY"},   {31896, "DESTROY"},
    {31897, "DESTROY"},   {31898, "DESTROY"},   {31899, "DESTROY"},   {31900, "DESTROY"},   {31901, "DESTROY"},
    {31902, "DESTROY"},   {31903, "DESTROY"},   {31904, "DESTROY"},   {31905, "DESTROY"},   {31906, "DESTROY"},
    {31907, "DESTROY"},   {31908, "DESTROY"},   {31909, "DESTROY"},   {31910, "DESTROY"},   {31911, "DESTROY"},
    {31912, "DESTROY"},   {31913, "DESTROY"},   {31914, "DESTROY"},   {31915, "DESTROY"},   {31916, "DESTROY"},
    {31917, "DESTROY"},   {31918, "DESTROY"},   {31919, "DESTROY"},   {31920, "DESTROY"},   {31921, "DESTROY"},
    {31922, "DESTROY"},   {31923, "DESTROY"},   {31924, "DESTROY"},   {31925, "DESTROY"},   {31926, "DESTROY"},
    {31927, "DESTROY"},   {31928, "DESTROY"},   {31929, "DESTROY"},   {31930, "DESTROY"},   {31931, "DESTROY"},
    {31932, "DESTROY"},   {31933, "DESTROY"},   {31934, "DESTROY"},   {31935, "DESTROY"},   {31936, "DESTROY"},
    {31937, "DESTROY"},   {31938, "DESTROY"},   {31939, "DESTROY"},   {31940, "DESTROY"},   {31941, "DESTROY"},
    {31942, "DESTROY"},   {31943, "DESTROY"},   {31944, "DESTROY"},   {31945, "DESTROY"},   {31946, "DESTROY"},
    {31947, "DESTROY"},   {31948, "DESTROY"},   {31949, "DESTROY"},   {31950, "DESTROY"},   {31951, "DESTROY"},
    {31952, "DESTROY"},   {31953, "DESTROY"},   {31954, "DESTROY"},   {31955, "DESTROY"},   {31956, "DESTROY"},
    {31957, "DESTROY"},   {31958, "DESTROY"},   {31959, "DESTROY"},   {31960, "DESTROY"},   {31961, "DESTROY"},
    {31962, "DESTROY"},   {31963, "DESTROY"},   {31964, "DESTROY"},   {31965, "DESTROY"},   {31966, "DESTROY"},
    {31967, "DESTROY"},   {31968, "DESTROY"},   {31969, "DESTROY"},   {31970, "DESTROY"},   {31971, "DESTROY"},
    {31972, "DESTROY"},   {31973, "DESTROY"},   {31974, "DESTROY"},   {31975, "DESTROY"},   {31976, "DESTROY"},
    {31977, "DESTROY"},   {31978, "DESTROY"},   {31979, "DESTROY"},   {31980, "DESTROY"},   {31981, "DESTROY"},
    {31982, "DESTROY"},   {31983, "DESTROY"},   {31984, "DESTROY"},   {31985, "DESTROY"},   {31986, "DESTROY"},
    {31987, "DESTROY"},   {31988, "DESTROY"},   {31989, "DESTROY"},   {31990, "DESTROY"},   {31991, "DESTROY"},
    {31992, "DESTROY"},   {31993, "DESTROY"},   {31994, "DESTROY"},   {31995, "DESTROY"},   {31996, "DESTROY"},
    {31997, "DESTROY"},   {31998, "DESTROY"},   {31999, "DESTROY"},   {32000, "DESTROY"},   {32001, "DESTROY"},
    {32002, "DESTROY"},   {32003, "DESTROY"},   {32004, "DESTROY"},   {32005, "DESTROY"},   {32006, "DESTROY"},
    {32007, "DESTROY"},   {32008, "DESTROY"},   {32009, "DESTROY"},   {32010, "DESTROY"},   {32011, "DESTROY"},
    {32012, "DESTROY"},   {32013, "DESTROY"},   {32014, "DESTROY"},   {32015, "DESTROY"},   {32016, "DESTROY"},
    {32017, "DESTROY"},   {32018, "DESTROY"},   {32019, "DESTROY"},   {32020, "DESTROY"},   {32021, "DESTROY"},
    {32022, "DESTROY"},   {32023, "DESTROY"},   {32024, "DESTROY"},   {32025, "DESTROY"},   {32026, "DESTROY"},
    {32027, "DESTROY"},   {32028, "DESTROY"},   {32029, "DESTROY"},   {32030, "DESTROY"},   {32031, "DESTROY"},
    {32032, "DESTROY"},   {32033, "DESTROY"},   {32034, "DESTROY"},   {32035, "DESTROY"},   {32036, "DESTROY"},
    {32037, "DESTROY"},   {32038, "DESTROY"},   {32039, "DESTROY"},   {32040, "DESTROY"},   {32041, "DESTROY"},
    {32042, "DESTROY"},   {32043, "DESTROY"},   {32044, "DESTROY"},   {32045, "DESTROY"},   {32046, "DESTROY"},
    {32047, "DESTROY"},   {32048, "DESTROY"},   {32049, "DESTROY"},   {32050, "DESTROY"},   {32051, "DESTROY"},
    {32052, "DESTROY"},   {32053, "DESTROY"},   {32054, "DESTROY"},   {32055, "DESTROY"},   {32056, "DESTROY"},
    {32057, "DESTROY"},   {32058, "DESTROY"},   {32059, "DESTROY"},   {32060, "DESTROY"},   {32061, "DESTROY"},
    {32062, "DESTROY"},   {32063, "DESTROY"},   {32064, "DESTROY"},   {32065, "DESTROY"},   {32066, "DESTROY"},
    {32067, "DESTROY"},   {32068, "DESTROY"},   {32069, "DESTROY"},   {32070, "DESTROY"},   {32071, "DESTROY"},
    {32072, "DESTROY"},   {32073, "DESTROY"},   {32074, "DESTROY"},   {32075, "DESTROY"},   {32076, "DESTROY"},
    {32077, "DESTROY"},   {32078, "DESTROY"},   {32079, "DESTROY"},   {32080, "DESTROY"},   {32081, "DESTROY"},
    {32082, "DESTROY"},   {32083, "DESTROY"},   {32084, "DESTROY"},   {32085, "DESTROY"},   {32086, "DESTROY"},
    {32087, "DESTROY"},   {32088, "DESTROY"},   {32089, "DESTROY"},   {32090, "DESTROY"},   {32091, "DESTROY"},
    {32092, "DESTROY"},   {32093, "DESTROY"},   {32094, "DESTROY"},   {32095, "DESTROY"},   {32096, "DESTROY"},
    {32097, "DESTROY"},   {32098, "DESTROY"},   {32099, "DESTROY"},   {32100, "DESTROY"},   {32101, "DESTROY"},
    {32102, "DESTROY"},   {32103, "DESTROY"},   {32104, "DESTROY"},   {32105, "DESTROY"},   {32106, "DESTROY"},
    {32107, "DESTROY"},   {32108, "DESTROY"},   {32109, "DESTROY"},   {32110, "DESTROY"},   {32111, "DESTROY"},
    {32112, "DESTROY"},   {32113, "DESTROY"},   {32114, "DESTROY"},   {32115, "DESTROY"},   {32116, "DESTROY"},
    {32117, "DESTROY"},   {32118, "DESTROY"},   {32119, "DESTROY"},   {32120, "DESTROY"},   {32121, "DESTROY"},
    {32122, "DESTROY"},   {32123, "DESTROY"},   {32124, "DESTROY"},   {32125, "DESTROY"},   {32126, "DESTROY"},
    {32127, "DESTROY"},   {32128, "DESTROY"},   {32129, "DESTROY"},   {32130, "DESTROY"},   {32131, "DESTROY"},
    {32132, "DESTROY"},   {32133, "DESTROY"},   {32134, "DESTROY"},   {32135, "DESTROY"},   {32136, "DESTROY"},
    {32137, "DESTROY"},   {32138, "DESTROY"},   {32139, "DESTROY"},   {32140, "DESTROY"},   {32141, "DESTROY"},
    {32142, "DESTROY"},   {32143, "DESTROY"},   {32144, "DESTROY"},   {32145, "DESTROY"},   {32146, "DESTROY"},
    {32147, "DESTROY"},   {32148, "DESTROY"},   {32149, "DESTROY"},   {32150, "DESTROY"},   {32151, "DESTROY"},
    {32152, "DESTROY"},   {32153, "DESTROY"},   {32154, "DESTROY"},   {32155, "DESTROY"},   {32156, "DESTROY"},
    {32157, "DESTROY"},   {32158, "DESTROY"},   {32159, "DESTROY"},   {32160, "DESTROY"},   {32161, "DESTROY"},
    {32162, "DESTROY"},   {32163, "DESTROY"},   {32164, "DESTROY"},   {32165, "DESTROY"},   {32166, "DESTROY"},
    {32167, "DESTROY"},   {32168, "DESTROY"},   {32169, "DESTROY"},   {32170, "DESTROY"},   {32171, "DESTROY"},
    {32172, "DESTROY"},   {32173, "DESTROY"},   {32174, "DESTROY"},   {32175, "DESTROY"},   {32176, "DESTROY"},
    {32177, "DESTROY"},   {32178, "DESTROY"},   {32179, "DESTROY"},   {32180, "DESTROY"},   {32181, "DESTROY"},
    {32182, "DESTROY"},   {32183, "DESTROY"},   {32184, "DESTROY"},   {32185, "DESTROY"},   {32186, "DESTROY"},
    {32187, "DESTROY"},   {32188, "DESTROY"},   {32189, "DESTROY"},   {32190, "DESTROY"},   {32191, "DESTROY"},
    {32192, "DESTROY"},   {32193, "DESTROY"},   {32194, "DESTROY"},   {32195, "DESTROY"},   {32196, "DESTROY"},
    {32197, "DESTROY"},   {32198, "DESTROY"},   {32199, "DESTROY"},   {32200, "DESTROY"},   {32201, "DESTROY"},
    {32202, "DESTROY"},   {32203, "DESTROY"},   {32204, "DESTROY"},   {32205, "DESTROY"},   {32206, "DESTROY"},
    {32207, "DESTROY"},   {32208, "DESTROY"},   {32209, "DESTROY"},   {32210, "DESTROY"},   {32211, "DESTROY"},
    {32212, "DESTROY"},   {32213, "DESTROY"},   {32214, "DESTROY"},   {32215, "DESTROY"},   {32216, "DESTROY"},
    {32217, "DESTROY"},   {32218, "DESTROY"},   {32219, "DESTROY"},   {32220, "DESTROY"},   {32221, "DESTROY"},
    {32222, "DESTROY"},   {32223, "DESTROY"},   {32224, "DESTROY"},   {32225, "DESTROY"},   {32226, "DESTROY"},
    {32227, "DESTROY"},   {32228, "DESTROY"},   {32229, "DESTROY"},   {32230, "DESTROY"},   {32231, "DESTROY"},
    {32232, "DESTROY"},   {32233, "DESTROY"},   {32234, "DESTROY"},   {32235, "DESTROY"},   {32236, "DESTROY"},
    {32237, "DESTROY"},   {32238, "DESTROY"},   {32239, "DESTROY"},   {32240, "DESTROY"},   {32241, "DESTROY"},
    {32242, "DESTROY"},   {32243, "DESTROY"},   {32244, "DESTROY"},   {32245, "DESTROY"},   {32246, "DESTROY"},
    {32247, "DESTROY"},   {32248, "DESTROY"},   {32249, "DESTROY"},   {32250, "DESTROY"},   {32251, "DESTROY"},
    {32252, "DESTROY"},   {32253, "DESTROY"},   {32254, "DESTROY"},   {32255, "DESTROY"},   {32256, "DESTROY"},
    {32257, "DESTROY"},   {32258, "DESTROY"},   {32259, "DESTROY"},   {32260, "DESTROY"},   {32261, "DESTROY"},
    {32262, "DESTROY"},   {32263, "DESTROY"},   {32264, "DESTROY"},   {32265, "DESTROY"},   {32266, "DESTROY"},
    {32267, "DESTROY"},   {32268, "DESTROY"},   {32269, "DESTROY"},   {32270, "DESTROY"},   {32271, "DESTROY"},
    {32272, "DESTROY"},   {32273, "DESTROY"},   {32274, "DESTROY"},   {32275, "DESTROY"},   {32276, "DESTROY"},
    {32277, "DESTROY"},   {32278, "DESTROY"},   {32279, "DESTROY"},   {32280, "DESTROY"},   {32281, "DESTROY"},
    {32282, "DESTROY"},   {32283, "DESTROY"},   {32284, "DESTROY"},   {32285, "DESTROY"},   {32286, "DESTROY"},
    {32287, "DESTROY"},   {32288, "DESTROY"},   {32289, "DESTROY"},   {32290, "DESTROY"},   {32291, "DESTROY"},
    {32292, "DESTROY"},   {32293, "DESTROY"},   {32294, "DESTROY"},   {32295, "DESTROY"},   {32296, "DESTROY"},
    {32297, "DESTROY"},   {32298, "DESTROY"},   {32299, "DESTROY"},   {32300, "DESTROY"},   {32301, "DESTROY"},
    {32302, "DESTROY"},   {32303, "DESTROY"},   {32304, "DESTROY"},   {32305, "DESTROY"},   {32306, "DESTROY"},
    {32307, "DESTROY"},   {32308, "DESTROY"},   {32309, "DESTROY"},   {32310, "DESTROY"},   {32311, "DESTROY"},
    {32312, "DESTROY"},   {32313, "DESTROY"},   {32314, "DESTROY"},   {32315, "DESTROY"},   {32316, "DESTROY"},
    {32317, "DESTROY"},   {32318, "DESTROY"},   {32319, "DESTROY"},   {32320, "DESTROY"},   {32321, "DESTROY"},
    {32322, "DESTROY"},   {32323, "DESTROY"},   {32324, "DESTROY"},   {32325, "DESTROY"},   {32326, "DESTROY"},
    {32327, "DESTROY"},   {32328, "DESTROY"},   {32329, "DESTROY"},   {32330, "DESTROY"},   {32331, "DESTROY"},
    {32332, "DESTROY"},   {32333, "DESTROY"},   {32334, "DESTROY"},   {32335, "DESTROY"},   {32336, "DESTROY"},
    {32337, "DESTROY"},   {32338, "DESTROY"},   {32339, "DESTROY"},   {32340, "DESTROY"},   {32341, "DESTROY"},
    {32342, "DESTROY"},   {32343, "DESTROY"},   {32344, "DESTROY"},   {32345, "DESTROY"},   {32346, "DESTROY"},
    {32347, "DESTROY"},   {32348, "DESTROY"},   {32349, "DESTROY"},   {32350, "DESTROY"},   {32351, "DESTROY"},
    {32352, "DESTROY"},   {32353, "DESTROY"},   {32354, "DESTROY"},   {32355, "DESTROY"},   {32356, "DESTROY"},
    {32357, "DESTROY"},   {32358, "DESTROY"},   {32359, "DESTROY"},   {32360, "DESTROY"},   {32361, "DESTROY"},
    {32362, "DESTROY"},   {32363, "DESTROY"},   {32364, "DESTROY"},   {33117, "DESTROY"},   {33118, "DESTROY"},
    {33119, "DESTROY"},   {33120, "DESTROY"},   {33121, "DESTROY"},   {33122, "DESTROY"},   {33123, "DESTROY"},
    {33124, "DESTROY"},   {33125, "DESTROY"},   {33126, "DESTROY"},   {33127, "DESTROY"},   {33128, "DESTROY"},
    {33129, "DESTROY"},   {33130, "DESTROY"},   {33131, "DESTROY"},   {33132, "DESTROY"},   {33133, "DESTROY"},
    {33134, "DESTROY"},   {33135, "DESTROY"},   {33136, "DESTROY"},   {33137, "DESTROY"},   {33138, "DESTROY"},
    {33139, "DESTROY"},   {33140, "DESTROY"},   {33141, "DESTROY"},   {33142, "DESTROY"},   {33143, "DESTROY"},
    {33144, "DESTROY"},   {33145, "DESTROY"},   {33146, "DESTROY"},   {33147, "DESTROY"},   {33148, "DESTROY"},
    {33149, "DESTROY"},   {33150, "DESTROY"},   {33151, "DESTROY"},   {33152, "DESTROY"},   {33153, "DESTROY"},
    {33154, "DESTROY"},   {33155, "DESTROY"},   {33156, "DESTROY"},   {33157, "DESTROY"},   {33158, "DESTROY"},
    {33159, "DESTROY"},   {33160, "DESTROY"},   {33161, "DESTROY"},   {33162, "DESTROY"},   {33163, "DESTROY"},
    {33164, "DESTROY"},   {33165, "DESTROY"},   {33166, "DESTROY"},   {33167, "DESTROY"},   {33168, "DESTROY"},
    {33169, "DESTROY"},   {33170, "DESTROY"},   {33171, "DESTROY"},   {33172, "DESTROY"},   {33173, "DESTROY"},
    {33174, "DESTROY"},   {33175, "DESTROY"},   {33176, "DESTROY"},   {33177, "DESTROY"},   {33178, "DESTROY"},
    {33179, "DESTROY"},   {33180, "DESTROY"},   {33181, "DESTROY"},   {33182, "DESTROY"},   {33183, "DESTROY"},
    {33184, "DESTROY"},   {33185, "DESTROY"},   {33186, "DESTROY"},   {33187, "DESTROY"},   {33188, "DESTROY"},
    {33189, "DESTROY"},   {33190, "DESTROY"},   {33191, "DESTROY"},   {33192, "DESTROY"},   {33193, "DESTROY"},
    {33194, "DESTROY"},   {33195, "DESTROY"},   {33196, "DESTROY"},   {33197, "DESTROY"},   {33198, "DESTROY"},
    {33199, "DESTROY"},   {33200, "DESTROY"},   {33201, "DESTROY"},   {33202, "DESTROY"},   {33203, "DESTROY"},
    {33204, "DESTROY"},   {33205, "DESTROY"},   {33206, "DESTROY"},   {33207, "DESTROY"},   {33208, "DESTROY"},
    {33209, "DESTROY"},   {33210, "DESTROY"},   {33211, "DESTROY"},   {33212, "DESTROY"},   {33213, "DESTROY"},
    {33214, "DESTROY"},   {33215, "DESTROY"},   {33216, "DESTROY"},   {33217, "DESTROY"},   {33218, "DESTROY"},
    {33219, "DESTROY"},   {33220, "DESTROY"},   {33221, "DESTROY"},   {33222, "DESTROY"},   {33223, "DESTROY"},
    {33224, "DESTROY"},   {33225, "DESTROY"},   {33226, "DESTROY"},   {33227, "DESTROY"},   {33228, "DESTROY"},
    {33229, "DESTROY"},   {33230, "DESTROY"},   {33231, "DESTROY"},   {33232, "DESTROY"},   {33233, "DESTROY"},
    {33234, "DESTROY"},   {33235, "DESTROY"},   {33236, "DESTROY"},   {33237, "DESTROY"},   {33238, "DESTROY"},
    {33239, "DESTROY"},   {33240, "DESTROY"},   {33241, "DESTROY"},   {33242, "DESTROY"},   {33243, "DESTROY"},
    {33244, "DESTROY"},   {33245, "DESTROY"},   {33246, "DESTROY"},   {33247, "DESTROY"},   {33248, "DESTROY"},
    {33249, "DESTROY"},   {33250, "DESTROY"},   {33251, "DESTROY"},   {33252, "DESTROY"},   {33253, "DESTROY"},
    {33254, "DESTROY"},   {33255, "DESTROY"},   {33256, "DESTROY"},   {33257, "DESTROY"},   {33258, "DESTROY"},
    {33259, "DESTROY"},   {33260, "DESTROY"},   {33261, "DESTROY"},   {33262, "DESTROY"},   {33263, "DESTROY"},
    {33264, "DESTROY"},   {33265, "DESTROY"},   {33266, "DESTROY"},   {33267, "DESTROY"},   {33268, "DESTROY"},
    {33269, "DESTROY"},   {33270, "DESTROY"},   {33271, "DESTROY"},   {33272, "DESTROY"},   {33273, "DESTROY"},
    {33274, "DESTROY"},   {33275, "DESTROY"},   {33276, "DESTROY"},   {33277, "DESTROY"},   {33278, "DESTROY"},
    {33279, "DESTROY"},   {33280, "DESTROY"},   {33281, "DESTROY"},   {33282, "DESTROY"},   {33283, "DESTROY"},
    {33284, "DESTROY"},   {33285, "DESTROY"},   {33286, "DESTROY"},   {33287, "DESTROY"},   {33288, "DESTROY"},
    {33289, "DESTROY"},   {33290, "DESTROY"},   {33291, "DESTROY"},   {33292, "DESTROY"},   {33293, "DESTROY"},
    {33294, "DESTROY"},   {33295, "DESTROY"},   {33296, "DESTROY"},   {33297, "DESTROY"},   {33298, "DESTROY"},
    {33299, "DESTROY"},   {33300, "DESTROY"},   {33301, "DESTROY"},   {33302, "DESTROY"},   {33303, "DESTROY"},
    {33304, "DESTROY"},   {33305, "DESTROY"},   {33306, "DESTROY"},   {33307, "DESTROY"},   {33308, "DESTROY"},
    {33309, "DESTROY"},   {33310, "DESTROY"},   {33311, "DESTROY"},   {33312, "DESTROY"},   {33313, "DESTROY"},
    {33314, "DESTROY"},   {33315, "DESTROY"},   {33316, "DESTROY"},   {33317, "DESTROY"},   {33318, "DESTROY"},
    {33319, "DESTROY"},   {33320, "DESTROY"},   {33321, "DESTROY"},   {33322, "DESTROY"},   {33323, "DESTROY"},
    {33324, "DESTROY"},   {33325, "DESTROY"},   {33326, "DESTROY"},   {33327, "DESTROY"},   {33328, "DESTROY"},
    {33329, "DESTROY"},   {33330, "DESTROY"},   {33331, "DESTROY"},   {33332, "DESTROY"},   {33333, "DESTROY"},
    {33334, "DESTROY"},   {33335, "DESTROY"},   {33336, "DESTROY"},   {33337, "DESTROY"},   {33338, "DESTROY"},
    {33339, "DESTROY"},   {33340, "DESTROY"},   {33341, "DESTROY"},   {33342, "DESTROY"},   {33343, "DESTROY"},
    {33344, "DESTROY"},   {33345, "DESTROY"},   {33346, "DESTROY"},   {33347, "DESTROY"},   {33348, "DESTROY"},
    {33349, "DESTROY"},   {33350, "DESTROY"},   {33351, "DESTROY"},   {33352, "DESTROY"},   {33353, "DESTROY"},
    {33354, "DESTROY"},   {33355, "DESTROY"},   {33356, "DESTROY"},   {33357, "DESTROY"},   {33358, "DESTROY"},
    {33359, "DESTROY"},   {33360, "DESTROY"},   {33361, "DESTROY"},   {33362, "DESTROY"},   {33363, "DESTROY"},
    {33364, "DESTROY"},   {33365, "DESTROY"},   {33366, "DESTROY"},   {33367, "DESTROY"},   {33368, "DESTROY"},
    {33369, "DESTROY"},   {33370, "DESTROY"},   {33371, "DESTROY"},   {33372, "DESTROY"},   {33566, "DESTROY"},
    {33567, "DESTROY"},   {33568, "DESTROY"},   {33569, "DESTROY"},   {33570, "DESTROY"},   {33571, "DESTROY"},
    {33572, "DESTROY"},   {33573, "DESTROY"},   {33574, "DESTROY"},   {33575, "DESTROY"},   {33576, "DESTROY"},
    {33577, "DESTROY"},   {33578, "DESTROY"},   {33579, "DESTROY"},   {33580, "DESTROY"},   {33581, "DESTROY"},
    {33582, "DESTROY"},   {33583, "DESTROY"},   {33584, "DESTROY"},   {33585, "DESTROY"},   {33586, "DESTROY"},
    {33587, "DESTROY"},   {33588, "DESTROY"},   {33589, "DESTROY"},   {33590, "DESTROY"},   {33591, "DESTROY"},
    {33592, "DESTROY"},   {33593, "DESTROY"},   {33594, "DESTROY"},   {33595, "DESTROY"},   {33596, "DESTROY"},
    {33597, "DESTROY"},   {33598, "DESTROY"},   {33599, "DESTROY"},   {33600, "DESTROY"},   {33601, "DESTROY"},
    {33602, "DESTROY"},   {33603, "DESTROY"},   {33604, "DESTROY"},   {33605, "DESTROY"},   {33606, "DESTROY"},
    {33607, "DESTROY"},   {33608, "DESTROY"},   {33609, "DESTROY"},   {33610, "DESTROY"},   {33611, "DESTROY"},
    {33612, "DESTROY"},   {33613, "DESTROY"},   {33614, "DESTROY"},   {33615, "DESTROY"},   {33616, "DESTROY"},
    {33617, "DESTROY"},   {33618, "DESTROY"},   {33619, "DESTROY"},   {33620, "DESTROY"},   {33621, "DESTROY"},
    {33622, "DESTROY"},   {33623, "DESTROY"},   {33624, "DESTROY"},   {33625, "DESTROY"},   {33626, "DESTROY"},
    {33627, "DESTROY"},   {33628, "DESTROY"},   {33629, "DESTROY"},   {33630, "DESTROY"},   {33631, "DESTROY"},
    {33632, "DESTROY"},   {33633, "DESTROY"},   {33634, "DESTROY"},   {33635, "DESTROY"},   {33636, "DESTROY"},
    {33637, "DESTROY"},   {33638, "DESTROY"},   {33639, "DESTROY"},   {33640, "DESTROY"},   {33641, "DESTROY"},
    {33642, "DESTROY"},   {33643, "DESTROY"},   {33644, "DESTROY"},   {33645, "DESTROY"},   {33646, "DESTROY"},
    {33647, "DESTROY"},   {33648, "DESTROY"},   {33649, "DESTROY"},   {33650, "DESTROY"},   {33651, "DESTROY"},
    {33652, "DESTROY"},   {33653, "DESTROY"},   {33654, "DESTROY"},   {33655, "DESTROY"},   {33656, "DESTROY"},
    {33657, "DESTROY"},   {33658, "DESTROY"},   {33659, "DESTROY"},   {33660, "DESTROY"},   {33661, "DESTROY"},
    {33662, "DESTROY"},   {33663, "DESTROY"},   {33664, "DESTROY"},   {33665, "DESTROY"},   {33666, "DESTROY"},
    {33667, "DESTROY"},   {33668, "DESTROY"},   {33669, "DESTROY"},   {33670, "DESTROY"},   {33671, "DESTROY"},
    {33672, "DESTROY"},   {33673, "DESTROY"},   {33674, "DESTROY"},   {33675, "DESTROY"},   {33676, "DESTROY"},
    {33677, "DESTROY"},   {33678, "DESTROY"},   {33679, "DESTROY"},   {33680, "DESTROY"},   {33681, "DESTROY"},
    {33682, "DESTROY"},   {33683, "DESTROY"},   {33684, "DESTROY"},   {33685, "DESTROY"},   {33686, "DESTROY"},
    {33687, "DESTROY"},   {33688, "DESTROY"},   {33689, "DESTROY"},   {33690, "DESTROY"},   {33691, "DESTROY"},
    {33692, "DESTROY"},   {33693, "DESTROY"},   {33694, "DESTROY"},   {33695, "DESTROY"},   {33696, "DESTROY"},
    {33697, "DESTROY"},   {33698, "DESTROY"},   {33699, "DESTROY"},   {33700, "DESTROY"},   {33701, "DESTROY"},
    {33702, "DESTROY"},   {33703, "DESTROY"},   {33704, "DESTROY"},   {33705, "DESTROY"},   {33706, "DESTROY"},
    {33707, "DESTROY"},   {33708, "DESTROY"},   {33709, "DESTROY"},   {33710, "DESTROY"},   {33711, "DESTROY"},
    {33712, "DESTROY"},   {33713, "DESTROY"},   {33714, "DESTROY"},   {33715, "DESTROY"},   {33716, "DESTROY"},
    {33717, "DESTROY"},   {33718, "DESTROY"},   {33719, "DESTROY"},   {33720, "DESTROY"},   {33721, "DESTROY"},
    {33722, "DESTROY"},   {33723, "DESTROY"},   {33724, "DESTROY"},   {33725, "DESTROY"},   {33726, "DESTROY"},
    {33727, "DESTROY"},   {33728, "DESTROY"},   {33729, "DESTROY"},   {33730, "DESTROY"},   {33731, "DESTROY"},
    {33732, "DESTROY"},   {33733, "DESTROY"},   {33734, "DESTROY"},   {33735, "DESTROY"},   {33736, "DESTROY"},
    {33737, "DESTROY"},   {33738, "DESTROY"},   {33739, "DESTROY"},   {33740, "DESTROY"},   {33741, "DESTROY"},
    {33742, "DESTROY"},   {33743, "DESTROY"},   {33744, "DESTROY"},   {33745, "DESTROY"},   {33746, "DESTROY"},
    {33747, "DESTROY"},   {33748, "DESTROY"},   {33749, "DESTROY"},   {33750, "DESTROY"},   {33751, "DESTROY"},
    {33752, "DESTROY"},   {33753, "DESTROY"},   {33754, "DESTROY"},   {33755, "DESTROY"},   {33756, "DESTROY"},
    {33757, "DESTROY"},   {33758, "DESTROY"},   {33759, "DESTROY"},   {33760, "DESTROY"},   {33761, "DESTROY"},
    {33762, "DESTROY"},   {33763, "DESTROY"},   {33764, "DESTROY"},   {33765, "DESTROY"},   {33766, "DESTROY"},
    {33767, "DESTROY"},   {33768, "DESTROY"},   {33769, "DESTROY"},   {33770, "DESTROY"},   {35430, "DESTROY"},
    {35431, "DESTROY"},   {35441, "DESTROY"},   {35442, "BLOCK"},     {35443, "DESTROY"},   {35444, "DESTROY"},
    {35445, "DESTROY"},   {35446, "DESTROY"},   {35447, "DESTROY"},   {35448, "DESTROY"},   {35449, "DESTROY"},
    {35450, "DESTROY"},   {35451, "DESTROY"},   {35452, "DESTROY"},   {35453, "DESTROY"},   {35454, "DESTROY"},
    {35455, "DESTROY"},   {35456, "DESTROY"},   {35457, "DESTROY"},   {35458, "DESTROY"},   {35553, "DESTROY"},
    {35554, "DESTROY"},   {35555, "DESTROY"},   {35556, "DESTROY"},   {35557, "DESTROY"},   {35558, "DESTROY"},
    {35559, "DESTROY"},   {35560, "DESTROY"},   {35561, "DESTROY"},   {35562, "DESTROY"},   {35563, "DESTROY"},
    {35564, "DESTROY"},   {35565, "DESTROY"},   {35566, "DESTROY"},   {35567, "DESTROY"},   {35568, "DESTROY"},
    {35569, "DESTROY"},   {35570, "DESTROY"},   {35571, "DESTROY"},   {35572, "DESTROY"},   {35573, "DESTROY"},
    {35574, "DESTROY"},   {35575, "DESTROY"},   {35576, "DESTROY"},   {35577, "DESTROY"},   {35578, "DESTROY"},
    {35579, "DESTROY"},   {35580, "DESTROY"},   {35581, "DESTROY"},   {35582, "DESTROY"},   {35583, "DESTROY"},
    {35584, "DESTROY"},   {35585, "DESTROY"},   {35586, "DESTROY"},   {35587, "DESTROY"},   {35588, "DESTROY"},
    {35589, "DESTROY"},   {35590, "DESTROY"},   {35591, "DESTROY"},   {35592, "DESTROY"},   {35593, "DESTROY"},
    {35594, "DESTROY"},   {35595, "DESTROY"},   {35596, "DESTROY"},   {35597, "DESTROY"},   {35598, "DESTROY"},
    {35599, "DESTROY"},   {35600, "DESTROY"},   {35601, "DESTROY"},   {35602, "DESTROY"},   {35603, "DESTROY"},
    {35604, "DESTROY"},   {35605, "DESTROY"},   {35606, "DESTROY"},   {35607, "DESTROY"},   {35608, "DESTROY"},
    {35609, "DESTROY"},   {35610, "DESTROY"},   {35611, "DESTROY"},   {35612, "DESTROY"},   {35613, "DESTROY"},
    {35614, "DESTROY"},   {35615, "DESTROY"},   {35616, "DESTROY"},   {35617, "DESTROY"},   {35618, "DESTROY"},
    {35619, "DESTROY"},   {35620, "DESTROY"},   {35621, "DESTROY"},   {35622, "DESTROY"},   {35623, "DESTROY"},
    {35624, "DESTROY"},   {35625, "DESTROY"},   {35626, "DESTROY"},   {35627, "DESTROY"},   {35628, "DESTROY"},
    {35629, "DESTROY"},   {35630, "DESTROY"},   {35631, "DESTROY"},   {35632, "DESTROY"},   {35633, "DESTROY"},
    {35634, "DESTROY"},   {35635, "DESTROY"},   {35636, "DESTROY"},   {35637, "DESTROY"},   {35638, "DESTROY"},
    {35639, "DESTROY"},   {35640, "DESTROY"},   {35641, "DESTROY"},   {35642, "DESTROY"},   {35643, "DESTROY"},
    {35644, "DESTROY"},   {35645, "DESTROY"},   {35646, "DESTROY"},   {35647, "DESTROY"},   {35648, "DESTROY"},
    {35649, "DESTROY"},   {35650, "DESTROY"},   {35651, "DESTROY"},   {35652, "DESTROY"},   {35653, "DESTROY"},
    {35654, "DESTROY"},   {35655, "DESTROY"},   {35656, "DESTROY"},   {35657, "DESTROY"},   {35658, "DESTROY"},
    {35659, "DESTROY"},   {35660, "DESTROY"},   {35661, "DESTROY"},   {35662, "DESTROY"},   {35663, "DESTROY"},
    {35664, "DESTROY"},   {35665, "DESTROY"},   {35666, "DESTROY"},   {35667, "DESTROY"},   {35668, "DESTROY"},
    {35669, "DESTROY"},   {35670, "DESTROY"},   {35671, "DESTROY"},   {35672, "DESTROY"},   {35673, "DESTROY"},
    {35674, "DESTROY"},   {35675, "DESTROY"},   {35676, "DESTROY"},   {35677, "DESTROY"},   {35678, "DESTROY"},
    {35679, "DESTROY"},   {35680, "DESTROY"},   {35681, "DESTROY"},   {35682, "DESTROY"},   {35683, "DESTROY"},
    {35684, "DESTROY"},   {35685, "DESTROY"},   {35686, "DESTROY"},   {35687, "DESTROY"},   {35688, "DESTROY"},
    {35689, "DESTROY"},   {35690, "DESTROY"},   {35691, "DESTROY"},   {35692, "DESTROY"},   {35693, "DESTROY"},
    {35694, "DESTROY"},   {35695, "DESTROY"},   {35696, "DESTROY"},   {35697, "DESTROY"},   {35698, "DESTROY"},
    {35699, "DESTROY"},   {35700, "DESTROY"},   {35701, "DESTROY"},   {35702, "DESTROY"},   {35703, "DESTROY"},
    {35704, "DESTROY"},   {35705, "DESTROY"},   {35706, "DESTROY"},   {35707, "DESTROY"},   {35708, "DESTROY"},
    {35709, "DESTROY"},   {35710, "DESTROY"},   {35711, "DESTROY"},   {35712, "DESTROY"},   {35713, "DESTROY"},
    {35714, "DESTROY"},   {35715, "DESTROY"},   {35716, "DESTROY"},   {35717, "DESTROY"},   {35718, "DESTROY"},
    {35719, "DESTROY"},   {35720, "DESTROY"},   {35721, "DESTROY"},   {35722, "DESTROY"},
}};

constexpr std::array<BrewingMix, 65> kBrewingMixesTable = {{
    {"potionMixes", "awkward", "blaze_powder", "strength"},
    {"potionMixes", "awkward", "breeze_rod", "wind_charged"},
    {"potionMixes", "awkward", "cobweb", "weaving"},
    {"potionMixes", "awkward", "ghast_tear", "regeneration"},
    {"potionMixes", "awkward", "glistering_melon_slice", "healing"},
    {"potionMixes", "awkward", "golden_carrot", "night_vision"},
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

constexpr std::array<std::pair<std::int32_t, std::int32_t>, 1189> kBlockMapColorsTable = {{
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
    {7951, 14},  {8015, 53},  {8079, 56},  {8143, 28},  {8207, 22},  {8271, 18},  {8335, 13},  {8351, 2},   {8359, 15},
    {8367, 42},  {8375, 10},  {8383, 26},  {8391, 14},  {8399, 28},  {8407, 22},  {8415, 53},  {8423, 56},  {8431, 18},
    {8439, 0},   {8463, 11},  {8465, 6},   {8529, 13},  {8531, 34},  {8533, 2},   {8535, 10},  {8537, 15},  {8539, 36},
    {8541, 26},  {8543, 14},  {8545, 28},  {8547, 22},  {8549, 18},  {8551, 11},  {8553, 59},  {8555, 0},   {8589, 8},
    {8597, 5},   {8598, 8},   {8599, 7},   {8615, 20},  {8616, 9},   {8617, 7},   {8633, 10},  {8635, 13},  {8667, 35},
    {8668, 26},  {8670, 29},  {8676, 0},   {8686, 2},   {8687, 0},   {8689, 15},  {8697, 0},   {8768, 8},   {8769, 15},
    {8770, 16},  {8771, 17},  {8772, 18},  {8773, 19},  {8774, 20},  {8775, 21},  {8776, 22},  {8777, 23},  {8778, 24},
    {8779, 25},  {8780, 26},  {8781, 27},  {8782, 28},  {8783, 29},  {8784, 13},  {8848, 34},  {8912, 2},   {8976, 10},
    {9040, 15},  {9104, 36},  {9168, 26},  {9232, 14},  {9296, 28},  {9360, 22},  {9424, 18},  {9488, 11},  {9492, 10},
    {9493, 44},  {9494, 9},   {9500, 10},  {9564, 28},  {9628, 3},   {9692, 0},   {10066, 15}, {10067, 19}, {10068, 7},
    {10124, 61}, {10252, 37}, {10380, 13}, {10412, 28}, {10492, 11}, {10572, 44}, {10652, 24}, {10654, 7},  {10655, 37},
    {11068, 35}, {11181, 28}, {11186, 6},  {11194, 11}, {11202, 29}, {11203, 27}, {11211, 2},  {11212, 29}, {11213, 37},
    {11215, 7},  {11227, 40}, {11235, 2},  {11315, 11}, {11316, 59}, {11317, 11}, {11325, 0},  {11469, 33}, {11470, 34},
    {11550, 2},  {11630, 10}, {11710, 26}, {11722, 31}, {11723, 11}, {12371, 0},  {12402, 7},  {12418, 0},  {12962, 6},
    {12974, 13}, {12998, 30}, {13014, 6},  {13030, 0},  {13046, 13}, {13078, 4},  {13079, 35}, {13080, 11}, {13090, 14},
    {13175, 0},  {13199, 11}, {13211, 36}, {13212, 37}, {13213, 38}, {13214, 39}, {13215, 40}, {13216, 41}, {13217, 42},
    {13218, 43}, {13219, 44}, {13220, 45}, {13221, 46}, {13222, 47}, {13223, 48}, {13224, 49}, {13225, 50}, {13226, 51},
    {13227, 0},  {13739, 15}, {13819, 36}, {13899, 26}, {13979, 14}, {14059, 28}, {14139, 22}, {14219, 18}, {14379, 1},
    {14380, 12}, {14381, 0},  {14382, 12}, {14383, 0},  {14384, 12}, {14385, 0},  {14386, 12}, {14387, 0},  {14388, 12},
    {14389, 0},  {14390, 12}, {14391, 0},  {14392, 12}, {14393, 0},  {14394, 12}, {14395, 0},  {14396, 12}, {14397, 0},
    {14398, 12}, {14399, 0},  {14400, 12}, {14401, 0},  {14402, 12}, {14403, 0},  {14404, 12}, {14405, 0},  {14406, 12},
    {14407, 0},  {14408, 12}, {14409, 0},  {14410, 12}, {14411, 0},  {14412, 12}, {14413, 0},  {14414, 6},  {14478, 23},
    {14479, 31}, {14481, 23}, {14561, 31}, {14721, 23}, {14727, 31}, {14739, 14}, {14740, 18}, {14743, 8},  {14744, 15},
    {14745, 16}, {14746, 17}, {14747, 18}, {14748, 19}, {14749, 20}, {14750, 21}, {14751, 22}, {14752, 23}, {14753, 24},
    {14754, 25}, {14755, 26}, {14756, 27}, {14757, 28}, {14758, 29}, {14759, 15}, {14760, 29}, {14761, 5},  {14762, 7},
    {14774, 13}, {15094, 15}, {15177, 13}, {15183, 34}, {15189, 2},  {15195, 10}, {15201, 15}, {15207, 36}, {15213, 26},
    {15219, 14}, {15225, 28}, {15231, 22}, {15237, 18}, {15249, 11}, {15255, 2},  {15267, 13}, {15273, 11}, {15279, 28},
    {15285, 11}, {15291, 44}, {15297, 35}, {15303, 14}, {15309, 15}, {15321, 11}, {15328, 2},  {15329, 14}, {15330, 15},
    {15331, 34}, {15363, 2},  {15395, 10}, {15427, 15}, {15459, 36}, {15491, 26}, {15523, 14}, {15555, 28}, {15587, 22},
    {15619, 18}, {15651, 34}, {15683, 2},  {15715, 10}, {15747, 15}, {15779, 36}, {15811, 26}, {15843, 14}, {15875, 28},
    {15907, 22}, {15939, 18}, {15971, 34}, {16035, 2},  {16099, 10}, {16163, 15}, {16227, 36}, {16291, 26}, {16355, 14},
    {16419, 28}, {16483, 22}, {16547, 18}, {16611, 0},  {16617, 24}, {16687, 16}, {16777, 2},  {16778, 7},  {16796, 10},
    {16797, 29}, {16798, 24}, {16810, 27}, {16822, 5},  {16826, 35}, {16827, 28}, {16828, 35}, {16829, 2},  {16832, 0},
    {16833, 11}, {16845, 24}, {16851, 8},  {16857, 15}, {16863, 16}, {16869, 17}, {16875, 18}, {16881, 19}, {16887, 20},
    {16893, 21}, {16899, 22}, {16905, 23}, {16911, 46}, {16917, 25}, {16923, 26}, {16929, 27}, {16935, 28}, {16941, 29},
    {16947, 8},  {16951, 15}, {16955, 16}, {16959, 17}, {16963, 18}, {16967, 19}, {16971, 20}, {16975, 21}, {16979, 22},
    {16983, 23}, {16987, 24}, {16991, 25}, {16995, 26}, {16999, 27}, {17003, 28}, {17007, 29}, {17011, 8},  {17012, 15},
    {17013, 16}, {17014, 17}, {17015, 18}, {17016, 19}, {17017, 20}, {17018, 21}, {17019, 22}, {17020, 23}, {17021, 24},
    {17022, 25}, {17023, 26}, {17024, 27}, {17025, 28}, {17026, 29}, {17027, 8},  {17107, 15}, {17187, 16}, {17267, 17},
    {17347, 18}, {17427, 19}, {17507, 20}, {17587, 21}, {17667, 22}, {17747, 23}, {17827, 24}, {17907, 25}, {17987, 26},
    {18067, 27}, {18147, 28}, {18227, 29}, {18307, 8},  {18313, 15}, {18319, 16}, {18325, 17}, {18331, 18}, {18337, 19},
    {18343, 20}, {18349, 21}, {18355, 22}, {18361, 23}, {18367, 24}, {18373, 25}, {18379, 26}, {18385, 27}, {18391, 28},
    {18397, 29}, {18403, 8},  {18404, 15}, {18405, 16}, {18406, 17}, {18407, 18}, {18408, 19}, {18409, 20}, {18410, 21},
    {18411, 22}, {18412, 23}, {18413, 24}, {18414, 25}, {18415, 26}, {18416, 27}, {18417, 28}, {18418, 29}, {18419, 12},
    {18446, 27}, {18447, 2},  {18459, 28}, {18462, 21}, {18499, 25}, {18500, 20}, {18501, 24}, {18502, 28}, {18503, 18},
    {18504, 21}, {18514, 25}, {18516, 20}, {18518, 24}, {18520, 28}, {18522, 18}, {18524, 21}, {18534, 25}, {18536, 20},
    {18538, 24}, {18540, 28}, {18542, 18}, {18544, 21}, {18584, 25}, {18592, 20}, {18600, 24}, {18608, 28}, {18616, 18},
    {18624, 27}, {18632, 5},  {18633, 31}, {18635, 13}, {18636, 7},  {18648, 0},  {18651, 12}, {18653, 10}, {18733, 15},
    {18813, 11}, {18893, 14}, {18973, 11}, {19053, 2},  {19133, 11}, {19213, 2},  {19293, 14}, {19373, 10}, {19453, 11},
    {19533, 35}, {19613, 11}, {19693, 14}, {19773, 10}, {19779, 15}, {19785, 11}, {19791, 14}, {19797, 11}, {19803, 2},
    {19815, 14}, {19821, 10}, {19827, 11}, {19833, 35}, {19839, 11}, {19845, 14}, {19851, 28}, {20175, 23}, {20499, 15},
    {20823, 11}, {21147, 10}, {21471, 11}, {21795, 44}, {22119, 35}, {22443, 11}, {22767, 35}, {23091, 2},  {23739, 14},
    {24063, 2},  {24095, 13}, {24111, 11}, {24127, 13}, {24129, 6},  {24141, 13}, {24158, 11}, {24162, 30}, {24194, 6},
    {24234, 34}, {24298, 7},  {24302, 56}, {24308, 57}, {24314, 55}, {24315, 23}, {24316, 58}, {24317, 23}, {24319, 53},
    {24325, 54}, {24331, 52}, {24332, 35}, {24333, 28}, {24334, 35}, {24361, 23}, {24388, 35}, {24389, 53}, {24390, 56},
    {24391, 53}, {24397, 56}, {24403, 53}, {24405, 56}, {24407, 53}, {24439, 56}, {24471, 53}, {24535, 56}, {24599, 53},
    {24631, 56}, {24663, 53}, {24743, 56}, {24823, 0},  {24871, 53}, {24935, 56}, {24999, 53}, {25031, 56}, {25063, 53},
    {25071, 56}, {25079, 22}, {25099, 0},  {25100, 13}, {25109, 14}, {25125, 18}, {25149, 13}, {25173, 15}, {25175, 29},
    {25183, 0},  {25187, 6},  {25188, 29}, {26102, 0},  {26126, 29}, {26450, 35}, {26452, 14}, {26453, 2},  {26469, 3},
    {26485, 15}, {26501, 16}, {26517, 17}, {26533, 18}, {26549, 19}, {26565, 20}, {26581, 21}, {26597, 22}, {26613, 23},
    {26629, 24}, {26645, 25}, {26661, 26}, {26677, 27}, {26693, 28}, {26709, 29}, {26725, 0},  {26759, 24}, {26809, 43},
    {28044, 18}, {28045, 30}, {28050, 18}, {29283, 28}, {30517, 36}, {30518, 21}, {30519, 8},  {30520, 23}, {31000, 29},
    {31139, 15}, {31140, 44}, {31141, 56}, {31142, 55}, {31143, 15}, {31144, 44}, {31145, 56}, {31146, 55}, {31147, 11},
    {31148, 59}, {31149, 15}, {31150, 44}, {31151, 56}, {31152, 55}, {31153, 15}, {31154, 44}, {31155, 56}, {31156, 55},
    {31157, 15}, {31158, 44}, {31159, 56}, {31160, 55}, {31161, 15}, {31162, 44}, {31163, 56}, {31164, 55}, {31165, 15},
    {31245, 44}, {31325, 56}, {31405, 55}, {31485, 15}, {31565, 44}, {31645, 56}, {31725, 55}, {31805, 15}, {31811, 44},
    {31817, 56}, {31823, 55}, {31829, 15}, {31835, 44}, {31841, 56}, {31847, 55}, {31853, 15}, {31917, 44}, {31981, 56},
    {32045, 55}, {32109, 15}, {32173, 44}, {32237, 56}, {32301, 55}, {32365, 15}, {32429, 44}, {32493, 56}, {32557, 55},
    {32621, 15}, {32685, 44}, {32749, 56}, {32813, 55}, {32877, 15}, {32879, 44}, {32881, 56}, {32883, 55}, {32885, 15},
    {32887, 44}, {32889, 56}, {32891, 55}, {32893, 15}, {32897, 44}, {32901, 56}, {32905, 55}, {32909, 15}, {32913, 44},
    {32917, 56}, {32921, 55}, {32925, 15}, {32949, 44}, {32973, 56}, {32997, 55}, {33021, 15}, {33045, 44}, {33069, 56},
    {33093, 55}, {33117, 15}, {33149, 44}, {33181, 56}, {33213, 55}, {33245, 15}, {33277, 44}, {33309, 56}, {33341, 55},
    {33373, 15}, {33397, 44}, {33421, 56}, {33445, 55}, {33469, 15}, {33493, 44}, {33517, 56}, {33541, 55}, {33565, 48},
    {33586, 18}, {33606, 7},  {33663, 27}, {33664, 7},  {33696, 26}, {33712, 27}, {33713, 7},  {33769, 10}, {33772, 45},
    {33773, 59}, {35426, 29}, {35427, 60}, {35428, 15}, {35429, 30}, {35430, 0},  {35432, 2},  {35435, 61}, {35438, 20},
    {35441, 12}, {35442, 59}, {35443, 50}, {35459, 11}, {35551, 6},  {35553, 22}, {35718, 15}, {35719, 6},  {35720, 0},
    {35722, 7},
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
    {232, 30, 20},   {233, 30, 20},   {234, 30, 20},   {244, 5, 20},    {329, 60, 100},  {333, 5, 20},
    {416, 15, 100},  {417, 15, 100},  {419, 5, 20},    {455, 5, 20},    {456, 5, 20},    {457, 5, 20},
    {569, 5, 20},    {570, 5, 20},    {571, 5, 20},    {572, 5, 20},    {573, 5, 20},    {574, 5, 20},
    {575, 5, 20},    {576, 5, 20},    {591, 60, 20},   {592, 60, 20},   {593, 60, 20},   {594, 60, 20},
    {595, 60, 20},   {596, 60, 20},   {597, 60, 20},   {598, 60, 20},   {599, 60, 20},   {600, 60, 20},
    {601, 60, 20},   {602, 60, 20},   {603, 60, 20},   {604, 60, 20},   {605, 60, 20},   {606, 60, 20},
    {607, 60, 20},   {609, 5, 5},     {611, 60, 100},  {612, 60, 100},  {613, 60, 100},  {614, 60, 100},
    {615, 60, 100},  {616, 60, 100},  {653, 5, 20},    {654, 5, 20},    {655, 5, 20},    {656, 5, 20},
    {657, 5, 20},    {658, 5, 20},    {659, 5, 20},    {660, 5, 20},    {661, 5, 20},    {662, 5, 20},
    {663, 5, 20},    {664, 5, 20},    {682, 5, 20},    {683, 5, 20},    {684, 5, 20},    {685, 5, 20},
    {686, 5, 20},    {687, 5, 20},    {688, 5, 20},    {689, 5, 20},    {690, 5, 20},    {691, 5, 20},
    {692, 5, 20},    {693, 5, 20},    {694, 5, 20},    {695, 5, 20},    {696, 5, 20},    {697, 5, 20},
    {698, 5, 20},    {699, 5, 20},    {700, 5, 20},    {701, 5, 20},    {722, 60, 100},  {834, 30, 60},
    {882, 60, 60},   {927, 60, 60},   {935, 30, 20},   {951, 60, 100},  {999, 5, 20},    {1000, 15, 20},
    {1001, 30, 20},  {1002, 5, 20},   {1225, 15, 60},  {1226, 15, 60},  {1227, 60, 100}, {1228, 30, 60},
    {1229, 30, 60},  {1231, 60, 100}, {1232, 60, 100}, {1233, 60, 100}, {1235, 60, 100}, {1236, 60, 100},
    {1237, 60, 100}, {1238, 30, 60},  {1278, 5, 100},  {1279, 5, 100},  {1280, 5, 100},  {1281, 60, 100},
    {1282, 60, 100}, {1285, 60, 100},
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 19> kBlockFamiliesTable = {{
    {"prevents_decay", "AAAQAAAA+B//+/8/"
                       "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
                       "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAPHg=="},
    {"geyser_continuous", "AAAAAEA="},
    {"supports_cactus", "AAAAAIAD"},
    {"falling",
     "AAAAAIAPAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAHAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAA//8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAQ=="},
    {"block_entity",
     "AAAAAAAJAAAAAAAAAAAEAAAAAAAAAAAAgAAAwP8PLOD/4f////8DAAAQAAAAAAAAAAAAAAAAGAIIDAAAAAAA/P/IBAEAAAAAAAAAAAD+////"
     "AQAAAAAAAAAA4ID//wAAAAAAAAAAAAAAAAAAAAABAAAAAACOBGAAAAAAgH8GAAAAAAAAAAAAAAIAAMAMAAAAAAAAAADA/z8AAAAAAAAAHg=="},
    {"leaves", "AAAAAAAAAAAAAADA/w8="},
    {"exception",
     "AAAAAAAAAAAAAADA/"
     "w8AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYAAAAAAAAADAAAAAAAAAAAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAID//w=="},
    {"stairs", "AAAAAAAAAAAAAAAAAAAAAAAAAACA/"
               "38AAAAAAAAAEAAAEAAAAAAAAAAAAAAAAAAAAAAAAHAIAgCBAwAAAAAAAAAAQAAAAAD+AQcAAAAAAAAAEAAAAAAAAABAAAAAAAAAAAD/"
               "/wAAAAAAAAAAAACA/x8AAAAAAAAAAAAABgAAgIAEAAAAAAAQIYgIEQEAAADAPwAAAAAAAAAAAACIiA=="},
    {"maintains_farmland", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAQAAAAAAAgAAAAAAAAAAAAAAAAAAAAAAAAA8AgAAAAAAAAAAGAAAAAAAAA"
                           "AAAAAAAAAAAAAAAAAAAAAAPwPAAAACwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAQ=="},
    {"fence", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAAAAQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
              "AAAAAAAAAADwPwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAY"},
    {"fences_tag", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAAAAQAAAAAAAAAAAAAAAAAAAAAAAAA"
                   "AAAAAAAAAAAAAAADwPwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAY"},
    {"wooden_fences_tag", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
                          "AAAAAAAAAAAAAAAAAAAAAADwPwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAY"},
    {"soul_fire_base", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAQ=="},
    {"bars", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgP8AAgAAAAAAAAAAAAAAAAAAAAAA/v8B"},
    {"gate", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
             "AAAAAAAAPwPAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACAAQ=="},
    {"wall",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAMAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA/H8AAAAAAAAAAAAAAAFBAAAAAAAgQhARIgIAAAAAAAAAAAAAAAAAAAAgIgI="},
    {"walls_tag",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgAAAAMAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA/H8AAAAAAAAAAAAAAAFBAAAAAAAgQhARIgIAAAAAAAAAAAAAAAAAAAAgIgI="},
    {"geyser_periodic", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
                        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAI="},
    {"hatch_boost",
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQ="},
}};

constexpr std::array<std::string_view, 318> kItemStackingTable = {{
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
    "8687|nether_portal|axis=x,z",
    "11203|end_portal_frame|eye=true,false;facing=north,south,west,east",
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
    "8599|cactus|age=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15",
    "8616|clay|",
    "8635|oak_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "8784|oak_trapdoor|facing=north,south,west,east;half=top,bottom;open=true,false;powered=true,false;waterlogged="
    "true,false",
    "8848|spruce_trapdoor|facing=north,south,west,east;half=top,bottom;open=true,false;powered=true,false;waterlogged="
    "true,false",
    "8976|jungle_trapdoor|facing=north,south,west,east;half=top,bottom;open=true,false;powered=true,false;waterlogged="
    "true,false",
    "9488|stone_bricks|",
    "9692|iron_bars|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "10034|glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "10066|pumpkin|",
    "10067|melon|",
    "10076|pumpkin_stem|age=0,1,2,3,4,5,6,7",
    "10084|melon_stem|age=0,1,2,3,4,5,6,7",
    "10380|oak_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "11186|brewing_stand|has_bottle_0=true,false;has_bottle_1=true,false;has_bottle_2=true,false",
    "11195|water_cauldron|level=1,2,3",
    "11235|sandstone_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "11470|spruce_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_left,"
    "outer_right;waterlogged=true,false",
    "11723|cobblestone_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "12374|potted_spruce_sapling|",
    "12384|potted_dandelion|",
    "12386|potted_poppy|",
    "12400|potted_dead_bush|",
    "12401|potted_cactus|",
    "12402|carrots|age=0,1,2,3,4,5,6,7",
    "12410|potatoes|age=0,1,2,3,4,5,6,7",
    "12490|jungle_button|face=floor,wall,ceiling;facing=north,south,west,east;powered=true,false",
    "13211|white_terracotta|",
    "13212|orange_terracotta|",
    "13215|yellow_terracotta|",
    "13216|lime_terracotta|",
    "13225|red_terracotta|",
    "13227|white_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,"
    "false",
    "13259|orange_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west="
    "true,false",
    "13355|yellow_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west="
    "true,false",
    "13611|brown_stained_glass_pane|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,"
    "false",
    "13739|acacia_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_left,"
    "outer_right;waterlogged=true,false",
    "14740|hay_block|axis=x,y,z",
    "14743|white_carpet|",
    "14744|orange_carpet|",
    "14747|yellow_carpet|",
    "14748|lime_carpet|",
    "14753|purple_carpet|",
    "14754|blue_carpet|",
    "14756|green_carpet|",
    "14757|red_carpet|",
    "14759|terracotta|",
    "14761|packed_ice|",
    "14770|tall_grass|half=upper,lower",
    "14772|large_fern|half=upper,lower",
    "15078|brown_wall_banner|facing=north,south,west,east",
    "15177|oak_slab|type=top,bottom,double;waterlogged=true,false",
    "15183|spruce_slab|type=top,bottom,double;waterlogged=true,false",
    "15201|acacia_slab|type=top,bottom,double;waterlogged=true,false",
    "15255|sandstone_slab|type=top,bottom,double;waterlogged=true,false",
    "15273|cobblestone_slab|type=top,bottom,double;waterlogged=true,false",
    "15321|smooth_stone|",
    "15322|smooth_stone_slab|type=top,bottom,double;waterlogged=true,false",
    "15328|smooth_sandstone|",
    "15331|spruce_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "15395|jungle_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "15427|acacia_fence_gate|facing=north,south,west,east;in_wall=true,false;open=true,false;powered=true,false",
    "15651|spruce_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "15715|jungle_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "15747|acacia_fence|east=true,false;north=true,false;south=true,false;waterlogged=true,false;west=true,false",
    "15971|spruce_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,"
    "false",
    "16099|jungle_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,"
    "false",
    "16163|acacia_door|facing=north,south,west,east;half=upper,lower;hinge=left,right;open=true,false;powered=true,"
    "false",
    "16792|beetroots|age=0,1,2,3",
    "16796|dirt_path|",
    "16947|white_glazed_terracotta|facing=north,south,west,east",
    "16951|orange_glazed_terracotta|facing=north,south,west,east",
    "16959|light_blue_glazed_terracotta|facing=north,south,west,east",
    "16963|yellow_glazed_terracotta|facing=north,south,west,east",
    "16967|lime_glazed_terracotta|facing=north,south,west,east",
    "18624|sea_pickle|pickles=1,2,3,4;waterlogged=true,false",
    "18632|blue_ice|",
    "18650|cave_air|",
    "19213|smooth_sandstone_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,"
    "outer_left,outer_right;waterlogged=true,false",
    "19373|granite_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "19693|diorite_stairs|facing=north,south,west,east;half=top,bottom;shape=straight,inner_left,inner_right,outer_"
    "left,outer_right;waterlogged=true,false",
    "19809|smooth_sandstone_slab|type=top,bottom,double;waterlogged=true,false",
    "19845|diorite_slab|type=top,bottom,double;waterlogged=true,false",
    "21147|granite_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "23091|sandstone_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "23739|diorite_wall|east=none,low,tall;north=none,low,tall;south=none,low,tall;up=true,false;waterlogged=true,"
    "false;west=none,low,tall",
    "24095|loom|facing=north,south,west,east",
    "24099|barrel|facing=north,east,south,west,up,down;open=true,false",
    "24111|smoker|facing=north,south,west,east;lit=true,false",
    "24119|blast_furnace|facing=north,south,west,east;lit=true,false",
    "24127|cartography_table|",
    "24128|fletching_table|",
    "24129|grindstone|face=floor,wall,ceiling;facing=north,south,west,east",
    "24141|lectern|facing=north,south,west,east;has_book=true,false;powered=true,false",
    "24157|smithing_table|",
    "24158|stonecutter|facing=north,south,west,east",
    "24162|bell|attachment=floor,ceiling,single_wall,double_wall;facing=north,south,west,east;powered=true,false",
    "24194|lantern|hanging=true,false;waterlogged=true,false",
    "24234|campfire|facing=north,south,west,east;lit=true,false;signal_fire=true,false;waterlogged=true,false",
    "25083|jigsaw|orientation=down_east,down_north,down_south,down_west,up_east,up_north,up_south,up_west,west_up,east_"
    "up,north_up,south_up",
    "25100|composter|level=0,1,2,3,4,5,6,7,8",
}};

constexpr std::array<std::pair<std::string_view, std::string_view>, 796> kBlockInstrumentsTable = {{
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
     "AAAAAAAAAAAAAAAAAAAAAANAOAPAQARASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASAS"
     "ASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASA"
     "SASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASAS"
     "ASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASA"
     "SASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASAS"
     "ASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASA"
     "SASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASAS"
     "ASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASA"
     "SASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASASAS"
     "ASASASASASASASASASASASASASASASASASASASATAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAU"
     "AUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUA"
     "UAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAUAAAAAAAAAVAVAVAVAVAVAVAVAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWA"
     "WAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWA"
     "WAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWA"
     "WAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAXAXAXAXAXAXAXAXAYAYAYAYAYAYAYAYAXAXAXAXAXAXAXAXAYAYAYAYAYAYAYAYAXAXAXAXAXAXAXAXAYAYAYAYAYA"
     "YAYAYAXAXAXAXAXAXAXAXAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAa"
     "AaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAZAZAaAaAbAbAcAcAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd"
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd"
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd"
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd"
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd",
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd"
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAd"
     "AdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdA"
     "dAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAdAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYAYAYAYAYAYAYAYAOAOAPAPAQ"
     "AQARARAeAeAeAeAeAeAeAeAfAfAgAgAgAgAgAgAgAgAYAYAYAYAYAYAYAYAgAgAgAgAgAgAgAgAYAYAYAYAYAYAYAYAgAgAgAgAgAgAgAgAYAYAYA"
     "YAYAYAYAYAgAgAgAgAgAgAgAgAYAYAYAYAYAYAYAYAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAAAAAAAAANANAOAOAPAPAQAQARAR"
     "AYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAhAhAhAhAhAhAhAhAAAAABABABABABABABABABABABABABABABABAiAAAjAjAjAjA"
     "jAjAjAjAjAjAjAjAjAjAjAjAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAANAO"
     "APAQARANAOAPAQARAAAAAAAAAAAAAAAAAAAAAAAWAWAWAWAWAWAWAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFA"
     "FAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVAVA"
     "VAVAkAlAmAnAoApAqArAsAtAuAvAwAxAyAzA0A1A2A3A4A5A6A7A8A9A+A/"
     "BABBBCABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABBDABBDABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAzABAzABABABABABABABABABABABABAB"
     "A7ABA7ABABABABABA/ABA/"
     "ABBEABBEBCABBCABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABA"
     "BABABABABABABABABABABABABBDABBDABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAzABAzABABABABABABABABAB"
     "ABABABABA7ABA7ABABABABABA/ABA/"
     "ABBEABBEBCABBCABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB"
     "FAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABGBGBGBGAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABHBIBJBKB"
     "HBIBJBKBHBIBJBKAOAPAQARAOAPAQARAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAOAOAPAPAQAQARA"
     "RAOAOAPAPAQAQARARAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAVAVAVAV"
     "AVAVAVAVAVAVAVAVAVAVAVAVAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeA"
     "eAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAY"
     "AYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQA"
     "QARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAe"
     "AeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfAfA"
     "fAfAfAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAFAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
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
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLAAAAAABMACBNACBOACBPACBQACBRACAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWA"
     "WAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWA"
     "WAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbA"
     "cAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAZAaAbAcAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAABSBSBSBSBSBSBSBSAYAYAYAYAYAYAYAYBSBSBSBSBSBSBSBSAYAYAYAYAY",
     "AYAYAYBSBSBSBSBSBSBSBSAYAYAYAYAYAYAYAYBSBSBSBSBSBSBSBSAYAYAYAYAYAYAYAYBTBTBTBTBTBTBTBTAYAYAYAYAYAYAYAYBTBTBTBTBTB"
     "TBTBTAYAYAYAYAYAYAYAYBTBTBTBTBTBTBTBTAYAYAYAYAYAYAYAYBTBTBTBTBTBTBTBTAYAYAYAYAYAYAYAYBUBUBUBUBUBUBUBUAYAYAYAYAYAY"
     "AYAYBUBUBUBUBUBUBUBUAYAYAYAYAYAYAYAYBUBUBUBUBUBUBUBUAYAYAYAYAYAYAYAYBUBUBUBUBUBUBUBUAYAYAYAYAYAYAYAYBVBVBVBVBVBVB"
     "VBVAYAYAYAYAYAYAYAYBVBVBVBVBVBVBVBVAYAYAYAYAYAYAYAYBVBVBVBVBVBVBVBVAYAYAYAYAYAYAYAYBVBVBVBVBVBVBVBVAYAYAYAYAYAYAY"
     "AYBWBWBWBWBWBWBWBWAYAYAYAYAYAYAYAYBWBWBWBWBWBWBWBWAYAYAYAYAYAYAYAYBWBWBWBWBWBWBWBWAYAYAYAYAYAYAYAYBWBWBWBWBWBWBWB"
     "WAYAYAYAYAYAYAYAYBXBXBXBXBXBXBXBXAYAYAYAYAYAYAYAYBXBXBXBXBXBXBXBXAYAYAYAYAYAYAYAYBXBXBXBXBXBXBXBXAYAYAYAYAYAYAYAY"
     "BXBXBXBXBXBXBXBXAYAYAYAYAYAYAYAYBYBYBYBYBYBYBYBYAYAYAYAYAYAYAYAYBYBYBYBYBYBYBYBYAYAYAYAYAYAYAYAYBYBYBYBYBYBYBYBYA"
     "YAYAYAYAYAYAYAYBYBYBYBYBYBYBYBYAYAYAYAYAYAYAYAYBZBZBZBZBZBZBZBZAYAYAYAYAYAYAYAYBZBZBZBZBZBZBZBZAYAYAYAYAYAYAYAYBZ"
     "BZBZBZBZBZBZBZAYAYAYAYAYAYAYAYBZBZBZBZBZBZBZBZAYAYAYAYAYAYAYAYBaBaBaBaBaBaBaBaAYAYAYAYAYAYAYAYBaBaBaBaBaBaBaBaAYA"
     "YAYAYAYAYAYAYBaBaBaBaBaBaBaBaAYAYAYAYAYAYAYAYBaBaBaBaBaBaBaBaAYAYAYAYAYAYAYAYBbBbBbBbBbBbBbBbAYAYAYAYAYAYAYAYBbBb"
     "BbBbBbBbBbBbAYAYAYAYAYAYAYAYBbBbBbBbBbBbBbBbAYAYAYAYAYAYAYAYBbBbBbBbBbBbBbBbAYAYAYAYAYAYAYAYAAAAAAAAAAAABcBcBcBcB"
     "cBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBcBc"
     "BcBcBcABABABABABABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAVAVBdAVBdAVBdAVBdAVBdAVBe"
     "ACAVAVAVAVAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABfBfBfBfBfBfBfBfBfBfB"
     "fBfBfBfBfBfBfBfBfBfBfBfBfBfBfBfBfAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYA"
     "YAYAOAOAPAPAQAQARARAOAOAPAPAQAQARARAOAOAPAPAQAQARARAOAOAPAPAQAQARARAOAOAPAPAQAQARARAOAOAPAPAQAQARARAOAOAPAPAQAQAR"
     "ARAOAOAPAPAQAQARARAOAOAPAPAQAQARARAOAOAPAPAQAQARARBgBgBgBgBgBgBgBgAAAAAABhBhBhBhBhBhBhBhBhBhBhBhBhAAAAAABiBiAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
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
     "AAAAAAAAAAAAABjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjBjAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYAYAYAYAYAYAYA"
     "YAdAdAdAdAdAdAdAdAPAPAOAOARARAQAQAPAPAOAOARARAQAQAdAdANANAdAdANANAdAdANANAdAdANANAdAdANANAdAdANANAdAdANANAdAdANAN"
     "AdAdANANAdAdANANAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAACACACACAAAAAAAAAAAAAAAAAAAAAAAAAABkAABkBkAAAAAAAAAAAAAAAAAAAAAAAAAABkAABlBlBlBlBl"
     "BlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBlBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBmBkAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAfAfAfAfAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeA"
     "YAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeBnBnBnBnBnBnBnBnAYAYAYAYAYAYAYAYBnBnBnBnBnBnBnBnAYAYAYAYAYAYAYAYBn"
     "BnBnBnBnBnBnBnAYAYAYAYAYAYAYAYBnBnBnBnBnBnBnBnAYAYAYAYAYAYAYAYBoBoBoBoBoBoBoBoAYAYAYAYAYAYAYAYBoBoBoBoBoBoBoBoAYA"
     "YAYAYAYAYAYAYBoBoBoBoBoBoBoBoAYAYAYAYAYAYAYAYBoBoBoBoBoBoBoBoAYAYAYAYAYAYAYAYAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAW"
     "AWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAZAZAaAaAbAbAcAcAZAZA"
     "aAaAbAbAcAcAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAfAfAYAYAYAYAYAYAYAYAOAOAPAPAQAQARARAeAeAeAeAeAeAeAeAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANAN"
     "ANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANA"
     "NANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANAN"
     "ANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANA"
     "NANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANANAN"
     "ANANANANANANANANANANANANANAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAWAAAAAOAOARARAPAPAQA"
     "QAYAYAeAeAOAOARARAPAPAQAQAYAYAeAeAOAOARARAPAPAQAQAYAYAeAeAOAOARARAPAPAQAQAYAYAeAeAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABABABABAB"
     "ABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABABB"
     "DABBDABABABABABABABABABABABABABABABABABABABABABABABABABABABABABAzABAzABABABABABABABABABABABABABA7ABA7ABABABABABA/"
     "ABA/"
     "ABBEABBEBCABBCABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABpBpB"
     "pBpBpBpBpBpAYAYAYAYAYAYAYAYBpBpBpBpBpBpBpBpAYAYAYAYAYAYAYAYBpBpBpBpBpBpBpBpAYAYAYAYAYAYAYAYBpBpBpBpBpBpBpBpAYAYAY"
     "AYAYAYAYAYBqBqBqBqBqBqBqBqAYAYAYAYAYAYAYAYBqBqBqBqBqBqBqBqAYAYAYAYAYAYAYAYBqBqBqBqBqBqBqBqAYAYAYAYAYAYAYAYBqBqBqB"
     "qBqBqBqBqAYAYAYAYAYAYAYAYBrBrBrBrBrBrBrBrAYAYAYAYAYAYAYAYBrBrBr",
     "BrBrBrBrBrAYAYAYAYAYAYAYAYBrBrBrBrBrBrBrBrAYAYAYAYAYAYAYAYBrBrBrBrBrBrBrBrAYAYAYAYAYAYAYAYBsBsBsBsBsBsBsBsAYAYAYA"
     "YAYAYAYAYBsBsBsBsBsBsBsBsAYAYAYAYAYAYAYAYBsBsBsBsBsBsBsBsAYAYAYAYAYAYAYAYBsBsBsBsBsBsBsBsAYAYAYAYAYAYAYAYBtBtBtBt"
     "BtBtBtBtAYAYAYAYAYAYAYAYBtBtBtBtBtBtBtBtAYAYAYAYAYAYAYAYBtBtBtBtBtBtBtBtAYAYAYAYAYAYAYAYBtBtBtBtBtBtBtBtAYAYAYAYA"
     "YAYAYAYBuBuBuBuBuBuBuBuAYAYAYAYAYAYAYAYBuBuBuBuBuBuBuBuAYAYAYAYAYAYAYAYBuBuBuBuBuBuBuBuAYAYAYAYAYAYAYAYBuBuBuBuBu"
     "BuBuBuAYAYAYAYAYAYAYAYBvBvBvBvBvBvBvBvAYAYAYAYAYAYAYAYBvBvBvBvBvBvBvBvAYAYAYAYAYAYAYAYBvBvBvBvBvBvBvBvAYAYAYAYAYA"
     "YAYAYBvBvBvBvBvBvBvBvAYAYAYAYAYAYAYAYBwBwBwBwBwBwBwBwAYAYAYAYAYAYAYAYBwBwBwBwBwBwBwBwAYAYAYAYAYAYAYAYBwBwBwBwBwBw"
     "BwBwAYAYAYAYAYAYAYAYBwBwBwBwBwBwBwBwAYAYAYAYAYAYAYAYAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABxBxAeAeBxBxAeAeBxBxAeAeBxBxAeAe"
     "BxBxAeAeByByAeAeByByAeAeByByAeAeByByAeAeByByAeAeBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzB"
     "zBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzBzAdAEAEBLACACACACACACACACACACACACACACACACACACACACACACACACACACACACACACAC"
     "ACAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAYAAB0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0B0ABABABABABABA"
     "BABB1B1B2B2B1B1B2B2B1B1B2B2B1B1B2B2AeAeAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAB3AAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
     "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABLBLBLBLBLB"
     "LBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBL"
     "BLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLBLB4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B"
     "4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B4B5B5ACACAAAAAC"});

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
