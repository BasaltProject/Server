#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/registry/World.hpp>
#include <basalt/server/runtime/command/RegistryArguments.hpp>
#include <basalt/server/runtime/command/commands/LocateCommand.hpp>
#include <basalt/server/runtime/world/LoadedWorld.hpp>
#include <basalt/server/runtime/world/poi/PoiManager.hpp>
#include <basalt/server/world/terrain/StrongholdStructureGenerator.hpp>
#include <basalt/server/world/terrain/VillageStructureGenerator.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace basalt::server::runtime::command::commands {
namespace {

namespace reg = server::registry;
namespace terrain = server::world::terrain;

using wire::common::Identifier;
using wire::text::Component;

/// parity: vanilla's own search limits for a biome: every 32 blocks, out to 6400.
constexpr std::int32_t kStepBlocks = 32;
constexpr std::int32_t kMaxRadiusBlocks = 6400;
constexpr std::int32_t kSampleStepY = 64;
constexpr std::int32_t kOverworldMinY = -64;
constexpr std::int32_t kOverworldMaxY = 319;
/// parity: `PoiManager.findClosestWithType`'s own radius, in blocks.
constexpr std::int32_t kPoiRadius = 256;
/// parity: `LocateCommand`'s search, 100 cells of each placement grid.
constexpr std::int32_t kLocateCells = 100;

/// The one structure that is not placed on a grid, so it answers from its own ring list.
[[nodiscard]] const Identifier& stronghold() {
    static const Identifier id = Identifier::vanilla("stronghold");
    return id;
}

[[nodiscard]] std::int32_t rounded(double value) { return static_cast<std::int32_t>(std::llround(value)); }

/// parity: `ComponentUtils.wrapInSquareBrackets` over a green `chat.coordinates` that suggests `/tp @s x ~ z`.
[[nodiscard]] Component at(std::int32_t x, std::int32_t z) {
    const std::string coordinates = std::to_string(x) + " ~ " + std::to_string(z);
    return Component::translatable(
        "chat.square_brackets",
        {Component::translatable("chat.coordinates", {Component::text(std::to_string(x)), Component::text("~"),
                                                      Component::text(std::to_string(z))})
             .color(wire::text::kGreen)
             .clickEvent(wire::text::ClickEvent::suggestCommand("/tp @s " + coordinates))
             .hoverEvent(wire::text::HoverEvent::showText(Component::translatable("chat.coordinates.tooltip")))});
}

[[nodiscard]] Component atExact(std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::string coordinates = std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(z);
    return Component::translatable(
        "chat.square_brackets",
        {Component::translatable("chat.coordinates",
                                 {Component::text(std::to_string(x)), Component::text(std::to_string(y)),
                                  Component::text(std::to_string(z))})
             .color(wire::text::kGreen)
             .clickEvent(wire::text::ClickEvent::suggestCommand("/tp @s " + coordinates))
             .hoverEvent(wire::text::HoverEvent::showText(Component::translatable("chat.coordinates.tooltip")))});
}

/// parity: `Mth.outFromOrigin`, the origin first and then alternating below and above in steps.
[[nodiscard]] std::vector<std::int32_t> outFromOrigin(std::int32_t origin, std::int32_t lower, std::int32_t upper,
                                                      std::int32_t step) {
    const std::int32_t start = std::clamp(origin, lower, upper);
    std::vector<std::int32_t> values;
    std::int32_t cursor = start;
    while (true) {
        const std::int32_t distance = std::abs(start - cursor);
        if (!(start - distance >= lower || start + distance <= upper)) {
            break;
        }
        values.push_back(cursor);
        const bool previousWasNegative = cursor <= start;
        const bool canMovePositive = start + distance + step <= upper;
        if (!previousWasNegative || !canMovePositive) {
            const std::int32_t attempted = start - distance - (previousWasNegative ? step : 0);
            if (attempted >= lower) {
                cursor = attempted;
                continue;
            }
        }
        cursor = start + distance + step;
    }
    return values;
}

/// parity: `BlockPos.spiralAround` with EAST then SOUTH, as the offsets from the centre.
[[nodiscard]] std::vector<std::pair<std::int32_t, std::int32_t>> spiralAround(std::int32_t radius) {
    constexpr std::array<std::pair<std::int32_t, std::int32_t>, 4> kDirections{{{1, 0}, {0, 1}, {-1, 0}, {0, -1}}};
    std::vector<std::pair<std::int32_t, std::int32_t>> cells;
    std::int32_t x = 0;
    std::int32_t z = 1;
    const std::int32_t legs = 4 * radius;
    std::int32_t leg = -1;
    std::int32_t legSize = 0;
    std::int32_t legIndex = 0;
    while (true) {
        const auto& direction = kDirections[static_cast<std::size_t>((leg + 4) % 4)];
        x += direction.first;
        z += direction.second;
        if (legIndex >= legSize) {
            if (leg >= legs) {
                break;
            }
            ++leg;
            legIndex = 0;
            legSize = leg / 2 + 1;
        }
        ++legIndex;
        cells.emplace_back(x, z);
    }
    return cells;
}

[[nodiscard]] std::int32_t horizontalDistance(std::int32_t x, std::int32_t z, std::int32_t fromX, std::int32_t fromZ) {
    const auto dx = static_cast<double>(x - fromX);
    const auto dz = static_cast<double>(z - fromZ);
    return rounded(std::sqrt((dx * dx) + (dz * dz)));
}

[[nodiscard]] CommandSyntaxError notFound(std::string_view key, const Identifier& id) {
    return CommandSyntaxError{.component = Component::translatable(std::string{key}, {Component::text(id.toString())})};
}

} // namespace

LocateCommand::LocateCommand() : Command("locate", permissionLevel::kGamemasters) {}

void LocateCommand::build(const CommandNodeBuilder& root) const {
    root.literal("biome", [](const CommandNodeBuilder& form) {
        form.argument("biome", resourceOrTagArgument("minecraft:worldgen/biome"), [](const CommandNodeBuilder& named) {
            named.suggestsFromServer([](const SuggestionContext& context) {
                std::vector<Identifier> ids;
                for (const std::int32_t id : reg::biomes::registry().ids()) {
                    if (const Identifier* name = reg::biomes::registry().nameOf(id); name != nullptr) {
                        ids.push_back(*name);
                    }
                }
                return context.matchingIds(ids);
            });
            named.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                const Parsed<world::LoadedWorld*> world = context.world();
                if (!world.has_value()) {
                    return std::unexpected{world.error()};
                }
                const terrain::OverworldBiomeSource* source = (*world)->biomeSource();
                if (source == nullptr) {
                    return std::unexpected{CommandSyntaxError{
                        .component = Component::text("World '" + (*world)->name() +
                                                     "' has no biome source to search: only a normal "
                                                     "Overworld does.")}};
                }
                const auto* wanted = context.get<Identifier>("biome");
                if (wanted == nullptr) {
                    return 0;
                }
                const std::array<double, 3> origin = context.source().position();
                const std::int32_t startX = rounded(origin[0]);
                const std::int32_t startY = rounded(origin[1]);
                const std::int32_t startZ = rounded(origin[2]);

                // parity: `BiomeSource.findClosestBiome3d`, sampling every 32 blocks and every 64 up and down.
                const std::vector<std::int32_t> sampleYs =
                    outFromOrigin(startY, kOverworldMinY + 1, kOverworldMaxY + 1, kSampleStepY);
                for (const auto& [cellX, cellZ] : spiralAround(kMaxRadiusBlocks / kStepBlocks)) {
                    const std::int32_t x = startX + (cellX * kStepBlocks);
                    const std::int32_t z = startZ + (cellZ * kStepBlocks);
                    for (const std::int32_t y : sampleYs) {
                        if (source->biomeAt(x, y, z) != wanted->path()) {
                            continue;
                        }
                        const auto dx = static_cast<float>(x - startX);
                        const auto dy = static_cast<float>(y - startY);
                        const auto dz = static_cast<float>(z - startZ);
                        const auto distance =
                            static_cast<std::int32_t>(std::floor(std::sqrt((dx * dx) + (dy * dy) + (dz * dz))));
                        context.success(Component::translatable("commands.locate.biome.success",
                                                                {Component::text(wanted->toString()), atExact(x, y, z),
                                                                 Component::text(std::to_string(distance))}));
                        return distance;
                    }
                }
                return std::unexpected{notFound("commands.locate.biome.not_found", *wanted)};
            });
        });
    });

    root.literal("structure", [](const CommandNodeBuilder& form) {
        form.argument(
            "structure", resourceOrTagKeyArgument("minecraft:worldgen/structure"), [](const CommandNodeBuilder& named) {
                named.suggestsFromServer([](const SuggestionContext& context) {
                    const world::LoadedWorld* world = context.world();
                    std::vector<Identifier> ids = world == nullptr ? terrain::VillageStructureGenerator::structureIds()
                                                                   : world->structureSetIds();
                    if (world != nullptr) {
                        for (const world::StructureLocator& locator : world->structureLocators()) {
                            ids.push_back(locator.id);
                        }
                    }
                    ids.push_back(stronghold());
                    return context.matchingIds(ids);
                });
                named.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                    const Parsed<world::LoadedWorld*> world = context.world();
                    if (!world.has_value()) {
                        return std::unexpected{world.error()};
                    }
                    const auto* wanted = context.get<Identifier>("structure");
                    if (wanted == nullptr) {
                        return 0;
                    }
                    const std::array<double, 3> origin = context.source().position();
                    const std::int32_t startX = rounded(origin[0]);
                    const std::int32_t startZ = rounded(origin[2]);

                    std::int32_t x = 0;
                    std::int32_t z = 0;
                    if (*wanted == stronghold()) {
                        // parity: the concentric rings path of `findNearestMapStructure`, which is not a search.
                        terrain::StrongholdStructureGenerator* strongholds = (*world)->strongholdGenerator();
                        const std::optional<std::pair<std::int32_t, std::int32_t>> found =
                            strongholds == nullptr ? std::nullopt : strongholds->locate(startX, startZ);
                        if (!found.has_value()) {
                            return std::unexpected{notFound("commands.locate.structure.not_found", stronghold())};
                        }
                        x = found->first * 16;
                        z = found->second * 16;
                    } else if (const auto locator = std::ranges::find((*world)->structureLocators(), *wanted,
                                                                      &world::StructureLocator::id);
                               locator != (*world)->structureLocators().end()) {
                        const std::optional<std::pair<std::int32_t, std::int32_t>> found =
                            locator->locate((*world)->metadata().seed, startX >> 4, startZ >> 4, kLocateCells, {});
                        if (!found.has_value()) {
                            return std::unexpected{notFound("commands.locate.structure.not_found", *wanted)};
                        }
                        x = found->first * 16 + locator->locateOffsetX;
                        z = found->second * 16 + locator->locateOffsetZ;
                    } else {
                        const std::vector<Identifier> known = (*world)->structureSetIds();
                        if (known.empty()) {
                            return std::unexpected{notFound("commands.locate.structure.not_found", *wanted)};
                        }
                        terrain::VillageStructureGenerator* generator = (*world)->structureSetGenerator(*wanted);
                        if (generator == nullptr) {
                            std::string listed;
                            for (const Identifier& id : known) {
                                listed += listed.empty() ? id.toString() : ", " + id.toString();
                            }
                            return std::unexpected{CommandSyntaxError{
                                .component = Component::text(
                                    "'" + wanted->toString() +
                                    "' is not a structure this build generates. Available: " + listed)}};
                        }
                        const std::optional<terrain::LocatedVillage> found =
                            generator->locate((*world)->metadata().seed, startX >> 4, startZ >> 4, wanted);
                        if (!found.has_value()) {
                            return std::unexpected{notFound("commands.locate.structure.not_found", *wanted)};
                        }
                        // parity: `StructurePlacement.getLocatePos`.
                        x = found->chunkX * 16;
                        z = found->chunkZ * 16;
                    }
                    const std::int32_t distance = horizontalDistance(x, z, startX, startZ);
                    context.success(Component::translatable(
                        "commands.locate.structure.success",
                        {Component::text(wanted->toString()), at(x, z), Component::text(std::to_string(distance))}));
                    return distance;
                });
            });
    });

    /// parity: `LocateCommand.locatePoi`.
    root.literal("poi", [](const CommandNodeBuilder& form) {
        form.argument(
            "poi", resourceOrTagArgument("minecraft:point_of_interest_type"), [](const CommandNodeBuilder& named) {
                named.suggestsFromServer(
                    [](const SuggestionContext& context) { return context.matchingIds(reg::pointsOfInterest::ids()); });
                named.executes([](const CommandContext& context) -> Parsed<std::int32_t> {
                    const Parsed<world::LoadedWorld*> world = context.world();
                    if (!world.has_value()) {
                        return std::unexpected{world.error()};
                    }
                    const auto* wanted = context.get<Identifier>("poi");
                    if (wanted == nullptr) {
                        return 0;
                    }
                    const std::optional<world::poi::PoiType> type = world::poi::poiTypes::byName(wanted->toString());
                    if (!type.has_value()) {
                        return std::unexpected{notFound("commands.locate.poi.not_found", *wanted)};
                    }
                    // parity: `BlockPos.containing` of the source and `findClosestWithType` at any occupancy.
                    const std::array<double, 3> origin = context.source().position();
                    const world::poi::BlockPos from{static_cast<std::int32_t>(std::floor(origin[0])),
                                                    static_cast<std::int32_t>(std::floor(origin[1])),
                                                    static_cast<std::int32_t>(std::floor(origin[2]))};
                    const std::optional<world::poi::BlockPos> found = (*world)->state().poi().findClosest(
                        world::poi::maskOf(*type), from, kPoiRadius, world::poi::Occupancy::kAny);
                    if (!found.has_value()) {
                        return std::unexpected{notFound("commands.locate.poi.not_found", *wanted)};
                    }
                    const auto dx = static_cast<float>(found->x - from.x);
                    const auto dz = static_cast<float>(found->z - from.z);
                    const auto distance = static_cast<std::int32_t>(std::floor(std::sqrt((dx * dx) + (dz * dz))));
                    context.success(Component::translatable(
                        "commands.locate.poi.success", {Component::text(wanted->toString()), at(found->x, found->z),
                                                        Component::text(std::to_string(distance))}));
                    return distance;
                });
            });
    });
}

} // namespace basalt::server::runtime::command::commands
