#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/entity/CarriedBlockNbt.hpp>
#include <basalt/wire/common/Identifier.hpp>

#include <map>
#include <string>
#include <utility>

namespace basalt::server::runtime::entity::carriedBlockNbt {
namespace {

constexpr const char* kKey = "carriedBlockState";

} // namespace

std::optional<std::int32_t> read(const wire::nbt::NbtCompound& tag) {
    const wire::nbt::NbtTag* held = tag.find(kKey);
    if (held == nullptr) {
        return std::nullopt;
    }
    std::string_view name;
    std::map<std::string, std::string> properties;
    const wire::nbt::NbtCompound* compound = held->get<wire::nbt::NbtCompound>();
    if (const std::string* bare = held->get<std::string>(); bare != nullptr) {
        name = *bare;
    } else if (compound != nullptr) {
        const bool legacy = compound->contains("Name");
        name = compound->getString(legacy ? "Name" : "id");
        if (const wire::nbt::NbtCompound* values = compound->getCompound(legacy ? "Properties" : "properties");
            values != nullptr) {
            for (std::size_t index = 0; index < values->size(); ++index) {
                if (const auto* value = values->values()[index].get<std::string>(); value != nullptr) {
                    properties.emplace(values->names()[index], *value);
                }
            }
        }
    }
    const auto block = wire::common::Identifier::parse(name);
    if (name.empty() || !block.has_value()) {
        return std::nullopt;
    }
    const std::optional<std::int32_t> state =
        server::registry::blockStateDefinitions::stateIdOf(*block, properties, std::nullopt);
    return state.has_value() && !server::registry::blocks::isAir(*state) ? state : std::nullopt;
}

void write(wire::nbt::NbtCompound& tag, std::optional<std::int32_t> stateId) {
    const wire::common::Identifier* block =
        stateId.has_value() ? server::registry::blockStateDefinitions::blockOf(*stateId) : nullptr;
    if (block == nullptr) {
        tag.remove(kKey);
        return;
    }
    if (server::registry::blocks::defaultStateIdOf(*block) == stateId) {
        tag.putString(kKey, block->toString());
        return;
    }
    wire::nbt::NbtCompound values;
    for (const auto& [key, value] : server::registry::blockStateDefinitions::propertiesOf(*stateId)) {
        values.putString(key, value);
    }
    wire::nbt::NbtCompound state;
    state.putString("id", block->toString());
    state.set("properties", wire::nbt::NbtTag::ofCompound(std::move(values)));
    tag.set(kKey, wire::nbt::NbtTag::ofCompound(std::move(state)));
}

} // namespace basalt::server::runtime::entity::carriedBlockNbt
