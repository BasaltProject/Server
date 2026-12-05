#pragma once

#include <basalt/server/runtime/entity/MobEquipment.hpp>
#include <basalt/server/world/loot/Loot.hpp>

#include <functional>
#include <optional>

namespace basalt::server::runtime::entity::itemReplace {

using Stack = server::world::loot::ItemStack;
using Preferred = std::function<bool(const Stack&)>;

/// parity: `Mob.canReplaceCurrentItem`, with `preferred` standing in for `getPreferredWeaponType`.
[[nodiscard]] bool canReplace(const Stack& incoming, const std::optional<Stack>& current, mobEquipment::Slot slot,
                              const Preferred& preferred = {});

} // namespace basalt::server::runtime::entity::itemReplace
