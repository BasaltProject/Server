#pragma once

#include <basalt/server/storage/SkinRepository.hpp>
#include <basalt/wire/auth/HttpsClient.hpp>
#include <basalt/wire/auth/SessionProfile.hpp>
#include <basalt/wire/common/logging/Logger.hpp>

#include <chrono>
#include <expected>
#include <functional>
#include <mutex>
#include <optional>
#include <string_view>
#include <vector>

namespace basalt::server::runtime {

class SkinResolver {
public:
    using Lookup = std::function<std::expected<wire::auth::HttpsResponse, wire::auth::HttpsError>(
        std::string_view url, std::chrono::steady_clock::time_point deadline)>;

    explicit SkinResolver(storage::SkinRepository& repository, Lookup lookup = {});

    /// What can be answered without asking Mojang, or nothing when only a lookup would tell.
    [[nodiscard]] std::optional<std::vector<wire::auth::SessionProfileProperty>> knownFor(std::string_view name);

    /// The `textures` property for the name, or nothing; never waits longer than a few seconds.
    [[nodiscard]] std::vector<wire::auth::SessionProfileProperty> propertiesFor(std::string_view name);

private:
    storage::SkinRepository* repository_;
    Lookup lookup_;
    wire::common::Logger logger_{"Skins"};
    std::mutex mutex_;
    std::chrono::steady_clock::time_point pausedUntil_{};
};

} // namespace basalt::server::runtime
