#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/world/ChunkDataCodec.hpp>
#include <basalt/server/world/light/Light.hpp>
#include <basalt/server/world/light/LightUpdate.hpp>
#include <basalt/wire/protocol/play/BitStorage.hpp>
#include <basalt/wire/protocol/play/PalettedContainer.hpp>

#include <doctest.h>

#include <cstdint>

using namespace basalt::server::world;
namespace registry = basalt::server::registry;

TEST_CASE("the encoded sections carry both counts and both containers") {
    // parity: LevelChunkSection.write always writes two shorts, never just one.
    Chunk chunk{0, 0};
    chunk.setBlockStateId(0, 0, 0, registry::blocks::stone().stateId);
    chunk.setBlockStateId(1, 0, 0, registry::blocks::water().stateId);

    const std::vector<std::uint8_t> encoded = chunkDataCodec::encodeSections(chunk);
    basalt::wire::io::ByteBuffer buffer = basalt::wire::io::ByteBuffer::wrap(encoded);
    const auto sectionIndex = static_cast<std::size_t>((0 >> 4) - chunk.verticalBounds().minSection());
    for (std::size_t skipped = 0; skipped < sectionIndex; ++skipped) {
        CHECK(buffer.readShort() == 0);
        CHECK(buffer.readShort() == 0);
        static_cast<void>(basalt::wire::protocol::play::palettedContainer::read(buffer, 4096, 8));
        static_cast<void>(basalt::wire::protocol::play::palettedContainer::read(buffer, 64, 3));
    }
    CHECK(buffer.readShort() == 2);
    CHECK(buffer.readShort() == 1);
    const std::vector<std::int32_t> blocks = basalt::wire::protocol::play::palettedContainer::read(buffer, 4096, 8);
    CHECK(blocks[0] == registry::blocks::stone().stateId);
    CHECK(blocks[1] == registry::blocks::water().stateId);
    CHECK_FALSE(buffer.failed());
}

TEST_CASE("a cached section encoding follows every write to the section") {
    Chunk chunk{3, 4};
    const auto uncached = [&chunk] {
        std::vector<std::vector<std::int32_t>> all;
        for (std::size_t i = 0; i < chunk.sectionCount(); ++i) {
            all.push_back(chunk.section(i).blockStateIds());
        }
        return chunkDataCodec::encodeSections(chunk, all);
    };
    chunk.setBlockStateId(5, 70, 5, registry::blocks::stone().stateId);
    CHECK(chunkDataCodec::encodeSections(chunk) == uncached());
    CHECK(chunkDataCodec::encodeSections(chunk) == uncached());
    chunk.setBlockStateId(5, 70, 5, registry::blocks::water().stateId);
    CHECK(chunkDataCodec::encodeSections(chunk) == uncached());
    chunk.setBiomeId(1, 17, 1, 3);
    CHECK(chunkDataCodec::encodeSections(chunk) == uncached());
    Chunk copy{3, 4};
    copy.setBlockStateId(5, 70, 5, registry::blocks::stone().stateId);
    CHECK(chunkDataCodec::encodeSections(copy) != chunkDataCodec::encodeSections(chunk));
}

TEST_CASE("the heightmap is packed into the storage the client expects") {
    Chunk chunk{0, 0};
    chunk.setBlockStateId(0, 64, 0, registry::blocks::stone().stateId);
    const std::vector<std::int64_t> packed = chunkDataCodec::encodeHeightmap(chunk);
    CHECK(packed.size() == 37);

    basalt::wire::protocol::play::BitStorage storage{9, 256, std::vector<std::uint64_t>{packed.begin(), packed.end()}};
    CHECK(storage.get(0) == 65 - chunk.verticalBounds().minY());
}

TEST_CASE("an unlit chunk sends empty masks rather than empty arrays") {
    Chunk chunk{0, 0};
    const chunkDataCodec::LightData data = chunkDataCodec::encodeLight(chunk, false);
    CHECK(data.skyLight.empty());
    CHECK(data.blockLight.empty());
    CHECK(data.skyLightMask.front() == 0);

    const chunkDataCodec::LightData lit = chunkDataCodec::encodeLight(chunk, true);
    CHECK(lit.skyLight.size() == chunk.sectionCount());
    CHECK(lit.emptySkyLightMask.front() == 0);
}

TEST_CASE("a slab stops the sky by the face it fills") {
    const std::int32_t bottomSlab =
        registry::blockStateDefinitions::stateIdOf(basalt::wire::common::Identifier::vanilla("stone_slab"),
                                                   {{"type", "bottom"}, {"waterlogged", "false"}})
            .value_or(0);
    REQUIRE(bottomSlab != 0);
    Chunk chunk{0, 0};
    for (std::int32_t x = 0; x < 16; ++x) {
        for (std::int32_t z = 0; z < 16; ++z) {
            chunk.setBlockStateId(x, 64, z, bottomSlab);
        }
    }
    const light::LightWindow window{chunk, [&chunk](std::int32_t, std::int32_t) { return &chunk; }};
    const std::vector<light::SectionLight> sky = light::skyLight::compute(window);
    const auto levelAt = [&](std::int32_t y) {
        return sky[static_cast<std::size_t>((y - chunk.verticalBounds().minY()) >> 4)]
                  [static_cast<std::size_t>(((y & 15) << 8) | (8 << 4) | 8)];
    };
    CHECK(levelAt(64) == 15);
    CHECK(levelAt(63) == 0);
}

TEST_CASE("patched light matches a full recompute after random changes") {
    const auto state = [](const char* name, const std::map<std::string, std::string>& properties) {
        return registry::blockStateDefinitions::stateIdOf(basalt::wire::common::Identifier::vanilla(name), properties)
            .value_or(0);
    };
    const std::array<std::int32_t, 8> palette{0,
                                              0,
                                              state("stone", {}),
                                              state("glowstone", {}),
                                              state("torch", {}),
                                              state("water", {{"level", "0"}}),
                                              state("stone_slab", {{"type", "bottom"}, {"waterlogged", "false"}}),
                                              state("stone_slab", {{"type", "top"}, {"waterlogged", "false"}})};
    std::vector<Chunk> chunks;
    for (std::int32_t at = 0; at < 9; ++at) {
        chunks.emplace_back(at % 3 - 1, at / 3 - 1);
    }
    const auto find = [&chunks](std::int32_t x, std::int32_t z) -> Chunk* {
        return x < -1 || x > 1 || z < -1 || z > 1 ? nullptr : &chunks[static_cast<std::size_t>((z + 1) * 3 + x + 1)];
    };
    const auto packed = [](const std::vector<light::SectionLight>& sections) {
        Chunk::PackedLight out;
        for (const light::SectionLight& section : sections) {
            std::vector<std::uint8_t> bytes(section.size() / 2);
            for (std::size_t cell = 0; cell < section.size(); ++cell) {
                bytes[cell / 2] = static_cast<std::uint8_t>(bytes[cell / 2] | (section[cell] << ((cell & 1) * 4)));
            }
            out.push_back(std::move(bytes));
        }
        return out;
    };
    const auto fresh = [&](Chunk& chunk, bool sky) {
        const light::LightWindow window{chunk, find};
        if (sky) {
            return packed(light::skyLight::compute(window));
        }
        const auto computed = light::blockLight::compute(window);
        return computed.has_value() ? packed(*computed) : Chunk::PackedLight{};
    };
    std::uint32_t seed = 1;
    const auto next = [&seed](std::uint32_t bound) {
        seed = seed * 1103515245U + 12345U;
        return static_cast<std::int32_t>((seed >> 8) % bound);
    };
    // The window is three chunks wide, so changes stay where their light cannot reach past it.
    const auto change = [&](std::vector<light::LightChange>& changes) {
        const light::LightChange at{next(16), 60 + next(20), next(16)};
        find(0, 0)->setBlockStateId(at.x, at.y, at.z, palette[static_cast<std::size_t>(next(8))]);
        changes.push_back(at);
    };
    std::vector<light::LightChange> ignored;
    for (int i = 0; i < 1500; ++i) {
        change(ignored);
    }
    for (Chunk& chunk : chunks) {
        static_cast<void>(chunk.skyLight([&] { return fresh(chunk, true); }));
        static_cast<void>(chunk.blockLight([&] { return fresh(chunk, false); }));
    }
    for (int round = 0; round < 60; ++round) {
        std::vector<light::LightChange> changes;
        for (int i = 0; i <= round % 7; ++i) {
            const light::LightChange at{next(16), 60 + next(20), next(16)};
            find(0, 0)->setBlockStateId(at.x, at.y, at.z, palette[static_cast<std::size_t>(next(8))],
                                        Chunk::Light::Keep);
            changes.push_back(at);
        }
        light::LightUpdate::apply(find, changes, true);
        for (Chunk& chunk : chunks) {
            for (const bool skyLayer : {false, true}) {
                const Chunk::PackedLight expected = fresh(chunk, skyLayer);
                const Chunk::SharedLight held = skyLayer ? chunk.cachedSkyLight() : chunk.cachedBlockLight();
                std::size_t wrong = 0;
                for (std::size_t section = 0; section < chunk.sectionCount(); ++section) {
                    for (std::size_t byte = 0; byte < 2048; ++byte) {
                        const auto at = [&](const Chunk::PackedLight& light) {
                            return section < light.size() && !light[section].empty() ? light[section][byte] : 0;
                        };
                        wrong += at(expected) != at(*held) ? 1U : 0U;
                    }
                }
                CAPTURE(round);
                CAPTURE(skyLayer);
                REQUIRE(wrong == 0);
            }
        }
    }
}
