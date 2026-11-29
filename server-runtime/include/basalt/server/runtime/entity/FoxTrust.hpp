#pragma once

#include <basalt/server/runtime/entity/ServerEntity.hpp>

#include <string_view>

namespace basalt::server::runtime::entity::foxTrust {

/// parity: `Fox.trusts`, over the uuids its `Trusted` list holds.
[[nodiscard]] bool trusts(const ServerEntity& fox, std::string_view uuid);

/// parity: `Fox.addTrustedEntity`: the first free place of two, then the second over again.
void add(ServerEntity& fox, std::string_view uuid);

} // namespace basalt::server::runtime::entity::foxTrust
