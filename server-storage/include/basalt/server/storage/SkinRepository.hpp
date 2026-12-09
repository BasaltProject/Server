#pragma once

#include <basalt/wire/sql/Sqlite.hpp>

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace basalt::server::storage {
struct StoredSkin {
    bool found = false;
    std::string value;
    std::optional<std::string> signature;
    std::int64_t fetchedAtEpochSeconds = 0;
};

class SkinRepository {
public:
    explicit SkinRepository(wire::sql::Database& database) : database_(&database) {}

    [[nodiscard]] std::optional<StoredSkin> get(std::string_view key);

    void put(std::string_view key, const StoredSkin& skin);

private:
    wire::sql::Database* database_;
};
} // namespace basalt::server::storage
