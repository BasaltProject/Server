#pragma once

#include <basalt/server/plugins/PluginPackets.hpp>
#include <basalt/server/plugins/PluginServerControl.hpp>
#include <basalt/server/registry/ItemFood.hpp>
#include <basalt/server/runtime/Announcement.hpp>
#include <basalt/server/runtime/EntityVisibilityTracker.hpp>
#include <basalt/server/runtime/bedrock/BedrockCarry.hpp>
#include <basalt/server/runtime/chat/ChatFormat.hpp>
#include <basalt/server/runtime/chat/SecureChat.hpp>
#include <basalt/server/runtime/config/LimitsConfig.hpp>
#include <basalt/server/runtime/config/MessagesConfig.hpp>
#include <basalt/server/runtime/config/ServerTuning.hpp>
#include <basalt/server/runtime/config/UiConfigs.hpp>
#include <basalt/server/runtime/entity/EntityCombat.hpp>
#include <basalt/server/runtime/net/ConnectionGate.hpp>
#include <basalt/server/runtime/net/PacketLimiter.hpp>
#include <basalt/server/runtime/net/ProxyLogin.hpp>
#include <basalt/server/runtime/net/ProxyProtocol.hpp>
#include <basalt/server/runtime/net/QueryServer.hpp>
#include <basalt/server/runtime/net/SessionOutbox.hpp>
#include <basalt/server/runtime/net/SharedPacket.hpp>
#include <basalt/server/runtime/net/SocketOptions.hpp>
#include <basalt/server/runtime/player/PlayerConnection.hpp>
#include <basalt/server/runtime/player/PlayerRegistry.hpp>
#include <basalt/server/runtime/player/PlayerSession.hpp>
#include <basalt/server/runtime/ui/PlayerUi.hpp>
#include <basalt/server/runtime/world/Dialogs.hpp>
#include <basalt/server/runtime/world/RealBannerPatterns.hpp>
#include <basalt/server/runtime/world/RealBlockTags.hpp>
#include <basalt/server/runtime/world/RealDamageTypeTags.hpp>
#include <basalt/server/runtime/world/RealEnchantmentTags.hpp>
#include <basalt/server/runtime/world/RealEntityTypeTags.hpp>
#include <basalt/server/runtime/world/RealFluidTags.hpp>
#include <basalt/server/runtime/world/RealItemTags.hpp>
#include <basalt/server/runtime/world/RealTimelineTags.hpp>
#include <basalt/wire/auth/Cfb8Cipher.hpp>
#include <basalt/wire/auth/KeyExchange.hpp>
#include <basalt/wire/auth/SessionKeyPair.hpp>
#include <basalt/wire/auth/SessionProfile.hpp>
#include <basalt/wire/common/logging/Logger.hpp>
#include <basalt/wire/common/placeholder/Placeholders.hpp>
#include <basalt/wire/io/ByteBuffer.hpp>
#include <basalt/wire/io/TcpSocket.hpp>
#include <basalt/wire/multiversion/LoginShapes.hpp>
#include <basalt/wire/multiversion/ProtocolChain.hpp>
#include <basalt/wire/multiversion/ProtocolGate.hpp>
#include <basalt/wire/multiversion/SubstitutionLabels.hpp>
#include <basalt/wire/multiversion/java/JavaTranslators.hpp>
#include <basalt/wire/protocol/EnvelopeEndpoint.hpp>
#include <basalt/wire/protocol/ProtocolState.hpp>
#include <basalt/wire/protocol/configuration/ConfigurationPackets.hpp>
#include <basalt/wire/protocol/handshake/HandshakePacket.hpp>
#include <basalt/wire/protocol/login/LoginPackets.hpp>
#include <basalt/wire/protocol/play/EntityData.hpp>
#include <basalt/wire/protocol/play/HudPackets.hpp>
#include <basalt/wire/protocol/play/PlayPackets.hpp>
#include <basalt/wire/protocol/play/SpawnInfo.hpp>
#include <basalt/wire/protocol/play/UiPackets.hpp>
#include <basalt/wire/protocol/status/StatusPackets.hpp>
#include <basalt/wire/text/LangTable.hpp>

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <thread>
#include <vector>

namespace basalt::server::runtime {
class SkinResolver;
}

namespace basalt::server::runtime::command {
class CommandDispatcher;
}

namespace basalt::server::runtime::sched {
class Owner;
}

namespace basalt::server::runtime::command::commands {
class BossBarRegistry;
}

namespace basalt::server::runtime::world::jukeboxes {
class SongOutputs;
}

namespace basalt::server::runtime::world {
class LoadedWorld;
class WorldState;
class ChunkGenerationQueue;
class RealLootTables;
class RealRecipes;
class RealVillagerTrades;
class RealBlockTransformers;
class RealEnchantments;
class PlayerProgress;
class AdvancementTriggers;
class PlayerAdvancements;
class WorldWeather;
class RealDialogs;
class RealTimelines;
} // namespace basalt::server::runtime::world

namespace basalt::server::storage {
class PlayerStore;
}

namespace basalt::server::runtime::plugins {
class EventSink;
}

namespace basalt::server::runtime {

class ChunkStreamer;
class CombatHandler;
class BlockChangeBroadcaster;
class BlockTests;
class ContainerMenuController;
class CombatSystem;
class VehicleSystem;
class EndFightSystem;
class FishingSystem;
class MapSystem;
class FireworkSystem;
class WitherSystem;
class MobActionSystem;
class VaultSystem;
class StructureBlockSystem;
class ExplosionSystem;
class BlockInteractionHandler;
class ItemUseTimers;
class PlayerLifecycle;
class UiStateSync;
class VillagerTradeController;

class ClientSession {
public:
    /// parity: vanilla's own fifteen seconds between keep-alives.
    static constexpr std::int64_t kKeepAliveIntervalSeconds = 15;

    static constexpr std::int32_t kFirstBlockContainerId = 1;
    static constexpr std::int32_t kMaxContainerId = 100;

    static constexpr float kInitialChunksPerTick = 4.0F;

    struct PluginHooks {
        std::function<std::optional<std::string>(const std::string& name, const std::string& uuid,
                                                 const std::string& address)>
            loginRefused;
        /// Every packet on this connection goes through it (all states, both ways) while somebody listens.
        server::plugins::PluginPacketBus* packets = nullptr;
        std::function<bool(const std::string& channel)> listensOn;
        std::function<void(const std::string& uuid, const std::string& channel, std::span<const std::uint8_t> payload)>
            channelMessage;

        using Surfaces = ui::PluginSurfaces;

        Surfaces surfaces;
        std::function<std::vector<NpcView>()> npcs;
        std::function<bool(std::int32_t entityId, const std::string& playerUuid)> npcClicked;
        std::function<std::optional<std::array<double, 3>>(std::int32_t entityId)> npcAt;
        std::function<bool(const player::PlayerSession& player, const std::string& item, std::int32_t count,
                           std::int32_t entityId)>
            pickupAllowed;
        std::function<bool(const player::PlayerSession& player, double fromX, double fromY, double fromZ, double toX,
                           double toY, double toZ)>
            moveAllowed;

        using ChatRouting = chat::ChatRouting;

        std::function<bool(const player::PlayerSession& player, std::string& message, ChatRouting& routing)>
            chatAllowed;
        /// A plugin's chat line with {player} and {message} still in it, sent unsigned.
        std::function<std::optional<std::string>(const player::PlayerSession& player)> chatFormat;
        std::function<bool(const player::PlayerSession& player, std::string& command)> commandAllowed;
        std::function<bool(const player::PlayerSession& player)> swapHandsAllowed;
        std::function<bool(std::string& message)> broadcastAllowed;

        std::function<Announcement(const player::PlayerSession& player)> joined;
        std::function<void(const player::PlayerSession& player, bool sprinting)> sprintChanged;
        std::function<void(const player::PlayerSession& player, bool sneaking)> sneakChanged;
        std::function<void(const player::PlayerSession& player, std::int32_t slot, std::int32_t fromSlot)>
            heldSlotChanged;
    };

    struct Options {
        std::function<wire::protocol::status::ServerStatusPayload(std::int32_t protocolVersion, const std::string& host,
                                                                  const std::optional<std::string>& address)>
            statusProvider;
        std::int32_t compressionThreshold = 256;
        config::ServerTuning tuning;
        std::function<std::int32_t()> idleTimeoutMinutes;
        std::function<std::int32_t()> maxPlayers;
        std::optional<net::proxyProtocol::Origin> origin;
        /// Set when a holder owns the client's socket; `resume` is what the previous process left about it.
        bool held = false;
        std::vector<std::uint8_t> resume;
        net::ConnectionGate* gate = nullptr;
        std::shared_ptr<const config::LimitsConfig> limits;
        std::shared_ptr<const config::MessagesConfig> messages;
        wire::auth::SessionService* onlineMode = nullptr;
        SkinResolver* skins = nullptr;
        /// Takes a Bedrock player a proxy carries; null when this server does not serve Bedrock.
        std::function<std::shared_ptr<bedrock::Carried>(const bedrock::Identity&, std::unique_ptr<bedrock::Channel>)>
            carryBedrock;
        wire::auth::forwarding::ProxyForwarding forwarding{};
        player::PlayerRegistry* playerRegistry = nullptr;
        std::map<std::string, world::LoadedWorld*, std::less<>> worlds;
        std::function<std::map<std::string, std::shared_ptr<world::LoadedWorld>>()> worldsNow;
        world::LoadedWorld* defaultWorld = nullptr;
        command::CommandDispatcher* commands = nullptr;
        wire::protocol::play::Gamemode defaultGamemode = wire::protocol::play::Gamemode::Survival;
        std::string difficulty = "easy";
        storage::PlayerStore* playerStore = nullptr;
        bool rememberIp = false;
        /// parity: `WorldDataConfiguration.enabledFeatures`.
        std::function<std::vector<std::string>()> enabledFeatures;
        /// parity: `DedicatedServer.createServerLinks`; empty when unset or not http(s).
        std::string bugReportLink;
        /// The links clients list in their pause menu, when something other than `bugReportLink` decides them.
        std::function<std::vector<server::plugins::PluginServerLink>()> serverLinks;

        struct ResourcePack {
            wire::common::Uuid id;
            std::string url;
            std::string hash;
            bool required = false;
            std::optional<wire::text::Component> prompt;
        };

        /// What a joining client is offered, lowest priority first, given its protocol and the address it typed.
        std::function<std::vector<ResourcePack>(std::int32_t protocol, const std::string& address, std::uint16_t port)>
            resourcePacks;
        /// One pack of the folder by file name, for a plugin to send.
        std::function<std::optional<ResourcePack>(std::int32_t protocol, const std::string& address, std::uint16_t port,
                                                  const std::string& name)>
            hostedResourcePack;
        std::function<std::shared_ptr<const config::UiConfigs>()> ui;
        const wire::common::placeholder::PlaceholderRegistry* placeholders = nullptr;
        world::RealLootTables* lootTables = nullptr;
        world::RealRecipes* recipes = nullptr;
        world::RealVillagerTrades* villagerTrades = nullptr;
        world::RealBlockTransformers* blockTransformers = nullptr;
        world::jukeboxes::SongOutputs* jukeboxes = nullptr;
        std::function<bool()> whitelistEnforced;
        /// parity: `MinecraftServer.findRespawnDimension`, where a player without a spawn point comes back.
        std::function<world::LoadedWorld*()> respawnWorld;
        /// parity: `DedicatedServer.isUnderSpawnProtection`.
        std::function<bool(const player::PlayerSession& player, const world::LoadedWorld& world, std::int32_t x,
                           std::int32_t z)>
            spawnProtected;
        world::RealEnchantments* enchantments = nullptr;
        world::PlayerProgress* progress = nullptr;
        world::PlayerAdvancements* advancements = nullptr;
        std::function<void(const player::PlayerSession& player)> departed;
        world::AdvancementTriggers* advancementTriggers = nullptr;
        const world::realBlockTags::TagMembers* blockTags = nullptr;
        const world::realItemTags::TagMembers* itemTags = nullptr;
        const world::realEnchantmentTags::TagMembers* enchantmentTags = nullptr;
        const world::realDamageTypeTags::TagMembers* damageTypeTags = nullptr;
        const world::realFluidTags::TagMembers* fluidTags = nullptr;
        const world::realTimelineTags::TagMembers* timelineTags = nullptr;
        const world::realEntityTypeTags::TagMembers* entityTypeTags = nullptr;
        const world::realBannerPatterns::TagOrder* bannerPatterns = nullptr;
        world::RealDialogs* dialogs = nullptr;
        world::RealTimelines* timelines = nullptr;
        const wire::multiversion::SubstitutionLabels* substitutionLabels = nullptr;
        const wire::auth::SessionKeyPair* keyPair = nullptr;
        const wire::auth::ServicesKeySet* servicesKeys = nullptr;
        /// parity: 1.19.2 `enforce-secure-profile` at login, which holds whether or not Mojang's keys were fetched.
        bool requireProfileKey = false;
        bool enforceSecureProfile = false;
        const command::commands::BossBarRegistry* bossBars = nullptr;
        wire::multiversion::ProtocolGate protocolGate{{wire::multiversion::protocolVersions::kNative},
                                                      wire::multiversion::UnknownProtocolPolicy::Warn,
                                                      wire::multiversion::UnknownProtocolPolicy::Refuse};
        std::function<std::int64_t()> nextSeed;
        std::function<float()> nextFloat;
        std::function<double()> nextDouble;
        std::function<bool()> nextBool;
        BlockChangeBroadcaster* blocks = nullptr;
        ExplosionSystem* explosions = nullptr;
        CombatSystem* combat = nullptr;
        VehicleSystem* vehicles = nullptr;
        EndFightSystem* endFight = nullptr;
        FishingSystem* fishing = nullptr;
        MapSystem* maps = nullptr;
        WitherSystem* withers = nullptr;
        FireworkSystem* fireworks = nullptr;
        MobActionSystem* mobs = nullptr;
        VaultSystem* vaults = nullptr;
        StructureBlockSystem* structureBlocks = nullptr;
        BlockTests* blockTests = nullptr;
        std::function<void(world::LoadedWorld& world, double x, double y, double z, std::int32_t amount)>
            awardExperience;
        /// parity: `new ExperienceOrb`.
        std::function<void(world::LoadedWorld& world, double x, double y, double z, std::int32_t value)> spawnOrb;
        /// parity: `SpawnEggItem.useOn` spawns through `EntityType.spawn`, which runs `finalizeSpawn`.
        std::function<bool(world::LoadedWorld& world, const wire::common::Identifier& type, double x, double y,
                           double z)>
            spawnFromEgg;
        PluginHooks plugins;
        /// Where the session tells the plugins what happens; null in a test, and then nobody hears.
        plugins::EventSink* events = nullptr;
    };

    ClientSession(wire::io::TcpConnection connection, Options options);

    ClientSession(const ClientSession&) = delete;
    ClientSession& operator=(const ClientSession&) = delete;
    ClientSession(ClientSession&&) = delete;
    ClientSession& operator=(ClientSession&&) = delete;
    ~ClientSession();

    /// The whole session lives on this thread.
    void run();

    [[nodiscard]] const wire::common::Logger& logger() const noexcept { return logger_; }

    [[nodiscard]] const Options& options() const noexcept { return options_; }

    [[nodiscard]] wire::protocol::ProtocolState state() const noexcept { return state_; }

    [[nodiscard]] player::PlayerSession* playerSession() const noexcept { return playerSession_.get(); }

    [[nodiscard]] std::unique_ptr<player::PlayerSession> takePlayerSession() noexcept {
        return std::move(playerSession_);
    }

    [[nodiscard]] world::LoadedWorld* currentWorld() const noexcept { return currentWorld_; }

    [[nodiscard]] world::WorldState& world() const;

    [[nodiscard]] world::ChunkGenerationQueue& generationQueue() const;

    [[nodiscard]] std::string worldName() const;

    [[nodiscard]] std::optional<std::string> remoteAddress() const;

    /// The client's address as the socket or a PROXY header reports it, before any forwarding mode is applied.
    [[nodiscard]] const std::string& peerAddress() const;
    [[nodiscard]] std::uint16_t peerPort() const;

    [[nodiscard]] std::optional<std::string> rememberAddress() const;

    [[nodiscard]] ui::PlayerUi& playerUi() noexcept { return playerUi_; }

    void sendPlayPacket(std::int32_t id, const std::function<void(wire::io::ByteBuffer&)>& writeBody);

    void sendShared(const net::SharedPacket& packet);

    void sendCompressed(std::int32_t id, const std::function<void(wire::io::ByteBuffer&)>& writeBody);

    /// Same bytes on the wire as `sendCompressed`, but a plain connection reuses the frame another one already got.
    void sendDeduplicated(std::int32_t id, const std::function<void(wire::io::ByteBuffer&)>& writeBody);

    /// parity: `CraftInventoryView.sendInventoryTitleChange`, the open screen again under a new title.
    bool retitleScreen(const wire::text::Component& title);

    /// Sends a clientbound packet (id and body) past the plugin listeners unless `intercept`; any thread.
    bool sendRaw(std::int32_t id, std::span<const std::uint8_t> body, bool intercept);

    /// Handles a serverbound packet as if the client had sent it.
    bool receiveRaw(std::int32_t id, std::span<const std::uint8_t> body, bool intercept);

    [[nodiscard]] std::uint64_t connectionId() const noexcept { return connectionId_; }

    [[nodiscard]] std::shared_ptr<server::plugins::PacketEndpoint> endpoint() const;

    void disconnect(const wire::text::Component& reason);

    /// Runs `work` on the owner and waits for it, up to `timeout`; false when it had not finished by then.
    [[nodiscard]] bool onOwnerWait(std::function<void()> work, std::chrono::milliseconds timeout);

    [[nodiscard]] ContainerMenuController& menus() noexcept { return *menus_; }

    [[nodiscard]] BlockInteractionHandler& blockInteraction() noexcept { return *blockInteraction_; }

    [[nodiscard]] ChunkStreamer& chunkStreamer() noexcept { return *chunkStreamer_; }

    [[nodiscard]] CombatHandler& combat() noexcept { return *combat_; }

    [[nodiscard]] EntityVisibilityTracker& entityTracker() noexcept { return *entityTracker_; }

    [[nodiscard]] ItemUseTimers& itemUseTimers() noexcept { return *itemUseTimers_; }

    [[nodiscard]] PlayerLifecycle& lifecycle() noexcept { return *lifecycle_; }

    [[nodiscard]] UiStateSync& uiState() noexcept { return *uiState_; }

    [[nodiscard]] VillagerTradeController& trades() noexcept { return *trades_; }

    [[nodiscard]] std::vector<player::PlayerSession*> playersInSameWorld() const;

    [[nodiscard]] wire::protocol::play::SpawnInfo spawnInfo(wire::protocol::play::Gamemode gamemode) const;

    void updatePosition(double x, double y, double z, float yaw, float pitch, bool onGround);

    /// parity: `ServerGamePacketListenerImpl.teleport`.
    void sendPlayerPosition(double x, double y, double z, float yaw, float pitch);

    /// parity: 26.3 `ServerPlayer.sendPostEffects`, the whole list, on join and on respawn.
    void sendPostEffects();

    /// parity: 26.3 `handleAcceptTeleportPacket`.
    void acceptTeleport(const wire::protocol::play::AcceptTeleportationPacket& accept);

    /// parity: `updateAwaitingTeleport`.
    [[nodiscard]] bool updateAwaitingTeleport();

    /// Not vanilla: Paper's `prevent-moving-into-unloaded-chunks`; the height to take, the current one while the
    /// client would drop through a chunk it has not been sent.
    [[nodiscard]] double heldHeight(double x, double y, double z);

    /// parity: `ServerPlayer.tick`'s own pickup pass.
    void tryPickupNearbyItems();

    void hurt(float amount, std::string_view deathMessageId, const wire::common::Identifier& damageType,
              const std::optional<entity::DamageSource>& source = std::nullopt);

    void heal(float amount, std::string_view cause);

    void killPlayer(std::string_view deathMessageId);

    void wakeUp();

    void sendPluginNotice(const std::string& message);

    void sendActionBar(const wire::text::Component& message);

    /// parity: `ServerGamePacketListenerImpl`'s `SWAP_ITEM_WITH_OFFHAND`: the F key.
    void swapWithOffhand();

    void broadcastToEveryone(const wire::text::Component& message);

    /// parity: `Player.canReach`.
    [[nodiscard]] bool withinAttackReach(const player::PlayerSession& session,
                                         const entity::ServerEntity& target) const;

    [[nodiscard]] const wire::text::LangTable& consoleLang() const;

    void resendChunk(std::int32_t chunkX, std::int32_t chunkZ);

    void sendBiomes(const std::vector<std::pair<std::int32_t, std::int32_t>>& chunks);

    /// parity: `Entity.stopRiding`: off the cart, standing where it left them.
    void dismount(player::PlayerSession& session);

    void sendPluginText(const wire::text::Component& text, bool actionBar);

    /// parity: `LivingEntity.addEffect`, for what a mob puts on somebody rather than a drink.
    void addEffect(const wire::common::Identifier& effect, std::int32_t durationTicks, std::int32_t amplifier);

    void syncHeldAttributes();

    void syncExperience();

    void sendStats();

    void sendTime(world::LoadedWorld& world);

    void sendWeather(const world::WorldWeather& weather);

    void sendCommandTree();

    void broadcastSound(std::string_view sound, double x, double y, double z, wire::protocol::play::SoundSource source,
                        float volume = 1.0F, float pitch = 1.0F);

    void sendInventory();
    void sendInventoryAll();
    void sendInventorySlot(std::int32_t slot);
    void syncHealth();

    void spawnDroppedItem(const wire::common::Identifier& item, std::int32_t count, double x, double y, double z,
                          double velocityX = 0.0, double velocityY = 0.0, double velocityZ = 0.0);

    /// parity: `Consumable.onConsume`, which is what makes a golden apple worth eating.
    void applyConsumeEffects(player::PlayerSession& session,
                             const std::vector<server::registry::ConsumeEffect>& effects);

    void setGamemode(wire::protocol::play::Gamemode mode, std::string_view cause = "unknown");

    bool switchWorld(world::LoadedWorld& target, double x, double y, double z);

    void teleportTo(double x, double y, double z, float yaw, float pitch, std::string_view cause = "command");

    [[nodiscard]] std::optional<storage::StoredPlayer> storedSnapshot() const;

    std::unique_ptr<player::PlayerSession> playerSession_;
    world::LoadedWorld* currentWorld_ = nullptr;

    std::int32_t lastSyncedLevel = -1;

    std::int64_t uiTick = 0;
    std::int64_t firstSeenEpochSeconds = 0;
    std::int64_t playTimeTicks = 0;
    double lastStepSquared = 0.0;
    bool addressRecorded = false;

    void handOverToRegionOf(world::LoadedWorld& world);

private:
    std::int32_t lastScreenId_ = 0;
    std::int32_t lastScreenType_ = -1;

    void writeDeferredDirect();
    void writeToSocket(const wire::io::ByteBuffer& frame);
    void writeBytesToSocket(std::span<const std::uint8_t> bytes);

    void sendUncompressed(std::int32_t id, const std::function<void(wire::io::ByteBuffer&)>& writeBody);

    void sendTranslated(const wire::multiversion::ProtocolChain& chain, std::int32_t id,
                        std::span<const std::uint8_t> body);

    void startOutboundLoop();

    void drainFrames();

    void handleFrame(wire::io::ByteBuffer& body);

    /// One packet of the client as it speaks it, once any envelope around it is gone.
    void handleOriginalPacket(wire::io::ByteBuffer& body);

    /// A frame of the session envelope: the Open that starts it, or a packet of the client carried inside.
    void handleEnvelopeFrame(wire::io::ByteBuffer& body);

    /// Takes on the protocol the proxy says the client speaks, as if that client had connected here itself.
    void activateEnvelope(const wire::protocol::sessionEnvelope::Open& open);
    void closeAfterGoodbye();
    class BedrockChannel;

    void sendEnvelopeControl(std::span<const std::uint8_t> control);

    /// Frames one packet for the wire: inside a data frame once the envelope is active.
    void frameOutgoing(std::span<const std::uint8_t> whole);

    void appendFrame(wire::io::ByteBuffer& frame, std::span<const std::uint8_t> packetIdAndData);

    void dispatchOutgoing(std::int32_t id, std::span<const std::uint8_t> whole, bool intercept);
    [[nodiscard]] bool tapListens(bool serverbound, std::int32_t id) const noexcept;
    /// False when a listener cancelled the packet; `replacement` is set when one rewrote the body.
    [[nodiscard]] bool tap(bool serverbound, std::int32_t id, std::span<const std::uint8_t> body,
                           std::optional<std::vector<std::uint8_t>>& replacement);
    class Endpoint;
    void attachEndpoint();
    void detachEndpoint();
    void announceClosed();

    void handleFrameBody(std::int32_t packetId, wire::io::ByteBuffer& body);

    void handleHandshake(std::int32_t packetId, wire::io::ByteBuffer& body);

    void handleStatus(std::int32_t packetId, wire::io::ByteBuffer& body);

    void handleLogin(std::int32_t packetId, wire::io::ByteBuffer& body);

    void handleConfiguration(std::int32_t packetId, wire::io::ByteBuffer& body);

    void handlePlay(std::int32_t packetId, wire::io::ByteBuffer& body);

    void answerForm(const wire::protocol::play::ServerboundCustomClickActionPacket& packet);

    [[nodiscard]] bool evictDuplicateLogin(player::PlayerRegistry& registry);
    void enterPlay();

    void flushOutbox();

    void writeFrame(std::span<const std::uint8_t> frame);
    void writeFrames(const std::deque<net::SessionOutbox::Entry>& entries);

    void handleCustomPayload(wire::io::ByteBuffer& body);

    void onOwner(std::function<void()> work);

    void fetchSkinInBackground();

    bool handleChatPacket(std::int32_t packetId, wire::io::ByteBuffer& body);

    /// parity: `tryHandleChat`.
    [[nodiscard]] bool tryHandleChat(const std::string& message, bool isCommand);

    void broadcastChat(const chat::PlayerChatMessage& message);

    void runCommand(const std::string& command, const chat::SignedArguments* signedArguments = nullptr);

    void runSignedCommand(const wire::protocol::play::SignedChatCommandPacket& packet,
                          const std::vector<chat::MessageSignature>& lastSeen);

    /// parity: `sendPlayerChatMessage` and `sendDisguisedChatMessage`.
    void deliverChat(const chat::PlayerChatMessage& message, const chat::BoundChatType& chatType);

    /// parity: `detectRateSpam`, which spares operators.
    void detectSpam(chat::ChatThrottle& throttle);
    void detectCommandSpam(const std::string& command);

    void kickIfIdle();

    [[nodiscard]] bool noBlocksAround(const player::PlayerSession& session);
    void noteFloating(double dy);
    void kickIfFloating();

    [[nodiscard]] wire::text::Component messageFor(std::string_view key, wire::text::Component vanilla,
                                                   std::string_view reason = {}) const;

    [[nodiscard]] bool translatedClient() const;

    void sendSuggestions(const wire::protocol::play::CommandSuggestionRequestPacket& request);

    /// parity: `ClientboundUpdateRecipesPacket`, of which this sends the stonecutter half.
    void sendStonecutterRecipes();

    void seenAdvancements(wire::io::ByteBuffer& body);

    void sendServerLinks(const std::vector<server::plugins::PluginServerLink>& links);

    [[nodiscard]] player::PlayerConnection playerConnection();

    void handleLoginStart(wire::io::ByteBuffer& body);

    void handleKey(wire::io::ByteBuffer& body);
    void handleExchangeReply(wire::io::ByteBuffer& body);
    void handleOptionsApplied();
    /// 26.4 and later exchange X25519 keys and switch compression on at the acknowledgement.
    [[nodiscard]] bool modernLogin() const;

    void handleForwardingAnswer(wire::io::ByteBuffer& body);

    void startForwardedLogin(const wire::protocol::login::LoginStartPacket& loginStart);

    void finishLogin(wire::common::Uuid id, const std::string& name,
                     const std::vector<wire::auth::SessionProfileProperty>& properties);

    [[nodiscard]] std::optional<wire::text::Component> loginRefusal(wire::common::Uuid id, const std::string& name);

    [[nodiscard]] bool pluginRefusesLogin(const std::string& name, const std::string& profileId);

    void disconnectFromLogin(const std::string& miniMessage);

    void captureLoginSignatures(std::int32_t packetId, std::span<const std::uint8_t> body);

    /// parity: 1.19.2 `ServerLoginPacketListenerImpl.validatePublicKey`; false once the client is refused.
    [[nodiscard]] bool acceptProfileKey();

    [[nodiscard]] bool challengeAnswered(const wire::protocol::login::KeyPacket& reply);
    void refuseLogin(const wire::text::Component& reason);
    [[nodiscard]] bool validUsername(const std::string& name) const;
    [[nodiscard]] std::optional<wire::text::Component> serverFullRefusal(wire::common::Uuid id);

    void refuseVersion(const std::string& name, const wire::multiversion::ProtocolVerdict::Refused& refusal);

    void enterConfiguration();

    [[nodiscard]] bool holdable() const;
    [[nodiscard]] std::vector<std::uint8_t> resumeBlob() const;
    /// Tells the holder how to carry this client to the next process.
    void publishHold();
    void releaseHold();
    void resumeHeld();
    [[nodiscard]] bool useCiphers(std::span<const std::uint8_t> inboundKey, std::span<const std::uint8_t> inboundIv,
                                  std::span<const std::uint8_t> outboundKey, std::span<const std::uint8_t> outboundIv);

public:
    /// parity: `ServerGamePacketListenerImpl.switchToConfig`; false for a client that has no configuration phase.
    bool reenterConfiguration();

    void sendKeepAliveIfDue();

private:
    void sendRegistriesThenFinish();

    void finishConfiguration();

    [[nodiscard]] std::vector<Options::ResourcePack> offeredPacks();
    /// For the versions that get their packs once in the world, having had no chance to before.
    void offerPacksInPlay();
    void handleResourcePackResponse(const wire::protocol::configuration::ResourcePackResponsePacket& response,
                                    bool configuring);

    wire::io::TcpConnection connection_;
    Options options_;
    wire::common::Logger logger_{"Session"};
    net::SessionOutbox outbox_;
    std::thread::id ownThread_;
    std::vector<net::SessionOutbox::Frame> deferred_;
    std::int64_t deferredBytes_ = 0;
    bool deferredOverflowed_ = false;
    net::ProxyLogin proxy_;
    std::mutex sendMutex_;
    std::uint64_t connectionId_ = 0;
    std::shared_ptr<Endpoint> endpoint_;
    wire::io::ByteBuffer incoming_;
    wire::protocol::ProtocolState state_ = wire::protocol::ProtocolState::Handshake;
    std::optional<wire::protocol::handshake::HandshakePacket> handshake_;
    wire::multiversion::ProtocolVerdict verdict_{wire::multiversion::ProtocolVerdict::Native{}};
    std::unique_ptr<wire::multiversion::java::JavaChain> translation_;
    /// The links keep per-connection scratch and counters, and the tick, read and outbound threads all send.
    std::recursive_mutex translationMutex_;
    /// Present from the login the proxy selected the envelope for: the next frame it sends is the Open.
    std::optional<wire::protocol::sessionEnvelope::EnvelopeEndpoint> envelope_;
    std::shared_ptr<bedrock::Carried> carried_;
    std::optional<wire::auth::Cfb8Cipher> decryptCipher_;
    std::optional<wire::auth::Cfb8Cipher> encryptCipher_;
    bool compressionEnabled_ = false;
    ui::PlayerUi playerUi_;

    std::mutex formsLock_;
    std::map<std::int32_t, std::shared_ptr<const world::dialogs::Dialog>> forms_;
    std::int32_t nextFormId_ = 1;
    std::unique_ptr<ContainerMenuController> menus_;
    std::unique_ptr<BlockInteractionHandler> blockInteraction_;
    std::unique_ptr<ChunkStreamer> chunkStreamer_;
    std::unique_ptr<CombatHandler> combat_;
    std::unique_ptr<EntityVisibilityTracker> entityTracker_;
    std::unique_ptr<ItemUseTimers> itemUseTimers_;
    std::unique_ptr<PlayerLifecycle> lifecycle_;
    std::unique_ptr<UiStateSync> uiState_;
    std::unique_ptr<VillagerTradeController> trades_;

    std::chrono::steady_clock::time_point lastKeepAlive_ = std::chrono::steady_clock::now();
    std::int64_t keepAliveToken_ = 0;
    player::ClientOptions pendingOptions_;
    std::string pendingBrand_;
    std::atomic<bool> streaming_{false};
    std::atomic<bool> switchingToConfiguration_{false};
    std::atomic<bool> tickTaskPending_{false};
    std::atomic<bool> closeWhenDrained_{false};
    std::jthread outbound_;

    struct OwnerWork {
        std::atomic<bool> alive{true};
        std::atomic<std::int32_t> running{0};
    };

    std::shared_ptr<OwnerWork> ownerWork_{std::make_shared<OwnerWork>()};

    std::int32_t lastPacketId_ = -1;

    mutable std::mutex regionOwnerMutex_;
    std::shared_ptr<sched::Owner> regionOwner_;

    std::optional<std::string> pendingUsername_;
    /// A name whose skin is asked of Mojang once its player is in, so the login never waits for it.
    std::optional<std::string> skinToFetch_;
    std::jthread skinLookup_;
    std::vector<std::uint8_t> challenge_;
    /// Read before translation, which has no place for them: only 1.19 to 1.19.2 send either.
    std::optional<wire::multiversion::loginShapes::ClientLoginStart> signedStart_;
    std::optional<wire::multiversion::loginShapes::ChallengeSignature> challengeSignature_;
    std::optional<wire::auth::KeyExchange> exchange_;
    std::int64_t exchangeSalt_ = 0;
    std::optional<wire::auth::ExchangeResult> exchanged_;
    std::optional<wire::auth::SessionProfile> verified_;
    bool compressOnAcknowledge_ = false;
    /// Carried over from the previous process, so nobody is told they joined again.
    bool resumed_ = false;
    std::optional<wire::auth::SessionProfile> pendingProfile_;
    std::int8_t pendingSkinParts_ = static_cast<std::int8_t>(0x7F);
    std::int32_t pendingMainHand_ = 1;
    std::int32_t pendingChatVisibility_ = 0;
    /// parity: `ClientInformation.viewDistance`, kept until the chunk view exists to take it.
    std::int32_t pendingViewDistance_ = 2;
    /// Offered and not yet answered for good, then those whose refusal ends the connection.
    std::vector<wire::common::Uuid> pendingPacks_;
    std::vector<wire::common::Uuid> requiredPacks_;
    bool awaitingResourcePack_ = false;
    std::unique_ptr<chat::SecureChat> secureChat_;
    net::PacketLimiter packetLimiter_;
    bool clientFloating_ = false;
    std::int32_t floatingTicks_ = 0;
    chat::ChatThrottle chatSpam_;
    chat::ChatThrottle commandSpam_;
    std::optional<wire::auth::forwarding::ForwardingResult> forwardedHandshake_;
    /// Sent from the tick thread, accepted on the network one.
    std::mutex teleportMutex_;
    std::int32_t awaitingTeleport_ = 0;
    std::optional<std::array<double, 3>> awaitingPosition_;
    std::int64_t awaitingTeleportTime_ = 0;
};

} // namespace basalt::server::runtime
