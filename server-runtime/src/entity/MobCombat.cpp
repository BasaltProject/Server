#include <basalt/server/runtime/entity/MobCombat.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>

#include <cmath>

namespace basalt::server::runtime::entity::mobCombat {

double attackReach() {
    static const double reach = std::sqrt(2.04) - 0.6;
    return reach;
}

std::array<std::int32_t, 3> blockPosition(const ServerEntity& mob) {
    return {static_cast<std::int32_t>(std::floor(mob.x)), static_cast<std::int32_t>(std::floor(mob.y)),
            static_cast<std::int32_t>(std::floor(mob.z))};
}

} // namespace basalt::server::runtime::entity::mobCombat
