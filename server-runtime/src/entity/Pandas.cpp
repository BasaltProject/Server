#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/Pandas.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>

namespace basalt::server::runtime::entity::pandas {

bool isPanda(const ServerEntity& mob) { return mob.type().path() == "panda"; }

std::string_view variant(const ServerEntity& panda) {
    if (!panda.sourceNbt.has_value()) {
        return "normal";
    }
    const std::string_view main = panda.sourceNbt->getString("MainGene");
    if (main == "brown" || main == "weak") {
        return main == panda.sourceNbt->getString("HiddenGene") ? main : std::string_view{"normal"};
    }
    return main.empty() ? std::string_view{"normal"} : main;
}

bool canAct(const ServerEntity& panda) {
    const mobMisc::State* held = mobMisc::peek(panda);
    return (panda.pandaFlags & (kOnBack | kRolling | kSitting)) == 0 && panda.pandaEat == 0 &&
           (held == nullptr || !held->pandaScared);
}

} // namespace basalt::server::runtime::entity::pandas
