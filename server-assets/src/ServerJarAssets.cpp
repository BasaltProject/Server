#include <basalt/server/assets/ServerJarAssets.hpp>
#include <basalt/wire/io/FileIO.hpp>
#include <basalt/wire/io/ZipReader.hpp>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <format>
#include <mutex>
#include <set>
#include <span>
#include <thread>
#include <unordered_map>
#include <utility>

#ifndef _WIN32
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace basalt::server::assets {
namespace {
constexpr std::string_view kDataPrefix = "data/";
constexpr std::string_view kLangPrefix = "assets/minecraft/lang/";
constexpr std::string_view kVanillaPrefix = "data/minecraft/";

constexpr std::string_view kUnpackFormat = "v2-lang";

[[nodiscard]] std::vector<std::string> splitLines(std::string_view text) {
    std::vector<std::string> lines;
    std::size_t start = 0;
    while (start <= text.size()) {
        const std::size_t end = std::min(text.find('\n', start), text.size());
        std::string_view line = text.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }
        if (!line.empty()) {
            lines.emplace_back(line);
        }
        if (end == text.size()) {
            break;
        }
        start = end + 1;
    }
    return lines;
}

[[nodiscard]] std::string join(const std::vector<std::string>& lines) {
    std::string joined;
    for (const std::string& line : lines) {
        if (!joined.empty()) {
            joined += '\n';
        }
        joined += line;
    }
    return joined;
}

constexpr std::string_view kPackName = "/.pack";
constexpr std::string_view kPackMagic = "BSP1";

void putSized(std::vector<std::uint8_t>& out, std::span<const std::uint8_t> bytes) {
    const auto size = static_cast<std::uint32_t>(bytes.size());
    for (std::uint32_t shift = 0; shift < 32; shift += 8) {
        out.push_back(static_cast<std::uint8_t>(size >> shift));
    }
    out.insert(out.end(), bytes.begin(), bytes.end());
}

[[nodiscard]] std::optional<std::span<const std::uint8_t>> takeSized(std::span<const std::uint8_t>& from) {
    if (from.size() < 4) {
        return std::nullopt;
    }
    std::uint32_t size = 0;
    for (std::uint32_t at = 0; at < 4; ++at) {
        size |= static_cast<std::uint32_t>(from[at]) << (at * 8);
    }
    if (from.size() - 4 < size) {
        return std::nullopt;
    }
    const std::span<const std::uint8_t> taken = from.subspan(4, size);
    from = from.subspan(4 + static_cast<std::size_t>(size));
    return taken;
}

[[nodiscard]] std::span<const std::uint8_t> asBytes(std::string_view text) {
    return {static_cast<const std::uint8_t*>(static_cast<const void*>(text.data())), text.size()};
}
} // namespace

struct ServerJarAssets::Pack {
    std::unordered_map<std::string_view, std::span<const std::uint8_t>> entries;

    Pack() = default;
    Pack(const Pack&) = delete;
    Pack& operator=(const Pack&) = delete;

    ~Pack() {
#ifndef _WIN32
        if (mapped_ != MAP_FAILED) {
            ::munmap(mapped_, size_);
        }
#endif
    }

    /// The file's bytes, mapped where the platform allows it, or empty when there is none to use.
    [[nodiscard]] std::span<const std::uint8_t> read(const std::string& path) {
#ifndef _WIN32
        const int file = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
        if (file < 0) {
            return {};
        }
        struct stat status{};
        if (::fstat(file, &status) == 0 && status.st_size > 0) {
            size_ = static_cast<std::size_t>(status.st_size);
            int flags = MAP_PRIVATE;
#ifdef MAP_POPULATE
            flags |= MAP_POPULATE;
#endif
            mapped_ = ::mmap(nullptr, size_, PROT_READ, flags, file, 0);
        }
        ::close(file);
        return mapped_ == MAP_FAILED ? std::span<const std::uint8_t>{}
                                     : std::span<const std::uint8_t>{static_cast<const std::uint8_t*>(mapped_), size_};
#else
        if (std::optional<std::vector<std::uint8_t>> stored = wire::io::fileIO::readBytes(path)) {
            bytes_ = std::move(*stored);
        }
        return bytes_;
#endif
    }

private:
#ifndef _WIN32
    void* mapped_ = MAP_FAILED;
    std::size_t size_ = 0;
#else
    std::vector<std::uint8_t> bytes_;
#endif
};

struct ServerJarAssets::PackSlot {
    std::mutex mutex;
    std::shared_ptr<const Pack> pack;
};

ServerJarAssets::ServerJarAssets(std::string dataRoot, std::vector<std::string> entryNames, wire::common::Logger logger)
    : dataRoot_(std::move(dataRoot)), entryNames_(std::move(entryNames)), logger_(std::move(logger)),
      pack_(std::make_shared<PackSlot>()) {}

void ServerJarAssets::loadPack() const {
    const std::string path = dataRoot_ + std::string{kPackName};
    auto pack = std::make_shared<Pack>();
    if (std::span<const std::uint8_t> rest = pack->read(path); !rest.empty()) {
        pack->entries.reserve(entryNames_.size());
        const auto magic = takeSized(rest);
        if (magic.has_value() && std::ranges::equal(*magic, asBytes(kPackMagic))) {
            while (const auto name = takeSized(rest)) {
                const auto data = takeSized(rest);
                if (!data.has_value()) {
                    break;
                }
                pack->entries.emplace(
                    std::string_view{static_cast<const char*>(static_cast<const void*>(name->data())), name->size()},
                    *data);
            }
        }
        // A cut or foreign file is rebuilt below rather than trusted for part of the data.
        if (pack->entries.size() == entryNames_.size()) {
            const std::lock_guard<std::mutex> lock{pack_->mutex};
            pack_->pack = std::move(pack);
            return;
        }
    }
    std::vector<std::uint8_t> built;
    putSized(built, asBytes(kPackMagic));
    for (const std::string& name : entryNames_) {
        const std::optional<std::vector<std::uint8_t>> data = wire::io::fileIO::readBytes(pathFor(name));
        if (!data.has_value()) {
            return;
        }
        putSized(built, asBytes(name));
        putSized(built, *data);
    }
    wire::io::fileIO::writeBytes(path, built);
}

void ServerJarAssets::releasePack() const {
    const std::lock_guard<std::mutex> lock{pack_->mutex};
    pack_->pack.reset();
}

std::string ServerJarAssets::pathFor(std::string_view name) const {
    if (name.starts_with(kVanillaPrefix)) {
        name.remove_prefix(kVanillaPrefix.size());
    }
    return dataRoot_ + "/" + std::string{name};
}

std::expected<ServerJarAssets, AssetError> ServerJarAssets::open(std::string_view versionId, std::string dataRoot,
                                                                 const Source& source, wire::common::Logger logger) {
    const std::string marker = dataRoot + "/.unpacked";
    const std::string stamp = std::string{versionId} + " " + std::string{kUnpackFormat};
    if (const std::optional<std::string> written = wire::io::fileIO::readText(marker); written.has_value()) {
        std::string_view trimmed{*written};
        while (!trimmed.empty() && (trimmed.back() == '\n' || trimmed.back() == '\r' || trimmed.back() == ' ')) {
            trimmed.remove_suffix(1);
        }
        if (trimmed == stamp) {
            const std::optional<std::string> index = wire::io::fileIO::readText(dataRoot + "/.index");
            ServerJarAssets opened{std::move(dataRoot),
                                   index.has_value() ? splitLines(*index) : std::vector<std::string>{},
                                   std::move(logger)};
            opened.loadPack();
            return opened;
        }
    }

    const std::expected<std::string, AssetError> archivePath = source();
    if (!archivePath.has_value()) {
        return std::unexpected(archivePath.error());
    }
    const std::optional<std::vector<std::uint8_t>> outerBytes = wire::io::fileIO::readBytes(*archivePath);
    if (!outerBytes.has_value()) {
        return std::unexpected(AssetError{std::format("{} data not found at {}", versionId, *archivePath)});
    }
    const std::string innerEntryName = std::format("META-INF/versions/{0}/server-{0}.jar", versionId);
    const std::expected<wire::io::ZipReader, wire::io::ZipError> outer = wire::io::ZipReader::open(*outerBytes);
    if (!outer.has_value()) {
        return std::unexpected(AssetError{std::format("{} is not a readable archive", *archivePath)});
    }
    const std::expected<std::vector<std::uint8_t>, wire::io::ZipError> innerBytes = outer->read(innerEntryName);
    if (!innerBytes.has_value()) {
        return std::unexpected(
            AssetError{std::format("{} does not contain {}'s data where expected", *archivePath, versionId)});
    }
    const std::expected<wire::io::ZipReader, wire::io::ZipError> inner = wire::io::ZipReader::open(*innerBytes);
    if (!inner.has_value()) {
        return std::unexpected(AssetError{std::format("{}'s inner archive is not readable", *archivePath)});
    }

    wire::io::fileIO::remove(dataRoot + std::string{kPackName});
    logger.info([&] { return std::format("Unpacking {} data into {}...", versionId, dataRoot); });
    ServerJarAssets built{std::move(dataRoot), {}, std::move(logger)};
    std::vector<std::string> wanted;
    std::set<std::string> directories;
    for (const std::string& name : inner->entryNames()) {
        if (name.ends_with('/') || (!name.starts_with(kDataPrefix) && !name.starts_with(kLangPrefix))) {
            continue;
        }
        const std::string path = built.pathFor(name);
        directories.insert(path.substr(0, path.find_last_of('/')));
        wanted.push_back(name);
    }
    for (const std::string& directory : directories) {
        wire::io::fileIO::createDirectories(directory);
    }
    // Thousands of small files: inflating and writing them on every core is most of a first start.
    std::vector<std::uint8_t> extracted(wanted.size(), 0);
    std::atomic<std::size_t> next{0};
    {
        std::vector<std::jthread> workers;
        const std::uint32_t threads = std::clamp(std::thread::hardware_concurrency(), 1U, 16U);
        workers.reserve(threads);
        for (std::uint32_t worker = 0; worker < threads; ++worker) {
            workers.emplace_back([&] {
                for (std::size_t at = next.fetch_add(1); at < wanted.size(); at = next.fetch_add(1)) {
                    const std::expected<std::vector<std::uint8_t>, wire::io::ZipError> bytes = inner->read(wanted[at]);
                    if (!bytes.has_value()) {
                        continue;
                    }
                    wire::io::fileIO::writeBytes(built.pathFor(wanted[at]), *bytes);
                    extracted[at] = 1;
                }
            });
        }
    }
    for (std::size_t at = 0; at < wanted.size(); ++at) {
        if (extracted[at] != 0) {
            built.entryNames_.push_back(std::move(wanted[at]));
        }
    }
    wire::io::fileIO::createDirectories(built.dataRoot_);
    wire::io::fileIO::writeText(built.dataRoot_ + "/.index", join(built.entryNames_));
    wire::io::fileIO::writeText(built.dataRoot_ + "/.unpacked", stamp);

    wire::io::fileIO::remove(*archivePath);
    wire::io::fileIO::remove(*archivePath + ".verified");
    built.logger_.info(
        [&] { return std::format("Unpacked {} {} data file(s).", built.entryNames_.size(), versionId); });
    // The pack is written from what was just unpacked, and the next start reads it.
    built.loadPack();
    return built;
}

std::optional<std::vector<std::uint8_t>> ServerJarAssets::readEntry(std::string_view name) const {
    std::shared_ptr<const Pack> pack;
    {
        const std::lock_guard<std::mutex> lock{pack_->mutex};
        pack = pack_->pack;
    }
    if (pack != nullptr) {
        if (const auto found = pack->entries.find(name); found != pack->entries.end()) {
            return std::vector<std::uint8_t>{found->second.begin(), found->second.end()};
        }
    }
    return wire::io::fileIO::readBytes(pathFor(name));
}

std::expected<std::string, AssetError> ServerJarAssets::readText(std::string_view name) const {
    const std::optional<std::vector<std::uint8_t>> bytes = readEntry(name);
    if (!bytes.has_value()) {
        return std::unexpected(AssetError{std::format("'{}' is missing from the {} data", name, dataRoot_)});
    }
    return std::string{bytes->begin(), bytes->end()};
}

std::vector<std::string> ServerJarAssets::entriesUnder(std::string_view prefix) const {
    std::vector<std::string> found;
    for (const std::string& name : entryNames_) {
        if (name.starts_with(prefix)) {
            found.push_back(name);
        }
    }
    return found;
}

std::vector<wire::common::Identifier> ServerJarAssets::dataIds(std::string_view directory,
                                                               std::string_view extension) const {
    std::vector<wire::common::Identifier> ids;
    for (const std::string& entry : entriesUnder(kDataPrefix)) {
        const std::string_view rest = std::string_view{entry}.substr(kDataPrefix.size());
        const std::size_t slash = rest.find('/');
        if (slash == std::string_view::npos || slash == 0) {
            continue;
        }
        const std::string_view name = rest.substr(0, slash);
        const std::string wanted = std::string{name} + "/" + std::string{directory} + "/";
        if (!rest.starts_with(wanted) || !rest.ends_with(extension)) {
            continue;
        }
        const std::string_view path = rest.substr(wanted.size(), rest.size() - wanted.size() - extension.size());
        ids.push_back(wire::common::Identifier{std::string{name}, std::string{path}});
    }
    return ids;
}
} // namespace basalt::server::assets
