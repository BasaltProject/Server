#include <basalt/server/storage/SkinRepository.hpp>

namespace basalt::server::storage {
std::optional<StoredSkin> SkinRepository::get(std::string_view key) {
    wire::sql::Statement statement =
        database_->prepare("SELECT found, value, signature, fetched_at FROM skin_cache WHERE name = ?");
    statement.bind(1, key);
    if (!statement.step()) {
        return std::nullopt;
    }
    return StoredSkin{.found = statement.integer(0) != 0,
                      .value = statement.text(1),
                      .signature = statement.textOrNull(2),
                      .fetchedAtEpochSeconds = statement.integer(3)};
}

void SkinRepository::put(std::string_view key, const StoredSkin& skin) {
    wire::sql::Statement statement = database_->prepare(
        "INSERT OR REPLACE INTO skin_cache(name, found, value, signature, fetched_at) VALUES (?, ?, ?, ?, ?)");
    statement.bind(1, key);
    statement.bind(2, static_cast<std::int64_t>(skin.found ? 1 : 0));
    statement.bind(3, skin.value);
    statement.bind(4, skin.signature);
    statement.bind(5, skin.fetchedAtEpochSeconds);
    statement.execute();
}
} // namespace basalt::server::storage
