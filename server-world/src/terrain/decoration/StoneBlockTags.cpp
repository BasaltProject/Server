#include <basalt/server/world/terrain/decoration/StoneBlockTags.hpp>

namespace basalt::server::world::terrain::decoration {

const stoneBlockTags::PathSet& stoneBlockTags::baseStoneOverworld() {
    static const PathSet paths = {"stone", "granite", "diorite", "andesite", "tuff", "deepslate"};
    return paths;
}

const stoneBlockTags::PathSet& stoneBlockTags::stoneOreReplaceables() {
    static const PathSet paths = {"stone", "granite", "diorite", "andesite"};
    return paths;
}

const stoneBlockTags::PathSet& stoneBlockTags::deepslateOreReplaceables() {
    static const PathSet paths = {"deepslate"};
    return paths;
}

const stoneBlockTags::PathSet& stoneBlockTags::heightSpecificOreReplaceables() {
    static const PathSet paths = {"tuff"};
    return paths;
}

const stoneBlockTags::PathSet& stoneBlockTags::iceCaveBaseStone() {
    static const PathSet paths = {"stone", "granite",   "diorite", "andesite",
                                  "tuff",  "deepslate", "calcite", "packed_ice"};
    return paths;
}

const stoneBlockTags::PathSet& stoneBlockTags::iceCaveHeightSpecific() {
    static const PathSet paths = {"tuff", "calcite", "packed_ice"};
    return paths;
}

} // namespace basalt::server::world::terrain::decoration
