#pragma once

#include <basalt/wire/common/Identifier.hpp>

#include <memory>

namespace basalt::server::runtime::entity {
class ServerEntity;
}

namespace basalt::server::runtime::entity::ai {

class GoalSelector;

/// parity: every mob's own `registerGoals`, priority for priority.
namespace mobGoals {

/// parity: `Mob.registerGoals` for this type, or nothing when this build has none for it.
[[nodiscard]] std::unique_ptr<GoalSelector> forType(const wire::common::Identifier& type);

/// The goals of this very mob, which for the killer rabbit are not its type's; it also takes on that one's armour.
[[nodiscard]] std::unique_ptr<GoalSelector> forMob(ServerEntity& mob);

} // namespace mobGoals

} // namespace basalt::server::runtime::entity::ai
