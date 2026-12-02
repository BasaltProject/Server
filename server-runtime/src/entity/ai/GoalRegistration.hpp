#pragma once

#include <basalt/server/runtime/entity/ai/GoalSelector.hpp>

#include <cstdint>
#include <functional>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <utility>

namespace basalt::server::runtime::entity::ai {

using Names = std::set<std::string, std::less<>>;

/// parity: `LookAtPlayerGoal`'s range, six blocks for an animal and eight for a monster.
inline constexpr double kLookNear = 6.0;
inline constexpr double kLookFar = 8.0;

template <typename GoalType, typename... Args>
void add(GoalSelector& selector, std::int32_t priority, Args&&... args) {
    selector.add(priority, std::make_unique<GoalType>(std::forward<Args>(args)...), goalNameOf<GoalType>());
}

[[nodiscard]] const Names& monsterNames();
[[nodiscard]] const Names& enemyNames();
[[nodiscard]] const Names& raiderNames();
[[nodiscard]] const Names& wolfBegItems();

/// parity: `AbstractHorse.registerGoals` and the llamas'; false for anything else.
bool buildHorse(GoalSelector& selector, std::string_view path);

/// parity: the `registerGoals` of the water creatures; false for anything else.
bool buildSwimmer(GoalSelector& selector, std::string_view path);

/// parity: `WanderingTrader.registerGoals`; false for anything else.
bool buildVillage(GoalSelector& selector, std::string_view path);

} // namespace basalt::server::runtime::entity::ai
