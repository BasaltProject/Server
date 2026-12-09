#include <basalt/server/plugins/PluginEventTypes.hpp>
#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/runtime/command/ArgumentTypes.hpp>
#include <basalt/server/runtime/command/CommandTarget.hpp>
#include <basalt/server/runtime/command/RegistryArguments.hpp>
#include <basalt/server/runtime/command/commands/EffectCommand.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/entity/MobStatusEffects.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/MobEffects.hpp>
#include <basalt/server/runtime/world/RealDamageTypeTags.hpp>

#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::runtime::command::commands {
namespace {

using wire::common::Identifier;
using wire::text::Component;
using wire::text::kGray;
using wire::text::kWhite;

constexpr std::int32_t kTicksPerSecond = 20;
constexpr std::int32_t kDefaultSeconds = 30;
constexpr std::int32_t kInfinite = -1;
constexpr std::int32_t kMaxSeconds = 1'000'000;
constexpr std::int32_t kMaxAmplifier = 255;
/// parity: `HealOrHarmMobEffect`, three hearts' worth doubled by each level.
constexpr float kInstantAmount = 6.0F;

struct Targets {
    std::vector<player::PlayerSession*> players;
    std::vector<entity::ServerEntity*> mobs;
    std::vector<std::string> mobWorlds;
    std::string firstName;

    [[nodiscard]] std::size_t size() const { return players.size() + mobs.size(); }
};

/// parity: `CommandResponseTracker`.
struct Tracker {
    std::int32_t elements = 0;
    std::int32_t changed = 0;
    std::int32_t total = 0;
    std::string element;
    std::string changedElement;

    void track(std::string_view name, std::int32_t value) {
        total += value;
        if (++elements == 1) {
            element = name;
        }
        if (value != 0 && ++changed == 1) {
            changedElement = name;
        }
    }
};

[[nodiscard]] Component number(std::int32_t value) { return Component::text(std::to_string(value)); }

/// parity: `LivingEntity.addEffect` and `removeEffect` raise `EntityPotionEffectEvent` for a command as well.
[[nodiscard]] bool mobEffectAllowed(const CommandContext& context, const entity::ServerEntity& mob,
                                    const std::string& world, const world::ActiveEffect& effect,
                                    std::string_view action) {
    const server::plugins::PluginEvent* answered = server::plugins::emit(
        context.environment().pluginEvents(), &server::plugins::pluginEventTypes::entityPotionEffect(),
        [&](server::plugins::PluginEvent& event) {
            event.set("entity_id", static_cast<std::int64_t>(mob.entityId()));
            event.set("entity_type", mob.type().toString());
            event.set("world", world);
            event.set("effect", effect.effect.toString());
            event.set("amplifier", static_cast<std::int64_t>(effect.amplifier));
            event.set("duration", static_cast<std::int64_t>(effect.remainingTicks));
            event.set("action", std::string{action});
            event.set("cause", std::string{"command"});
        });
    return answered == nullptr || !answered->cancelled();
}

[[nodiscard]] std::expected<Targets, CommandSyntaxError> targetsOf(const CommandContext& context) {
    Targets targets;
    const auto* matched = context.get<std::vector<CommandTarget>>("targets");
    if (matched == nullptr) {
        return targets;
    }
    for (const CommandTarget& target : *matched) {
        if (player::PlayerSession* session = target.player(); session != nullptr) {
            targets.players.push_back(session);
        } else if (entity::ServerEntity* mob = target.entity(); mob != nullptr && mob->livingType()) {
            targets.mobs.push_back(mob);
            targets.mobWorlds.push_back(target.worldName());
        } else {
            continue;
        }
        if (targets.firstName.empty()) {
            targets.firstName = target.name();
        }
    }
    if (targets.size() == 0) {
        return std::unexpected{CommandSyntaxError{
            .component = Component::translatable("commands.effect.give.failed.multiple",
                                                 {number(1), number(static_cast<std::int32_t>(matched->size()))})}};
    }
    return targets;
}

[[nodiscard]] Parsed<std::int32_t> give(const CommandContext& context, std::int32_t durationTicks,
                                        std::int32_t amplifier, bool visible) {
    const auto* effect = context.get<Identifier>("effect");
    if (effect == nullptr || !world::mobEffects::protocolIdOf(*effect).has_value()) {
        return std::unexpected{CommandSyntaxError{
            .component = Component::translatable(
                "effect.effectNotFound", {Component::text(effect == nullptr ? std::string{} : effect->toString())})}};
    }
    const std::expected<Targets, CommandSyntaxError> targets = targetsOf(context);
    if (!targets.has_value()) {
        return std::unexpected{targets.error()};
    }
    Tracker tracker;
    for (std::size_t at = 0; at < targets->mobs.size(); ++at) {
        entity::ServerEntity* mob = targets->mobs[at];
        const world::ActiveEffect asked{.effect = *effect, .amplifier = amplifier, .remainingTicks = durationTicks};
        if (!mobEffectAllowed(context, *mob, targets->mobWorlds[at], asked,
                              mob->effects.contains(*effect) ? "changed" : "added")) {
            tracker.track(mob->type().path(), 0);
            continue;
        }
        std::int32_t applied = 1;
        const entity::mobStatusEffects::Instant instant = entity::mobStatusEffects::instantOf(*mob, *effect, amplifier);
        if (instant.heal > 0.0F) {
            mob->health = std::min(mob->attributeWithModifiers("minecraft:max_health"),
                                   mob->health + static_cast<double>(instant.heal));
        } else if (instant.damage > 0.0F) {
            static_cast<void>(
                entity::entityCombat::hurt(*mob, instant.damage, std::nullopt, std::nullopt, {}, "magic"));
        } else {
            applied = entity::mobStatusEffects::add(*mob, world::ActiveEffect{.effect = *effect,
                                                                              .amplifier = amplifier,
                                                                              .remainingTicks = durationTicks,
                                                                              .visible = visible,
                                                                              .showIcon = visible})
                          ? 1
                          : 0;
        }
        tracker.track(mob->type().path(), applied);
    }
    for (player::PlayerSession* session : targets->players) {
        // parity: the two instantaneous effects act once and are never carried.
        if (*effect == world::mobEffects::instantHealth()) {
            if (session->connection().heal) {
                session->connection().heal(kInstantAmount * static_cast<float>(1 << amplifier), "magic");
            }
            tracker.track(session->name(), 1);
            continue;
        }
        if (*effect == world::mobEffects::instantDamage()) {
            if (session->connection().hurt) {
                session->connection().hurt(kInstantAmount * static_cast<float>(1 << amplifier), "magic",
                                           world::damageTypes::kMagic, std::nullopt);
            }
            tracker.track(session->name(), 1);
            continue;
        }
        if (session->connection().effectAllowed &&
            !session->connection().effectAllowed(*effect, durationTicks, amplifier)) {
            tracker.track(session->name(), 0);
            continue;
        }
        const world::ActiveEffect active{.effect = *effect,
                                         .amplifier = amplifier,
                                         .remainingTicks = durationTicks,
                                         .visible = visible,
                                         .showIcon = visible};
        session->effects.insert_or_assign(*effect, active);
        if (session->connection().sendEffect) {
            session->connection().sendEffect(active);
        }
        tracker.track(session->name(), 1);
    }
    if (tracker.total == 0) {
        return std::unexpected{CommandSyntaxError{
            .component = tracker.elements == 1 ? Component::translatable("commands.effect.give.failed.single",
                                                                         {number(1), Component::text(tracker.element)})
                                               : Component::translatable("commands.effect.give.failed.multiple",
                                                                         {number(1), number(tracker.elements)})}};
    }
    context.success(tracker.changed == 1
                        ? Component::translatable("commands.effect.give.success.single",
                                                  {number(tracker.total), Component::text(tracker.changedElement)})
                        : Component::translatable("commands.effect.give.success.multiple",
                                                  {number(tracker.total), number(tracker.changed)}),
                    true);
    return tracker.total;
}

[[nodiscard]] Parsed<std::int32_t> clear(const CommandContext& context, const Targets& targets,
                                         const Identifier* effect) {
    Tracker tracker;
    for (std::size_t at = 0; at < targets.mobs.size(); ++at) {
        entity::ServerEntity* mob = targets.mobs[at];
        std::int32_t cleared = 0;
        if (effect == nullptr) {
            cleared = mob->effects.empty() ? 0 : 1;
            entity::mobStatusEffects::clear(*mob);
        } else if (mob->effects.contains(*effect) &&
                   mobEffectAllowed(context, *mob, targets.mobWorlds[at], world::ActiveEffect{.effect = *effect},
                                    "removed") &&
                   entity::mobStatusEffects::remove(*mob, *effect)) {
            cleared = 1;
        }
        tracker.track(mob->type().path(), cleared);
    }
    for (player::PlayerSession* session : targets.players) {
        std::vector<Identifier> removed;
        if (effect == nullptr) {
            for (const auto& [id, active] : session->effects) {
                removed.push_back(id);
            }
        } else if (session->effects.contains(*effect)) {
            removed.push_back(*effect);
        }
        for (const Identifier& id : removed) {
            session->effects.erase(id);
            if (session->connection().sendEffectRemoved) {
                session->connection().sendEffectRemoved(id);
            }
        }
        tracker.track(session->name(), removed.empty() ? 0 : 1);
    }
    if (effect == nullptr) {
        if (tracker.changed == 0) {
            return std::unexpected{
                CommandSyntaxError{.component = Component::translatable("commands.effect.clear.everything.failed")}};
        }
        context.success(tracker.changed == 1
                            ? Component::translatable("commands.effect.clear.everything.success.single",
                                                      {Component::text(tracker.changedElement)})
                            : Component::translatable("commands.effect.clear.everything.success.multiple",
                                                      {number(tracker.changed)}),
                        true);
        return tracker.total;
    }
    if (tracker.total == 0) {
        return std::unexpected{CommandSyntaxError{
            .component = tracker.elements == 1
                             ? Component::translatable("commands.effect.clear.specific.failed.single",
                                                       {Component::text(tracker.element)})
                             : Component::translatable("commands.effect.clear.specific.failed.multiple",
                                                       {number(tracker.elements)})}};
    }
    context.success(tracker.changed == 1
                        ? Component::translatable("commands.effect.clear.specific.success.single",
                                                  {number(tracker.total), Component::text(tracker.changedElement)})
                        : Component::translatable("commands.effect.clear.specific.success.multiple",
                                                  {number(tracker.total), number(tracker.changed)}),
                    true);
    return tracker.total;
}

} // namespace

EffectCommand::EffectCommand() : Command("effect", permissionLevel::kGamemasters) {}

void EffectCommand::build(const CommandNodeBuilder& root) const {
    root.literal("clear", [](const CommandNodeBuilder& form) {
        form.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
            Targets self;
            if (player::PlayerSession* player = context.source().player(); player != nullptr) {
                self.players.push_back(player);
                self.firstName = player->name();
            }
            return clear(context, self, nullptr);
        });
        form.argument("targets", entitiesArgument(), [](const CommandNodeBuilder& targets) {
            targets.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                const auto targets = targetsOf(context);
                return targets.has_value() ? clear(context, *targets, nullptr)
                                           : Parsed<std::int32_t>{std::unexpected{targets.error()}};
            });
            targets.argument("effect", resourceOrTagArgument("minecraft:mob_effect"),
                             [](const CommandNodeBuilder& effect) {
                                 effect.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                                     const auto targets = targetsOf(context);
                                     if (!targets.has_value()) {
                                         return std::unexpected{targets.error()};
                                     }
                                     return clear(context, *targets, context.get<Identifier>("effect"));
                                 });
                             });
        });
    });

    const auto lengths = [](const CommandNodeBuilder& node,
                            const std::function<std::int32_t(const CommandContext&)>& ticks) {
        node.executes([ticks](const CommandContext& context) { return give(context, ticks(context), 0, true); });
        node.argument("amplifier", integerArgument(0, kMaxAmplifier), [ticks](const CommandNodeBuilder& amplifier) {
            amplifier.executes([ticks](const CommandContext& context) {
                const auto* level = context.get<std::int32_t>("amplifier");
                return give(context, ticks(context), level == nullptr ? 0 : *level, true);
            });
            amplifier.argument("hideParticles", boolArgument(), [ticks](const CommandNodeBuilder& hidden) {
                hidden.executes([ticks](const CommandContext& context) {
                    const auto* level = context.get<std::int32_t>("amplifier");
                    const auto* hide = context.get<bool>("hideParticles");
                    return give(context, ticks(context), level == nullptr ? 0 : *level, hide == nullptr || !*hide);
                });
            });
        });
    };

    root.literal("give", [lengths](const CommandNodeBuilder& form) {
        form.argument("targets", entitiesArgument(), [lengths](const CommandNodeBuilder& targets) {
            targets.argument("effect", resourceOrTagArgument("minecraft:mob_effect"),
                             [lengths](const CommandNodeBuilder& effect) {
                                 effect.executes([](const CommandContext& context) {
                                     return give(context, kDefaultSeconds * kTicksPerSecond, 0, true);
                                 });
                                 effect.literal("infinite", [lengths](const CommandNodeBuilder& infinite) {
                                     lengths(infinite, [](const CommandContext&) { return kInfinite; });
                                 });
                                 effect.argument("seconds", integerArgument(1, kMaxSeconds),
                                                 [lengths](const CommandNodeBuilder& seconds) {
                                                     lengths(seconds, [](const CommandContext& context) {
                                                         const auto* value = context.get<std::int32_t>("seconds");
                                                         return value == nullptr ? 0 : *value * kTicksPerSecond;
                                                     });
                                                 });
                             });
        });
    });
}

WorldCommand::WorldCommand() : Command("world", permissionLevel::kGamemasters) {}

namespace {

[[nodiscard]] std::int32_t playersIn(const CommandContext& context, const world::LoadedWorld& world) {
    std::int32_t counted = 0;
    for (const player::PlayerSession* player : context.environment().players().snapshot()) {
        if (player->worldName == world.name()) {
            counted++;
        }
    }
    return counted;
}

[[nodiscard]] std::int32_t listWorlds(const CommandContext& context) {
    std::vector<world::LoadedWorld*> worlds;
    for (const auto& [name, world] : context.environment().options().worlds) {
        worlds.push_back(world);
    }
    std::ranges::sort(worlds, {}, [](const world::LoadedWorld* world) { return world->name(); });
    const player::PlayerSession* runner = context.source().player();
    context.source().sendSystemMessage(Component::text(std::to_string(worlds.size()) + " world(s) loaded:", kGray));
    for (const world::LoadedWorld* world : worlds) {
        const std::string marker = runner != nullptr && runner->worldName == world->name() ? " <-- you are here" : "";
        context.source().sendSystemMessage(
            Component::text("  " + world->name(), kWhite)
                .append(Component::text("  " + std::string{config::worldTypeName(world->declaration().type)} + "  " +
                                            std::to_string(playersIn(context, *world)) + " player(s)" + marker,
                                        kGray)));
    }
    return static_cast<std::int32_t>(worlds.size());
}

[[nodiscard]] Parsed<std::int32_t> sendTo(const CommandContext& context,
                                          const std::vector<player::PlayerSession*>& targets, world::LoadedWorld& world,
                                          bool atSpawn) {
    const std::array<double, 3>& spawn = world.spawn();
    std::int32_t moved = 0;
    for (player::PlayerSession* target : targets) {
        if (target->worldName == world.name()) {
            if (targets.size() == 1) {
                return std::unexpected{CommandSyntaxError{
                    .component = Component::text(target->name() + " is already in " + world.name() + ".")}};
            }
            continue;
        }
        const std::array<double, 3> at = atSpawn ? spawn : std::array<double, 3>{target->x, target->y, target->z};
        if (target->connection().switchWorld && target->connection().switchWorld(world, at[0], at[1], at[2])) {
            moved++;
        }
    }
    if (moved == 0) {
        return std::unexpected{CommandSyntaxError{.component = Component::text("Nobody moved.")}};
    }
    std::string who = std::to_string(moved) + " players";
    if (moved == 1) {
        for (const player::PlayerSession* target : targets) {
            if (target->worldName == world.name()) {
                who = target->name();
                break;
            }
        }
    }
    context.success(Component::text("Moved " + who + " to " + world.name() + "."), true);
    return moved;
}

} // namespace

void WorldCommand::build(const CommandNodeBuilder& root) const {
    root.executes([](const CommandContext& context) -> Parsed<std::int32_t> { return listWorlds(context); });
    root.literal("list", [](const CommandNodeBuilder& list) {
        list.executes([](const CommandContext& context) -> Parsed<std::int32_t> { return listWorlds(context); });
    });
    root.literal("info", [](const CommandNodeBuilder& info) {
        info.argument("world", worldArgument(), [](const CommandNodeBuilder& named) {
            named.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                auto* const* found = context.get<world::LoadedWorld*>("world");
                if (found == nullptr || *found == nullptr) {
                    return 0;
                }
                const world::LoadedWorld& world = **found;
                const std::array<double, 3>& spawn = world.spawn();
                const std::vector<std::string> lines{
                    "world: " + world.name(),
                    "type: " + std::string{config::worldTypeName(world.declaration().type)},
                    "dimension: " + std::string{config::dimensionName(world.declaration().dimension)},
                    "linked to: " + world.declaration().linkedTo.value_or("-"),
                    "seed: " + std::to_string(world.metadata().seed),
                    "spawn: " + std::to_string(spawn[0]) + ", " + std::to_string(spawn[1]) + ", " +
                        std::to_string(spawn[2]),
                    "chunks loaded: " + std::to_string(world.state().loadedChunkCount()),
                    "players: " + std::to_string(playersIn(context, world))};
                for (const std::string& line : lines) {
                    context.source().sendSystemMessage(Component::text(line, kGray));
                }
                return 1;
            });
        });
    });
    root.argument("world", worldArgument(), [](const CommandNodeBuilder& named) {
        named.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
            const Parsed<player::PlayerSession*> self = context.requirePlayer();
            if (!self.has_value()) {
                return std::unexpected{self.error()};
            }
            auto* const* found = context.get<world::LoadedWorld*>("world");
            return found == nullptr || *found == nullptr ? 0 : sendTo(context, {*self}, **found, false);
        });
        named.argument("targets", playersArgument(false), [](const CommandNodeBuilder& targets) {
            targets.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                const auto* matched = context.get<std::vector<player::PlayerSession*>>("targets");
                auto* const* found = context.get<world::LoadedWorld*>("world");
                if (matched == nullptr || found == nullptr || *found == nullptr) {
                    return 0;
                }
                return sendTo(context, *matched, **found, false);
            });
        });
    });
    root.literal("spawn", [](const CommandNodeBuilder& spawn) {
        spawn.argument("world", worldArgument(), [](const CommandNodeBuilder& named) {
            named.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                const Parsed<player::PlayerSession*> self = context.requirePlayer();
                if (!self.has_value()) {
                    return std::unexpected{self.error()};
                }
                auto* const* found = context.get<world::LoadedWorld*>("world");
                return found == nullptr || *found == nullptr ? 0 : sendTo(context, {*self}, **found, true);
            });
            named.argument("targets", playersArgument(false), [](const CommandNodeBuilder& targets) {
                targets.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                    const auto* matched = context.get<std::vector<player::PlayerSession*>>("targets");
                    auto* const* found = context.get<world::LoadedWorld*>("world");
                    if (matched == nullptr || found == nullptr || *found == nullptr) {
                        return 0;
                    }
                    return sendTo(context, *matched, **found, true);
                });
            });
        });
    });
}

} // namespace basalt::server::runtime::command::commands
