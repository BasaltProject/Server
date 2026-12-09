#pragma once

#include <basalt/server/runtime/world/BlockInventory.hpp>
#include <basalt/server/runtime/world/DispenseBehaviors.hpp>
#include <basalt/server/runtime/world/Dispensers.hpp>

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::runtime::world::dispensers::detail {

using registry::BlockFace;
using ItemStack = server::world::loot::ItemStack;

struct Shot {
    const fluidFlow::Context& context;
    const Hooks& hooks;
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
    BlockFace out = BlockFace::North;
    std::int32_t tx = 0;
    std::int32_t ty = 0;
    std::int32_t tz = 0;
};

/// parity: `DispenseBehavior.DispenseResult`.
struct Outcome {
    enum class Status : std::uint8_t { Failure, Success, Stop };

    Status status = Status::Failure;
    std::optional<ItemStack> left;
    /// parity: `consumeWithRemainder`, what the used item turned into.
    std::optional<ItemStack> remainder;
    std::optional<BlockChange> change;
    /// Replaces the default click when it holds anything.
    std::vector<BlockEffect> sounds;
    bool silent = false;
};

[[nodiscard]] inline Outcome success(std::optional<ItemStack> left, std::optional<BlockChange> change = std::nullopt) {
    return Outcome{.status = Outcome::Status::Success, .left = std::move(left), .change = std::move(change)};
}

[[nodiscard]] Outcome actOnBlock(const Shot& shot, const DispenseStep& step, const ItemStack& stack);

[[nodiscard]] Outcome actOnEntity(const Shot& shot, const DispenseStep& step, const ItemStack& stack);

[[nodiscard]] std::optional<ItemStack> minusOne(const ItemStack& stack);

[[nodiscard]] std::optional<ItemStack> wornOnce(const ItemStack& stack, std::int32_t damage,
                                                random::RandomSource& random);

[[nodiscard]] std::string propertyOf(std::int32_t stateId, const std::string& name);

[[nodiscard]] std::optional<std::int32_t> protocolTypeOf(const Hooks& hooks, const wire::common::Identifier& type);

[[nodiscard]] std::int32_t nextEntityId(const Hooks& hooks);

/// parity: `TypedEntityData.getType`, the item's own id when it names no entity.
[[nodiscard]] wire::common::Identifier entityTypeFor(const ItemStack& stack);

[[nodiscard]] bool inFront(const Shot& shot, const entity::ServerEntity& entity);

/// parity: `Level.gameEvent(null, event, pos)` from a dispenser's behaviour.
void heard(WorldState& world, std::string_view event, std::int32_t x, std::int32_t y, std::int32_t z,
           std::int64_t gameTime);

/// parity: `DefaultDispenseItemBehavior.spawnItem`.
void throwOut(const Shot& shot, const ItemStack& stack);

} // namespace basalt::server::runtime::world::dispensers::detail
