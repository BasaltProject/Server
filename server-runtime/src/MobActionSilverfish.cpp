#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/BlockChangeBroadcaster.hpp>
#include <basalt/server/runtime/MobActionSystem.hpp>
#include <basalt/server/runtime/NaturalSpawningSystem.hpp>
#include <basalt/server/runtime/entity/MobOverrides.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/plugins/HookEvents.hpp>
#include <basalt/server/runtime/world/GameRules.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <string_view>

namespace basalt::server::runtime {
namespace {

/// parity: `InfestedBlock`'s hosts, null for anything else.
[[nodiscard]] const server::registry::BlockState* infestedFor(const world::LoadedWorld& world,
                                                              const std::array<std::int32_t, 3>& at) {
    static constexpr std::array<std::string_view, 7> kHosts{"stone",
                                                            "cobblestone",
                                                            "stone_bricks",
                                                            "mossy_stone_bricks",
                                                            "cracked_stone_bricks",
                                                            "chiseled_stone_bricks",
                                                            "deepslate"};
    const std::optional<std::int32_t> state = world.state().blockState(at[0], at[1], at[2]);
    const wire::common::Identifier* block =
        state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
    if (block == nullptr || std::ranges::find(kHosts, block->path()) == kHosts.end()) {
        return nullptr;
    }
    return server::registry::blocks::named("infested_" + std::string{block->path()});
}

} // namespace

bool MobActionSystem::canInfest(const entity::ServerEntity& mob, const std::array<std::int32_t, 3>& at) {
    const world::LoadedWorld* world = worldOf(mob);
    return world != nullptr &&
           entity::mobOverrides::griefing(mob, world->gameRules().get(world::gameRules::kMobGriefing)) &&
           infestedFor(*world, at) != nullptr;
}

void MobActionSystem::infest(entity::ServerEntity& silverfish, const std::array<std::int32_t, 3>& at) {
    world::LoadedWorld* world = worldOf(silverfish);
    if (world == nullptr) {
        return;
    }
    const server::registry::BlockState* infested = infestedFor(*world, at);
    const std::optional<std::int32_t> before = world->state().blockState(at[0], at[1], at[2]);
    if (infested == nullptr || !before.has_value() ||
        !plugins::hookEvents::changeBlockAllowed(world->events(), world->name(), silverfish, at[0], at[1], at[2],
                                                 *before, infested->stateId, "enter_block") ||
        !world->state().setBlockState(at[0], at[1], at[2], infested->stateId)) {
        return;
    }
    broadcaster_->announceBlock(watchersOf(*world),
                                world::BlockChange{.x = at[0], .y = at[1], .z = at[2], .stateId = infested->stateId});
    silverfish.removed = true;
}

void MobActionSystem::wakeSilverfish(entity::ServerEntity& silverfish, random::RandomSource& random) {
    world::LoadedWorld* world = worldOf(silverfish);
    if (world == nullptr) {
        return;
    }
    const bool griefing =
        entity::mobOverrides::griefing(silverfish, world->gameRules().get(world::gameRules::kMobGriefing));
    const auto x = static_cast<std::int32_t>(std::floor(silverfish.x));
    const auto y = static_cast<std::int32_t>(std::floor(silverfish.y));
    const auto z = static_cast<std::int32_t>(std::floor(silverfish.z));
    // parity: `SilverfishWakeUpFriendsGoal` searches outwards: zero, one, minus one, two and so on.
    const auto next = [](std::int32_t offset) { return offset <= 0 ? 1 - offset : -offset; };
    for (std::int32_t dy = 0; dy <= 5 && dy >= -5; dy = next(dy)) {
        for (std::int32_t dx = 0; dx <= 10 && dx >= -10; dx = next(dx)) {
            for (std::int32_t dz = 0; dz <= 10 && dz >= -10; dz = next(dz)) {
                const std::array<std::int32_t, 3> at{x + dx, y + dy, z + dz};
                const std::optional<std::int32_t> state = world->state().blockState(at[0], at[1], at[2]);
                const wire::common::Identifier* block =
                    state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
                if (block == nullptr || !block->path().starts_with("infested_")) {
                    continue;
                }
                const server::registry::BlockState* host =
                    server::registry::blocks::named(std::string{block->path().substr(9)});
                const std::int32_t after =
                    griefing || host == nullptr ? server::registry::blocks::air().stateId : host->stateId;
                if (!world->state().setBlockState(at[0], at[1], at[2], after)) {
                    continue;
                }
                broadcaster_->announceBlock(watchersOf(*world),
                                            world::BlockChange{.x = at[0], .y = at[1], .z = at[2], .stateId = after});
                if (griefing) {
                    static_cast<void>(spawning_->spawnMob(*world, wire::common::Identifier::vanilla("silverfish"),
                                                          at[0] + 0.5, at[1], at[2] + 0.5));
                }
                if (random.nextBoolean()) {
                    return;
                }
            }
        }
    }
}

} // namespace basalt::server::runtime
