#include <basalt/server/runtime/command/ArgumentTypes.hpp>
#include <basalt/server/runtime/command/CommandTarget.hpp>
#include <basalt/server/runtime/command/RegistryArguments.hpp>
#include <basalt/server/runtime/command/commands/EntityCommands.hpp>
#include <basalt/server/runtime/entity/Attributes.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/player/PlayerAttributes.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/world/RealEnchantments.hpp>

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace basalt::server::runtime::command::commands {
namespace {

using entity::AttributeModifier;
using entity::AttributeOperation;
using entity::ServerEntity;
using wire::common::Identifier;
using wire::text::Component;

using player::PlayerSession;
namespace playerAttributes = player::playerAttributes;

/// A mob or a player, whose attributes the server keeps in two different shapes.
class Holder {
public:
    Holder(ServerEntity* mob, PlayerSession* player, playerAttributes::DefinitionOf definitionOf)
        : mob_(mob), player_(player), definitionOf_(std::move(definitionOf)) {}

    [[nodiscard]] std::string name() const {
        return player_ != nullptr ? player_->name() : std::string{mob_->type().path()};
    }

    [[nodiscard]] double base(const std::string& id) const {
        return player_ != nullptr ? playerAttributes::baseOf(*player_, id) : mob_->attribute(id);
    }

    [[nodiscard]] double value(const std::string& id) const {
        return player_ != nullptr ? playerAttributes::valueOf(*player_, id, definitionOf_)
                                  : mob_->attributeWithModifiers(id);
    }

    void setBase(const std::string& id, std::optional<double> base) const {
        if (player_ != nullptr) {
            if (base.has_value()) {
                player_->attributeBases.insert_or_assign(id, *base);
            } else {
                player_->attributeBases.erase(id);
            }
        } else if (base.has_value()) {
            mob_->attributeValues.insert_or_assign(id, *base);
        } else {
            mob_->attributeValues.erase(id);
        }
        changed(id);
    }

    [[nodiscard]] std::vector<std::string> modifierIds(const std::string& attribute) const {
        std::vector<std::string> named;
        if (player_ != nullptr) {
            if (const auto found = player_->attributeModifiers.find(attribute);
                found != player_->attributeModifiers.end()) {
                for (const playerAttributes::Modifier& one : found->second) {
                    named.push_back(one.id.toString());
                }
            }
        } else if (const auto found = mob_->attributeModifiers.find(attribute);
                   found != mob_->attributeModifiers.end()) {
            for (const auto& [id, one] : found->second) {
                named.push_back(id);
            }
        }
        return named;
    }

    [[nodiscard]] std::optional<double> modifierAmount(const std::string& attribute, const std::string& id) const {
        if (player_ != nullptr) {
            if (const auto found = player_->attributeModifiers.find(attribute);
                found != player_->attributeModifiers.end()) {
                for (const playerAttributes::Modifier& one : found->second) {
                    if (one.id.toString() == id) {
                        return one.amount;
                    }
                }
            }
            return std::nullopt;
        }
        const auto found = mob_->attributeModifiers.find(attribute);
        if (found == mob_->attributeModifiers.end()) {
            return std::nullopt;
        }
        const auto one = found->second.find(id);
        return one == found->second.end() ? std::nullopt : std::optional{one->second.amount};
    }

    [[nodiscard]] bool addModifier(const std::string& attribute, const Identifier& id, double amount,
                                   AttributeOperation operation) const {
        if (modifierAmount(attribute, id.toString()).has_value()) {
            return false;
        }
        if (player_ != nullptr) {
            player_->attributeModifiers[attribute].push_back(playerAttributes::Modifier{
                .id = id, .amount = amount, .operation = static_cast<playerAttributes::Operation>(operation)});
        } else {
            mob_->attributeModifiers[attribute].insert_or_assign(
                id.toString(), AttributeModifier{.id = id.toString(), .amount = amount, .operation = operation});
        }
        changed(attribute);
        return true;
    }

    [[nodiscard]] bool removeModifier(const std::string& attribute, const std::string& id) const {
        bool removed = false;
        if (player_ != nullptr) {
            if (const auto found = player_->attributeModifiers.find(attribute);
                found != player_->attributeModifiers.end()) {
                removed = std::erase_if(found->second, [&id](const playerAttributes::Modifier& one) {
                              return one.id.toString() == id;
                          }) > 0;
            }
        } else if (const auto found = mob_->attributeModifiers.find(attribute);
                   found != mob_->attributeModifiers.end()) {
            removed = found->second.erase(id) > 0;
        }
        if (removed) {
            changed(attribute);
        }
        return removed;
    }

private:
    /// parity: `LivingEntity.onAttributeUpdated`, health never above the new maximum.
    void changed(const std::string& id) const {
        if (id != entity::attribute::kMaxHealth) {
            return;
        }
        if (player_ != nullptr) {
            player_->setMaxHealth(static_cast<float>(value(id)));
        } else {
            mob_->health = std::min(mob_->health, value(id));
        }
    }

    ServerEntity* mob_;
    PlayerSession* player_;
    playerAttributes::DefinitionOf definitionOf_;
};

[[nodiscard]] std::expected<Holder, CommandSyntaxError> holderOf(const CommandContext& context,
                                                                 world::RealEnchantments* enchantments) {
    const auto* matched = context.get<std::vector<CommandTarget>>("target");
    const CommandTarget* only = matched == nullptr || matched->size() != 1 ? nullptr : &matched->front();
    if (only == nullptr || (only->entity() == nullptr && only->player() == nullptr)) {
        return std::unexpected{CommandSyntaxError{
            .component = Component::translatable("commands.attribute.failed.entity",
                                                 {Component::text(only == nullptr ? "" : only->name())})}};
    }
    return Holder{only->entity(), only->player(), [enchantments](const Identifier& id) {
                      return enchantments == nullptr ? nullptr : enchantments->definitionOf(id);
                  }};
}

[[nodiscard]] std::expected<std::string, CommandSyntaxError> attributeId(const CommandContext& context) {
    const auto* named = context.get<Identifier>("attribute");
    const std::string id = named == nullptr ? std::string{} : named->toString();
    if (!entity::attribute::defaultFor(id).has_value()) {
        return std::unexpected{
            CommandSyntaxError{.component = Component::translatable("attribute.unknown", {Component::text(id)})}};
    }
    return id;
}

[[nodiscard]] std::string modifierIdOf(const CommandContext& context) {
    const auto* named = context.get<Identifier>("id");
    return named == nullptr ? std::string{} : named->toString();
}

[[nodiscard]] double scaleOf(const CommandContext& context) {
    const auto* scale = context.get<double>("scale");
    return scale == nullptr ? 1.0 : *scale;
}

[[nodiscard]] CommandSyntaxError noModifier(const std::string& attribute, const Holder& holder, const std::string& id) {
    return CommandSyntaxError{.component = Component::translatable(
                                  "commands.attribute.failed.no_modifier",
                                  {Component::text(attribute), Component::text(holder.name()), Component::text(id)})};
}

struct Asked {
    Holder holder;
    std::string attribute;
};

[[nodiscard]] std::expected<Asked, CommandSyntaxError> askedOf(const CommandContext& context,
                                                               world::RealEnchantments* enchantments) {
    std::expected<Holder, CommandSyntaxError> holder = holderOf(context, enchantments);
    if (!holder.has_value()) {
        return std::unexpected{holder.error()};
    }
    std::expected<std::string, CommandSyntaxError> id = attributeId(context);
    if (!id.has_value()) {
        return std::unexpected{id.error()};
    }
    return Asked{.holder = std::move(*holder), .attribute = std::move(*id)};
}

void buildModifiers(const CommandNodeBuilder& modifier, world::RealEnchantments* enchantments) {
    const auto carried = [](const SuggestionContext& context) {
        std::vector<std::string> named;
        const auto* matched = context.argument<std::vector<CommandTarget>>("target");
        const auto* attribute = context.argument<Identifier>("attribute");
        if (matched != nullptr && matched->size() == 1 && attribute != nullptr) {
            const Holder holder{matched->front().entity(), matched->front().player(), {}};
            if (matched->front().entity() != nullptr || matched->front().player() != nullptr) {
                named = holder.modifierIds(attribute->toString());
            }
        }
        return context.matching(named);
    };

    modifier.literal("add", [enchantments](const CommandNodeBuilder& add) {
        add.argument("id", resourceLocationArgument(), [enchantments](const CommandNodeBuilder& id) {
            id.argument("value", doubleArgument(), [enchantments](const CommandNodeBuilder& value) {
                for (const AttributeOperation operation :
                     {AttributeOperation::AddValue, AttributeOperation::AddMultipliedBase,
                      AttributeOperation::AddMultipliedTotal}) {
                    value.literal(
                        std::string{entity::attributeOperationName(operation)},
                        [operation, enchantments](const CommandNodeBuilder& one) {
                            one.executes([operation,
                                          enchantments](const CommandContext& context) -> Parsed<std::int32_t> {
                                const auto asked = askedOf(context, enchantments);
                                if (!asked.has_value()) {
                                    return std::unexpected{asked.error()};
                                }
                                const auto* named = context.get<Identifier>("id");
                                const auto* amount = context.get<double>("value");
                                if (named == nullptr || amount == nullptr) {
                                    return 0;
                                }
                                const std::vector<Component> shown{Component::text(named->toString()),
                                                                   Component::text(asked->attribute),
                                                                   Component::text(asked->holder.name())};
                                if (!asked->holder.addModifier(asked->attribute, *named, *amount, operation)) {
                                    return std::unexpected{CommandSyntaxError{
                                        .component = Component::translatable(
                                            "commands.attribute.failed.modifier_already_present", shown)}};
                                }
                                context.success(
                                    Component::translatable("commands.attribute.modifier.add.success", shown), true);
                                return 1;
                            });
                        });
                }
            });
        });
    });

    modifier.literal("remove", [carried, enchantments](const CommandNodeBuilder& remove) {
        remove.argument("id", resourceLocationArgument(), [carried, enchantments](const CommandNodeBuilder& id) {
            id.suggestsFromServer(carried);
            id.executes([enchantments](const CommandContext& context) -> Parsed<std::int32_t> {
                const auto asked = askedOf(context, enchantments);
                if (!asked.has_value()) {
                    return std::unexpected{asked.error()};
                }
                const std::string named = modifierIdOf(context);
                if (!asked->holder.removeModifier(asked->attribute, named)) {
                    return std::unexpected{noModifier(asked->attribute, asked->holder, named)};
                }
                context.success(Component::translatable("commands.attribute.modifier.remove.success",
                                                        {Component::text(named), Component::text(asked->attribute),
                                                         Component::text(asked->holder.name())}),
                                true);
                return 1;
            });
        });
    });

    modifier.literal("value", [carried, enchantments](const CommandNodeBuilder& value) {
        value.literal("get", [carried, enchantments](const CommandNodeBuilder& get) {
            get.argument("id", resourceLocationArgument(), [carried, enchantments](const CommandNodeBuilder& id) {
                id.suggestsFromServer(carried);
                const auto report = [enchantments](const CommandContext& context) -> Parsed<std::int32_t> {
                    const auto asked = askedOf(context, enchantments);
                    if (!asked.has_value()) {
                        return std::unexpected{asked.error()};
                    }
                    const std::string named = modifierIdOf(context);
                    const std::optional<double> held = asked->holder.modifierAmount(asked->attribute, named);
                    if (!held.has_value()) {
                        return std::unexpected{noModifier(asked->attribute, asked->holder, named)};
                    }
                    const double amount = *held * scaleOf(context);
                    context.success(Component::translatable("commands.attribute.modifier.value.get.success",
                                                            {Component::text(named), Component::text(asked->attribute),
                                                             Component::text(asked->holder.name()),
                                                             Component::text(std::to_string(amount))}));
                    return static_cast<std::int32_t>(amount);
                };
                id.executes(report);
                id.argument("scale", doubleArgument(0.0),
                            [report](const CommandNodeBuilder& scale) { scale.executes(report); });
            });
        });
    });
}

} // namespace

AttributeCommand::AttributeCommand(world::RealEnchantments* enchantments)
    : Command("attribute", permissionLevel::kGamemasters), enchantments_(enchantments) {}

void AttributeCommand::build(const CommandNodeBuilder& root) const {
    world::RealEnchantments* enchantments = enchantments_;
    const auto read = [enchantments](const CommandContext& context, bool withModifiers) -> Parsed<std::int32_t> {
        const auto asked = askedOf(context, enchantments);
        if (!asked.has_value()) {
            return std::unexpected{asked.error()};
        }
        const std::string& id = asked->attribute;
        const double value = (withModifiers ? asked->holder.value(id) : asked->holder.base(id)) * scaleOf(context);
        context.success(Component::translatable(
            withModifiers ? "commands.attribute.value.get.success" : "commands.attribute.base_value.get.success",
            {Component::text(id), Component::text(asked->holder.name()), Component::text(std::to_string(value))}));
        return static_cast<std::int32_t>(value);
    };
    const auto write = [enchantments](const CommandContext& context, bool reset) -> Parsed<std::int32_t> {
        const auto asked = askedOf(context, enchantments);
        if (!asked.has_value()) {
            return std::unexpected{asked.error()};
        }
        const auto* wanted = context.get<double>("value");
        if (!reset && wanted == nullptr) {
            return 0;
        }
        const std::string& id = asked->attribute;
        asked->holder.setBase(id, reset ? std::nullopt : std::optional{*wanted});
        const double now = reset ? asked->holder.base(id) : *wanted;
        context.success(
            Component::translatable(
                reset ? "commands.attribute.base_value.reset.success" : "commands.attribute.base_value.set.success",
                {Component::text(id), Component::text(asked->holder.name()), Component::text(std::to_string(now))}),
            true);
        return static_cast<std::int32_t>(now);
    };

    root.argument("target", entitiesArgument(true), [=](const CommandNodeBuilder& target) {
        target.argument("attribute", resourceArgument("minecraft:attribute"), [=](const CommandNodeBuilder& attribute) {
            attribute.literal("get", [read](const CommandNodeBuilder& get) {
                get.executes([read](const CommandContext& context) { return read(context, true); });
                get.argument("scale", doubleArgument(0.0), [read](const CommandNodeBuilder& scale) {
                    scale.executes([read](const CommandContext& context) { return read(context, true); });
                });
            });
            attribute.literal("base", [read, write](const CommandNodeBuilder& base) {
                base.literal("get", [read](const CommandNodeBuilder& get) {
                    get.executes([read](const CommandContext& context) { return read(context, false); });
                    get.argument("scale", doubleArgument(0.0), [read](const CommandNodeBuilder& scale) {
                        scale.executes([read](const CommandContext& context) { return read(context, false); });
                    });
                });
                base.literal("set", [write](const CommandNodeBuilder& set) {
                    set.argument("value", doubleArgument(), [write](const CommandNodeBuilder& value) {
                        value.executes([write](const CommandContext& context) { return write(context, false); });
                    });
                });
                base.literal("reset", [write](const CommandNodeBuilder& reset) {
                    reset.executes([write](const CommandContext& context) { return write(context, true); });
                });
            });
            attribute.literal("modifier", [enchantments](const CommandNodeBuilder& modifier) {
                buildModifiers(modifier, enchantments);
            });
        });
    });
}

} // namespace basalt::server::runtime::command::commands
