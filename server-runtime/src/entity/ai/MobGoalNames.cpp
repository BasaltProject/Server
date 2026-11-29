#include "GoalRegistration.hpp"

namespace basalt::server::runtime::entity::ai {

/// parity: every type under `Monster`.
const Names& monsterNames() {
    static const Names kTypes{
        "blaze",    "bogged",         "breeze",          "cave_spider",     "creaking", "creeper",
        "drowned",  "elder_guardian", "enderman",        "endermite",       "evoker",   "giant",
        "guardian", "husk",           "illusioner",      "parched",         "piglin",   "piglin_brute",
        "pillager", "ravager",        "silverfish",      "skeleton",        "spider",   "stray",
        "vex",      "vindicator",     "warden",          "witch",           "wither",   "wither_skeleton",
        "zoglin",   "zombie",         "zombie_villager", "zombified_piglin"};
    return kTypes;
}

/// parity: `Enemy`, the monsters and those that are hostile without being one.
const Names& enemyNames() {
    static const Names kTypes = [] {
        Names types = monsterNames();
        types.insert({"ender_dragon", "ghast", "hoglin", "magma_cube", "phantom", "shulker", "slime"});
        return types;
    }();
    return kTypes;
}

/// parity: `Raider`, whose hits the illagers let pass.
const Names& raiderNames() {
    static const Names kTypes{"pillager", "vindicator", "evoker", "illusioner", "witch", "ravager"};
    return kTypes;
}

} // namespace basalt::server::runtime::entity::ai
