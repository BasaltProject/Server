#include <basalt/server/runtime/ClientSession.hpp>
#include <basalt/wire/auth/SessionKeyPair.hpp>
#include <basalt/wire/auth/SignatureValidator.hpp>
#include <basalt/wire/multiversion/LoginShapes.hpp>
#include <basalt/wire/multiversion/ProtocolVersions.hpp>
#include <basalt/wire/protocol/login/LoginPackets.hpp>
#include <basalt/wire/text/Component.hpp>

#include <chrono>
#include <cstdint>
#include <optional>
#include <vector>

namespace basalt::server::runtime {

namespace login = wire::protocol::login;

void ClientSession::captureLoginSignatures(std::int32_t packetId, std::span<const std::uint8_t> body) {
    namespace shapes = wire::multiversion::loginShapes;
    if (!handshake_.has_value() || !shapes::signsChallenge(handshake_->protocolVersion)) {
        return;
    }
    wire::io::ByteBuffer copy;
    copy.writeBytes(body);
    // parity: both editions of 1.19 number the login start zero and the encryption response one.
    if (packetId == 0) {
        signedStart_ = shapes::readClientLoginStart(handshake_->protocolVersion, copy);
    } else if (packetId == 1) {
        challengeSignature_ = shapes::readChallengeSignature(handshake_->protocolVersion, copy);
    }
}

bool ClientSession::acceptProfileKey() {
    if (!signedStart_.has_value()) {
        return true;
    }
    if (!signedStart_->key.has_value()) {
        if (options_.requireProfileKey) {
            refuseLogin(wire::text::Component::translatable("multiplayer.disconnect.missing_public_key"));
        }
        return !options_.requireProfileKey;
    }
    const wire::multiversion::loginShapes::ClientProfileKey& key = *signedStart_->key;
    const auto now =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch());
    if (key.expiresAt < now.count()) {
        refuseLogin(wire::text::Component::translatable("multiplayer.disconnect.expired_public_key"));
        return false;
    }
    // A key nothing can vouch for is refused: vanilla carries Mojang's key and never takes one on trust.
    bool signedByMojang = false;
    if (options_.servicesKeys == nullptr) {
        signedByMojang = false;
    } else if (handshake_->protocolVersion == wire::multiversion::protocolVersions::kV1_19) {
        signedByMojang = options_.servicesKeys->verifyProfileKey(
            wire::auth::legacyProfileKeyPayload(key.expiresAt, key.publicKey), key.signature);
    } else if (signedStart_->profileId.has_value()) {
        signedByMojang = options_.servicesKeys->verifyProfileKey(
            wire::auth::profileKeyPayload(*signedStart_->profileId, key.expiresAt, key.publicKey), key.signature);
    }
    if (!signedByMojang) {
        refuseLogin(wire::text::Component::translatable("multiplayer.disconnect.invalid_public_key_signature"));
    }
    return signedByMojang;
}

bool ClientSession::challengeAnswered(const login::KeyPacket& reply) {
    // parity: a client that announced a key has to sign with it; any other encrypts the challenge back.
    if (signedStart_.has_value() && signedStart_->key.has_value()) {
        if (!challengeSignature_.has_value()) {
            return false;
        }
        const std::optional<wire::auth::RsaPublicKey> key =
            wire::auth::RsaPublicKey::parseDer(signedStart_->key->publicKey);
        std::vector<std::uint8_t> payload = challenge_;
        const auto salt = static_cast<std::uint64_t>(challengeSignature_->salt);
        for (int shift = 56; shift >= 0; shift -= 8) {
            payload.push_back(static_cast<std::uint8_t>(salt >> shift));
        }
        return key.has_value() &&
               key->verify(wire::auth::SignatureAlgorithm::Sha256WithRsa, payload, challengeSignature_->signature);
    }
    const std::optional<std::vector<std::uint8_t>> decrypted = options_.keyPair->decrypt(reply.encryptedChallenge);
    return decrypted.has_value() && *decrypted == challenge_;
}

} // namespace basalt::server::runtime
