#include <basalt/server/runtime/ClientSession.hpp>
#include <basalt/wire/holder/Link.hpp>
#include <basalt/wire/protocol/ProtocolBuffer.hpp>
#include <basalt/wire/protocol/VarInt.hpp>
#include <basalt/wire/protocol/configuration/ConfigurationPackets.hpp>
#include <basalt/wire/text/MiniMessage.hpp>

#include <algorithm>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace basalt::server::runtime {
namespace {

namespace holder = wire::holder;
namespace mv = wire::multiversion;

// Bumped whenever the layout changes: a build that cannot read what an older one left lets the client go.
constexpr std::uint8_t kResumeLayout = 2;
constexpr std::int32_t kStartConfigurationPlayId = 121;
constexpr std::int32_t kConfigurationAcknowledgedPlayId = 16;
constexpr std::int64_t kHolderKeepAliveToken = 0x484F'4C44'4552;
constexpr std::int32_t kMaxText = 32767;
constexpr std::int32_t kMaxProperties = 16;

} // namespace

bool ClientSession::holdable() const {
    return options_.held && handshake_.has_value() && handshake_->protocolVersion >= mv::protocolVersions::kV1_20_2 &&
           mv::protocolVersions::isNativeShape(handshake_->protocolVersion) && translation_ == nullptr &&
           !envelope_.has_value() && carried_ == nullptr && pendingProfile_.has_value() &&
           // Compressed to the last byte, an acknowledgement could not be matched as it is.
           options_.compressionThreshold != 0;
}

std::vector<std::uint8_t> ClientSession::resumeBlob() const {
    wire::io::ByteBuffer out;
    out.writeByte(kResumeLayout);
    wire::protocol::varInt::write(out, handshake_->protocolVersion);
    wire::protocol::writeString(out, handshake_->hostName);
    wire::protocol::varInt::write(out, handshake_->port);
    wire::protocol::varInt::write(out, compressionEnabled_ ? options_.compressionThreshold : -1);
    wire::protocol::writeUuid(out, pendingProfile_->id);
    wire::protocol::writeString(out, pendingProfile_->name);
    wire::protocol::varInt::write(out, static_cast<std::int32_t>(pendingProfile_->properties.size()));
    for (const wire::auth::SessionProfileProperty& property : pendingProfile_->properties) {
        wire::protocol::writeString(out, property.name);
        wire::protocol::writeString(out, property.value);
        wire::protocol::writeBoolean(out, property.signature.has_value());
        wire::protocol::writeString(out, property.signature.value_or(""));
    }
    wire::protocol::writeString(out, peerAddress());
    wire::protocol::varInt::write(out, peerPort());
    wire::protocol::writeBoolean(out, proxy_.login().has_value());
    if (proxy_.login().has_value()) {
        wire::protocol::writeString(out, proxy_.login()->address);
        wire::protocol::varInt::write(out, static_cast<std::int32_t>(proxy_.login()->capabilities));
    }
    wire::protocol::writeString(out, pendingBrand_);
    wire::protocol::writeString(out, pendingOptions_.locale);
    wire::protocol::varInt::write(out, pendingViewDistance_);
    wire::protocol::varInt::write(out, pendingMainHand_);
    wire::protocol::varInt::write(out, pendingChatVisibility_);
    wire::protocol::varInt::write(out, pendingOptions_.particleStatus);
    out.writeByte(static_cast<std::uint8_t>(pendingSkinParts_));
    wire::protocol::writeBoolean(out, pendingOptions_.chatColors);
    wire::protocol::writeBoolean(out, pendingOptions_.textFiltering);
    wire::protocol::writeBoolean(out, pendingOptions_.serverListings);
    const std::span<const std::uint8_t> bytes = out.readable();
    return {bytes.begin(), bytes.end()};
}

void ClientSession::publishHold() {
    if (!holdable()) {
        return;
    }
    const auto framed = [this](std::int32_t id, const auto& writeBody) {
        wire::io::ByteBuffer body;
        wire::protocol::varInt::write(body, id);
        writeBody(body);
        wire::io::ByteBuffer frame;
        appendFrame(frame, body.readable());
        const std::span<const std::uint8_t> bytes = frame.readable();
        return std::vector<std::uint8_t>(bytes.begin(), bytes.end());
    };
    const auto empty = [](wire::io::ByteBuffer&) {};
    const auto token = [](wire::io::ByteBuffer& buffer) {
        wire::protocol::configuration::KeepAlivePacket{.keepAliveId = kHolderKeepAliveToken}.write(buffer);
    };
    const holder::Hold hold{.reconfigure = framed(kStartConfigurationPlayId, empty),
                            .acknowledged = framed(kConfigurationAcknowledgedPlayId, empty),
                            .keepAlive = framed(wire::protocol::configuration::KeepAlivePacket::kId, token),
                            .keepAliveReply = framed(wire::protocol::configuration::KeepAlivePacket::kId, token),
                            .resume = resumeBlob()};
    const std::vector<std::uint8_t> message = holder::encodeHold(hold);
    writeBytesToSocket(message);
}

void ClientSession::releaseHold() {
    if (options_.held) {
        writeBytesToSocket(holder::encodeRelease());
    }
}

bool ClientSession::useCiphers(std::span<const std::uint8_t> inboundKey, std::span<const std::uint8_t> inboundIv,
                               std::span<const std::uint8_t> outboundKey, std::span<const std::uint8_t> outboundIv) {
    if (!options_.held) {
        decryptCipher_ = wire::auth::Cfb8Cipher::create(inboundKey, inboundIv);
        encryptCipher_ = wire::auth::Cfb8Cipher::create(outboundKey, outboundIv);
        return decryptCipher_.has_value() && encryptCipher_.has_value();
    }
    // The holder ciphers for the client, so that the stream outlives this process.
    holder::Keys keys;
    if (inboundKey.size() != keys.inboundKey.size() || inboundIv.size() != keys.inboundIv.size() ||
        outboundKey.size() != keys.outboundKey.size() || outboundIv.size() != keys.outboundIv.size()) {
        return false;
    }
    std::ranges::copy(inboundKey, keys.inboundKey.begin());
    std::ranges::copy(inboundIv, keys.inboundIv.begin());
    std::ranges::copy(outboundKey, keys.outboundKey.begin());
    std::ranges::copy(outboundIv, keys.outboundIv.begin());
    writeBytesToSocket(holder::encodeKeys(keys));
    return true;
}

void ClientSession::resumeHeld() {
    wire::io::ByteBuffer in;
    in.writeBytes(options_.resume);
    if (in.readByte() != kResumeLayout) {
        connection_.close();
        return;
    }
    wire::protocol::handshake::HandshakePacket handshake;
    handshake.protocolVersion = wire::protocol::varInt::read(in);
    handshake.hostName = wire::protocol::readString(in, kMaxText);
    handshake.port = static_cast<std::uint16_t>(wire::protocol::varInt::read(in));
    handshake.intent = wire::protocol::handshake::ClientIntent::Login;
    const std::int32_t threshold = wire::protocol::varInt::read(in);
    wire::auth::SessionProfile profile;
    profile.id = wire::protocol::readUuid(in);
    profile.name = wire::protocol::readString(in, kMaxText);
    const std::int32_t properties = std::clamp(wire::protocol::varInt::read(in), 0, kMaxProperties);
    for (std::int32_t index = 0; index < properties; index++) {
        wire::auth::SessionProfileProperty property;
        property.name = wire::protocol::readString(in, kMaxText);
        property.value = wire::protocol::readString(in, kMaxText);
        const bool is_signed = wire::protocol::readBoolean(in);
        std::string signature = wire::protocol::readString(in, kMaxText);
        if (is_signed) {
            property.signature = std::move(signature);
        }
        profile.properties.push_back(std::move(property));
    }
    net::proxyProtocol::Origin origin;
    origin.address = wire::protocol::readString(in, kMaxText);
    origin.port = static_cast<std::uint16_t>(wire::protocol::varInt::read(in));
    options_.origin = origin;
    if (wire::protocol::readBoolean(in)) {
        wire::auth::forwarding::ForwardedLogin forwarded;
        forwarded.address = wire::protocol::readString(in, kMaxText);
        forwarded.capabilities = static_cast<std::uint32_t>(wire::protocol::varInt::read(in));
        forwarded.host = handshake.hostName;
        forwarded.profileId = profile.id;
        forwarded.properties = profile.properties;
        proxy_.restore(std::move(forwarded));
    }
    pendingBrand_ = wire::protocol::readString(in, kMaxText);
    pendingOptions_.locale = wire::protocol::readString(in, kMaxText);
    pendingViewDistance_ = wire::protocol::varInt::read(in);
    pendingOptions_.viewDistance = pendingViewDistance_;
    pendingMainHand_ = wire::protocol::varInt::read(in);
    pendingChatVisibility_ = wire::protocol::varInt::read(in);
    pendingOptions_.particleStatus = wire::protocol::varInt::read(in);
    pendingSkinParts_ = static_cast<std::int8_t>(in.readByte());
    pendingOptions_.chatColors = wire::protocol::readBoolean(in);
    pendingOptions_.textFiltering = wire::protocol::readBoolean(in);
    pendingOptions_.serverListings = wire::protocol::readBoolean(in);
    verdict_ = options_.protocolGate.verdictFor(handshake.protocolVersion);
    if (in.failed() || std::holds_alternative<mv::ProtocolVerdict::Refused>(verdict_.value) ||
        !mv::protocolVersions::isNativeShape(handshake.protocolVersion)) {
        connection_.close();
        return;
    }
    handshake_ = std::move(handshake);
    compressionEnabled_ = threshold >= 0;
    if (compressionEnabled_) {
        options_.compressionThreshold = threshold;
    }
    pendingUsername_ = profile.name;
    pendingProfile_ = std::move(profile);
    resumed_ = true;
    state_ = wire::protocol::ProtocolState::Configuration;

    std::optional<wire::text::Component> refusal = loginRefusal(pendingProfile_->id, pendingProfile_->name);
    if (!refusal.has_value() && options_.plugins.loginRefused) {
        if (const std::optional<std::string> reason = options_.plugins.loginRefused(
                pendingProfile_->name, pendingProfile_->id.toString(), remoteAddress().value_or(""))) {
            refusal = wire::text::miniMessage::parse(reason->empty() ? "<red>You may not join this server" : *reason);
        }
    }
    if (refusal.has_value()) {
        sendCompressed(wire::protocol::configuration::ConfigurationDisconnectPacket::kId,
                       [&refusal](wire::io::ByteBuffer& buffer) {
                           wire::protocol::configuration::ConfigurationDisconnectPacket{.reason = *refusal}.write(
                               buffer);
                       });
        connection_.close();
        return;
    }
    enterConfiguration();
}

} // namespace basalt::server::runtime
