#pragma once

#include <basalt/server/runtime/entity/ai/BrainKit.hpp>

#include <cstdint>
#include <optional>

namespace basalt::server::runtime::entity {

/// parity: `Nautilus`, `ZombieNautilus`, their two `Ai` classes and `ChargeAttack`.
namespace nautiluses {

struct NautilusState {
    ai::brainKit::Motion motion;
    ai::brainKit::Look look;
    ai::brainKit::Temptation temptation;
    ai::brainKit::Memory<std::int32_t> angryAt;
    std::optional<std::int32_t> breedTarget;
    std::int32_t panicTicks = 0;
    std::int32_t chargeCooldown = 0;
    std::int32_t attackCooldown = 0;
    std::int32_t chargeTicks = 0;
    ai::brainKit::Vec chargeFrom{};
    ai::brainKit::Vec chargeVelocity{};
    bool seeded = false;
};

[[nodiscard]] NautilusState& stateOf(ServerEntity& nautilus);

[[nodiscard]] inline bool isNautilus(const wire::common::Identifier& type) {
    return type.path() == "nautilus" || type.path() == "zombie_nautilus";
}

} // namespace nautiluses

} // namespace basalt::server::runtime::entity
