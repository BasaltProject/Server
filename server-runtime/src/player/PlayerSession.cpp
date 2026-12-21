#include <basalt/server/runtime/player/PlayerSession.hpp>

#include <algorithm>
#include <cstdint>
#include <utility>

namespace basalt::server::runtime::player {

PlayerSession::PlayerSession(wire::common::Uuid uuid, std::string name, std::int32_t entityId,
                             PlayerConnection connection, wire::protocol::play::Gamemode gamemode)
    : gamemode(gamemode), inventory(connection.enchantmentIds), uuid_(uuid), name_(std::move(name)),
      entityId_(entityId), connection_(std::move(connection)) {}

void PlayerSession::setMaxHealth(float value) {
    maxHealth_ = std::max(value, 1.0F);
    if (health_ > maxHealth_) {
        health_ = maxHealth_;
    }
}

float PlayerSession::luck() const {
    // parity: `Attributes.LUCK`, base 0 and clamped to 1024 either way.
    constexpr double kLuckLimit = 1024.0;
    const auto base = attributeBases.find("minecraft:luck");
    double value = base == attributeBases.end() ? 0.0 : base->second;
    for (const auto& [id, effect] : effects) {
        if (id.namespaceName() == "minecraft" && (id.path() == "luck" || id.path() == "unluck")) {
            value += (id.path() == "luck" ? 1.0 : -1.0) * static_cast<double>(effect.amplifier + 1);
        }
    }
    return static_cast<float>(std::clamp(value, -kLuckLimit, kLuckLimit));
}

bool PlayerSession::mayFly() const noexcept {
    return extras.allowFlight.value_or(gamemode == wire::protocol::play::Gamemode::Creative ||
                                       gamemode == wire::protocol::play::Gamemode::Spectator);
}

bool PlayerSession::invulnerable() const noexcept {
    return gamemode == wire::protocol::play::Gamemode::Creative ||
           gamemode == wire::protocol::play::Gamemode::Spectator;
}

bool PlayerSession::instabuild() const noexcept { return gamemode == wire::protocol::play::Gamemode::Creative; }

void PlayerSession::sendSystemMessage(const wire::text::Component& message) const {
    if (chatVisibility.load() != ChatVisibility::Hidden && connection_.sendSystemMessage) {
        connection_.sendSystemMessage(message);
    }
}

void PlayerSession::sendChatMessage(const chat::PlayerChatMessage& message, const chat::BoundChatType& chatType) const {
    if (chatVisibility.load() != ChatVisibility::Full) {
        return;
    }
    if (connection_.sendChatMessage) {
        connection_.sendChatMessage(message, chatType);
    } else if (connection_.sendSystemMessage) {
        connection_.sendSystemMessage(chatType.decorate(message.decoratedContent()));
    }
}

std::optional<wire::protocol::play::RemoteChatSessionData> PlayerSession::chatSession() const {
    const std::scoped_lock lock{chatSessionMutex_};
    return chatSession_;
}

void PlayerSession::setChatSession(std::optional<wire::protocol::play::RemoteChatSessionData> session) {
    const std::scoped_lock lock{chatSessionMutex_};
    chatSession_ = std::move(session);
}

void PlayerSession::grantPermission(const std::string_view source, const std::string_view node,
                                    const std::optional<bool> granted) {
    const std::scoped_lock lock{permissionMutex_};
    auto& held = permissionGrants_[std::string{source}];
    if (granted.has_value()) {
        held.insert_or_assign(std::string{node}, *granted);
    } else {
        held.erase(std::string{node});
    }
}

bool PlayerSession::replacePermissionGrants(const std::string_view source,
                                            std::map<std::string, bool, std::less<>> next) {
    const std::scoped_lock lock{permissionMutex_};
    auto& held = permissionGrants_[std::string{source}];
    if (held == next) {
        return false;
    }
    held = std::move(next);
    return true;
}

std::optional<bool> PlayerSession::permissionGrant(const std::string_view node) const {
    const std::scoped_lock lock{permissionMutex_};
    std::optional<bool> exact;
    std::optional<bool> wildcard;
    std::size_t bestLength = 0;
    for (const auto& [source, grants] : permissionGrants_) {
        for (const auto& [pattern, granted] : grants) {
            if (pattern == node) {
                exact = exact.value_or(true) && granted;
                continue;
            }
            if (!pattern.ends_with('*')) {
                continue;
            }
            const std::string_view prefix = std::string_view{pattern}.substr(0, pattern.size() - 1);
            if ((!prefix.empty() && prefix.back() != '.') || !node.starts_with(prefix)) {
                continue;
            }
            if (!wildcard.has_value() || prefix.size() > bestLength) {
                wildcard = granted;
                bestLength = prefix.size();
            } else if (prefix.size() == bestLength) {
                wildcard = *wildcard && granted;
            }
        }
    }
    return exact.has_value() ? exact : wildcard;
}

void PlayerSession::resetForRespawn() {
    health_ = maxHealth_;
    food.reset();
    if (!keepLevelOnRespawn) {
        experience.reset();
    }
    keepLevelOnRespawn = false;
    dead = false;
    clientLoadTicks = kClientLoadTimeoutTicks;
    flying = gamemode == wire::protocol::play::Gamemode::Spectator;
    sprinting = false;
    vehicleId.reset();
    // parity: `ServerPlayer.restoreFrom` on a respawn, which starts them breathing and unlit.
    airSupply = world::fluids::kMaxAir;
    fireTicks = 0;
    effects.clear();
    swimming = false;
    pose = wire::protocol::play::Pose::Standing;
    arrowCount = 0;
    removeArrowTime = 0;
    stingerCount = 0;
    removeStingerTime = 0;
    combatRecords.clear();
    inCombat = false;
}

} // namespace basalt::server::runtime::player
