#pragma once

#include <basalt/server/storage/AccessRepository.hpp>
#include <basalt/server/storage/PlayerRepository.hpp>
#include <basalt/server/storage/PluginDataRepository.hpp>
#include <basalt/server/storage/ProgressRepository.hpp>
#include <basalt/server/storage/SkinRepository.hpp>
#include <basalt/wire/sql/Sqlite.hpp>

#include <cstdint>
#include <expected>
#include <memory>
#include <string>

namespace basalt::server::storage {
struct PlayerDatabaseSchemaError {
    std::string message;
};

enum class LegacyDatabaseMove : std::uint8_t { NothingToMove, Moved, BothPresent };

class PlayerStore {
public:
    /// Renames a database at `from` and its WAL sidecars to `to`; never replaces an existing `to`.
    [[nodiscard]] static std::expected<LegacyDatabaseMove, PlayerDatabaseSchemaError>
    moveLegacy(const std::string& from, const std::string& to);

    PlayerStore(const PlayerStore&) = delete;
    PlayerStore& operator=(const PlayerStore&) = delete;
    PlayerStore(PlayerStore&&) noexcept = default;
    PlayerStore& operator=(PlayerStore&&) noexcept = default;
    ~PlayerStore();

    [[nodiscard]] static std::expected<std::unique_ptr<PlayerStore>, PlayerDatabaseSchemaError>
    open(const std::string& path);

    [[nodiscard]] PlayerRepository& players() noexcept { return players_; }

    [[nodiscard]] AccessRepository& access() noexcept { return access_; }

    [[nodiscard]] ProgressRepository& progress() noexcept { return progress_; }

    [[nodiscard]] PluginDataRepository& pluginData() noexcept { return pluginData_; }

    [[nodiscard]] SkinRepository& skins() noexcept { return skins_; }

    [[nodiscard]] wire::sql::Database& database() noexcept { return *database_; }

    [[nodiscard]] bool isOpen() const noexcept { return open_; }

    void close();

private:
    explicit PlayerStore(std::unique_ptr<wire::sql::Database> database);

    std::unique_ptr<wire::sql::Database> database_;
    PlayerRepository players_;
    AccessRepository access_;
    ProgressRepository progress_;
    PluginDataRepository pluginData_;
    SkinRepository skins_;
    bool open_ = true;
};
} // namespace basalt::server::storage
