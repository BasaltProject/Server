#include "RuleErrors.hpp"

#include <basalt/server/runtime/config/BasaltConfig.hpp>
#include <basalt/server/runtime/config/ConfigDefaults.hpp>
#include <basalt/server/runtime/config/GameplayRules.hpp>
#include <basalt/server/runtime/config/WorldsConfig.hpp>
#include <basalt/wire/common/placeholder/Placeholders.hpp>
#include <basalt/wire/io/FileIO.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <utility>

namespace basalt::server::runtime::config {
namespace {

using wire::common::placeholder::lowercaseAscii;
using wire::common::toml::TomlTable;

constexpr std::array<WorldType, 6> kWorldTypes{WorldType::Normal,    WorldType::Flat,        WorldType::Void,
                                               WorldType::Amplified, WorldType::LargeBiomes, WorldType::Debug};
constexpr std::array<WorldDimension, 3> kDimensions{WorldDimension::Overworld, WorldDimension::Nether,
                                                    WorldDimension::End};

[[nodiscard]] std::string everyWorldTypeName() {
    std::string names;
    for (const WorldType type : kWorldTypes) {
        if (!names.empty()) {
            names += ", ";
        }
        names += worldTypeName(type);
    }
    return names;
}

[[nodiscard]] std::string everyDimensionName() {
    std::string names;
    for (const WorldDimension dimension : kDimensions) {
        if (!names.empty()) {
            names += ", ";
        }
        names += dimensionName(dimension);
    }
    return names;
}

} // namespace

std::expected<WorldSettings, std::string> WorldSettings::parse(const TomlTable* table, const WorldSettings& inherited,
                                                               std::string_view file) {
    const ruleErrors::Scope scope;
    WorldSettings settings = from(table, inherited);
    if (scope.error().has_value()) {
        return std::unexpected(std::string{file} + ": " + *scope.error());
    }
    if (table != nullptr) {
        if (const TomlTable* mobs = table->table("mobs"); mobs != nullptr) {
            std::expected<MobSettings, std::string> parsedMobs = MobSettings::from(*mobs, inherited.mobs, file);
            if (!parsedMobs.has_value()) {
                return std::unexpected(parsedMobs.error());
            }
            settings.mobs = *std::move(parsedMobs);
        }
    }
    return settings;
}

WorldSettings WorldSettings::from(const TomlTable* table, const WorldSettings& inherited) {
    if (table == nullptr) {
        return inherited;
    }
    WorldSettings settings = inherited;
    settings.difficulty = std::string{table->string("difficulty").value_or(inherited.difficulty)};
    settings.viewDistance = static_cast<std::int32_t>(table->integer("view-distance").value_or(inherited.viewDistance));
    // parity: `PlayerList.setSimulationDistance`, clamped as `setViewDistance` is.
    settings.simulationDistance = ruleErrors::whole(*table, "simulation-distance", inherited.simulationDistance, 2, 32);
    settings.saveIntervalSeconds = static_cast<std::int32_t>(
        std::max<std::int64_t>(table->integer("save-interval-seconds").value_or(inherited.saveIntervalSeconds), 0));
    if (table->find("region-format") != nullptr) {
        const std::optional<std::string_view> named = table->string("region-format");
        if (named == "auto") {
            settings.regionFormat = RegionFormatSetting::Auto;
        } else if (named == "bsw") {
            settings.regionFormat = RegionFormatSetting::Bsw;
        } else if (named == "linear") {
            settings.regionFormat = RegionFormatSetting::Linear;
        } else if (named == "anvil") {
            settings.regionFormat = RegionFormatSetting::Anvil;
        } else {
            ruleErrors::report("region-format", "must be \"bsw\", \"linear\", \"anvil\" or \"auto\"");
        }
    }
    settings.openEndExitPortal = table->boolean("open-end-exit-portal").value_or(inherited.openEndExitPortal);
    settings.hardcore = ruleErrors::flag(*table, "hardcore", inherited.hardcore);
    settings.lootRefill = ruleErrors::flag(*table, "loot-refill", inherited.lootRefill);
    constexpr std::int64_t kMost = 1 << 30;
    settings.lootRefillMinSeconds =
        ruleErrors::whole(*table, "loot-refill-min-seconds", inherited.lootRefillMinSeconds, 0, kMost);
    settings.lootRefillMaxSeconds =
        std::max(ruleErrors::whole(*table, "loot-refill-max-seconds", inherited.lootRefillMaxSeconds, 0, kMost),
                 settings.lootRefillMinSeconds);
    settings.lootMaxRefills = ruleErrors::whole(*table, "loot-max-refills", inherited.lootMaxRefills, -1, kMost);
    settings.lootRelootSeconds =
        ruleErrors::whole(*table, "loot-reloot-seconds", inherited.lootRelootSeconds, -1, kMost);
    if (const TomlTable* mobs = table->table("mobs"); mobs != nullptr) {
        if (std::expected<MobSettings, std::string> parsedMobs = MobSettings::from(*mobs, inherited.mobs, "");
            parsedMobs.has_value()) {
            settings.mobs = *std::move(parsedMobs);
        }
    }
    settings.rules = WorldRules::from(table, inherited.rules);
    const GameplayRules inheritedRules = inherited.gameplay.ptr != nullptr ? *inherited.gameplay.ptr : GameplayRules{};
    settings.gameplay =
        std::make_shared<const GameplayRules>(GameplayRules::from(table->table("gameplay"), inheritedRules));
    return settings;
}

std::string_view worldTypeName(WorldType type) noexcept {
    switch (type) {
    case WorldType::Flat:
        return "flat";
    case WorldType::Void:
        return "void";
    case WorldType::Amplified:
        return "amplified";
    case WorldType::LargeBiomes:
        return "large_biomes";
    case WorldType::Debug:
        return "debug";
    case WorldType::Normal:
    default:
        return "normal";
    }
}

std::optional<WorldType> worldTypeByName(std::string_view name) {
    const std::string lowercase = lowercaseAscii(name);
    for (const WorldType type : kWorldTypes) {
        if (lowercase == worldTypeName(type)) {
            return type;
        }
    }
    return std::nullopt;
}

const DimensionFacts& dimensionFacts(WorldDimension dimension) noexcept {
    static constexpr DimensionFacts kOverworld{.configName = "overworld",
                                               .registryPath = "overworld",
                                               .registryIndex = 0,
                                               .seaLevel = 63,
                                               .chunkHeight = world::kOverworldHeight,
                                               .hasSkylight = true,
                                               .hasCeiling = false,
                                               .coordinateScale = 1.0,
                                               .spawnsPortalPiglins = true,
                                               .skyLightLevel = 15.0F,
                                               .hasDayTimeline = true};
    static constexpr DimensionFacts kNether{.configName = "nether",
                                            .registryPath = "the_nether",
                                            .registryIndex = 1,
                                            .seaLevel = 32,
                                            .chunkHeight = world::kNetherHeight,
                                            .hasSkylight = false,
                                            .hasCeiling = true,
                                            .coordinateScale = 8.0,
                                            .spawnsPortalPiglins = false,
                                            .skyLightLevel = 4.0F,
                                            .hasDayTimeline = false,
                                            .ambientLight = 0.1F};
    static constexpr DimensionFacts kEnd{.configName = "end",
                                         .registryPath = "the_end",
                                         .registryIndex = 2,
                                         .seaLevel = 0,
                                         .chunkHeight = world::kEndHeight,
                                         .hasSkylight = true,
                                         .hasCeiling = false,
                                         .coordinateScale = 1.0,
                                         .spawnsPortalPiglins = false,
                                         .skyLightLevel = 15.0F,
                                         .hasDayTimeline = false,
                                         .ambientLight = 0.25F};
    switch (dimension) {
    case WorldDimension::Nether:
        return kNether;
    case WorldDimension::End:
        return kEnd;
    case WorldDimension::Overworld:
    default:
        return kOverworld;
    }
}

std::string_view dimensionName(WorldDimension dimension) noexcept { return dimensionFacts(dimension).configName; }

std::string dimensionRegistryKey(WorldDimension dimension) {
    return "minecraft:" + std::string{dimensionFacts(dimension).registryPath};
}

std::optional<WorldDimension> dimensionByName(std::string_view name) {
    const std::string lowercase = lowercaseAscii(name);
    for (const WorldDimension dimension : kDimensions) {
        const DimensionFacts& facts = dimensionFacts(dimension);
        if (lowercase == facts.configName || lowercase == facts.registryPath ||
            lowercase == dimensionRegistryKey(dimension)) {
            return dimension;
        }
    }
    return std::nullopt;
}

bool canHaveWeather(WorldDimension dimension) noexcept {
    const DimensionFacts& facts = dimensionFacts(dimension);
    return facts.hasSkylight && !facts.hasCeiling && dimension != WorldDimension::End;
}

const WorldDeclaration& WorldsConfig::defaultWorld() const {
    for (const WorldDeclaration& world : worlds_) {
        if (world.isDefault) {
            return world;
        }
    }
    return worlds_.front();
}

const WorldDeclaration& WorldsConfig::overworldOf(const WorldDeclaration& world) const {
    if (world.dimension == WorldDimension::Overworld) {
        return world;
    }
    const std::string& name = world.linkedTo.has_value() ? *world.linkedTo : defaultWorld().name;
    for (const WorldDeclaration& candidate : worlds_) {
        if (candidate.name == name) {
            return candidate;
        }
    }
    // `load` refuses links to undeclared worlds, so this covers a configuration built in code.
    return defaultWorld();
}

const WorldDeclaration* WorldsConfig::portalTarget(const WorldDeclaration& world, WorldDimension dimension) const {
    const WorldDeclaration& overworld = overworldOf(world);
    if (dimension == WorldDimension::Overworld) {
        return &overworld;
    }
    for (const WorldDeclaration& candidate : worlds_) {
        const std::string& linked = candidate.linkedTo.has_value() ? *candidate.linkedTo : defaultWorld().name;
        if (candidate.dimension == dimension && linked == overworld.name) {
            return &candidate;
        }
    }
    return nullptr;
}

WorldSettings WorldsConfig::settingsFor(const WorldDeclaration& world) const {
    const std::string directory = worldsRoot_ + "/" + world.name;
    const std::string path = directory + "/settings.toml";
    const std::optional<std::string> text = wire::io::fileIO::readText(path);
    if (!text.has_value()) {
        // Asked rather than left to the write failing: what is being decided is whether the world exists.
        if (wire::io::fileIO::isDirectory(directory)) {
            wire::io::fileIO::writeText(path, kWorldSettingsDefaultToml);
        }
        return defaults_;
    }
    const std::expected<TomlTable, wire::common::toml::TomlError> parsed = wire::common::toml::parse(*text);
    // An unparsable settings file loses one world's preferences, not the server's configuration.
    if (!parsed.has_value()) {
        return defaults_;
    }
    std::expected<WorldSettings, std::string> checked = WorldSettings::parse(&*parsed, defaults_, path);
    if (!checked.has_value()) {
        const wire::common::Logger logger{"Config"};
        logger.warn([&checked] { return checked.error() + " This world keeps the default settings."; });
        return defaults_;
    }
    return *std::move(checked);
}

namespace {

// Refuses links that cannot mean one thing, instead of silently sending every portal to one of two Nethers.
[[nodiscard]] std::optional<std::string> validateLinks(const std::vector<WorldDeclaration>& worlds,
                                                       const std::string& path) {
    const auto byName = [&worlds](std::string_view name) -> const WorldDeclaration* {
        for (const WorldDeclaration& world : worlds) {
            if (world.name == name) {
                return &world;
            }
        }
        return nullptr;
    };
    const WorldDeclaration* defaultWorld = &worlds.front();
    for (const WorldDeclaration& world : worlds) {
        if (world.isDefault) {
            defaultWorld = &world;
            break;
        }
    }

    std::vector<std::pair<std::pair<std::string, WorldDimension>, std::string>> claimed;
    for (const WorldDeclaration& world : worlds) {
        if (world.dimension == WorldDimension::Overworld) {
            continue;
        }
        const std::string targetName = world.linkedTo.value_or(defaultWorld->name);
        const WorldDeclaration* target = byName(targetName);
        if (target == nullptr) {
            return "World '" + world.name + "' is linked to '" + targetName + "', which " + path + " does not declare.";
        }
        if (target->dimension != WorldDimension::Overworld) {
            return "World '" + world.name + "' is linked to '" + targetName + "', which is a " +
                   std::string{dimensionName(target->dimension)} + " rather than an overworld.";
        }
        const std::pair<std::string, WorldDimension> claim{targetName, world.dimension};
        const auto already =
            std::ranges::find_if(claimed, [&claim](const auto& entry) { return entry.first == claim; });
        if (already != claimed.end()) {
            return "Worlds '" + already->second + "' and '" + world.name + "' are both the " +
                   std::string{dimensionName(world.dimension)} + " of '" + targetName + "'. A world has one of each.";
        }
        claimed.emplace_back(claim, world.name);
    }
    return std::nullopt;
}

/// parity: `WorldOptions.parseSeed`: a number as it stands, any other text by `String.hashCode`.
[[nodiscard]] std::optional<std::int64_t> seedOf(std::string_view text) {
    if (text.empty()) {
        return std::nullopt;
    }
    std::int64_t number = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), number);
    if (error == std::errc{} && end == text.data() + text.size()) {
        return number;
    }
    std::uint32_t hash = 0;
    for (const char letter : text) {
        if (static_cast<unsigned char>(letter) > 127) {
            return std::nullopt;
        }
        hash = (31U * hash) + static_cast<std::uint32_t>(letter);
    }
    return static_cast<std::int32_t>(hash);
}

/// The default template with the `level-type` and `level-seed` of a vanilla server applied to the first world.
[[nodiscard]] std::string withLegacyWorld(std::string text,
                                          const std::map<std::string, std::string, std::less<>>& legacy) {
    const std::size_t world = text.find("\n[worlds.world]\n");
    if (world == std::string::npos) {
        return text;
    }
    if (const auto found = legacy.find("level-seed"); found != legacy.end()) {
        constexpr std::string_view kSeedLine = "# seed = 12345";
        if (const std::optional<std::int64_t> seed = seedOf(found->second); seed.has_value()) {
            if (const std::size_t at = text.find(kSeedLine, world); at != std::string::npos) {
                text.replace(at, kSeedLine.size(), "seed = " + std::to_string(*seed));
            }
        }
    }
    if (const auto found = legacy.find("level-type"); found != legacy.end()) {
        std::string_view name = found->second;
        if (name.starts_with("minecraft:")) {
            name.remove_prefix(std::string_view{"minecraft:"}.size());
        }
        if (name == "debug_all_block_states") {
            name = "debug";
        }
        constexpr std::string_view kTypeLine = "type = \"normal\"";
        if (const std::optional<WorldType> type = worldTypeByName(std::string{name}); type.has_value()) {
            if (const std::size_t at = text.find(kTypeLine, world); at != std::string::npos) {
                text.replace(at, kTypeLine.size(), "type = \"" + std::string{name} + "\"");
            }
        }
    }
    return text;
}

} // namespace

std::expected<WorldsConfig, std::string> WorldsConfig::load(const ConfigDirectory& directory,
                                                            const std::string& worldsRoot,
                                                            const wire::common::Logger& logger,
                                                            const std::string& legacyPropertiesPath) {
    const std::string path = directory.pathOf(kFileName);
    if (!wire::io::fileIO::exists(path)) {
        if (const std::optional<std::string> legacy = wire::io::fileIO::readText(legacyPropertiesPath);
            legacy.has_value()) {
            wire::io::fileIO::createDirectories(directory.root());
            wire::io::fileIO::writeText(path,
                                        withLegacyWorld(std::string{kWorldsDefaultToml}, parseJavaProperties(*legacy)));
        }
    }
    const std::expected<TomlTable, std::string> root = directory.load(kFileName, kWorldsDefaultToml);
    if (!root.has_value()) {
        return std::unexpected(root.error());
    }
    std::expected<WorldSettings, std::string> parsedDefaults =
        WorldSettings::parse(root->table("defaults"), WorldSettings::vanilla(), path);
    if (!parsedDefaults.has_value()) {
        return std::unexpected(parsedDefaults.error());
    }
    const WorldSettings defaults = *std::move(parsedDefaults);
    const TomlTable* declared = root->table("worlds");

    std::vector<WorldDeclaration> worlds;
    if (declared != nullptr) {
        for (const std::string& name : declared->keys()) {
            const TomlTable* table = declared->table(name);
            if (table == nullptr) {
                continue;
            }
            const std::string typeName{table->string("type").value_or("normal")};
            const std::optional<WorldType> type = worldTypeByName(typeName);
            if (!type.has_value()) {
                return std::unexpected("World '" + name + "' declares an unknown type '" + typeName +
                                       "'. Known types: " + everyWorldTypeName() + ".");
            }
            const std::string dimensionSpelling{table->string("dimension").value_or("overworld")};
            const std::optional<WorldDimension> dimension = dimensionByName(dimensionSpelling);
            if (!dimension.has_value()) {
                return std::unexpected("World '" + name + "' declares an unknown dimension '" + dimensionSpelling +
                                       "'. Known dimensions: " + everyDimensionName() + ".");
            }
            std::optional<std::string> linkedTo;
            if (const std::optional<std::string_view> linked = table->string("linked_to"); linked.has_value()) {
                linkedTo = std::string{*linked};
            }
            if (linkedTo.has_value() && *dimension == WorldDimension::Overworld) {
                return std::unexpected("World '" + name + "' is an overworld and declares linked_to = \"" + *linkedTo +
                                       "\". Only a nether or an end names the overworld its portals lead to.");
            }
            worlds.push_back(WorldDeclaration{.name = name,
                                              .dimension = *dimension,
                                              .type = *type,
                                              .seed = table->integer("seed"),
                                              .isDefault = table->boolean("default").value_or(false),
                                              .linkedTo = std::move(linkedTo)});
        }
    }

    if (worlds.empty()) {
        return std::unexpected(path + " declares no worlds: a server needs at least one.");
    }
    const std::size_t defaults_count = static_cast<std::size_t>(
        std::ranges::count_if(worlds, [](const WorldDeclaration& world) { return world.isDefault; }));
    if (defaults_count > 1) {
        return std::unexpected(path + " marks more than one world as the default.");
    }
    if (defaults_count == 0) {
        logger.warn([&path, &worlds] {
            return "No world is marked as the default in " + path + "; using '" + worlds.front().name + "'.";
        });
    }
    if (const std::optional<std::string> broken = validateLinks(worlds, path); broken.has_value()) {
        return std::unexpected(*broken);
    }
    return WorldsConfig{std::move(worlds), defaults, worldsRoot};
}

} // namespace basalt::server::runtime::config
