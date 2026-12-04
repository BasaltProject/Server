#pragma once

#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>

#include <vector>

namespace basalt::server::runtime::happyGhast {

/// parity: `HappyGhast.tick`'s slow healing and its holding still for a player standing on it.
void tick(world::LoadedWorld& world, entity::ServerEntity& ghast, const std::vector<entity::ai::PlayerView>& players);

} // namespace basalt::server::runtime::happyGhast
