#pragma once

#include <basalt/server/registry/Tags.hpp>
#include <basalt/wire/common/Identifier.hpp>
#include <basalt/wire/common/logging/Logger.hpp>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace basalt::server::runtime::datapack {

using EntriesUnder = std::function<std::vector<std::string>(std::string_view prefix)>;
using ReadText = std::function<std::optional<std::string>(std::string_view name)>;

/// parity: `FileToIdConverter.listMatchingResources`, in `registryFileOrder`.
[[nodiscard]] std::vector<std::pair<wire::common::Identifier, std::string>>
dataFiles(const EntriesUnder& entriesUnder, std::string_view directory, std::string_view extension = ".json");

/// Calls work(index) for every index below count, across the machine's cores; work must be safe to run at once.
template <typename Work>
void forEachInParallel(std::size_t count, const Work& work) {
    std::atomic<std::size_t> next{0};
    const auto drain = [&] {
        for (std::size_t at = next++; at < count; at = next++) {
            work(at);
        }
    };
    const std::size_t helpers = std::min<std::size_t>(std::max(std::thread::hardware_concurrency(), 1U), 8U) - 1;
    std::vector<std::jthread> threads;
    threads.reserve(helpers);
    for (std::size_t index = 0; index < helpers; ++index) {
        threads.emplace_back(drain);
    }
    drain();
}

/// parity: `ResourceManagerRegistryLoadTask`.
[[nodiscard]] bool registryFileOrder(const wire::common::Identifier& left, const wire::common::Identifier& right,
                                     std::string_view extension = ".json");

/// parity: `TagLoader.load`.
[[nodiscard]] std::map<wire::common::Identifier, registry::tags::TagFile> tagFiles(const EntriesUnder& entriesUnder,
                                                                                   const ReadText& readText,
                                                                                   std::string_view registry,
                                                                                   const wire::common::Logger& logger);

[[nodiscard]] std::map<wire::common::Identifier, std::set<wire::common::Identifier>>
resolveTags(const EntriesUnder& entriesUnder, const ReadText& readText, std::string_view registry,
            const registry::tags::ElementExists& exists, const wire::common::Logger& logger);

[[nodiscard]] std::map<wire::common::Identifier, std::vector<wire::common::Identifier>>
resolveTagsOrdered(const EntriesUnder& entriesUnder, const ReadText& readText, std::string_view registry,
                   const registry::tags::ElementExists& exists, const wire::common::Logger& logger);

} // namespace basalt::server::runtime::datapack
