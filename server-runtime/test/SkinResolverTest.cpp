#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <basalt/server/runtime/SkinResolver.hpp>
#include <basalt/server/storage/Schema.hpp>

#include <doctest.h>

#include <string>
#include <vector>

using namespace basalt;

namespace {

wire::auth::HttpsResponse answer(std::int32_t status, std::string_view body) {
    return {.status = status, .body = std::vector<std::uint8_t>(body.begin(), body.end())};
}

} // namespace

TEST_CASE("a skin is looked up once, a missing name is remembered and a failure pauses lookups") {
    std::optional<wire::sql::Database> database = wire::sql::Database::open(":memory:");
    REQUIRE(database.has_value());
    REQUIRE(database->exec(server::storage::schema::ddl()));
    server::storage::SkinRepository repository{*database};
    std::int32_t requests = 0;
    bool mojangDown = false;
    server::runtime::SkinResolver resolver{
        repository,
        [&](std::string_view url,
            std::chrono::steady_clock::time_point) -> std::expected<wire::auth::HttpsResponse, wire::auth::HttpsError> {
            ++requests;
            if (mojangDown) {
                return answer(429, "");
            }
            if (url.find("/users/profiles/minecraft/Ghost") != std::string_view::npos) {
                return answer(404, "{}");
            }
            if (url.find("/users/profiles/minecraft/") != std::string_view::npos) {
                return answer(200, R"({"id":"069a79f444e94726a5befca90e38aaf5","name":"Notch"})");
            }
            return answer(200, R"({"id":"069a79f444e94726a5befca90e38aaf5","name":"Notch","properties":)"
                               R"([{"name":"textures","value":"skin","signature":"sig"}]})");
        }};

    const auto first = resolver.propertiesFor("Notch");
    REQUIRE(first.size() == 1);
    CHECK(first[0].value == "skin");
    CHECK(first[0].signature == "sig");
    const std::int32_t afterFirst = requests;
    CHECK(resolver.propertiesFor("notch").size() == 1);
    CHECK(requests == afterFirst);

    CHECK(resolver.propertiesFor("Ghost").empty());
    const std::int32_t afterGhost = requests;
    CHECK(resolver.propertiesFor("Ghost").empty());
    CHECK(requests == afterGhost);

    mojangDown = true;
    CHECK(resolver.propertiesFor("Someone").empty());
    const std::int32_t afterFailure = requests;
    CHECK(resolver.propertiesFor("Another").empty());
    CHECK(requests == afterFailure);

    CHECK(resolver.propertiesFor("no spaces!").empty());
    CHECK(requests == afterFailure);
}
