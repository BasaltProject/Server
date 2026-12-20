#pragma once

#include <basalt/server/assets/VersionMetadata.hpp>
#include <basalt/wire/common/Identifier.hpp>
#include <basalt/wire/common/logging/Logger.hpp>

#include <cstdint>
#include <expected>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace basalt::server::assets {
class ServerJarAssets {
public:
    using Source = std::function<std::expected<std::string, AssetError>()>;

    [[nodiscard]] static std::expected<ServerJarAssets, AssetError>
    open(std::string_view versionId, std::string dataRoot, const Source& source,
         wire::common::Logger logger = wire::common::Logger{"Assets"});

    [[nodiscard]] std::optional<std::vector<std::uint8_t>> readEntry(std::string_view name) const;

    [[nodiscard]] std::expected<std::string, AssetError> readText(std::string_view name) const;

    [[nodiscard]] std::vector<std::string> entriesUnder(std::string_view prefix) const;

    [[nodiscard]] std::vector<wire::common::Identifier> dataIds(std::string_view directory,
                                                                std::string_view extension) const;

    /// Frees the packed copy of the data a start reads from; later reads go to the files.
    void releasePack() const;

private:
    struct Pack;
    struct PackSlot;

    ServerJarAssets(std::string dataRoot, std::vector<std::string> entryNames, wire::common::Logger logger);

    /// Thousands of small files cost more to open than to parse, so a start reads them from one.
    void loadPack() const;

    [[nodiscard]] std::string pathFor(std::string_view name) const;

    std::string dataRoot_;
    std::vector<std::string> entryNames_;
    wire::common::Logger logger_;
    std::shared_ptr<PackSlot> pack_;
};
} // namespace basalt::server::assets
