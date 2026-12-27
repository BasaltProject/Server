#include <basalt/metamorph/datafix/DataFixer.hpp>
#include <basalt/server/plugins/PluginHookEventTypes.hpp>
#include <basalt/server/runtime/BasaltServer.hpp>
#include <basalt/server/runtime/command/ExecutionSource.hpp>
#include <basalt/server/runtime/datapack/RegistryValidation.hpp>
#include <basalt/server/runtime/player/PlayerSounds.hpp>
#include <basalt/server/runtime/registry/PackRegistries.hpp>
#include <basalt/server/runtime/registry/SyncedTags.hpp>
#include <basalt/server/runtime/scoreboard/ScoreboardStorage.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>
#include <basalt/server/runtime/world/RecipeBook.hpp>
#include <basalt/server/runtime/world/SavedDataFiles.hpp>
#include <basalt/server/runtime/world/TriggerFacts.hpp>
#include <basalt/wire/io/Compression.hpp>
#include <basalt/wire/io/FileIO.hpp>
#include <basalt/wire/nbt/NbtIO.hpp>
#include <basalt/wire/text/TranslationResolver.hpp>

#include <algorithm>
#include <exception>
#include <random>

namespace basalt::server::runtime {
namespace {

[[nodiscard]] std::int64_t freshSeed() {
    static thread_local std::mt19937_64 random{std::random_device{}()};
    return static_cast<std::int64_t>(random());
}

/// parity: brigadier's `CommandSyntaxException.getMessage`.
[[nodiscard]] std::string messageOf(const command::CommandSyntaxError& error, const wire::text::LangTable& lang) {
    std::string message = wire::text::resolvePlainText(error.component, lang);
    if (error.cursor < 0 || !error.input.has_value()) {
        return message;
    }
    const std::string& input = *error.input;
    const auto cursor = std::min(static_cast<std::size_t>(error.cursor), input.size());
    constexpr std::size_t kContext = 10;
    message += " at position " + std::to_string(cursor) + ": ";
    if (cursor > kContext) {
        message += "...";
    }
    message += input.substr(cursor > kContext ? cursor - kContext : 0, std::min(cursor, kContext));
    return message + "<--[HERE]";
}

} // namespace

void BasaltServer::saveSchedule() const {
    if (!world::savedData::write(worldRegistry_->defaultWorld().worldRoot(), "scheduled_events",
                                 functionSchedule_.toNbt())) {
        logger_.warn([] { return std::string{"Could not save the scheduled functions."}; });
    }
}

void BasaltServer::saveScoreboard() const {
    wire::nbt::NbtCompound root;
    root.set("data", wire::nbt::NbtTag::ofCompound(scoreboard::pack(scoreboard_, teams_)));
    root.putInt("DataVersion", metamorph::datafix::kCurrentVersion);
    const std::string path = worldRegistry_->defaultWorld().worldRoot() + "/scoreboard.nbt";
    if (!wire::io::fileIO::writeBytes(path, wire::nbt::nbtIO::write(wire::nbt::NbtTag::ofCompound(std::move(root))))) {
        logger_.warn([] { return std::string{"Could not save the scoreboard."}; });
    }
}

void BasaltServer::loadScoreboard() {
    const std::string root = worldRegistry_->defaultWorld().worldRoot();
    // A vanilla world copied in brings its own, gzipped, under data/minecraft.
    std::optional<std::vector<std::uint8_t>> bytes = wire::io::fileIO::readBytes(root + "/scoreboard.nbt");
    if (!bytes.has_value()) {
        bytes = wire::io::fileIO::readBytes(root + "/data/minecraft/scoreboard.dat");
        if (bytes.has_value() && bytes->size() > 2 && (*bytes)[0] == 0x1F && (*bytes)[1] == 0x8B) {
            auto plain = wire::io::gzip::decompress(*bytes);
            bytes = plain.has_value() ? std::optional{std::move(*plain)} : std::nullopt;
        }
    }
    if (!bytes.has_value()) {
        return;
    }
    const std::expected<wire::nbt::NamedTag, wire::nbt::NbtError> read = wire::nbt::nbtIO::read(*bytes);
    const wire::nbt::NbtCompound* file = read.has_value() ? read->tag.get<wire::nbt::NbtCompound>() : nullptr;
    const wire::nbt::NbtCompound* data = file == nullptr ? nullptr : file->getCompound("data");
    if (data == nullptr) {
        logger_.warn([] { return std::string{"The saved scoreboard could not be read and is ignored."}; });
        return;
    }
    scoreboard::unpack(*data, scoreboard_, teams_);
}

void BasaltServer::saveBossBars() const {
    wire::nbt::NbtCompound root;
    root.set("data", wire::nbt::NbtTag::ofCompound(bossBars_.encode()));
    root.putInt("DataVersion", metamorph::datafix::kCurrentVersion);
    const std::string path = worldRegistry_->defaultWorld().worldRoot() + "/custom_boss_events.nbt";
    if (!wire::io::fileIO::writeBytes(path, wire::nbt::nbtIO::write(wire::nbt::NbtTag::ofCompound(std::move(root))))) {
        logger_.warn([] { return std::string{"Could not save the custom boss bars."}; });
    }
}

void BasaltServer::saveStopwatches() const {
    wire::nbt::NbtCompound root;
    root.set("data", wire::nbt::NbtTag::ofCompound(stopwatches_->encode()));
    root.putInt("DataVersion", metamorph::datafix::kCurrentVersion);
    const std::string path = worldRegistry_->defaultWorld().worldRoot() + "/stopwatches.nbt";
    if (!wire::io::fileIO::writeBytes(path, wire::nbt::nbtIO::write(wire::nbt::NbtTag::ofCompound(std::move(root))))) {
        logger_.warn([] { return std::string{"Could not save the stopwatches."}; });
    }
}

void BasaltServer::loadStopwatches() {
    if (const std::optional<wire::nbt::NbtCompound> data =
            world::savedData::read(worldRegistry_->defaultWorld().worldRoot(), "stopwatches");
        data.has_value()) {
        stopwatches_->restore(*data);
    }
}

void BasaltServer::loadBossBars() {
    if (const std::optional<wire::nbt::NbtCompound> data =
            world::savedData::read(worldRegistry_->defaultWorld().worldRoot(), "custom_boss_events");
        data.has_value()) {
        bossBars_.restore(*data);
    }
}

VanillaGameData::Jar BasaltServer::dataJar() const {
    if (options_.datapacks != nullptr) {
        return VanillaGameData::jarOf(options_.datapacks->resources());
    }
    return VanillaGameData::jarOf(options_.serverJar);
}

std::unique_ptr<command::commands::FunctionRunner> BasaltServer::makeFunctionRunner(std::int32_t permissionLevel) {
    if (const std::optional<wire::nbt::NbtCompound> saved =
            world::savedData::read(worldRegistry_->defaultWorld().worldRoot(), "scheduled_events");
        saved.has_value()) {
        functionSchedule_.readNbt(*saved);
    }
    return std::make_unique<command::commands::FunctionRunner>(
        functions_,
        command::commands::FunctionRunner::Settings{
            .permissionLevel = permissionLevel, .commandLimit = [this](const command::CommandSource& source) {
                const world::LoadedWorld* world =
                    wired_.environment == nullptr ? nullptr : command::worldIn(source, *wired_.environment);
                return (world == nullptr ? worldRegistry_->defaultWorld() : *world)
                    .gameRules()
                    .number(world::gameRules::kMaxCommandSequenceLength);
            }});
}

void BasaltServer::loadFunctions() {
    const VanillaGameData::Jar jar = dataJar();
    // parity: `Commands.createCompilationContext`, the server's source at the function level.
    const command::ExecutionSource compilation{
        *consoleSource_,
        command::ExecutionSource::Changes{.permission = functionRunner_->permissionLevel(), .silent = true}};
    const function::CommandCheck check = [this, &compilation](const std::string& line) -> std::optional<std::string> {
        if (wired_.dispatcher == nullptr) {
            return std::nullopt;
        }
        const std::optional<command::CommandSyntaxError> error = wired_.dispatcher->check(compilation, line);
        return error.has_value() ? std::optional{messageOf(*error, options_.lang)} : std::nullopt;
    };
    static_cast<void>(functions_.load(jar.entriesUnder, jar.readText, check));
    functionRunner_->loaded();
}

bool BasaltServer::reloadData(const std::vector<std::string>& selected) {
    try {
        if (options_.datapacks != nullptr) {
            std::shared_ptr<const datapack::ResourceStack> resources = options_.datapacks->open(selected);
            // parity: one element that does not load fails the reload, and nothing changes.
            if (const std::vector<datapack::ElementError> errors = datapack::invalidElements(
                    *resources, datapack::builtInPackIds(options_.datapacks->repository()), false);
                !errors.empty()) {
                datapack::logElementErrors(errors, logger_);
                return false;
            }
            vanillaData_.reload(VanillaGameData::jarOf(resources), logger_);
            options_.datapacks->commit(selected, std::move(resources));
        } else {
            vanillaData_.reload(dataJar(), logger_);
        }
        bedrockRecipes_.reset();
        advancementTriggers_->reindex();
        loadFunctions();
        // parity: `PlayerAdvancements.reload`, everyone starting over with a reset.
        playerAdvancements_->reload();
        for (const player::PlayerSession* player : playerRegistry_.snapshot()) {
            advancementTriggers_->grantAutomatic(player->name(), player->uuid().toString());
        }
        resyncAfterReload();
        if (packCatalogue_ != nullptr) {
            packCatalogue_->reload();
            warmResourcePacks();
        }
        static std::int64_t generation = 0;
        if (plugins_ != nullptr) {
            static_cast<void>(server::plugins::emit(&plugins_->events(),
                                                    &server::plugins::pluginEventTypes::serverDataReload(),
                                                    [count = ++generation](server::plugins::PluginEvent& event) {
                                                        event.set(0, static_cast<std::int64_t>(count));
                                                    }));
        }
        return true;
    } catch (const std::exception& error) {
        logger_.warn([&error] { return std::string{"Failed to execute reload: "} + error.what(); });
        return false;
    }
}

void BasaltServer::runFunctionById(const wire::common::Identifier& id) {
    if (wired_.dispatcher == nullptr || consoleSource_ == nullptr) {
        return;
    }
    // parity: `TestEnvironmentDefinition.Functions.run`, the server's source as a game master, heard by nobody.
    const command::ExecutionSource source{
        *consoleSource_,
        command::ExecutionSource::Changes{.permission = command::permissionLevel::kGamemasters, .silent = true}};
    const function::ServerFunction* function = functions_.get(id);
    if (function == nullptr) {
        logger_.error([&id] { return "Test Batch failed for non-existent function " + id.toString(); });
        return;
    }
    static_cast<void>(functionRunner_->call(*wired_.dispatcher, source, *function));
}

void BasaltServer::tickFunctions() {
    if (wired_.dispatcher == nullptr || consoleSource_ == nullptr) {
        return;
    }
    // parity: `getGameLoopSender`, the server's source as a game master, heard by nobody.
    const command::ExecutionSource gameLoop{
        *consoleSource_,
        command::ExecutionSource::Changes{.permission = command::permissionLevel::kGamemasters, .silent = true}};
    try {
        functionRunner_->tick(*wired_.dispatcher, gameLoop);
        for (const command::commands::FunctionSchedule::Event& event :
             functionSchedule_.due(worldRegistry_->defaultWorld().gameTime())) {
            if (event.isTag) {
                functionRunner_->runTag(*wired_.dispatcher, gameLoop, event.id);
            } else if (const function::ServerFunction* function = functions_.get(event.id); function != nullptr) {
                static_cast<void>(functionRunner_->call(*wired_.dispatcher, gameLoop, *function));
            }
        }
    } catch (const std::exception& error) {
        logger_.error([&error] { return std::string{"A function failed: "} + error.what(); });
    }
}

void BasaltServer::resyncAfterReload() {
    // parity: `PlayerList.reloadResources`.
    const wire::protocol::configuration::TagsPacket tags{
        .groups = registry::syncedTags(registry::TagSources{.blocks = &vanillaData_.blockTags,
                                                            .items = &vanillaData_.itemTags,
                                                            .fluids = &vanillaData_.fluidTags,
                                                            .entityTypes = &vanillaData_.entityTags,
                                                            .timelines = &vanillaData_.timelineTags,
                                                            .timelineOrder = &vanillaData_.timelines})};
    for (player::PlayerSession* player : playerRegistry_.snapshot()) {
        if (player->connection().sendPlayPacket) {
            player->connection().sendPlayPacket(registry::kPlayTagsId,
                                                [&tags](wire::io::ByteBuffer& buffer) { tags.write(buffer); });
        }
    }
    for (player::PlayerSession* player : playerRegistry_.snapshot()) {
        const std::set<wire::common::Identifier> known = playerProgress_->knownRecipes(player->uuid().toString());
        world::recipeBook::resend(*player, vanillaData_.recipes, {known.begin(), known.end()},
                                  playerProgress_->highlightedRecipes(player->uuid().toString()));
    }
}

void BasaltServer::addAdvancementHooks(world::AdvancementTriggers::Hooks& hooks) {
    playerAdvancements_ = std::make_unique<world::PlayerAdvancements>(vanillaData_.advancements, *playerProgress_,
                                                                      &vanillaData_.enchantments);
    playerProgress_->onChanged([this](std::string_view uuid, const wire::common::Identifier& advancement) {
        playerAdvancements_->changed(uuid, advancement);
    });
    hooks.awardLoot = [this](std::string_view uuid, const std::vector<wire::common::Identifier>& tables) {
        awardAdvancementLoot(uuid, tables);
    };
    hooks.runFunction = [this](std::string_view uuid, const wire::common::Identifier& id) {
        const std::optional<wire::common::Uuid> parsed = wire::common::Uuid::parse(uuid);
        player::PlayerSession* player = parsed.has_value() ? playerRegistry_.get(*parsed) : nullptr;
        const function::ServerFunction* function = functions_.get(id);
        if (player == nullptr || function == nullptr || wired_.dispatcher == nullptr) {
            return;
        }
        // parity: the player's own source, silent, as a game master.
        const command::PlayerCommandSource source{*player, live_->current()->groups};
        const command::ExecutionSource running{
            source,
            command::ExecutionSource::Changes{.permission = command::permissionLevel::kGamemasters, .silent = true}};
        static_cast<void>(functionRunner_->call(*wired_.dispatcher, running, *function));
    };
    hooks.flush = [this](std::string_view uuid, bool showAdvancements) {
        const std::optional<wire::common::Uuid> parsed = wire::common::Uuid::parse(uuid);
        const player::PlayerSession* player = parsed.has_value() ? playerRegistry_.get(*parsed) : nullptr;
        if (player == nullptr) {
            return;
        }
        if (const auto packet = playerAdvancements_->flush(uuid, showAdvancements); packet.has_value()) {
            sendAdvancementPacket(*player, wire::protocol::play::UpdateAdvancementsPacket::kId,
                                  [&packet](wire::io::ByteBuffer& buffer) { packet->write(buffer); });
        }
    };
}

void BasaltServer::awardAdvancementLoot(std::string_view uuid, const std::vector<wire::common::Identifier>& tables) {
    const std::optional<wire::common::Uuid> parsed = wire::common::Uuid::parse(uuid);
    player::PlayerSession* player = parsed.has_value() ? playerRegistry_.get(*parsed) : nullptr;
    if (player == nullptr) {
        return;
    }
    const std::map<std::string, world::LoadedWorld*> worlds = worldRegistry_->worlds();
    const auto found = worlds.find(player->worldName);
    if (found == worlds.end()) {
        return;
    }
    world::LoadedWorld& world = *found->second;
    // parity: `ADVANCEMENT_REWARD`: the player as this entity, where they stand.
    const server::world::loot::LootContext context =
        world::triggerFacts::ofPlayerAt(vanillaData_.lootTables, world, *player, &playerRegistry_);
    random::RandomSource random = random::RandomSource::legacy(freshSeed());
    bool changes = false;
    for (const wire::common::Identifier& id : tables) {
        const server::world::loot::LootTable* table = vanillaData_.lootTables.byId(id);
        if (table == nullptr) {
            continue;
        }
        for (const server::world::loot::ItemStack& stack :
             table->generate(random, context.luck, std::nullopt, context)) {
            const std::int32_t left = player->inventory.add(storage::StoredItemStack{
                .id = stack.item.toString(), .count = stack.count, .components = stack.components});
            if (left == 0) {
                const float pitch = (((random.nextFloat() - random.nextFloat()) * 0.7F) + 1.0F) * 2.0F;
                for (const player::PlayerSession* heard : playerRegistry_.snapshot()) {
                    if (heard->worldName == player->worldName) {
                        player::playSoundFor(*heard, "entity.item.pickup", wire::protocol::play::SoundSource::Players,
                                             player->x, player->y, player->z, 0.2F, pitch, freshSeed());
                    }
                }
                changes = true;
                continue;
            }
            changes |= left < stack.count;
            // parity: `Player.drop(stack, false)` with no pickup delay, straight at their feet.
            world::DroppedItem dropped{.entityId = playerRegistry_.allocateEntityId(),
                                       .uuid = wire::common::Uuid::random(),
                                       .item = stack.item,
                                       .count = left,
                                       .x = player->x,
                                       .y = player->y + world::fluids::eyeHeight(player->sneaking) - 0.3,
                                       .z = player->z};
            dropped.components = stack.components;
            dropped.pickupDelay = 0;
            static_cast<void>(world.state().spawnItem(std::move(dropped)));
        }
    }
    if (changes && player->connection().sendInventoryAll) {
        player->connection().sendInventoryAll();
    }
}

void BasaltServer::sendAdvancementPacket(const player::PlayerSession& player, std::int32_t id,
                                         const std::function<void(wire::io::ByteBuffer&)>& write) const {
    if (player.connection().sendPlayPacket) {
        player.connection().sendPlayPacket(id, write);
    }
}

void BasaltServer::flushAdvancements() {
    if (playerAdvancements_ == nullptr) {
        return;
    }
    for (const player::PlayerSession* player : playerRegistry_.snapshot()) {
        const auto packet = playerAdvancements_->flush(player->uuid().toString(), true);
        if (packet.has_value()) {
            sendAdvancementPacket(*player, wire::protocol::play::UpdateAdvancementsPacket::kId,
                                  [&packet](wire::io::ByteBuffer& buffer) { packet->write(buffer); });
        }
    }
}

} // namespace basalt::server::runtime
