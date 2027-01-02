#include <basalt/server/plugins/PluginEventTypes.hpp>
#include <basalt/server/plugins/PluginHookEventTypes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/registry/Items.hpp>
#include <basalt/server/registry/Registries.hpp>
#include <basalt/server/runtime/BasaltServer.hpp>
#include <basalt/server/runtime/BlockTests.hpp>
#include <basalt/server/runtime/BuildInfo.hpp>
#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/CopperGolem.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/MobRules.hpp>
#include <basalt/server/runtime/entity/MobStatusEffects.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/WardenBrain.hpp>
#include <basalt/server/runtime/permission/ServerPermissions.hpp>
#include <basalt/server/runtime/placeholder/AnimationPlaceholders.hpp>
#include <basalt/server/runtime/placeholder/PlayerPlaceholders.hpp>
#include <basalt/server/runtime/placeholder/ServerPlaceholders.hpp>
#include <basalt/server/runtime/player/PlayerBlockSlots.hpp>
#include <basalt/server/runtime/player/PlayerContainers.hpp>
#include <basalt/server/runtime/player/PlayerInventory.hpp>
#include <basalt/server/runtime/player/StatAwards.hpp>
#include <basalt/server/runtime/plugins/PluginsCommand.hpp>
#include <basalt/server/runtime/plugins/VaultHooks.hpp>
#include <basalt/server/runtime/plugins/WorldEventHooks.hpp>
#include <basalt/server/runtime/sched/OnOwner.hpp>
#include <basalt/server/runtime/world/BiomeTagLoader.hpp>
#include <basalt/server/runtime/world/BiomeTagMembers.hpp>
#include <basalt/server/runtime/world/EndPodium.hpp>
#include <basalt/server/runtime/world/GameRules.hpp>
#include <basalt/server/runtime/world/NeighbourUpdates.hpp>
#include <basalt/server/runtime/world/RecipeBook.hpp>
#include <basalt/server/runtime/world/SummonAwards.hpp>
#include <basalt/server/runtime/world/TriggerFacts.hpp>
#include <basalt/server/world/GenerationMetrics.hpp>
#include <basalt/wire/auth/MojangSessionService.hpp>
#include <basalt/wire/io/FileIO.hpp>
#include <basalt/wire/multiversion/java/JavaTranslators.hpp>
#include <basalt/wire/plugins/PluginSignature.hpp>
#include <basalt/wire/text/TranslationResolver.hpp>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <utility>

namespace basalt::server::runtime {
namespace {

constexpr int kJavaGcIdleSweeps = 2;

// Beyond the view distance, so a requested chunk is still there when its session gets round to sending it.

[[nodiscard]] std::mt19937_64& scratchRandom() {
    static thread_local std::mt19937_64 kRandom{std::random_device{}()};
    return kRandom;
}

[[nodiscard]] std::int64_t scratchSeed() { return static_cast<std::int64_t>(scratchRandom()()); }

[[nodiscard]] double scratchDouble() { return std::uniform_real_distribution<double>{0.0, 1.0}(scratchRandom()); }

void golemSpawned(entity::ServerEntity* golem, world::AdvancementTriggers* triggers,
                  const std::vector<player::PlayerSession*>& players, std::string_view worldName) {
    if (golem == nullptr) {
        return;
    }
    if (entity::copperGolems::isCopperGolem(golem->type())) {
        random::RandomSource random = random::RandomSource::legacy(scratchSeed());
        entity::copperGolems::stateOf(*golem, random).fromPattern = true;
    }
    world::summonAwards::award(triggers, players, worldName, *golem, world::summonAwards::kGolemRange);
}

[[nodiscard]] wire::protocol::play::Gamemode gamemodeOf(std::string_view name) {
    if (name == "creative") {
        return wire::protocol::play::Gamemode::Creative;
    }
    if (name == "adventure") {
        return wire::protocol::play::Gamemode::Adventure;
    }
    if (name == "spectator") {
        return wire::protocol::play::Gamemode::Spectator;
    }
    return wire::protocol::play::Gamemode::Survival;
}

void moveLegacyPlayersDatabase(const wire::common::Logger& logger) {
    const std::string from{kLegacyPlayersDatabasePath};
    const std::string to{kPlayersDatabasePath};
    const std::expected<storage::LegacyDatabaseMove, storage::PlayerDatabaseSchemaError> moved =
        storage::PlayerStore::moveLegacy(from, to);
    if (!moved.has_value()) {
        throw std::runtime_error(std::string{kPlayersDatabaseFailure} + moved.error().message);
    }
    if (*moved == storage::LegacyDatabaseMove::Moved) {
        logger.info([&] { return "Moved " + from + " to " + to + "."; });
    } else if (*moved == storage::LegacyDatabaseMove::BothPresent) {
        logger.warn([&] {
            return "Both " + from + " and " + to + " exist; using " + to + " and leaving " + from + " untouched.";
        });
    }
}

} // namespace

void BasaltServer::toggleWhitelist(bool value) {
    if (whitelistEnforced_ == value) {
        return;
    }
    whitelistEnforced_ = value;
    eventSink_.notify(&server::plugins::pluginEventTypes::serverWhitelistToggle,
                      [value](server::plugins::PluginEvent& event) { event.set("enabled", value); });
}

BasaltServer::BasaltServer(const config::BasaltConfig& config, const config::WorldsConfig& worldsConfig,
                           config::LiveConfigs& live, Options options)
    : config_(&config), worldsConfig_(&worldsConfig), live_(&live), options_(std::move(options)),
      protocolGate_(options_.compatibility.gate(wire::multiversion::java::javaTranslators::supported(), logger_)),
      vanillaData_(dataJar(), logger_), chunkSimulation_(playerRegistry_) {
    permissions_ = std::make_unique<permission::ServerPermissions>(permission::ServerPermissions::Options{
        .groups = [this]() -> const config::GroupsConfig& { return live_->current()->groups; },
        .online = [this](std::string_view uuid) -> const player::PlayerSession* {
            const std::optional<wire::common::Uuid> parsed = wire::common::Uuid::parse(uuid);
            return parsed.has_value() ? playerRegistry_.get(*parsed) : nullptr;
        },
        .changed =
            [this] {
                for (player::PlayerSession* session : playerRegistry_.snapshot()) {
                    if (session->connection().sendCommandTree) {
                        session->connection().sendCommandTree();
                    }
                }
            }});
    playerRegistry_.setPermissions(permissions_.get());
    if (options_.compatibility.nameSubstitutes()) {
        substitutionLabels_ = std::make_unique<SubstituteLabels>();
    }
    // A percentage needs two readings; this is the first, so nobody asking later gets nothing.
    cpuMeter_.prime();

    if (options_.playersDatabasePath == kPlayersDatabasePath) {
        moveLegacyPlayersDatabase(logger_);
    }
    // Player state lives outside `worlds/`, so a world can be deleted, copied or reset without touching a row.
    std::expected<std::unique_ptr<storage::PlayerStore>, storage::PlayerDatabaseSchemaError> store =
        storage::PlayerStore::open(options_.playersDatabasePath);
    if (!store.has_value()) {
        throw std::runtime_error(std::string{kPlayersDatabaseFailure} + store.error().message);
    }
    playerStore_ = std::move(*store);
    skins_ = std::make_unique<SkinResolver>(playerStore_->skins());
    playerProgress_ = std::make_unique<world::PlayerProgress>(&playerStore_->progress());

    // The announcement goes to everyone only when the default world's rule allows it; advancements are per player.
    world::AdvancementTriggers::Hooks triggerHooks;
    triggerHooks.itemTagMembers = [this](const wire::common::Identifier& tag) {
        return world::realItemTags::membersOf(vanillaData_.itemTags, tag.toString());
    };
    triggerHooks.announce = [this](std::string_view, const wire::text::Component& message) {
        if (worldRegistry_ == nullptr ||
            !worldRegistry_->defaultWorld().gameRules().get(world::gameRules::kShowAdvancementMessages)) {
            return;
        }
        for (player::PlayerSession* player : playerRegistry_.snapshot()) {
            if (player->connection().sendSystemMessage) {
                player->connection().sendSystemMessage(message);
            }
        }
        // Resolved, not serialized: a client translates the key itself and a log cannot.
        logger_.info([this, &message] { return wire::text::resolvePlainText(message, options_.lang); });
    };
    triggerHooks.criterionAllowed = [this](std::string_view name, const wire::common::Identifier& advancement,
                                           std::string_view criterion) {
        if (!eventSink_.listening(&server::plugins::pluginEventTypes::playerAdvancementCriterionGrant)) {
            return true;
        }
        for (player::PlayerSession* player : playerRegistry_.snapshot()) {
            if (player->name() == name) {
                return eventSink_.allowed(&server::plugins::pluginEventTypes::playerAdvancementCriterionGrant,
                                          [&](server::plugins::PluginEvent& event) {
                                              plugins::EventSink::player(event, *player);
                                              event.set("advancement", advancement.toString());
                                              event.set("criterion", std::string{criterion});
                                          });
            }
        }
        return true;
    };
    triggerHooks.completed = [this](std::string_view name, const wire::common::Identifier& advancement) {
        if (!eventSink_.listening(&server::plugins::pluginEventTypes::playerAdvancement)) {
            return;
        }
        for (player::PlayerSession* player : playerRegistry_.snapshot()) {
            if (player->name() != name) {
                continue;
            }
            eventSink_.notify(&server::plugins::pluginEventTypes::playerAdvancement,
                              [&](server::plugins::PluginEvent& event) {
                                  plugins::EventSink::player(event, *player);
                                  event.set("advancement", advancement.toString());
                              });
        }
    };
    triggerHooks.entityTagged = [this](const wire::common::Identifier& type, std::string_view tag) {
        return world::realEntityTypeTags::membersOf(vanillaData_.entityTags,
                                                    wire::common::Identifier::parse(tag).value_or(type))
            .contains(type);
    };
    triggerHooks.awardExperience = [this](std::string_view name, std::int32_t amount) {
        for (player::PlayerSession* player : playerRegistry_.snapshot()) {
            if (player->name() != name) {
                continue;
            }
            player->experience.givePoints(amount);
            if (player->connection().syncExperience) {
                player->connection().syncExperience();
            }
        }
    };
    triggerHooks.awardRecipe = [this](std::string_view name, const wire::common::Identifier& recipe) {
        for (player::PlayerSession* player : playerRegistry_.snapshot()) {
            if (player->name() == name) {
                world::recipeBook::add(*player, vanillaData_.recipes, {recipe});
            }
        }
    };
    triggerHooks.tags = [this](std::string_view registry, const wire::common::Identifier& id, std::string_view tag) {
        const wire::common::Identifier named = wire::common::Identifier::parse(tag).value_or(id);
        if (registry == "item") {
            return world::realItemTags::membersOf(vanillaData_.itemTags, named.toString()).contains(id);
        }
        if (registry == "entity_type") {
            return world::realEntityTypeTags::membersOf(vanillaData_.entityTags, named).contains(id);
        }
        if (registry == "block") {
            return world::realBlockTags::membersOf(vanillaData_.blockTags, named.toString()).contains(id);
        }
        if (registry == "enchantment") {
            return std::ranges::contains(vanillaData_.lootRegistries.tagMembers(registry, named), id);
        }
        return false;
    };
    triggerHooks.damageTagged = [this](const wire::common::Identifier& type, std::string_view tag) {
        const std::expected<wire::common::Identifier, wire::common::IdentifierError> id =
            wire::common::Identifier::parse(tag);
        return id.has_value() && world::realDamageTypeTags::isIn(vanillaData_.damageTypeTags, *id, type);
    };
    triggerHooks.playerContext = [this](std::string_view uuid) -> std::optional<server::world::loot::LootContext> {
        const std::optional<wire::common::Uuid> id = wire::common::Uuid::parse(uuid);
        player::PlayerSession* player = id.has_value() ? playerRegistry_.get(*id) : nullptr;
        if (player == nullptr || worldRegistry_ == nullptr) {
            return std::nullopt;
        }
        const std::map<std::string, world::LoadedWorld*> worlds = worldRegistry_->worlds();
        const auto found = worlds.find(player->worldName);
        if (found == worlds.end()) {
            return std::nullopt;
        }
        return world::triggerFacts::ofPlayerAt(vanillaData_.lootTables, *found->second, *player, &playerRegistry_);
    };
    playerProgress_->onRevoke(
        [this](std::string_view uuid, const wire::common::Identifier& advancement, std::string_view criterion) {
            for (player::PlayerSession* player : playerRegistry_.snapshot()) {
                if (player->uuid().toString() != uuid) {
                    continue;
                }
                const auto fields = [&](server::plugins::PluginEvent& event) {
                    plugins::EventSink::player(event, *player);
                    event.set("advancement", advancement.toString());
                    event.set("criterion", std::string{criterion});
                };
                if (!eventSink_.allowed(&server::plugins::pluginEventTypes::playerAdvancementCriterionRevoke, fields)) {
                    return false;
                }
                const auto* definition = vanillaData_.advancements.find(advancement);
                auto granted = playerProgress_->grantedCriteria(uuid, advancement);
                if (definition != nullptr && definition->isComplete(granted)) {
                    granted.erase(std::string{criterion});
                    if (!definition->isComplete(granted)) {
                        (void)eventSink_.allowed(&server::plugins::pluginEventTypes::playerAdvancementRevoke, fields);
                    }
                }
                break;
            }
            return true;
        });
    addAdvancementHooks(triggerHooks);
    advancementTriggers_ = std::make_unique<world::AdvancementTriggers>(vanillaData_.advancements, *playerProgress_,
                                                                        std::move(triggerHooks));

    const VanillaGameData::Jar jar = dataJar();
    spawnEquipment_ = std::make_unique<world::SpawnEquipmentFinalizer>(
        world::SpawnEquipmentJar{.entriesUnder = jar.entriesUnder, .readText = jar.readText});

    WorldRegistry::Hooks worldHooks;
    worldHooks.worldLoaded = [this](const std::string& name) {
        server::plugins::PluginEventBus* bus = plugins_ == nullptr ? nullptr : &plugins_->events();
        static_cast<void>(
            server::plugins::emit(bus, bus == nullptr ? nullptr : &server::plugins::pluginEventTypes::worldLoad(),
                                  [&name](server::plugins::PluginEvent& event) { event.set(0, name); }));
    };
    worldHooks.rebuildCommands = [this] {
        if (wired_.environment != nullptr) {
            wired_.environment->setWorlds(namedWorlds());
        }
        if (pluginServices_ != nullptr) {
            pluginServices_->refreshCommands();
        }
    };
    server::world::generationMetrics::setEnabled(config.generationMetrics);
    worldRegistry_ = std::make_unique<WorldRegistry>(
        config, worldsConfig, options_.generators, playerRegistry_, std::move(worldHooks),
        WorldRegistry::Options{.worldsRoot = options_.worldsRoot,
                               .timings = &timings_,
                               .generationMetrics = config.generationMetrics,
                               .jukeboxes = &vanillaData_.jukeboxSongs,
                               .lootTables = &vanillaData_.lootTables,
                               .triggers = advancementTriggers_.get(),
                               .events = &eventSink_},
        logger_);

    for (const auto& [name, world] : worldRegistry_->worlds()) {
        logger_.info([world] {
            return "Loading world '" + world->name() + "' (seed " + std::to_string(world->metadata().seed) + ").";
        });
        world->warmSpawnArea();
        if (world->declaration().dimension == config::WorldDimension::End && world->settings().openEndExitPortal) {
            const std::optional<std::array<std::int32_t, 3>> origin =
                world::endPodium::ensure(world->state(), world->settings().openEndExitPortal);
            if (origin.has_value()) {
                logger_.info([world, &origin] {
                    return "Built the End's exit podium at " + std::to_string((*origin)[0]) + ", " +
                           std::to_string((*origin)[1]) + ", " + std::to_string((*origin)[2]) + " (" +
                           (world->settings().openEndExitPortal ? "open" : "closed") + ").";
                });
            }
        }
        world->saveDirty();
    }

    placeholders_.registerProvider(
        "basalt_player",
        placeholder::playerPlaceholders(placeholder::PlayerPlaceholderSources{
            .groups = [this]() -> const config::GroupsConfig& { return live_->current()->groups; },
            .world = [this](std::string_view name) -> const world::LoadedWorld* {
                const std::map<std::string, world::LoadedWorld*> loaded = worldRegistry_->worlds();
                const auto found = loaded.find(std::string{name});
                return found == loaded.end() ? nullptr : found->second;
            }}),
        placeholder::playerPlaceholderNames());
    placeholders_.registerProvider(
        std::string{placeholder::kAnimationIdentifier},
        placeholder::animationPlaceholders(placeholder::AnimationPlaceholderSources{
            .animations = [this]() -> const config::AnimationsConfig& { return live_->current()->animations; },
            .registry = [this]() -> const wire::common::placeholder::PlaceholderRegistry& { return placeholders_; },
            .nowMillis =
                [] {
                    return std::chrono::duration_cast<std::chrono::milliseconds>(
                               std::chrono::system_clock::now().time_since_epoch())
                        .count();
                }}));
    placeholder::ServerFacts facts;
    facts.versionName = std::string{buildInfo::kMinecraftVersion};
    facts.protocolVersion = buildInfo::kProtocolVersion;
    facts.maxPlayers = [this] { return config_->maxPlayers; };
    facts.onlineByWorld = [this] {
        std::map<std::string, std::int32_t> counted;
        for (const player::PlayerSession* player : playerRegistry_.snapshot()) {
            counted[player->worldName]++;
        }
        return counted;
    };
    facts.uniqueJoins = [this] { return static_cast<std::int64_t>(playerStore_->players().count()); };
    facts.loadedChunks = [this] {
        std::int32_t total = 0;
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            total += static_cast<std::int32_t>(world->state().loadedChunkCount());
        }
        return total;
    };
    facts.liveHeapBytes = [this] { return metrics_.residentBytesWithin(std::chrono::milliseconds{500}); };
    facts.tickRates = [this]() -> std::optional<std::array<double, 3>> {
        const TickRates rates = tickLoop_->tickRates();
        return std::array<double, 3>{rates.oneMinute, rates.fiveMinutes, rates.fifteenMinutes};
    };
    facts.cpuPercent = [this] { return cpuMeter_.percent(); };
    facts.startedAtMillis =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
            .count();
    facts.nowMillis = [] {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::system_clock::now().time_since_epoch())
            .count();
    };
    placeholders_.registerProvider("basalt_server", placeholder::serverPlaceholders(std::move(facts)));

    tickLoop_ = std::make_unique<TickLoop>(TickLoop::Options{
        .saveIntervalSeconds = worldRegistry_->defaultWorld().settings().saveIntervalSeconds,
        .onSaveInterval =
            [this] {
                if (saveControl_ != nullptr && saveControl_->enabled()) {
                    saveEverything();
                }
            },
        .playerSaveIntervalSeconds = config.tuning.playerAutosaveSeconds,
        .onPlayerSaveInterval =
            [this] {
                if (saveControl_ != nullptr && saveControl_->enabled()) {
                    persistence_->persistPlayers();
                }
            },
        .onUnloadInterval =
            [this] {
                persistence_->unloadUnreachableChunks();
                const bool idle = playerRegistry_.count() == 0;
                idleSweeps_ = idle ? idleSweeps_ + 1 : 0;
                const bool becameIdle = idleSweeps_ == 1;
                if (idleSweeps_ == kJavaGcIdleSweeps && playerRegistry_.count() == 0) {
                    collectJavaGarbage();
                }
                memoryReleaser_.request(becameIdle);
            },
        .pauseWhenEmptySeconds = [this] { return settings_.pauseAllowed() ? settings_.pauseWhenEmptySeconds() : 0; },
        .hasPlayers = [this] { return playerRegistry_.count() > 0; },
        .onIdle =
            [this] {
                static_cast<void>(
                    worldRegistry_->scheduler().global().runPending([this](const std::exception& failure) {
                        logger_.error([&failure] { return std::string{"A tick task failed: "} + failure.what(); });
                    }));
            },
        .onTick =
            [this](bool worldRuns) {
                if (const bool paused = tickLoop_->isPaused(); paused != pausedLogged_) {
                    pausedLogged_ = paused;
                    logger_.info([&] {
                        return paused ? "Server empty for " + std::to_string(settings_.pauseWhenEmptySeconds()) +
                                            " seconds, pausing"
                                      : std::string{"Server resumed"};
                    });
                }
                thread_local const wire::common::Timings* named = nullptr;
                if (named != &timings_) {
                    timings_.nameThread("Server thread");
                    named = &timings_;
                }
                const auto began = std::chrono::steady_clock::now();
                tickWorlds(worldRuns);
                if (timingsReport_ != nullptr) {
                    timingsReport_->sampleIfDue(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                                    std::chrono::steady_clock::now() - serverClock_)
                                                    .count());
                }
                eventSink_.notify(
                    &server::plugins::pluginEventTypes::serverTickEnd, [&](server::plugins::PluginEvent& event) {
                        const double took =
                            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - began).count();
                        event.set("tick", tickLoop_->ticksRun());
                        event.set("duration_ms", took);
                        event.set("remaining_ms", 50.0 - took);
                    });
            },
        .durationsOrigin = serverClock_});

    functionRunner_ = makeFunctionRunner(config.functionPermissionLevel);
    consoleSource_ = std::make_unique<command::ConsoleCommandSource>(
        logger_, options_.lang, [this] { return worldRegistry_->defaultWorld().spawn(); });
    stopwatches_ = std::make_unique<command::commands::Stopwatches>([this] {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - serverClock_)
            .count();
    });
    commandStorage_.load();
    loadStopwatches();

    PersistenceCoordinator::Hooks persistenceHooks;
    persistenceHooks.worlds = [this] { return worldRegistry_->worlds(); };
    persistenceHooks.wantsUnloadEvents = [this] {
        return plugins_ != nullptr &&
               plugins_->events().listening(server::plugins::pluginEventTypes::worldChunkUnload());
    };
    persistenceHooks.chunkUnloaded = [this](const std::string& worldName, std::int32_t chunkX, std::int32_t chunkZ) {
        server::plugins::PluginEventBus* bus = plugins_ == nullptr ? nullptr : &plugins_->events();
        static_cast<void>(server::plugins::emit(
            bus, bus == nullptr ? nullptr : &server::plugins::pluginEventTypes::worldChunkUnload(),
            [&worldName, chunkX, chunkZ](server::plugins::PluginEvent& event) {
                event.set(0, worldName);
                event.set(1, static_cast<std::int64_t>(chunkX));
                event.set(2, static_cast<std::int64_t>(chunkZ));
            }));
    };
    persistenceHooks.worldSaved = [this](const std::string& worldName) {
        server::plugins::PluginEventBus* bus = plugins_ == nullptr ? nullptr : &plugins_->events();
        static_cast<void>(
            server::plugins::emit(bus, bus == nullptr ? nullptr : &server::plugins::pluginEventTypes::worldSave(),
                                  [&worldName](server::plugins::PluginEvent& event) { event.set(0, worldName); }));
    };
    persistenceHooks.saveShared = [this] {
        if (maps_ != nullptr) {
            maps_->save();
        }
        saveSchedule();
        saveScoreboard();
        saveBossBars();
        saveStopwatches();
    };
    persistence_ = std::make_unique<PersistenceCoordinator>(std::move(persistenceHooks), playerRegistry_, *playerStore_,
                                                            commandStorage_, metrics_, logger_);
    saveControl_ = std::make_unique<command::commands::SaveControl>([this] { saveEverything(); });

    timings::ReportSources sources;
    sources.versionName = std::string{buildInfo::kMinecraftVersion};
    sources.protocolVersion = buildInfo::kProtocolVersion;
    sources.uptimeSeconds = [this] {
        return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - serverClock_)
            .count();
    };
    sources.onlinePlayers = [this] { return static_cast<std::int32_t>(playerRegistry_.snapshot().size()); };
    sources.maxPlayers = [this] { return config_->maxPlayers; };
    sources.loadedChunks = [this] {
        std::int32_t total = 0;
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            total += static_cast<std::int32_t>(world->state().loadedChunkCount());
        }
        return total;
    };
    const auto chunkMemory = [this] {
        struct Memo {
            std::chrono::steady_clock::time_point at{};
            world::WorldState::ChunkMemory total;
        };
        const auto memo = std::make_shared<Memo>();
        return [this, memo] {
            const auto now = std::chrono::steady_clock::now();
            if (now - memo->at > std::chrono::milliseconds{250}) {
                memo->total = {};
                for (const auto& [name, world] : worldRegistry_->worlds()) {
                    const auto one = world->state().chunkMemory();
                    memo->total.bytes += one.bytes;
                    memo->total.blockEntities += one.blockEntities;
                    memo->total.scheduledTicks += one.scheduledTicks;
                    memo->total.generatedEntities += one.generatedEntities;
                }
                memo->at = now;
            }
            return memo->total;
        };
    }();
    sources.chunkBytes = [chunkMemory] { return static_cast<std::int64_t>(chunkMemory().bytes); };
    sources.regionCacheBytes = [this] {
        std::int64_t total = 0;
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            total += world->regions().cachedRegionBytes();
        }
        return total;
    };
    sources.chunkBlockEntities = [chunkMemory] { return static_cast<std::int32_t>(chunkMemory().blockEntities); };
    sources.chunkScheduledTicks = [chunkMemory] { return static_cast<std::int32_t>(chunkMemory().scheduledTicks); };
    sources.chunkGeneratedEntities = [chunkMemory] {
        return static_cast<std::int32_t>(chunkMemory().generatedEntities);
    };
    sources.worldCount = [this] { return static_cast<std::int32_t>(worldRegistry_->worlds().size()); };
    sources.cpuPercent = [this] { return cpuMeter_.percent(); };
    sources.residentBytes = [this]() -> std::optional<std::int64_t> {
        const std::optional<std::uint64_t> bytes = metrics_.residentBytes();
        return bytes.has_value() ? std::optional{static_cast<std::int64_t>(*bytes)} : std::nullopt;
    };
    sources.buildVersion = std::string{buildInfo::kVersion};
    sources.systemCpuPercent = [this] { return systemCpu_.percent(); };
    sources.worlds = [this] {
        std::vector<timings::WorldFacts> facts;
        const std::vector<player::PlayerSession*> online = playerRegistry_.snapshot();
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            timings::WorldFacts entry;
            entry.name = name;
            entry.loadedChunks = static_cast<std::int32_t>(world->state().loadedChunkCount());
            entry.blockEntities = world->state().chunkMemory().blockEntities;
            for (const entity::ServerEntity* one : world->state().entities()) {
                entry.entities += 1;
                entry.entityCounts[one->type().path()] += 1;
                const auto chunkX = static_cast<std::int32_t>(std::floor(one->x)) >> 4;
                const auto chunkZ = static_cast<std::int32_t>(std::floor(one->z)) >> 4;
                entry.orphanEntities += world->state().chunkIfLoaded(chunkX, chunkZ) == nullptr ? 1 : 0;
            }
            for (const player::PlayerSession* player : online) {
                entry.players += player->worldName == world->name() ? 1 : 0;
            }
            facts.push_back(std::move(entry));
        }
        return facts;
    };
    sources.live = [this] {
        timings::LiveFacts live;
        live.players = static_cast<std::int32_t>(playerRegistry_.count());
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            live.chunks += static_cast<std::int32_t>(world->state().loadedChunkCount());
            live.entities += static_cast<std::int32_t>(world->state().entities().size());
        }
        live.cpuProcessPercentOfOneCore = cpuMeter_.percent();
        live.cpuSystemPercent = systemCpu_.percent();
        const std::optional<std::uint64_t> resident = metrics_.residentBytes();
        if (resident.has_value()) {
            live.residentBytes = static_cast<std::int64_t>(*resident);
        }
        return live;
    };
    sources.plugins = [this] {
        std::vector<timings::PluginFacts> found;
        if (plugins_ != nullptr) {
            for (const server::plugins::PluginStatus& status : plugins_->statuses()) {
                found.push_back({status.id, status.name, status.version, status.errors, status.disabled,
                                 status.runtime == "Lua" ? "lua" : "wasm"});
            }
        }
        for (const bukkit::JavaPluginJar& jar : javaPlugins_) {
            std::string id = "bukkit." + jar.name;
            std::ranges::transform(id, id.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            found.push_back({std::move(id), jar.name, jar.version, 0, !jar.loaded, "bukkit"});
        }
        return found;
    };
    nativeSampler_.start();
    sources.sampledThreads = [this] {
        std::vector<std::string> threads;
        for (std::string& java : javaProfile()) {
            threads.push_back(std::move(java));
        }
        if (plugins_ != nullptr) {
            for (std::string& lua : plugins_->luaProfile()) {
                threads.push_back(std::move(lua));
            }
        }
        return threads;
    };
    sources.backgroundThreads = [this] { return nativeSampler_.threadsJson(); };
    sources.configuration = [this] {
        const auto flag = [](bool on) { return std::string{on ? "true" : "false"}; };
        const world::LoadedWorld& main = worldRegistry_->defaultWorld();
        return std::vector<std::pair<std::string, std::string>>{
            {"max-players", std::to_string(config_->maxPlayers)},
            {"online-mode", flag(config_->onlineMode)},
            {"gamemode", config_->gamemode},
            {"difficulty", main.difficulty()},
            {"view-distance", std::to_string(main.settings().viewDistance)},
            {"whitelist", flag(config_->whitelist)},
            {"java-port", std::to_string(config_->port)},
            {"bedrock-enabled", flag(config_->bedrockEnabled)},
            {"pause-when-empty-seconds", std::to_string(config_->pauseWhenEmptySeconds)},
            {"regional", flag(config_->regional)},
            {"region-threads", std::to_string(config_->regionThreads)},
            {"plugins-enabled", flag(config_->pluginsEnabled)},
            {"compression-threshold", std::to_string(config_->tuning.compressionThreshold)},
            {"watchdog-seconds", std::to_string(config_->tuning.watchdogSeconds)},
        };
    };
    sources.loadedChunks = [this] {
        std::int32_t total = 0;
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            total += static_cast<std::int32_t>(world->state().loadedChunkCount());
        }
        return total;
    };
    timingsReport_ = std::make_unique<timings::TimingsReport>(timings_, tickLoop_->durations(), std::move(sources));
    whitelistEnforced_ = config.whitelist;
    idleTimeoutMinutes_ = config.tuning.playerIdleTimeoutMinutes;
    command::permissionLevel::setOperatorLevel(config.tuning.opPermissionLevel);
    world::neighbourUpdates::setChainedLimit(config.tuning.maxChainedNeighborUpdates);

    vanillaData_.lootTables.useScoreboard(&scoreboard_);
    loadScoreboard();
    loadBossBars();

    CommandWiring wiring;
    wiring.players = &playerRegistry_;
    wiring.live = live_;
    wiring.playerStore = playerStore_.get();
    wiring.gameData = &vanillaData_;
    wiring.scoreboard = &scoreboard_;
    wiring.teams = &teams_;
    wiring.progress = playerProgress_.get();
    wiring.advancementTriggers = advancementTriggers_.get();
    wiring.functions = &functions_;
    wiring.functionRunner = functionRunner_.get();
    wiring.functionSchedule = &functionSchedule_;
    wiring.datapacks = command::commands::DataPackControl{
        .packs = options_.datapacks,
        .reload = [this](const std::vector<std::string>& selected) { return reloadData(selected); }};
    wiring.bossBars = &bossBars_;
    wiring.commandStorage = &commandStorage_;
    wiring.stopwatches = stopwatches_.get();
    wiring.saveControl = saveControl_.get();
    wiring.timingsReport = timingsReport_.get();
    wiring.timingsHooks.viewerUrl = config.tuning.timingsUrl;
    wiring.timingsHooks.caFile = config.tuning.timingsCaFile;
    wiring.timingsHooks.postToTick = [this](std::function<void()> task) {
        static_cast<void>(worldRegistry_->defaultWorld().owner().submit(std::move(task)));
    };
    wiring.timingsHooks.tell = [this](const std::string& requester, const wire::text::Component& message) {
        tellRequester(requester, message);
    };
    wiring.timings = &timings_;
    wiring.tickDurations = &tickLoop_->durations();
    wiring.tickLoop = tickLoop_.get();
    wiring.placeholders = &placeholders_;
    wiring.protocolGate = &protocolGate_;
    wiring.worlds = namedWorlds();
    wiring.defaultWorldName = worldRegistry_->defaultWorld().name();
    wiring.worldSeed = worldRegistry_->worldSeed();
    wiring.maxPlayers = config.maxPlayers;
    wiring.port = config.port;
    wiring.lang = options_.lang;
    wiring.blockTests = [this] { return blockTests_.get(); };
    wiring.pluginEvents = [this] { return plugins_ == nullptr ? nullptr : &plugins_->events(); };
    wiring.randomSequences = [this]() -> world::RandomSequences& {
        return worldRegistry_->defaultWorld().randomSequences();
    };
    // parity: `halt` only marks the server, which stops after the tick; a plugin's JVM frame may be calling.
    wiring.stopServer = [this] { stopRequested_.store(true); };
    wiring.dropBrokenBlock = [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                                    std::int32_t destroyedState) {
        broadcaster_->dropBrokenBlock(world, x, y, z, destroyedState);
    };
    wiring.summonGolem = [this](world::LoadedWorld& world, std::string_view type, double x, double y, double z) {
        if (spawning_ == nullptr) {
            return;
        }
        golemSpawned(spawning_->spawnMob(world, wire::common::Identifier::vanilla(std::string{type}), x, y, z, 0.0F,
                                         "triggered", {}),
                     advancementTriggers_.get(), playerRegistry_.snapshot(), world.name());
    };
    wiring.damageEntity = [this](world::LoadedWorld& world, entity::ServerEntity& entity, float amount,
                                 const wire::common::Identifier& type, std::optional<std::array<double, 2>> from,
                                 std::optional<std::int32_t> directId, std::optional<std::int32_t> causeId) {
        if (combat_ == nullptr) {
            return false;
        }
        const std::vector<player::PlayerSession*> watchers = watchersIn(world);
        const auto attacker = std::ranges::find_if(
            watchers, [causeId](const player::PlayerSession* each) { return causeId == each->entityId(); });
        const bool byPlayer = attacker != watchers.end();
        const entity::ServerEntity* direct = directId.has_value() ? world.state().entity(*directId) : nullptr;
        if (directId.has_value()) {
            entity::entityCombat::blame(entity, causeId, *directId,
                                        direct != nullptr ? direct->type()
                                                          : wire::common::Identifier::vanilla("player"));
        }
        const std::optional<double> fromX = from.has_value() ? std::optional{(*from)[0]} : std::nullopt;
        const std::optional<double> fromZ = from.has_value() ? std::optional{(*from)[1]} : std::nullopt;
        const entity::entityCombat::Result result = entity::entityCombat::hurt(
            entity, amount, fromX, fromZ, mobCombatHooks_, type.path(), std::nullopt, byPlayer);
        // parity: `Warden.hurtServer` angers it even when the blow does no damage.
        if (causeId.has_value() && entity::wardens::isWarden(entity.type())) {
            entity::wardens::anger(entity, *causeId, entity::wardens::kHurt);
            const entity::ServerEntity* source = world.state().entity(*causeId);
            const double dx = byPlayer ? (*attacker)->x - entity.x : source != nullptr ? source->x - entity.x : 0.0;
            const double dy = byPlayer ? (*attacker)->y - entity.y : source != nullptr ? source->y - entity.y : 0.0;
            const double dz = byPlayer ? (*attacker)->z - entity.z : source != nullptr ? source->z - entity.z : 0.0;
            MobActionSystem::wardenStruck(entity, *causeId, directId == causeId, (dx * dx) + (dy * dy) + (dz * dz));
        }
        if (!result.landed) {
            return false;
        }
        if (causeId.has_value()) {
            entity.hurtBy = causeId;
            // parity: `PanicGoal` and `AnimalPanic` read the attack for forty ticks.
            entity.panicTicks = 40;
        }
        if (byPlayer) {
            entity::entityCombat::rememberPlayer(entity, (*attacker)->uuid());
        }
        combat_->announceEntityHit(watchers, entity, type, causeId.value_or(-1), result.died);
        return true;
    };
    wiring.killOutright = [this](world::LoadedWorld& world, entity::ServerEntity& entity) {
        return endFight_ != nullptr && endFight_->killOutright(world, entity);
    };
    wiring.summonMob = [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y,
                              double z) {
        return spawning_ != nullptr &&
               spawning_->spawnFinalized(world, type, x, y, z, world::MobSpawnReason::Command, "command") != nullptr;
    };
    wiring.restartKeepsPlayers = options_.holder != nullptr && config_->tuning.keepPlayersOnRestart;
    wiring.requestRestart = [this] {
        announceRestart();
        stopRequested_.store(true);
    };
    wiring.onConfigsReloaded = [this] {
        worldRegistry_->onConfigsReloaded();
        rebuildCommands();
    };
    wiring.nowNanos = [this] {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - serverClock_)
            .count();
    };
    wiring.nowMillis = [this] {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - serverClock_)
            .count();
    };
    wiring.nowEpochSeconds = [] {
        return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch())
            .count();
    };
    wiring.nextDouble = [] { return scratchDouble(); };
    wiring.nextSeed = [] { return scratchSeed(); };
    wiring.fetchMojangUuid = [](const std::string& name) { return wire::auth::mojangUuidOf(name); };
    wiring.whitelistEnforced = [this] { return whitelistEnforced_; };
    wiring.setWhitelistEnforced = [this](bool value) { toggleWhitelist(value); };
    wiring.broadcastConsoleToOps = config.tuning.broadcastConsoleToOps;
    wiring.broadcastRconToOps = config.tuning.broadcastRconToOps;
    wiring.kickUnlistedPlayers = [this] { kickUnlistedPlayers(); };
    wiring.setIdleTimeout = [this](std::int32_t minutes) { idleTimeoutMinutes_ = minutes; };
    wired_ = buildCommands(wiring);
    loadFunctions();

    // Plugins run on the global owner: the one owner that exists in both scheduler modes, as a single thread.
    plugins::ModelHooks model;
    model.worldFor = [this](const std::string& name) -> world::LoadedWorld* {
        const std::map<std::string, world::LoadedWorld*> loaded = worldRegistry_->worlds();
        const auto found = loaded.find(name);
        return found == loaded.end() ? nullptr : found->second;
    };
    model.allWorlds = [this] {
        std::vector<world::LoadedWorld*> all;
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            all.push_back(world);
        }
        return all;
    };
    model.defaultWorldName = [this] { return worldRegistry_->defaultWorld().name(); };
    model.blocks = [this] { return broadcaster_.get(); };
    model.groups = [this]() -> const config::GroupsConfig& { return live_->current()->groups; };
    model.spawnMob = [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y,
                            double z) { return spawning_->spawnMob(world, type, x, y, z, 0.0F, "plugin"); };
    model.makeWorld = [this](const std::string& name, config::WorldDimension dimension, config::WorldType type,
                             std::optional<std::int64_t> seed) {
        world::LoadedWorld* made = worldRegistry_->createWorld(name, dimension, type, seed);
        if (made != nullptr) {
            wireWorld(made->name(), *made);
        }
        return made;
    };
    model.unloadWorld = [this](const std::string& name, bool save) { return worldRegistry_->unloadWorld(name, save); };
    model.deleteWorld = [this](const std::string& name) { return worldRegistry_->deleteWorld(name); };
    model.environment = [this]() -> const command::CommandEnvironment& { return *wired_.environment; };
    model.tags = [this](std::string_view registry) {
        const world::realBlockTags::TagMembers* source = registry == "blocks"         ? &vanillaData_.blockTags
                                                         : registry == "items"        ? &vanillaData_.itemTags
                                                         : registry == "fluids"       ? &vanillaData_.fluidTags
                                                         : registry == "entity_types" ? &vanillaData_.entityTags
                                                         : registry == "game_events"  ? &vanillaData_.gameEventTags
                                                                                      : nullptr;
        std::vector<std::string> flat;
        if (source == nullptr) {
            return flat;
        }
        for (const auto& [tag, members] : *source) {
            std::string joined;
            for (const wire::common::Identifier& member : members) {
                joined += joined.empty() ? member.toString() : "|" + member.toString();
            }
            flat.push_back(tag.toString());
            flat.push_back(std::move(joined));
        }
        return flat;
    };
    model.endGatewayAt = [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z) {
        return endFight_ != nullptr && endFight_->spawnGatewayAt(world, x, y, z);
    };
    model.endFight = [this](world::LoadedWorld& world, std::string_view action, std::int32_t value) {
        return endFight_ != nullptr && endFight_->control(world, action, value);
    };
    model.endFightBar = [this](world::LoadedWorld& world, std::string_view action, std::string_view text,
                               std::int32_t value) {
        return endFight_ != nullptr && endFight_->controlBar(world, action, text, value);
    };
    model.sculk = [this](world::LoadedWorld& world, std::string_view action, const std::array<std::int32_t, 3>& at,
                         const std::array<std::int32_t, 3>& source, std::int32_t value, std::string_view player) {
        if (action == "shriek") {
            const std::optional<wire::common::Uuid> id = wire::common::Uuid::parse(player);
            player::PlayerSession* session = id.has_value() ? playerRegistry_.get(*id) : nullptr;
            if (shriekers_ == nullptr || session == nullptr) {
                return false;
            }
            shriekers_->tryShriek(world, *session, at[0], at[1], at[2]);
            return true;
        }
        if (action == "bloom") {
            if (sculkCatalysts_ == nullptr) {
                return false;
            }
            const server::world::Chunk* chunk = world.state().chunkIfLoaded(at[0] >> 4, at[2] >> 4);
            const server::world::ChunkBlockEntity* held =
                chunk == nullptr ? nullptr : chunk->blockEntityAt(at[0] & 15, at[1], at[2] & 15);
            if (held == nullptr || held->type().path() != "sculk_catalyst") {
                return false;
            }
            sculkCatalysts_->drink(world, at, source[0], source[1], source[2], value);
            return true;
        }
        if (action == "update") {
            return sculkCatalysts_ != nullptr && sculkCatalysts_->tick(world, at[0], at[1], at[2]);
        }
        return false;
    };
    model.creakingHeart = [this](world::LoadedWorld& world, std::string_view action,
                                 const std::array<std::int32_t, 3>& at) {
        return mobActions_ != nullptr ? mobActions_->heartCommand(world, at, action) : std::string{};
    };
    model.vault = [this](world::LoadedWorld& world, std::string_view action, const std::array<std::int32_t, 3>& at,
                         std::string_view player) {
        if (vaults_ == nullptr) {
            return 0;
        }
        if (action == "tick") {
            return vaults_->tick(world, at) ? 1 : 0;
        }
        const std::optional<wire::common::Uuid> id = wire::common::Uuid::parse(player);
        player::PlayerSession* session = id.has_value() ? playerRegistry_.get(*id) : nullptr;
        if (action != "insert_key" || session == nullptr) {
            return 0;
        }
        const std::int32_t slot = player::PlayerInventory::kHotbarStart + session->inventory.heldSlot();
        return player::useVaultFor(breakContext(), *session, world, at[0], at[1], at[2], slot,
                                   session->inventory.at(slot))
                   ? 1
                   : 0;
    };
    model.hive = [this](world::LoadedWorld& world, std::string_view action, const std::array<std::int32_t, 3>& at,
                        std::int32_t entityId, std::string_view player) {
        const std::optional<wire::common::Uuid> id = wire::common::Uuid::parse(player);
        const player::PlayerSession* session = id.has_value() ? playerRegistry_.get(*id) : nullptr;
        return mobActions_ != nullptr ? mobActions_->hiveCommand(world, at, action, entityId, session) : -1;
    };
    model.raidBar = [this](world::LoadedWorld& world, std::int32_t id, std::string_view action, std::string_view text,
                           std::int32_t value) {
        return raids_ != nullptr && raids_->controlBar(world, id, action, text, value);
    };
    model.raidControl = [this](world::LoadedWorld& world, std::int32_t id, std::string_view action,
                               const std::array<std::int32_t, 4>& arguments, std::int32_t value) {
        return raids_ != nullptr ? raids_->controlRaid(world, id, action, arguments, value) : -1;
    };
    model.npcs = &npcs_;
    model.lootTables = &vanillaData_.lootTables;
    model.trialSpawners = &vanillaData_.trialSpawnerConfigs;
    model.blockTags = &vanillaData_.blockTags;
    model.itemTags = &vanillaData_.itemTags;
    model.nextEntityId = [this] { return playerRegistry_.allocateEntityId(); };
    model.randomTick = [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z) {
        return redstone_ != nullptr && redstone_->randomTickAt(world, x, y, z);
    };
    model.spawnAllowed = [this](const world::LoadedWorld& world, const wire::common::Identifier& type, double x,
                                double y, double z, std::string_view cause) {
        return spawning_ == nullptr || spawning_->askSpawn(world, type, x, y, z, cause);
    };
    model.combatHooks = [this] { return mobCombatHooks_; };
    model.announceHit = [this](world::LoadedWorld& world, entity::ServerEntity& hit,
                               const wire::common::Identifier& type, std::int32_t causeId, bool died) {
        if (combat_ != nullptr) {
            combat_->announceEntityHit(watchersIn(world), hit, type, causeId, died);
        }
    };
    model.giveEffect = [this](world::LoadedWorld& world, entity::ServerEntity& affected,
                              const world::ActiveEffect& effect, std::int32_t sourceId) {
        return combat_ != nullptr && combat_->giveMobEffect(world, watchersIn(world), affected, effect, sourceId);
    };
    model.explode = [this](world::LoadedWorld& world, double x, double y, double z, float power, bool breakBlocks,
                           std::int32_t sourceEntityId, bool fire) {
        if (explosions_ == nullptr) {
            return;
        }
        world::explosions::Spares spare;
        if (!breakBlocks) {
            spare = [](world::WorldState&, std::int32_t, std::int32_t, std::int32_t, std::int32_t) { return true; };
        }
        explosions_->blowUp(world, watchersIn(world), x, y, z, power, "explosion", std::max(sourceEntityId, 0), spare,
                            {}, fire);
    };
    model.spawnAs = [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y,
                           double z, float yaw, std::string_view reason) {
        return spawning_ == nullptr ? nullptr : spawning_->spawnMob(world, type, x, y, z, yaw, reason);
    };
    model.reelIn = [this](world::LoadedWorld& world, player::PlayerSession& player, bool offHand) {
        const std::int32_t slot = offHand ? player::PlayerInventory::kOffhandSlot
                                          : player::PlayerInventory::kHotbarStart + player.inventory.heldSlot();
        return fishing_ == nullptr ? -1 : fishing_->reelIn(breakContext(), player, world, slot);
    };
    model.mobSystem = [this] { return mobActions_.get(); };
    model.entityBar = [this](std::int32_t entityId,
                             const std::function<void(BossBarView&, player::PlayerRegistry&)>& use) {
        return withers_ != nullptr && withers_->withBar(entityId, use);
    };
    model.progress = [this] { return playerProgress_.get(); };
    model.resourcePacks = [this] {
        return packCatalogue_ == nullptr ? std::vector<std::string>{} : packCatalogue_->names();
    };
    model.recipes = [this] { return &vanillaData_.recipes; };
    model.store = [this] { return playerStore_.get(); };

    const auto sessions = [this] { return playerRegistry_.snapshot(); };
    pluginPlayers_ = std::make_unique<plugins::RegistryPlayers>(playerRegistry_, model);
    pluginWorlds_ = std::make_unique<plugins::LoadedWorlds>(model, sessions);
    pluginPlaceholders_ = std::make_unique<plugins::RegistryPlaceholders>(placeholders_, *pluginPlayers_, sessions);
    pluginStorage_ = std::make_unique<plugins::DatabasePluginStorage>([this] { return playerStore_.get(); });
    pluginMenus_ = std::make_unique<plugins::SessionMenus>(playerRegistry_);
    pluginInventories_ =
        std::make_unique<plugins::ServerInventories>([this]() -> VanillaGameData& { return vanillaData_; });
    pluginPackets_ = std::make_unique<plugins::SessionPackets>(playerRegistry_);
    pluginChannels_ = std::make_unique<plugins::SessionChannels>(playerRegistry_);
    miscServices_.access = std::make_unique<plugins::ServerAccess>(plugins::ServerAccess::Hooks{
        .store = [this] { return playerStore_.get(); },
        .groups = [this]() -> const config::GroupsConfig& { return live_->current()->groups; },
        .sessions = sessions,
        .whitelistEnforced = [this] { return whitelistEnforced_; },
        .setWhitelistEnforced = [this](bool value) { toggleWhitelist(value); }});
    miscServices_.scoreboards = std::make_unique<plugins::ServerScoreboards>(
        plugins::ServerScoreboards::Hooks{.sessions = sessions, .main = &scoreboard_, .mainTeams = &teams_});
    miscServices_.bossBars = std::make_unique<plugins::ServerBossBars>(
        plugins::ServerBossBars::Hooks{.sessions = sessions, .registry = &bossBars_});
    miscServices_.advancements = std::make_unique<plugins::ServerAdvancements>(
        plugins::ServerAdvancements::Hooks{.advancements = [this] { return &vanillaData_.advancements; },
                                           .progress = [this] { return playerProgress_.get(); },
                                           .triggers = [this] { return advancementTriggers_.get(); },
                                           .sessions = sessions,
                                           .worldFor = model.worldFor,
                                           .lootTables = &vanillaData_.lootTables});
    miscServices_.datapacks = std::make_unique<plugins::ServerDatapacks>(
        [this] { return options_.datapacks; },
        [this](const std::vector<std::string>& selected) { return reloadData(selected); },
        [this] { return &functions_; }, &functionSchedule_,
        [this] { return worldRegistry_->defaultWorld().gameTime(); });
    miscServices_.maps = std::make_unique<plugins::ServerMaps>(
        plugins::ServerMaps::Hooks{.storage = &mapStorage_,
                                   .sessions = sessions,
                                   .worldFor = model.worldFor,
                                   .explore = [this](world::LoadedWorld& world, wire::nbt::NbtCompound& components,
                                                     const server::world::loot::ExplorationMapRequest& request,
                                                     const std::array<double, 3>& origin) {
                                       return maps_ != nullptr && maps_->explore(world, components, request, origin);
                                   }});
    miscServices_.structures = std::make_unique<plugins::ServerStructures>(
        plugins::ServerStructures::Hooks{.templates = &vanillaData_.structureTemplates,
                                         .blocks = [this] { return structureBlocks_.get(); },
                                         .worldFor = model.worldFor});
    miscServices_.worldgen = std::make_unique<plugins::ServerWorldgen>(
        plugins::ServerWorldgen::Hooks{.router = [this](std::string_view settings, std::int64_t seed) {
            return options_.generators == nullptr ? nullptr : options_.generators->router(settings, seed);
        }});
    miscServices_.loot =
        std::make_unique<plugins::ServerLoot>(plugins::ServerLoot::Hooks{.tables = &vanillaData_.lootTables,
                                                                         .villagerTrades = &vanillaData_.villagerTrades,
                                                                         .worldFor = model.worldFor,
                                                                         .sessions = sessions});
    miscServices_.selectors = std::make_unique<plugins::ServerSelectors>(plugins::ServerSelectors::Hooks{
        .environment = model.environment,
        .console = [this]() -> const command::CommandSource* { return consoleSource_.get(); },
        .sessions = sessions});
    settings_.use(plugins::ServerSettings::Hooks{
        .config = [this]() -> const config::BasaltConfig& { return *config_; },
        .serverList = [this]() -> const config::ServerListConfig& { return live_->current()->serverList; },
        .worlds = model.allWorlds,
        .idleTimeout = [this] { return idleTimeoutMinutes_; },
        .setIdleTimeout = [this](std::int32_t minutes) { idleTimeoutMinutes_ = minutes; },
        .autoSave = [this] { return saveControl_ == nullptr || saveControl_->enabled(); },
        .setAutoSave =
            [this](bool on) {
                if (saveControl_ != nullptr) {
                    static_cast<void>(saveControl_->setEnabled(on));
                }
            },
        .live = [this] { return config_->tuning.live.get(); },
        .whitelistOn = [this] { return whitelistEnforced_; },
        .setWhitelistOn = [this](bool value) { toggleWhitelist(value); },
        .kickUnlisted = [this] { kickUnlistedPlayers(); },
        .heartbeatSeconds = [this] { return heartbeatSeconds_.load(); },
        .setHeartbeatSeconds =
            [this](std::int32_t seconds) {
                heartbeatSeconds_ = seconds;
                if (remote_) {
                    remote_->setHeartbeatSeconds(seconds);
                }
            }});
    miscServices_.control = std::make_unique<plugins::ServerControl>(plugins::ServerControl::Hooks{
        .tickLoop = [this] { return tickLoop_.get(); },
        .bugReportLink = config.bugReportLink,
        .resourcePack = [this]() -> std::optional<server::plugins::PluginResourcePack> {
            const wire::packhost::PackSettings& packs = config_->resourcePacks;
            const auto listed = std::ranges::find_if(packs.packs, [](const std::string& entry) {
                // A file name cannot hold a separator, so only an address does.
                return entry.find("://") != std::string::npos;
            });
            if (listed == packs.packs.end()) {
                return std::nullopt;
            }
            const std::size_t mark = listed->find("#sha1=");
            const std::string url = listed->substr(0, mark);
            return server::plugins::PluginResourcePack{.id = wire::common::Uuid::nameBased(url).toString(),
                                                       .url = url,
                                                       .hash =
                                                           mark == std::string::npos ? "" : listed->substr(mark + 6),
                                                       .required = packs.required,
                                                       .prompt = packs.prompt};
        },
        .serverIcon = [this] { return serverList_->iconFor(live_->current()->serverList.defaultProfile()); },
        .reloadCommands = [this] { return reloadCommandConfig(); },
        .settings = &settings_,
        .stopwatches = [this] { return stopwatches_.get(); }});

    plugins::ServerPluginServices::Parts parts;
    parts.players = pluginPlayers_.get();
    parts.worlds = pluginWorlds_.get();
    parts.placeholders = pluginPlaceholders_.get();
    parts.storage = pluginStorage_.get();
    parts.menus = pluginMenus_.get();
    parts.inventories = pluginInventories_.get();
    parts.packets = pluginPackets_.get();
    parts.channels = pluginChannels_.get();
    parts.access = miscServices_.access.get();
    parts.scoreboards = miscServices_.scoreboards.get();
    parts.bossBars = miscServices_.bossBars.get();
    parts.advancements = miscServices_.advancements.get();
    parts.control = miscServices_.control.get();
    parts.datapacks = miscServices_.datapacks.get();
    parts.maps = miscServices_.maps.get();
    parts.loot = miscServices_.loot.get();
    parts.selectors = miscServices_.selectors.get();
    parts.structures = miscServices_.structures.get();
    parts.worldgen = miscServices_.worldgen.get();
    parts.permissions = permissions_.get();
    parts.ownerAt = [this](const std::string& name, double x, double z) -> sched::Owner* {
        const std::map<std::string, world::LoadedWorld*> loaded = worldRegistry_->worlds();
        const auto found = loaded.find(name);
        if (found == loaded.end()) {
            return nullptr;
        }
        return &worldRegistry_->scheduler()
                    .regionFor(found->second->name(), static_cast<std::int32_t>(x) >> 4,
                               static_cast<std::int32_t>(z) >> 4)
                    .owner();
    };
    pluginServices_ = std::make_unique<plugins::ServerPluginServices>(
        worldRegistry_->scheduler().global(), *wired_.dispatcher, [this] { return tickLoop_->ticksRun(); },
        [this]() -> const command::CommandSource* { return consoleSource_.get(); }, options_.pluginsRoot,
        std::move(parts));

    pluginServices_->setPlayerRunner([this](const std::string& uuid, const std::string& line) {
        for (player::PlayerSession* session : playerRegistry_.snapshot()) {
            if (session->uuid().toString() == uuid) {
                const command::PlayerCommandSource source{*session, live_->current()->groups};
                static_cast<void>(wired_.dispatcher->execute(source, line));
                return true;
            }
        }
        return false;
    });

    pluginServices_->setPlayerReplier([this](const std::string& uuid, const wire::text::Component& message) {
        for (player::PlayerSession* session : playerRegistry_.snapshot()) {
            if (session->uuid().toString() == uuid && session->connection().sendSystemMessage) {
                session->connection().sendSystemMessage(message);
            }
        }
    });

    // Read once, not swapped by a reload: the limits are baked into a plugin's state when it loads.
    plugins_ = std::make_unique<server::plugins::PluginHost>(*pluginServices_, config.pluginMemoryBytes);
    plugins_->setLuaInstructionsPerTurn(config.pluginLuaInstructionsPerTurn);
    plugins_->setWasmCacheDirectory(".basalt/wasm-cache");
    static_cast<void>(wired_.dispatcher->registerCommand(std::make_shared<plugins::PluginsCommand>(
        *plugins_,
        [this]() -> std::optional<std::string> {
            if (playerStore_ != nullptr && playerStore_->isOpen()) {
                static_cast<void>(playerStore_->database().exec("PRAGMA wal_checkpoint(TRUNCATE)"));
            }
            return options_.playersDatabasePath;
        },
        [this] { return javaPlugins_; },
        plugins::MarketHooks{
            .settings = {.url = config.pluginMarketplace,
                         .product = "server",
                         .extension = ".bspkg",
                         .directory = pluginServices_->paths().packages(),
                         .stateFile = ".basalt/marketplace.json",
                         .trustPem = config.pluginMarketplaceCaFile.empty()
                                         ? std::string{}
                                         : wire::io::fileIO::readText(config.pluginMarketplaceCaFile).value_or(""),
                         .transport = {}},
            .postToPlugins =
                [this](std::function<void()> task) { worldRegistry_->scheduler().global().submit(std::move(task)); },
            .tell = [this](const std::string& requester,
                           const wire::text::Component& message) { tellRequester(requester, message); }})));
    // A decider may only run on the owner plugins live on; unclaimed counts as ours, before the first tick.
    plugins_->setOnPluginThread([this] {
        return worldRegistry_->scheduler().global().isCurrent() || !worldRegistry_->scheduler().global().isClaimed();
    });
    plugins_->setProfiler(&timings_);
    plugins_->setTimings(
        [this](const std::string& pluginId, std::int64_t nanos) { timings_.of("plugin." + pluginId).record(nanos); });
    std::vector<wire::plugins::signature::PublicKey> trustedKeys;
    for (const std::string& hex : config_->pluginTrustedKeys) {
        const auto bytes = wire::plugins::signature::fromHex(hex, 32);
        if (!bytes.has_value()) {
            logger_.warn([&hex] { return "plugins.trusted-keys has '" + hex + "', which is not a 64 digit hex key"; });
            continue;
        }
        wire::plugins::signature::PublicKey key{};
        std::copy(bytes->begin(), bytes->end(), key.begin());
        trustedKeys.push_back(key);
    }
    plugins_->setTrustedKeys(std::move(trustedKeys));
    plugins_->setAllowed([this](const std::string& id) {
        std::set<wire::plugins::PluginPermission> granted;
        const auto found = config_->pluginAllowances.find(id);
        if (found == config_->pluginAllowances.end()) {
            return granted;
        }
        for (const std::string& name : found->second) {
            const std::optional<wire::plugins::PluginPermission> permission = wire::plugins::permissionOf(name);
            if (permission.has_value()) {
                granted.insert(*permission);
            }
        }
        return granted;
    });

    BlockChangeBroadcaster::Hooks broadcasterHooks{
        // parity: `spawnGolemInWorld`.
        .summonGolem = [this](world::LoadedWorld& world, std::string_view type, double x, double y, double z) {
            if (spawning_ == nullptr) {
                return;
            }
            golemSpawned(spawning_->spawnMob(world, wire::common::Identifier::vanilla(std::string{type}), x, y, z, 0.0F,
                                             "triggered", {}),
                         advancementTriggers_.get(), playerRegistry_.snapshot(), world.name());
        }};
    plugins::worldEventHooks::pistons(broadcasterHooks, eventSink_);
    broadcaster_ = std::make_unique<BlockChangeBroadcaster>(
        playerRegistry_, vanillaData_.lootTables, std::move(broadcasterHooks),
        BlockChangeBroadcaster::Options{.nextSeed = [] { return scratchSeed(); },
                                        .blockTags = &vanillaData_.blockTags});
    ExplosionSystem::Hooks explosionHooks{
        .struck =
            [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers, double x, double y,
                   double z, float power, std::int32_t sourceEntityId) {
                combat_->hurtByExplosion(world, watchers, x, y, z, power, sourceEntityId);
            },
        .hiveBlown =
            [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId,
                   const wire::nbt::NbtCompound& hive, std::int32_t sourceEntityId) {
                if (mobActions_ != nullptr) {
                    mobActions_->hiveBlown(world, {x, y, z}, stateId, hive, sourceEntityId);
                }
            }};
    blockTests_ = std::make_unique<BlockTests>(
        vanillaData_.structureTemplates, vanillaData_.testInstances, vanillaData_.testEnvironments, *wired_.environment,
        [this](const wire::common::Identifier& id) { runFunctionById(id); }, *broadcaster_, playerRegistry_);
    plugins::worldEventHooks::explosions(explosionHooks, eventSink_);
    explosions_ =
        std::make_unique<ExplosionSystem>(playerRegistry_, vanillaData_.lootTables, std::move(explosionHooks),
                                          ExplosionSystem::Options{.nextSeed = [] { return scratchSeed(); },
                                                                   .nextDouble = [] { return scratchDouble(); }});
    orbs_ = std::make_unique<ExperienceOrbSystem>(
        playerRegistry_,
        ExperienceOrbSystem::Options{
            .nextSeed = [] { return scratchSeed(); },
            .mend =
                [this](const player::PlayerSession& who, std::string_view slot, std::int32_t orbId,
                       std::int32_t& repair, std::int32_t consumed) {
                    const server::plugins::PluginEvent* event = eventSink_.ask(
                        &server::plugins::pluginEventTypes::playerItemMend, [&](server::plugins::PluginEvent& filled) {
                            plugins::EventSink::player(filled, who);
                            filled.set("slot", std::string{slot});
                            filled.set("orb_id", static_cast<std::int64_t>(orbId));
                            filled.set("repair", static_cast<std::int64_t>(repair));
                            filled.set("consumed", static_cast<std::int64_t>(consumed));
                        });
                    if (event == nullptr) {
                        return true;
                    }
                    if (const auto* edited = std::get_if<std::int64_t>(&event->get("repair")); edited != nullptr) {
                        repair = static_cast<std::int32_t>(std::max<std::int64_t>(0, *edited));
                    }
                    return !event->cancelled();
                },
            .gained =
                [this](const player::PlayerSession& who, std::int32_t amount, std::int32_t orbId) {
                    const server::plugins::PluginEvent* event = eventSink_.ask(
                        &server::plugins::pluginEventTypes::playerExpChange, [&](server::plugins::PluginEvent& filled) {
                            plugins::EventSink::player(filled, who);
                            filled.set("amount", static_cast<std::int64_t>(amount));
                            filled.set("source_id", static_cast<std::int64_t>(orbId));
                        });
                    const auto* edited = event == nullptr ? nullptr : std::get_if<std::int64_t>(&event->get("amount"));
                    return edited == nullptr ? amount : static_cast<std::int32_t>(std::max<std::int64_t>(0, *edited));
                }});
    fishing_ = std::make_unique<FishingSystem>(playerRegistry_, *orbs_,
                                               FishingSystem::Options{.nextSeed = [] { return scratchSeed(); }});
    mapStorage_.readAlsoFrom(worldRegistry_->defaultWorld().worldRoot() + "/data/minecraft/maps");
    mapStorage_.readAlsoFromLegacy(worldRegistry_->defaultWorld().worldRoot() + "/data");
    maps_ = std::make_unique<MapSystem>(
        playerRegistry_, mapStorage_,
        MapSystem::Options{.worldNamed = [this](std::string_view name) -> world::LoadedWorld* {
                               const std::map<std::string, world::LoadedWorld*> worlds = worldRegistry_->worlds();
                               const auto found = worlds.find(std::string{name});
                               return found == worlds.end() ? nullptr : found->second;
                           },
                           .itemTags = &vanillaData_.itemTags,
                           .nextSeed = [] { return scratchSeed(); },
                           .readJar = dataJar().readText});
    vanillaData_.lootTables.useExplorationMaps([this](world::LoadedWorld& world, server::world::loot::ItemStack& stack,
                                                      const server::world::loot::ExplorationMapRequest& request,
                                                      const std::array<double, 3>& origin) {
        static_cast<void>(maps_->explore(world, stack.components, request, origin));
    });
    NaturalSpawningSystem::Hooks spawningHooks;
    plugins::worldEventHooks::spawning(spawningHooks, eventSink_);
    spawning_ = std::make_unique<NaturalSpawningSystem>(
        playerRegistry_, vanillaData_.biomeSpawns, chunkSimulation_, *spawnEquipment_, std::move(spawningHooks),
        NaturalSpawningSystem::Options{.nextSeed = [] { return scratchSeed(); },
                                       .biomeTag = [loader = std::make_shared<world::BiomeTagLoader>(jar.readText)](
                                                       const std::string& tag) { return loader->biomesIn(tag); }});
    blockHooks_.spawnFromEgg = [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x,
                                      double y, double z) {
        return spawning_ != nullptr &&
               spawning_->spawnFinalized(world, type, x, y, z, world::MobSpawnReason::SpawnItemUse, "spawner_egg") !=
                   nullptr;
    };
    // parity: the biome tags a spawner's rules ask, read once: `BiomeTagLoader` caches as it goes.
    auto spawnerBiomes = std::make_shared<std::map<std::string, std::set<std::string>, std::less<>>>();
    world::biomeTagMembers::install(jar.readText);
    world::BiomeTagLoader biomeTags{jar.readText};
    for (const std::string tag :
         {"minecraft:more_frequent_drowned_spawns", "minecraft:allows_tropical_fish_spawns_at_any_height",
          "minecraft:polar_bears_spawn_on_alternate_blocks", "minecraft:allows_surface_slime_spawns"}) {
        spawnerBiomes->emplace(tag, biomeTags.biomesIn(tag));
    }
    entity::mobStatusEffects::bindEntityTags(&vanillaData_.entityTags);
    mobSpawners_ = std::make_unique<MobSpawnerSystem>(
        playerRegistry_, *spawning_,
        MobSpawnerSystem::Options{
            .nextSeed = [] { return scratchSeed(); },
            .facts = {.blockTagged =
                          [this](std::string_view tag, const wire::common::Identifier& block) {
                              return world::realBlockTags::contains(vanillaData_.blockTags, tag, block);
                          },
                      .biomeTagged =
                          [spawnerBiomes](std::string_view tag, const wire::common::Identifier& biome) {
                              const auto found = spawnerBiomes->find(tag);
                              return found != spawnerBiomes->end() && found->second.contains(biome.toString());
                          },
                      .playerWithin =
                          [this](const world::LoadedWorld& world, double x, double y, double z, double range) {
                              for (const player::PlayerSession* player : playerRegistry_.snapshot()) {
                                  const double dx = player->x - x;
                                  const double dy = player->y - y;
                                  const double dz = player->z - z;
                                  if (player->worldName == world.name() &&
                                      player->gamemode != wire::protocol::play::Gamemode::Creative &&
                                      player->gamemode != wire::protocol::play::Gamemode::Spectator &&
                                      (range < 0.0 || (dx * dx) + (dy * dy) + (dz * dz) < range * range)) {
                                      return true;
                                  }
                              }
                              return false;
                          }},
            .lootTables = &vanillaData_.lootTables});
    ominousItems_ = std::make_unique<OminousItemSpawnerSystem>(
        playerRegistry_, OminousItemSpawnerSystem::Options{.nextSeed = [] { return scratchSeed(); }});
    trialSpawners_ =
        std::make_unique<TrialSpawnerSystem>(playerRegistry_, *broadcaster_, *mobSpawners_, *ominousItems_,
                                             TrialSpawnerSystem::Options{.nextSeed = [] { return scratchSeed(); },
                                                                         .configs = &vanillaData_.trialSpawnerConfigs,
                                                                         .lootTables = &vanillaData_.lootTables});
    vaults_ = std::make_unique<VaultSystem>(
        playerRegistry_, *broadcaster_, plugins::vaultHooks(eventSink_),
        VaultSystem::Options{.nextSeed = [] { return scratchSeed(); }, .lootTables = &vanillaData_.lootTables});
    combat_ = std::make_unique<CombatSystem>(
        *broadcaster_, *explosions_, CombatSystem::Hooks{},
        CombatSystem::Options{
            .nextInt =
                [](std::int32_t bound) {
                    return bound <= 0
                               ? 0
                               : static_cast<std::int32_t>(scratchRandom()() % static_cast<std::uint64_t>(bound));
                },
            .nextSeed = [] { return scratchSeed(); },
            .hurtVehicle =
                [this](world::LoadedWorld& world, entity::ServerEntity& vehicle, const VehicleSystem::Hit& hit) {
                    return vehicles_ != nullptr && vehicles_->hurt(world, vehicle, hit);
                },
            .blockTags = &vanillaData_.blockTags,
            .entityTags = &vanillaData_.entityTags,
            .damageTypeTags = &vanillaData_.damageTypeTags,
            .itemTags = &vanillaData_.itemTags,
            .dragonFireballLanded =
                [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers,
                       const std::vector<entity::ServerEntity*>& living, const entity::ServerEntity& fireball) {
                    clouds_->fireballLanded(world, watchers, living, fireball);
                },
            .mobEffect =
                [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers,
                       entity::ServerEntity& mob, const world::ActiveEffect& effect, std::int32_t sourceId) {
                    return mobActions_ != nullptr && mobActions_->addMobEffect(world, watchers, mob, effect, sourceId);
                },
            .lingeringLanded =
                [this](world::LoadedWorld& world, const entity::ServerEntity& bottle,
                       const std::vector<world::ActiveEffect>& effects) {
                    clouds_->potionLanded(world, bottle, effects);
                },
            .witherSkullLanded =
                [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers,
                       entity::ServerEntity& skull, entity::ServerEntity* mob,
                       player::PlayerSession* player) { withers_->skullLanded(world, watchers, skull, mob, player); },
            .awardExperience =
                [this](world::LoadedWorld& world, double x, double y, double z, std::int32_t amount) {
                    const ExperienceOrbSystem::ReasonScope reason{ExperienceOrbSystem::Reason::ExpBottle};
                    orbs_->award(world, x, y, z, amount);
                },
            .targetHit =
                [this](world::LoadedWorld& world, player::PlayerSession& shooter,
                       const entity::ServerEntity& projectile, std::int32_t signal) {
                    player::statAwards::award(shooter, "target_hit");
                    advancementTriggers_->fire(
                        "target_hit", shooter.name(), shooter.uuid().toString(),
                        world::TriggerEvent{
                            .entities = {{"projectile", world::triggerFacts::ofEntity(world, projectile)}},
                            .numbers = {{"signal_strength", signal}}});
                },
            .advancementTriggers = advancementTriggers_.get(),
            .spawnMob =
                [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y, double z,
                       float yaw) {
                    if (spawning_ != nullptr) {
                        static_cast<void>(spawning_->spawnMob(world, type, x, y, z, yaw, "triggered"));
                    }
                },
            .spawnHatched =
                [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y, double z,
                       float yaw, std::string_view variant) {
                    if (spawning_ == nullptr) {
                        return;
                    }
                    spawning_->spawnMob(world, type, x, y, z, yaw, "egg", [variant](entity::ServerEntity& chick) {
                        chick.age = entity::breeding::kBabyAge;
                        if (chick.type().path() == "chicken") {
                            if (!chick.sourceNbt.has_value()) {
                                chick.sourceNbt = wire::nbt::NbtCompound{};
                            }
                            chick.sourceNbt->putString("variant", std::string{variant});
                        }
                    });
                },
            .crystalDestroyed =
                [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers,
                       const entity::ServerEntity& crystal, std::optional<std::int32_t> byPlayer) {
                    endFight_->crystalDestroyed(world, watchers, crystal, byPlayer);
                },
            .enchantmentDefinition =
                [this](const wire::common::Identifier& id) { return vanillaData_.enchantments.definitionOf(id); },
            .summonLightning =
                [this](world::LoadedWorld& world, double x, double y, double z, std::optional<std::int32_t> cause) {
                    static_cast<void>(
                        LightningBoltSystem::spawn(world, x, y, z, playerRegistry_.allocateEntityId(), cause));
                },
            // parity: `Entity.spawnAtLocation`.
            .dropItem =
                [this](world::LoadedWorld& world, double x, double y, double z,
                       const server::world::loot::ItemStack& stack) {
                    // parity: `spawnAtLocation` leaves a broken stack behind.
                    const std::int32_t damage = stack.components.getInt("minecraft:damage");
                    const std::int32_t durability = server::registry::itemDurability::maxDamageOf(stack.item);
                    if (durability > 0 && damage >= durability) {
                        return;
                    }
                    world.state().spawnItem(world::DroppedItem{.entityId = playerRegistry_.allocateEntityId(),
                                                               .uuid = wire::common::Uuid::random(),
                                                               .item = stack.item,
                                                               .count = stack.count,
                                                               .x = x,
                                                               .y = y,
                                                               .z = z,
                                                               .velocityX = (scratchDouble() * 0.2) - 0.1,
                                                               .velocityY = 0.2,
                                                               .velocityZ = (scratchDouble() * 0.2) - 0.1,
                                                               .pickupDelay = world::kSpawnedPickupDelay,
                                                               .components = stack.components});
                },
            .projectileHit =
                [this](world::LoadedWorld& world, const entity::ServerEntity& projectile, std::int32_t hitId,
                       std::int32_t x, std::int32_t y, std::int32_t z) {
                    return eventSink_.allowed(
                        &server::plugins::pluginEventTypes::projectileHit, [&](server::plugins::PluginEvent& event) {
                            event.set("entity_id", static_cast<std::int64_t>(projectile.entityId()));
                            event.set("entity_type", projectile.type().toString());
                            event.set("world", world.name());
                            event.set("hit_id", static_cast<std::int64_t>(hitId));
                            event.set("x", static_cast<std::int64_t>(x));
                            event.set("y", static_cast<std::int64_t>(y));
                            event.set("z", static_cast<std::int64_t>(z));
                        });
                }});
    fireworks_ = std::make_unique<FireworkSystem>(playerRegistry_, *combat_,
                                                  FireworkSystem::Options{.nextSeed = [] { return scratchSeed(); }});
    clouds_ = std::make_unique<AreaEffectCloudSystem>(
        playerRegistry_, *combat_, AreaEffectCloudSystem::Options{.entityTags = &vanillaData_.entityTags});
    endFight_ = std::make_unique<EndFightSystem>(
        playerRegistry_, *broadcaster_, *combat_, *explosions_, *clouds_,
        EndFightSystem::Options{
            .nextSeed = [] { return scratchSeed(); },
            .blockTags = &vanillaData_.blockTags,
            .awardExperience =
                [this](world::LoadedWorld& world, double x, double y, double z, std::int32_t amount) {
                    const ExperienceOrbSystem::ReasonScope reason{ExperienceOrbSystem::Reason::EntityDeath};
                    orbs_->award(world, x, y, z, amount);
                }});
    RedstoneTickSystem::Hooks redstoneHooks;
    plugins::worldEventHooks::redstone(redstoneHooks, eventSink_);
    plugins::worldEventHooks::growth(redstoneHooks, eventSink_);
    redstone_ = std::make_unique<RedstoneTickSystem>(
        playerRegistry_, vanillaData_.recipes, *broadcaster_, chunkSimulation_,
        // parity: `BaseCommandBlock.performCommand`.
        [this](std::int32_t x, std::int32_t y, std::int32_t z, const std::string& line, std::int32_t level) {
            command::CommandDispatcher* dispatcher = commands();
            if (dispatcher == nullptr) {
                return 0;
            }
            const command::CommandBlockSource source{{x + 0.5, y + 0.5, z + 0.5},
                                                     "@",
                                                     !live_->current()->commands.options().silentCommandBlockConsole,
                                                     wire::common::Logger{"CommandBlock"},
                                                     wire::text::LangTable{},
                                                     level};
            std::int32_t successes = 0;
            static_cast<void>(dispatcher->execute(source, line.starts_with('/') ? line.substr(1) : line, successes));
            return successes;
        },
        std::move(redstoneHooks),
        RedstoneTickSystem::Options{
            .nextSeed = [] { return scratchSeed(); },
            .jukeboxes = &vanillaData_.jukeboxSongs,
            .itemTags = &vanillaData_.itemTags,
            .blockTags = &vanillaData_.blockTags,
            .steppedOn =
                [this](world::LoadedWorld& world, player::PlayerSession& player, std::int32_t x, std::int32_t y,
                       std::int32_t z) {
                    if (shriekers_ != nullptr) {
                        shriekers_->steppedOn(world, player, x, y, z);
                    }
                },
            .spawnProtected = [this](const player::PlayerSession& who, const world::LoadedWorld& world, std::int32_t x,
                                     std::int32_t z) { return underSpawnProtection(who, world, x, z); },
            .foreignTick =
                [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers, std::int32_t x,
                       std::int32_t y, std::int32_t z) {
                    if (shriekers_ != nullptr) {
                        shriekers_->scheduledTick(world, watchers, x, y, z);
                    }
                    if (sculkCatalysts_ != nullptr) {
                        static_cast<void>(sculkCatalysts_->scheduledTick(world, x, y, z));
                    }
                },
            .skullPlaced =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z) {
                    if (withers_ != nullptr) {
                        withers_->placed(world, x, y, z);
                    }
                },
            .launchFirework =
                [this](world::LoadedWorld& world, double x, double y, double z, double dirX, double dirY, double dirZ,
                       const server::world::loot::ItemStack& stack) {
                    // parity: `FireworkRocketItem.asProjectile` takes one of the stack.
                    wire::nbt::NbtCompound item;
                    item.putString("id", stack.item.toString());
                    item.putInt("count", 1);
                    if (stack.components.size() > 0) {
                        item.set("components", wire::nbt::NbtTag::ofCompound(stack.components));
                    }
                    static_cast<void>(
                        fireworks_->shoot(world, std::move(item), x, y, z, dirX, dirY, dirZ, 0.5F, 1.0F, std::nullopt));
                },
            .spawnHatchling =
                [this](world::LoadedWorld& world, const world::scheduledBlocks::Hatchling& hatched) {
                    if (spawning_ == nullptr) {
                        return;
                    }
                    // parity: all three hatch with `EntitySpawnReason.BREEDING`.
                    spawning_->spawnMob(world, hatched.type, hatched.x, hatched.y, hatched.z, hatched.yaw, "breeding",
                                        [&hatched](entity::ServerEntity& born) {
                                            if (hatched.baby) {
                                                born.age = entity::breeding::kBabyAge;
                                            }
                                            born.persistent = hatched.persistent;
                                            born.headYaw = hatched.yaw;
                                            if (hatched.home.has_value()) {
                                                entity::mobMisc::of(born).turtleHome = hatched.home;
                                            }
                                        });
                },
            .advancementTriggers = advancementTriggers_.get(),
            .releaseHive =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                       std::int32_t stateId) {
                    if (mobActions_ != nullptr) {
                        mobActions_->emptyHive(world, {x, y, z}, stateId, nullptr,
                                               world::beehives::Release::BeeReleased);
                    }
                },
            .tickBeehive =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                       std::vector<world::BlockChange>& pending) {
                    return mobActions_ != nullptr && mobActions_->tickBeehive(world, x, y, z, pending);
                },
            .tickCreakingHeart =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                       std::vector<world::BlockChange>& pending) {
                    return mobActions_ != nullptr && mobActions_->tickCreakingHeart(world, x, y, z, pending);
                },
            .tickBell =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                       wire::nbt::NbtCompound& data) {
                    return mobActions_ != nullptr && mobActions_->tickBell(world, x, y, z, data);
                },
            .tickSculkCatalyst =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z) {
                    return sculkCatalysts_ != nullptr && sculkCatalysts_->tick(world, x, y, z);
                },
            .tickConduit =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                       wire::nbt::NbtCompound& data) {
                    return conduits_ != nullptr && conduits_->tick(world, x, y, z, data);
                },
            .triggerGatewayCooldown =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z) {
                    return environment_ == nullptr || environment_->triggerGatewayCooldown(world, x, y, z);
                },
            .shriekerHeard =
                [this](world::LoadedWorld& world, const world::vibrations::ShriekerArrival& arrival) {
                    if (shriekers_ != nullptr) {
                        shriekers_->heard(world, arrival);
                    }
                },
            .brushArmadillo =
                [this](world::LoadedWorld& world, entity::ServerEntity& armadillo) {
                    return mobActions_ != nullptr && mobActions_->brushArmadillo(world, armadillo);
                },
            .dispenseSpawnEgg =
                [this](world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y, double z) {
                    if (spawning_ != nullptr) {
                        static_cast<void>(spawning_->spawnFinalized(world, type, x, y, z,
                                                                    world::MobSpawnReason::Dispenser, "dispense_egg"));
                    }
                },
            .equipEntityAt =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t dx,
                       std::int32_t dy, std::int32_t dz, const server::world::loot::ItemStack& stack) {
                    if (mobActions_ == nullptr) {
                        return false;
                    }
                    for (entity::ServerEntity* candidate : world.state().entities()) {
                        if (!(candidate->x + (candidate->width() / 2.0) > x &&
                              candidate->x - (candidate->width() / 2.0) < x + 1.0 &&
                              candidate->y + candidate->height() > y && candidate->y < y + 1.0 &&
                              candidate->z + (candidate->width() / 2.0) > z &&
                              candidate->z - (candidate->width() / 2.0) < z + 1.0)) {
                            continue;
                        }
                        const std::optional<std::uint8_t> slot = mobActions_->dispenserEquipSlot(*candidate, stack);
                        if (!slot.has_value()) {
                            continue;
                        }
                        // parity: only the first entity that can wear it is offered the item.
                        if (!eventSink_.allowed(&server::plugins::pluginEventTypes::blockDispenseArmor,
                                                [&](server::plugins::PluginEvent& event) {
                                                    event.set("world", world.name());
                                                    event.set("x", static_cast<std::int64_t>(dx));
                                                    event.set("y", static_cast<std::int64_t>(dy));
                                                    event.set("z", static_cast<std::int64_t>(dz));
                                                    event.set("entity_id",
                                                              static_cast<std::int64_t>(candidate->entityId()));
                                                    event.set("item", stack.item.toString());
                                                })) {
                            return false;
                        }
                        mobActions_->dispenserEquip(*candidate, *slot, stack);
                        return true;
                    }
                    return false;
                },
            .shearEntityAt =
                [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t dx,
                       std::int32_t dy, std::int32_t dz, const std::string& tool) {
                    if (mobActions_ == nullptr) {
                        return false;
                    }
                    for (entity::ServerEntity* candidate : world.state().entities()) {
                        if (candidate->removed || !(candidate->x + (candidate->width() / 2.0) > x &&
                                                    candidate->x - (candidate->width() / 2.0) < x + 1.0 &&
                                                    candidate->y + candidate->height() > y && candidate->y < y + 1.0 &&
                                                    candidate->z + (candidate->width() / 2.0) > z &&
                                                    candidate->z - (candidate->width() / 2.0) < z + 1.0)) {
                            continue;
                        }
                        if (mobActions_->cutLeashes(world, *candidate, nullptr)) {
                            return true;
                        }
                        if (candidate->dying || !candidate->livingType() ||
                            !mobActions_->readyForShearing(*candidate)) {
                            continue;
                        }
                        // parity: `ShearsDispenseItemBehavior` keeps looking when `BlockShearEntityEvent` is refused
                        if (!eventSink_.allowed(&server::plugins::pluginEventTypes::blockShearEntity,
                                                [&](server::plugins::PluginEvent& event) {
                                                    event.set("world", world.name());
                                                    event.set("x", static_cast<std::int64_t>(dx));
                                                    event.set("y", static_cast<std::int64_t>(dy));
                                                    event.set("z", static_cast<std::int64_t>(dz));
                                                    event.set("entity_id",
                                                              static_cast<std::int64_t>(candidate->entityId()));
                                                    event.set("entity_type", candidate->type().toString());
                                                    event.set("tool", tool);
                                                })) {
                            continue;
                        }
                        if (mobActions_->shearMob(*candidate, wire::protocol::play::SoundSource::Blocks)) {
                            return true;
                        }
                    }
                    return false;
                },
            .sulfurCubeDispensed =
                [this](entity::ServerEntity& cube, const server::world::loot::ItemStack& stack) {
                    if (mobActions_ == nullptr) {
                        return false;
                    }
                    if (stack.item.path() == "flint_and_steel") {
                        return mobActions_->useOnSulfurCube(cube, stack) == MobActionSystem::SulfurUse::Wear;
                    }
                    return mobActions_->pluginSulfurSwallow(cube, stack);
                },
            .dispenseBehaviors = &vanillaData_.dispenseBehaviors,
            .blockTransformers = &vanillaData_.blockTransformers,
            .mobSpawners = mobSpawners_.get(),
            .trialSpawners = trialSpawners_.get(),
            .vaults = vaults_.get()});
    // parity: `Raid.absorbRaidOmen` and `Raid.tick`'s victory.
    RaidSystem::Hooks raidHooks;
    raidHooks.raidFinished = [this](const world::LoadedWorld& world, const entity::Raid& raid, bool won) {
        eventSink_.notify(&server::plugins::pluginEventTypes::raidFinish, [&](server::plugins::PluginEvent& event) {
            event.set("world", world.name());
            event.set("x", static_cast<std::int64_t>(raid.center[0]));
            event.set("y", static_cast<std::int64_t>(raid.center[1]));
            event.set("z", static_cast<std::int64_t>(raid.center[2]));
            event.set("waves", static_cast<std::int64_t>(raid.groupsSpawned));
            event.set("won", won);
        });
    };
    raidHooks.raidTriggered = [this](player::PlayerSession& player) {
        player::statAwards::award(player, "raid_trigger");
        advancementTriggers_->fire("voluntary_exile", player.name(), player.uuid().toString());
    };
    raidHooks.raidWon = [this](player::PlayerSession& player) {
        player::statAwards::award(player, "raid_win");
        advancementTriggers_->fire("hero_of_the_village", player.name(), player.uuid().toString());
    };
    raids_ = std::make_unique<RaidSystem>(playerRegistry_, *broadcaster_, *spawning_, std::move(raidHooks),
                                          RaidSystem::Options{.nextSeed = [] { return scratchSeed(); }}, logger_);
    statusEffects_ = std::make_unique<StatusEffectSystem>(
        playerRegistry_, [this](world::LoadedWorld& world, player::PlayerSession& player,
                                const world::ActiveEffect& active) { raids_->tickOmens(world, player, active); });
    EnvironmentTickSystem::Hooks environmentHooks;
    plugins::worldEventHooks::environment(environmentHooks, eventSink_);
    environment_ = std::make_unique<EnvironmentTickSystem>(
        playerRegistry_, worldsConfig, model.allWorlds, chunkSimulation_, *broadcaster_, *wired_.environment,
        *spawning_, std::move(environmentHooks),
        EnvironmentTickSystem::Options{.nextSeed = [] { return scratchSeed(); },
                                       .advancementTriggers = advancementTriggers_.get(),
                                       .difficulty = [this] { return difficulty_; },
                                       .respawnPoint = [this](const player::PlayerSession& who)
                                           -> std::optional<std::pair<std::string, std::array<double, 3>>> {
                                           if (playerStore_ == nullptr || !playerStore_->isOpen()) {
                                               return std::nullopt;
                                           }
                                           const std::optional<storage::StoredSpawnPoint> point =
                                               playerStore_->access().spawnPointOf(who.uuid().toString());
                                           if (!point.has_value()) {
                                               return std::nullopt;
                                           }
                                           return std::pair{point->world,
                                                            std::array<double, 3>{point->x, point->y, point->z}};
                                       }},
        logger_);
    MobActionSystem::Hooks mobHooks;
    plugins::worldEventHooks::mobs(mobHooks, eventSink_, [this](const entity::ServerEntity& mob) {
        for (const auto& [name, world] : worldRegistry_->worlds()) {
            if (world->state().entity(mob.entityId()) == &mob) {
                return name;
            }
        }
        return std::string{};
    });
    withers_ = std::make_unique<WitherSystem>(
        playerRegistry_, *broadcaster_, *explosions_,
        WitherSystem::Options{.nextSeed = [] { return scratchSeed(); },
                              .blockTags = &vanillaData_.blockTags,
                              .advancementTriggers = advancementTriggers_.get(),
                              .mobEffect =
                                  [this](world::LoadedWorld& world, const std::vector<player::PlayerSession*>& watchers,
                                         entity::ServerEntity& mob, const world::ActiveEffect& effect) {
                                      return mobActions_ != nullptr &&
                                             mobActions_->addMobEffect(world, watchers, mob, effect);
                                  }});
    mobCombatHooks_ = mobHooks.combat;
    combat_->raiseHitsThrough(mobHooks.combat);
    // parity: `ContainerOpenersCounter` over a chest a copper golem works.
    mobHooks.openersChanged = [this](world::LoadedWorld& world, std::int32_t x, std::int32_t y, std::int32_t z,
                                     std::int32_t openers) {
        const std::optional<std::int32_t> stateId = world.state().blockState(x, y, z);
        const wire::common::Identifier* block =
            stateId.has_value() ? registry::blockStateDefinitions::blockOf(*stateId) : nullptr;
        if (block == nullptr) {
            return;
        }
        player::OpenersContext context;
        context.blocks = breakContext();
        context.nextFloat = [] { return std::uniform_real_distribution<float>{0.0F, 1.0F}(scratchRandom()); };
        context.nextSeed = [] { return static_cast<std::int64_t>(scratchRandom()()); };
        player::announceOpeners(context, world, x, y, z, block->path(), openers);
    };
    mobHooks.teamCarried = [this](const std::string& from, const std::string& to) {
        scoreboard::Team* team = teams_.teamOf(from);
        if (team == nullptr) {
            return;
        }
        static_cast<void>(teams_.join(*team, to));
        static_cast<void>(team->removeMember(from));
        for (player::PlayerSession* player : playerRegistry_.snapshot()) {
            if (player->connection().sendPlayerTeam) {
                player->connection().sendPlayerTeam(team->name, wire::protocol::play::SetPlayerTeamPacket::kMethodJoin,
                                                    std::nullopt, {to});
                player->connection().sendPlayerTeam(team->name, wire::protocol::play::SetPlayerTeamPacket::kMethodLeave,
                                                    std::nullopt, {from});
            }
        }
    };
    mobHooks.curedZombieVillager = [this](const wire::common::Uuid& uuid) {
        player::PlayerSession* session = playerRegistry_.get(uuid);
        if (session != nullptr && advancementTriggers_ != nullptr) {
            // parity: `CuredZombieVillagerTrigger`, the zombie that was and the villager that is.
            advancementTriggers_->fire(
                "cured_zombie_villager", session->name(), uuid.toString(),
                world::TriggerEvent{
                    .entities = {{"zombie", {.type = wire::common::Identifier::vanilla("zombie_villager")}},
                                 {"villager", {.type = wire::common::Identifier::vanilla("villager")}}}});
        }
    };
    mobHooks.witherShoots = [this](world::LoadedWorld& world, entity::ServerEntity& wither) {
        withers_->shootAtTarget(world, wither);
    };
    mobHooks.launchFirework = [this](world::LoadedWorld& world, wire::nbt::NbtCompound item, double x, double y,
                                     double z, std::int32_t ownerId) {
        static_cast<void>(fireworks_->launch(world, std::move(item), x, y, z, ownerId));
    };
    mobHooks.spawnOrb = [this](world::LoadedWorld& world, double x, double y, double z, std::int32_t value) {
        const ExperienceOrbSystem::ReasonScope reason{ExperienceOrbSystem::Reason::Breed};
        orbs_->spawn(world, x, y, z, value);
    };
    mobHooks.bredAnimals = [this](std::string_view cause, const wire::common::Identifier& parent,
                                  const wire::common::Identifier& partner, const wire::common::Identifier& child) {
        const std::optional<wire::common::Uuid> uuid = wire::common::Uuid::parse(cause);
        player::PlayerSession* session = uuid.has_value() ? playerRegistry_.get(*uuid) : nullptr;
        if (session == nullptr) {
            return;
        }
        session->stats.increment(storage::stats::animalsBred());
        if (advancementTriggers_ != nullptr) {
            // parity: `BredAnimalsTrigger`, which tries the parents both ways round.
            const server::world::loot::EntityFacts newborn{.type = child, .baby = true};
            for (const auto& [one, other] : {std::pair{parent, partner}, std::pair{partner, parent}}) {
                advancementTriggers_->fire(
                    "bred_animals", session->name(), std::string{cause},
                    world::TriggerEvent{
                        .entities = {{"child", newborn}, {"parent", {.type = one}}, {"partner", {.type = other}}}});
            }
        }
    };
    // parity: `LevelResource.GENERATED_DIR`.
    vanillaData_.structureTemplates.setGeneratedRoot(std::filesystem::path{options_.worldsRoot}.parent_path() /
                                                     "generated");
    structureBlocks_ = std::make_unique<StructureBlockSystem>(vanillaData_.structureTemplates, playerRegistry_);
    mobActions_ =
        std::make_unique<MobActionSystem>(playerRegistry_, *broadcaster_, *explosions_, *spawning_, *combat_, *raids_,
                                          vanillaData_.lootTables, model.allWorlds, std::move(mobHooks),
                                          MobActionSystem::Options{.nextSeed = [] { return scratchSeed(); },
                                                                   .entityTags = &vanillaData_.entityTags,
                                                                   .teams = &teams_,
                                                                   .nextDouble = [] { return scratchDouble(); },
                                                                   .recipes = &vanillaData_.recipes,
                                                                   .damageTypeTags = &vanillaData_.damageTypeTags,
                                                                   .blockTags = &vanillaData_.blockTags,
                                                                   .itemTags = &vanillaData_.itemTags,
                                                                   .villagerTrades = &vanillaData_.villagerTrades,
                                                                   .advancementTriggers = advancementTriggers_.get()});
    shriekers_ = std::make_unique<ShriekerSystem>(playerRegistry_, *broadcaster_, *spawning_, *mobActions_,
                                                  ShriekerSystem::Options{.nextSeed = [] { return scratchSeed(); }});
    sculkCatalysts_ = std::make_unique<SculkCatalystSystem>(
        playerRegistry_, *broadcaster_,
        SculkCatalystSystem::Options{.nextSeed = [] { return scratchSeed(); }, .blockTags = &vanillaData_.blockTags});
    conduits_ = std::make_unique<ConduitSystem>(
        playerRegistry_, *broadcaster_,
        ConduitSystem::Options{.nextSeed = [] { return scratchSeed(); }, .blockTags = &vanillaData_.blockTags});
    lightning_ = std::make_unique<LightningBoltSystem>(*broadcaster_, *mobActions_, advancementTriggers_.get());
    lightning_->setStruckCheck([this](world::LoadedWorld& world, const entity::ServerEntity& bolt) {
        return eventSink_.allowed(&server::plugins::pluginEventTypes::worldLightning,
                                  [&](server::plugins::PluginEvent& event) {
                                      event.set("world", world.name());
                                      event.set("x", static_cast<std::int64_t>(std::floor(bolt.x)));
                                      event.set("y", static_cast<std::int64_t>(std::floor(bolt.y)));
                                      event.set("z", static_cast<std::int64_t>(std::floor(bolt.z)));
                                  });
    });
    pushes_ = std::make_unique<EntityPushSystem>(
        playerRegistry_, *combat_,
        EntityPushSystem::Hooks{
            // parity: `Warden.doPush`: once a second, anger at what it bumped into and a look there.
            .wardenTouched =
                [this](world::LoadedWorld& world, entity::ServerEntity& warden, const EntityPushSystem::Body& touched) {
                    static_cast<void>(world);
                    if (warden.noAi || warden.touchCooldown > 0) {
                        return;
                    }
                    warden.touchCooldown = 20;
                    const double x = touched.mob != nullptr ? touched.mob->x : touched.player->x;
                    const double y = touched.mob != nullptr ? touched.mob->y : touched.player->y;
                    const double z = touched.mob != nullptr ? touched.mob->z : touched.player->z;
                    const bool targetable =
                        touched.player != nullptr
                            ? !touched.player->dead &&
                                  (touched.player->gamemode == wire::protocol::play::Gamemode::Survival ||
                                   touched.player->gamemode == wire::protocol::play::Gamemode::Adventure)
                            : touched.mob->livingType() && !touched.mob->dying &&
                                  !entity::wardens::isWarden(touched.mob->type()) &&
                                  touched.mob->type().path() != "armor_stand";
                    if (targetable) {
                        mobActions_->wardenAngered(
                            warden, touched.mob != nullptr ? touched.mob->entityId() : touched.player->entityId(),
                            entity::wardens::kHeard, true);
                    }
                    entity::wardenBrain::setDisturbance(warden, {static_cast<std::int32_t>(std::floor(x)),
                                                                 static_cast<std::int32_t>(std::floor(y)),
                                                                 static_cast<std::int32_t>(std::floor(z))});
                },
            .golemTouched = [](entity::ServerEntity& golem,
                               entity::ServerEntity& monster) { golem.targetId = monster.entityId(); }},
        EntityPushSystem::Options{.nextSeed = [] { return scratchSeed(); },
                                  .blockTags = &vanillaData_.blockTags,
                                  .teams = &teams_,
                                  .minecartImprovements = [this] { return minecartImprovements(); }});
    vehicles_ = std::make_unique<VehicleSystem>(
        playerRegistry_, *broadcaster_, *explosions_, *pushes_, *mobActions_,
        VehicleSystem::Options{
            .nextSeed = [] { return scratchSeed(); },
            .minecartImprovements = [this] { return minecartImprovements(); },
            .itemTags = &vanillaData_.itemTags,
            .blockTags = &vanillaData_.blockTags,
            .damageTypeTags = &vanillaData_.damageTypeTags,
            .entityTags = &vanillaData_.entityTags,
            .lootTables = &vanillaData_.lootTables,
            // parity: `MinecartCommandBlock.MinecartCommandBase.createCommandSourceStack`.
            .runCommand =
                [this](world::LoadedWorld& world, entity::ServerEntity& cart, const std::string& line) {
                    command::CommandDispatcher* dispatcher = commands();
                    if (dispatcher == nullptr) {
                        return 0;
                    }
                    const command::CommandBlockSource source{
                        {cart.x, cart.y, cart.z},
                        "@",
                        !live_->current()->commands.options().silentCommandBlockConsole,
                        wire::common::Logger{"CommandBlock"},
                        wire::text::LangTable{},
                        world.settings().rules.tuning.commandBlockPermissionLevel};
                    std::int32_t successes = 0;
                    static_cast<void>(
                        dispatcher->execute(source, line.starts_with('/') ? line.substr(1) : line, successes));
                    return successes;
                },
            // parity: `MinecartSpawner.tick`, the same spawner run at the cart's square.
            .tickSpawner =
                [this](world::LoadedWorld& world, wire::nbt::NbtCompound& data, const std::array<std::int32_t, 3>& pos,
                       const std::function<void(std::int32_t eventId)>& broadcastEvent) {
                    return mobSpawners_ != nullptr && mobSpawners_->tick(world, data, pos, broadcastEvent);
                }});
    VehicleSystem::Hooks vehicleHooks;
    plugins::worldEventHooks::vehicles(vehicleHooks, eventSink_);
    vehicles_->setHooks(std::move(vehicleHooks));
    mobTicks_ = std::make_unique<MobTickSystem>(*mobActions_, *pushes_);
    mobTicks_->setMoveCheck(
        [this](world::LoadedWorld& world, const entity::ServerEntity& mob, const std::array<double, 5>& from) {
            if (!eventSink_.listening(&server::plugins::pluginEventTypes::entityMove)) {
                return true;
            }
            return eventSink_.allowed(&server::plugins::pluginEventTypes::entityMove,
                                      [&](server::plugins::PluginEvent& event) {
                                          event.set("entity_id", static_cast<std::int64_t>(mob.entityId()));
                                          event.set("entity_type", mob.type().toString());
                                          event.set("world", world.name());
                                          event.set("from_x", from[0]);
                                          event.set("from_y", from[1]);
                                          event.set("from_z", from[2]);
                                          event.set("x", mob.x);
                                          event.set("y", mob.y);
                                          event.set("z", mob.z);
                                          event.set("from_yaw", from[3]);
                                          event.set("from_pitch", from[4]);
                                          event.set("yaw", static_cast<double>(mob.yaw));
                                          event.set("pitch", static_cast<double>(mob.pitch));
                                      });
        });

    // The online count comes from the registry, not a second counter that could advertise numbers that never come down.
    ServerListStatus::Hooks listHooks;
    listHooks.ping = [this](const std::optional<std::string>& address, const std::string& motd, std::int32_t online,
                            std::int32_t max) {
        return sched::onOwner<ServerListStatus::Hooks::Answer>(worldRegistry_->defaultWorld().owner(), [&, this] {
            ServerListStatus::Hooks::Answer answer;
            const std::string shownMotd = settings_.motdOverride().value_or(motd);
            const std::int32_t shownMax = settings_.maxPlayersOverride().value_or(max);
            if (shownMotd != motd) {
                answer.motd = shownMotd;
            }
            if (shownMax != max) {
                answer.maxPlayers = shownMax;
            }
            const server::plugins::PluginEvent* event = eventSink_.ask(
                &server::plugins::pluginEventTypes::serverPing, [&](server::plugins::PluginEvent& filled) {
                    filled.set("address", address.value_or(std::string{}));
                    filled.set("motd", shownMotd);
                    filled.set("online", static_cast<std::int64_t>(online));
                    filled.set("max_players", static_cast<std::int64_t>(shownMax));
                });
            if (event == nullptr) {
                return answer;
            }
            if (const auto* edited = std::get_if<std::string>(&event->get("motd"));
                edited != nullptr && *edited != shownMotd) {
                answer.motd = *edited;
            }
            if (const auto* edited = std::get_if<std::int64_t>(&event->get("max_players"));
                edited != nullptr && *edited != shownMax) {
                answer.maxPlayers = static_cast<std::int32_t>(*edited);
            }
            return answer;
        });
    };
    listHooks.playerByAddress = [this](const std::string& address) {
        return playerStore_->players().findNameByAddress(address);
    };
    serverList_ = std::make_unique<ServerListStatus>(
        [this]() -> const config::ServerListConfig& { return live_->current()->serverList; }, placeholders_,
        [this] {
            std::vector<ListedPlayer> listed;
            for (const player::PlayerSession* player : playerRegistry_.snapshot()) {
                listed.push_back(ListedPlayer{.name = player->name(), .uuid = player->uuid().toString()});
            }
            return listed;
        },
        ServerListStatus::Options{.slots = config.maxPlayers,
                                  .versionName = std::string{buildInfo::kMinecraftVersion},
                                  .protocolVersion = buildInfo::kProtocolVersion},
        std::move(listHooks));

    defaultGamemode_ = gamemodeOf(config.gamemode);
    difficulty_ = worldRegistry_->defaultWorld().settings().difficulty;
}

BasaltServer::~BasaltServer() {
    nativeSampler_.stop();
    shutdown();
    entity::mobStatusEffects::bindEntityTags(nullptr);
    // Joined before any member dies: a stop requested from the tick leaves that thread finishing its turn.
    if (tickLoop_ != nullptr) {
        tickLoop_->stop();
    }
}

std::vector<player::PlayerSession*> BasaltServer::watchersIn(const world::LoadedWorld& world) {
    std::vector<player::PlayerSession*> watchers;
    for (player::PlayerSession* session : playerRegistry_.snapshot()) {
        if (session->worldName == world.name()) {
            watchers.push_back(session);
        }
    }
    return watchers;
}

void BasaltServer::tellRequester(const std::string& requester, const wire::text::Component& message) {
    if (requester.empty()) {
        logger_.info([&] { return wire::text::resolvePlainText(message, options_.lang); });
        return;
    }
    for (player::PlayerSession* player : playerRegistry_.snapshot()) {
        if (player->uuid().toString() == requester) {
            player->sendSystemMessage(message);
            return;
        }
    }
}

std::map<std::string, world::LoadedWorld*, std::less<>> BasaltServer::namedWorlds() const {
    std::map<std::string, world::LoadedWorld*, std::less<>> named;
    for (const auto& [name, world] : worldRegistry_->worlds()) {
        named.emplace(name, world);
    }
    return named;
}

} // namespace basalt::server::runtime

namespace basalt::server::runtime {

bool BasaltServer::reloadCommandConfig() {
    std::expected<config::ConfigSnapshot, std::string> next =
        config::LiveConfigs::read(config::ConfigDirectory{}, logger_);
    if (!next.has_value()) {
        logger_.warn([&next] { return "Commands not reloaded: " + next.error(); });
        return false;
    }
    live_->replace(std::move(*next));
    rebuildCommands();
    return true;
}

void BasaltServer::rebuildCommands() {
    wired_.dispatcher->rebuild();
    for (player::PlayerSession* session : playerRegistry_.snapshot()) {
        if (session->connection().sendCommandTree) {
            session->connection().sendCommandTree();
        }
    }
}

} // namespace basalt::server::runtime
