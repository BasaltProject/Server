#include <basalt/server/runtime/SkinResolver.hpp>
#include <basalt/wire/auth/MojangSessionService.hpp>

#include <algorithm>
#include <cctype>
#include <string>

namespace basalt::server::runtime {
namespace {

constexpr std::chrono::seconds kBudget{4};
constexpr std::chrono::seconds kPause{60};
constexpr std::int64_t kFoundSeconds = 24 * 3600;
constexpr std::int64_t kMissingSeconds = 6 * 3600;

[[nodiscard]] bool plausibleName(std::string_view name) {
    return name.size() >= 3 && name.size() <= 16 && std::ranges::all_of(name, [](char character) {
               return std::isalnum(static_cast<unsigned char>(character)) != 0 || character == '_';
           });
}

[[nodiscard]] std::int64_t nowSeconds() {
    return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch())
        .count();
}

[[nodiscard]] std::vector<wire::auth::SessionProfileProperty> propertiesOf(const storage::StoredSkin& skin) {
    if (!skin.found) {
        return {};
    }
    return {wire::auth::SessionProfileProperty{.name = "textures", .value = skin.value, .signature = skin.signature}};
}

} // namespace

SkinResolver::SkinResolver(storage::SkinRepository& repository, Lookup lookup)
    : repository_(&repository), lookup_(std::move(lookup)) {
    if (!lookup_) {
        lookup_ = [](std::string_view url, std::chrono::steady_clock::time_point deadline) {
            return wire::auth::httpsGetBounded(url, wire::auth::kMaxSessionProfileBytes, {.deadline = deadline});
        };
    }
}

std::optional<std::vector<wire::auth::SessionProfileProperty>> SkinResolver::knownFor(std::string_view name) {
    if (!plausibleName(name)) {
        return std::vector<wire::auth::SessionProfileProperty>{};
    }
    std::string key{name};
    std::ranges::transform(key, key.begin(), [](unsigned char character) { return std::tolower(character); });
    const std::lock_guard<std::mutex> lock{mutex_};
    const std::optional<storage::StoredSkin> cached = repository_->get(key);
    const std::int64_t age = cached.has_value() ? nowSeconds() - cached->fetchedAtEpochSeconds : 0;
    if (cached.has_value() && age < (cached->found ? kFoundSeconds : kMissingSeconds)) {
        return propertiesOf(*cached);
    }
    if (std::chrono::steady_clock::now() < pausedUntil_) {
        return cached.has_value() ? propertiesOf(*cached) : std::vector<wire::auth::SessionProfileProperty>{};
    }
    return std::nullopt;
}

std::vector<wire::auth::SessionProfileProperty> SkinResolver::propertiesFor(std::string_view name) {
    if (std::optional<std::vector<wire::auth::SessionProfileProperty>> known = knownFor(name)) {
        return std::move(*known);
    }
    std::string key{name};
    std::ranges::transform(key, key.begin(), [](unsigned char character) { return std::tolower(character); });
    std::optional<storage::StoredSkin> cached;
    {
        const std::lock_guard<std::mutex> lock{mutex_};
        cached = repository_->get(key);
    }

    const std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::now() + kBudget;
    std::int32_t status = 0;
    const wire::auth::MojangSessionService::Fetch fetch = [&](std::string_view url) {
        std::expected<wire::auth::HttpsResponse, wire::auth::HttpsError> answered = lookup_(url, deadline);
        status = answered.has_value() ? answered->status : 0;
        return answered;
    };
    const std::optional<std::string> id = wire::auth::mojangUuidOf(std::string{name}, fetch);
    std::optional<wire::auth::SessionProfile> profile;
    if (id.has_value()) {
        profile = wire::auth::mojangProfileOf(*id, fetch);
    }

    storage::StoredSkin fresh{.fetchedAtEpochSeconds = nowSeconds()};
    if (profile.has_value()) {
        const auto textures =
            std::ranges::find(profile->properties, "textures", &wire::auth::SessionProfileProperty::name);
        fresh.found = textures != profile->properties.end();
        if (fresh.found) {
            fresh.value = textures->value;
            fresh.signature = textures->signature;
        }
    } else if (!id.has_value() && (status == 404 || status == 204)) {
        // A name that is not an account: nothing to wear, and nothing to ask again soon.
    } else {
        const std::lock_guard<std::mutex> lock{mutex_};
        if (std::chrono::steady_clock::now() >= pausedUntil_) {
            logger_.warn([status] {
                return "Mojang did not answer a skin lookup (" +
                       (status == 0 ? std::string{"no response"} : "HTTP " + std::to_string(status)) +
                       "); skins are paused for a minute and players join with the default one.";
            });
        }
        pausedUntil_ = std::chrono::steady_clock::now() + kPause;
        return cached.has_value() ? propertiesOf(*cached) : std::vector<wire::auth::SessionProfileProperty>{};
    }
    {
        const std::lock_guard<std::mutex> lock{mutex_};
        repository_->put(key, fresh);
    }
    return propertiesOf(fresh);
}

} // namespace basalt::server::runtime
