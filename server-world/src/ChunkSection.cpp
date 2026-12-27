#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/world/ChunkSection.hpp>

#include <cstdint>
#include <stdexcept>

namespace basalt::server::world {
namespace {

[[nodiscard]] std::size_t index(std::int32_t x, std::int32_t y, std::int32_t z) {
    if (x < 0 || x > 15 || y < 0 || y > 15 || z < 0 || z > 15) {
        throw std::out_of_range{"coordinates out of section bounds"};
    }
    return static_cast<std::size_t>((y << 8) | (z << 4) | x);
}

std::atomic<std::uint64_t> gNextVersion{1};

} // namespace

std::uint64_t ContentVersion::get() const noexcept {
    std::uint64_t current = value_.load(std::memory_order_relaxed);
    if (current == 0) {
        const std::uint64_t fresh = gNextVersion.fetch_add(1, std::memory_order_relaxed);
        if (value_.compare_exchange_strong(current, fresh, std::memory_order_relaxed)) {
            return fresh;
        }
    }
    return current;
}

ChunkSection::ChunkSection() : blockStateIds_(kBlocks, registry::blocks::air().stateId), biomeIds_(kBiomes, 0, 1) {}

bool ChunkSection::mayContainRandomTicking(bool (*ticksRandomly)(std::int32_t)) const {
    const std::uint64_t version = version_.get();
    const std::uint64_t memo = randomTickingMemo_.load(std::memory_order_relaxed);
    if (memo != 0 && (memo >> 1) == version) {
        return (memo & 1U) != 0;
    }
    const bool found = blockStateIds_.anyValue(ticksRandomly);
    randomTickingMemo_.store((version << 1) | (found ? 1U : 0U), std::memory_order_relaxed);
    return found;
}

void ChunkSection::prefetchBlock(std::int32_t x, std::int32_t y, std::int32_t z) const {
    blockStateIds_.prefetch(index(x, y, z));
}

std::int32_t ChunkSection::blockStateId(std::int32_t x, std::int32_t y, std::int32_t z) const {
    return blockStateIds_.get(index(x, y, z));
}

bool ChunkSection::setBlockStateId(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId) {
    return exchangeBlockStateId(x, y, z, stateId) != stateId;
}

std::int32_t ChunkSection::exchangeBlockStateId(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t stateId) {
    const std::int32_t previous = blockStateIds_.exchange(index(x, y, z), stateId);
    if (previous == stateId) {
        return previous;
    }
    if (!registry::blocks::isAir(previous)) {
        nonAirBlockCount_.add(-1);
    }
    if (!registry::blocks::isAir(stateId)) {
        nonAirBlockCount_.add(1);
    }
    if (registry::blockFluids::hasFluid(previous)) {
        nonEmptyFluidCount_.add(-1);
    }
    if (registry::blockFluids::hasFluid(stateId)) {
        nonEmptyFluidCount_.add(1);
    }
    version_.clear();
    return previous;
}

std::int32_t ChunkSection::biomeId(std::int32_t x, std::int32_t y, std::int32_t z) const {
    return biomeIds_.get(index(x, y, z));
}

void ChunkSection::setBiomeId(std::int32_t x, std::int32_t y, std::int32_t z, std::int32_t biomeId) {
    if (biomeIds_.set(index(x, y, z), biomeId)) {
        version_.clear();
    }
}

void ChunkSection::setCellBiomeId(std::int32_t quartX, std::int32_t quartY, std::int32_t quartZ, std::int32_t biomeId) {
    for (std::int32_t y = quartY * 4; y < quartY * 4 + 4; ++y) {
        for (std::int32_t z = quartZ * 4; z < quartZ * 4 + 4; ++z) {
            for (std::int32_t x = quartX * 4; x < quartX * 4 + 4; ++x) {
                setBiomeId(x, y, z, biomeId);
            }
        }
    }
}

void ChunkSection::fillBiome(std::int32_t biomeId) {
    biomeIds_.fill(biomeId);
    version_.clear();
}

void ChunkSection::setBiomeIds(std::span<const std::int32_t> ids) {
    biomeIds_.setAll(ids);
    version_.clear();
}

std::vector<std::int32_t> ChunkSection::biomeIds() const { return biomeIds_.toVector(); }

std::size_t ChunkSection::residentBytes() const { return blockStateIds_.residentBytes() + biomeIds_.residentBytes(); }

std::vector<std::int32_t> ChunkSection::blockStateIds() const { return blockStateIds_.toVector(); }

void ChunkSection::copyBlockStateIdsInto(std::span<std::int32_t> dest) const { blockStateIds_.copyInto(dest); }

void ChunkSection::copyMappedBlockStatesInto(std::span<std::uint8_t> dest, std::span<const std::int32_t> table,
                                             std::uint8_t fallback) const {
    blockStateIds_.copyMappedInto(dest, table, fallback);
}

void ChunkSection::copyBiomeIdsInto(std::span<std::int32_t> dest) const { biomeIds_.copyInto(dest); }

void ChunkSection::setBlockStateIds(std::span<const std::int32_t> ids) {
    blockStateIds_.setAll(ids);
    std::int32_t nonAir = 0;
    std::int32_t fluids = 0;
    for (std::size_t begin = 0; begin < ids.size();) {
        std::size_t end = begin + 1;
        while (end < ids.size() && ids[end] == ids[begin]) {
            ++end;
        }
        const auto run = static_cast<std::int32_t>(end - begin);
        nonAir += registry::blocks::isAir(ids[begin]) ? 0 : run;
        fluids += registry::blockFluids::hasFluid(ids[begin]) ? run : 0;
        begin = end;
    }
    nonAirBlockCount_ = nonAir;
    nonEmptyFluidCount_ = fluids;
    version_.clear();
}

bool ChunkSection::restorePacked(const PackedContainer& blocks, const PackedContainer& biomes) {
    thread_local std::vector<std::uint32_t> counts;
    if (!blockStateIds_.assignPacked(blocks.palette, blocks.bits, blocks.wordBytes, counts)) {
        return false;
    }
    std::int32_t nonAir = 0;
    std::int32_t fluids = 0;
    for (std::size_t i = 0; i < blocks.palette.size(); ++i) {
        if (!registry::blocks::isAir(blocks.palette[i])) {
            nonAir += static_cast<std::int32_t>(counts[i]);
        }
        if (registry::blockFluids::hasFluid(blocks.palette[i])) {
            fluids += static_cast<std::int32_t>(counts[i]);
        }
    }
    nonAirBlockCount_ = nonAir;
    nonEmptyFluidCount_ = fluids;
    const bool restored = biomeIds_.assignPacked(biomes.palette, biomes.bits, biomes.wordBytes, counts);
    version_.clear();
    return restored;
}

} // namespace basalt::server::world
