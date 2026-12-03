#pragma once

#include <basalt/server/random/RandomSource.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>

namespace basalt::server::runtime::entity::offspring {

/// parity: each animal's `getBreedOffspring`, what the young takes after its two parents.
void inherit(ServerEntity& baby, const ServerEntity& parent, const ServerEntity& partner, random::RandomSource& random);

} // namespace basalt::server::runtime::entity::offspring
