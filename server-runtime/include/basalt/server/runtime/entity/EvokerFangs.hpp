#pragma once

#include <cstdint>

namespace basalt::server::runtime::entity::evokerFangs {

/// parity: `EvokerFangs`' own fields.
struct State {
    std::int32_t warmup = 0;
    std::int32_t life = 22;
    std::int32_t ownerId = 0;
    bool spiked = false;
};

} // namespace basalt::server::runtime::entity::evokerFangs
