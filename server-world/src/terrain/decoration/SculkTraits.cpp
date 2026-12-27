#include "SculkShared.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain::decoration::sculk {
namespace {

using PathSet = std::set<std::string, std::less<>>;

constexpr std::uint32_t kKnown = 1U << 31;

const PathSet& veinSupports() {
    static const PathSet paths = {"stone",           "andesite", "diorite", "granite",
                                  "dripstone_block", "calcite",  "tuff",    "deepslate"};
    return paths;
}

const PathSet& spreadForbiddenSupports() {
    static const PathSet paths = {"sculk", "sculk_catalyst", "moving_piston"};
    return paths;
}

const PathSet& nonSturdyBlocks() {
    static const PathSet paths = {"sculk_vein",        "sculk_sensor", "sculk_shrieker",
                                  "pointed_dripstone", "sulfur_spike", "snow"};
    return paths;
}

const PathSet& replaceable() {
    static const PathSet paths = {"stone",
                                  "granite",
                                  "diorite",
                                  "andesite",
                                  "tuff",
                                  "deepslate",
                                  "dirt",
                                  "coarse_dirt",
                                  "rooted_dirt",
                                  "mud",
                                  "muddy_mangrove_roots",
                                  "moss_block",
                                  "pale_moss_block",
                                  "grass_block",
                                  "podzol",
                                  "mycelium",
                                  "terracotta",
                                  "white_terracotta",
                                  "orange_terracotta",
                                  "magenta_terracotta",
                                  "light_blue_terracotta",
                                  "yellow_terracotta",
                                  "lime_terracotta",
                                  "pink_terracotta",
                                  "gray_terracotta",
                                  "light_gray_terracotta",
                                  "cyan_terracotta",
                                  "purple_terracotta",
                                  "blue_terracotta",
                                  "brown_terracotta",
                                  "green_terracotta",
                                  "red_terracotta",
                                  "black_terracotta",
                                  "crimson_nylium",
                                  "warped_nylium",
                                  "netherrack",
                                  "basalt",
                                  "blackstone",
                                  "sand",
                                  "red_sand",
                                  "gravel",
                                  "soul_sand",
                                  "soul_soil",
                                  "calcite",
                                  "smooth_basalt",
                                  "clay",
                                  "dripstone_block",
                                  "end_stone",
                                  "red_sandstone",
                                  "sandstone",
                                  "sulfur",
                                  "cinnabar"};
    return paths;
}

const PathSet& replaceableWorldGen() {
    static const PathSet paths = [] {
        PathSet built = replaceable();
        built.insert({"deepslate_bricks", "deepslate_tiles", "cobbled_deepslate", "cracked_deepslate_bricks",
                      "cracked_deepslate_tiles", "polished_deepslate"});
        return built;
    }();
    return paths;
}

[[nodiscard]] std::uint32_t computeTraits(const std::int32_t stateId) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    if (block == nullptr) {
        return 0;
    }
    const std::string& path = block->path();
    std::uint32_t traits = 0;
    for (const auto& [applies, trait] : std::initializer_list<std::pair<bool, std::uint32_t>>{
             {path == "water", kWater},
             {path == "sculk", kSculk},
             {path == "sculk_vein", kVein},
             {path == "sculk_sensor" || path == "sculk_shrieker", kGrowth},
             {nonSturdyBlocks().contains(path), kNonSturdy},
             {veinSupports().contains(path), kVeinSupport},
             {spreadForbiddenSupports().contains(path), kSpreadForbidden},
             {replaceable().contains(path), kReplaceable},
             {replaceableWorldGen().contains(path), kReplaceableWorldGen}}) {
        traits |= applies ? trait : 0;
    }
    const std::map<std::string, std::string> properties = registry::blockStateDefinitions::propertiesOf(stateId);
    for (const Direction& direction : kDirections) {
        const auto found = properties.find(std::string{direction.property});
        traits |= found != properties.end() && found->second == "true" ? faceBit(direction) : 0;
    }
    return traits;
}

} // namespace

std::uint32_t traitsOf(const std::int32_t stateId) {
    static std::vector<std::atomic<std::uint32_t>> table(
        static_cast<std::size_t>(registry::blockStateDefinitions::stateIdBound()));
    if (stateId < 0 || static_cast<std::size_t>(stateId) >= table.size()) {
        return 0;
    }
    std::atomic<std::uint32_t>& slot = table[static_cast<std::size_t>(stateId)];
    std::uint32_t traits = slot.load(std::memory_order_relaxed);
    if (traits == 0) {
        traits = computeTraits(stateId) | kKnown;
        slot.store(traits, std::memory_order_relaxed);
    }
    return traits;
}

std::int32_t veinWith(const std::uint32_t faces, const bool waterlogged) {
    static const std::array<std::int32_t, 128> byFaces = [] {
        std::array<std::int32_t, 128> built{};
        for (std::uint32_t at = 0; at < built.size(); ++at) {
            std::map<std::string, std::string> properties{{"waterlogged", at >= 64 ? "true" : "false"}};
            for (const Direction& direction : kDirections) {
                properties.emplace(std::string{direction.property}, (at & faceBit(direction)) != 0 ? "true" : "false");
            }
            const std::optional<std::int32_t> stateId =
                registry::blocks::stateIdOf(wire::common::Identifier::vanilla("sculk_vein"), properties);
            if (!stateId.has_value()) {
                throw std::runtime_error{"sculk_vein lacks a state"};
            }
            built[at] = *stateId;
        }
        return built;
    }();
    return byFaces[faces + (waterlogged ? 64U : 0U)];
}

bool isWaterBlock(const std::int32_t stateId) { return (traitsOf(stateId) & kWater) != 0; }

bool hasSourceWater(const std::int32_t stateId) {
    const std::int32_t water = registry::blocks::water().stateId;
    return registry::blockFluids::hasWaterFluid(stateId) && (stateId < water + 1 || stateId > water + 15);
}

} // namespace basalt::server::world::terrain::decoration::sculk
