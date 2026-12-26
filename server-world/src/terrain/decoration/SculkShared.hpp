#pragma once

#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/world/Chunk.hpp>
#include <basalt/server/world/terrain/decoration/Placement.hpp>
#include <basalt/server/world/terrain/decoration/PlacementRegion.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace basalt::server::world::terrain::decoration::sculk {

struct Direction {
    std::string_view property;
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;
    std::int32_t axis;
    std::size_t oppositeIndex;

    friend bool operator==(const Direction& left, const Direction& right) {
        return left.oppositeIndex == right.oppositeIndex;
    }
};

inline constexpr std::array<Direction, 6> kDirections{
    Direction{"down", 0, -1, 0, 1, 1}, Direction{"up", 0, 1, 0, 1, 0},    Direction{"north", 0, 0, -1, 2, 3},
    Direction{"south", 0, 0, 1, 2, 2}, Direction{"west", -1, 0, 0, 0, 5}, Direction{"east", 1, 0, 0, 0, 4}};

[[nodiscard]] inline const Direction& opposite(const Direction& direction) {
    return kDirections[direction.oppositeIndex];
}

[[nodiscard]] constexpr std::array<const Direction*, 6> everyDirection() {
    return {&kDirections[0], &kDirections[1], &kDirections[2], &kDirections[3], &kDirections[4], &kDirections[5]};
}

enum class SpreadType : std::uint8_t { SamePosition, SamePlane, WrapAround };

enum class SculkBehaviour : std::uint8_t { Default, Sculk, Vein };

struct SculkStates {
    std::int32_t sculk;
    std::int32_t vein;
    std::int32_t veinWaterlogged;
    std::int32_t catalyst;
    std::int32_t sensor;
    std::int32_t sensorWaterlogged;
    std::int32_t shrieker;
    std::int32_t shriekerWaterlogged;
};

[[nodiscard]] const SculkStates& states();

inline constexpr std::uint32_t kFaces = 0x3F;
inline constexpr std::uint32_t kWater = 1U << 6;
inline constexpr std::uint32_t kSculk = 1U << 7;
inline constexpr std::uint32_t kVein = 1U << 8;
inline constexpr std::uint32_t kGrowth = 1U << 9;
inline constexpr std::uint32_t kNonSturdy = 1U << 10;
inline constexpr std::uint32_t kVeinSupport = 1U << 11;
inline constexpr std::uint32_t kSpreadForbidden = 1U << 12;
inline constexpr std::uint32_t kReplaceable = 1U << 13;
inline constexpr std::uint32_t kReplaceableWorldGen = 1U << 14;

[[nodiscard]] constexpr std::uint32_t faceBit(const Direction& direction) {
    return 1U << kDirections[direction.oppositeIndex].oppositeIndex;
}

/// What the spread asks of a block state, faces included, as the bits above.
[[nodiscard]] std::uint32_t traitsOf(std::int32_t stateId);

[[nodiscard]] std::int32_t veinWith(std::uint32_t faces, bool waterlogged);

[[nodiscard]] bool isWaterBlock(std::int32_t stateId);

[[nodiscard]] bool hasSourceWater(std::int32_t stateId);

[[nodiscard]] DecorationPos offsetBy(const DecorationPos& position, const Direction& direction);

[[nodiscard]] std::int32_t manhattanDistance(const DecorationPos& a, const DecorationPos& b);

/// parity: `Util.shuffle`, the Fisher-Yates vanilla runs over its direction lists.
template <typename Values>
void shuffle(Values& values, random::RandomSource& random) {
    for (auto size = static_cast<std::int32_t>(values.size()); size >= 2; --size) {
        const std::int32_t swapTo = random.nextInt(size);
        std::swap(values[static_cast<std::size_t>(size - 1)], values[static_cast<std::size_t>(swapTo)]);
    }
}

class SculkRegion {
public:
    SculkRegion(Chunk& chunk, ExternalStateReader externalBlockState)
        : chunk_(&chunk), externalBlockState_(std::move(externalBlockState)) {}

    [[nodiscard]] Chunk& chunk() const noexcept { return *chunk_; }

    [[nodiscard]] std::optional<std::int32_t> get(const DecorationPos& position) const;

    void set(const DecorationPos& position, std::int32_t stateId);

    [[nodiscard]] std::uint32_t traitsAt(const DecorationPos& position) const;

    [[nodiscard]] bool isAirOrWaterBlock(const DecorationPos& position) const;

    [[nodiscard]] static bool isAirOrWaterBlock(std::int32_t stateId);

    [[nodiscard]] static bool isAirOrWaterFluid(std::int32_t stateId);

    [[nodiscard]] static bool isVein(std::int32_t stateId);

    [[nodiscard]] static SculkBehaviour behaviour(std::int32_t stateId);

    [[nodiscard]] bool canSpreadFrom(const DecorationPos& position) const;

    [[nodiscard]] static bool isReplaceableForVein(std::int32_t stateId);

    [[nodiscard]] bool hasSturdyFace(const DecorationPos& position, const Direction& face) const;

    [[nodiscard]] bool hasFullCollision(const DecorationPos& position) const;

    [[nodiscard]] static bool hasFace(std::int32_t stateId, const Direction& direction);

    [[nodiscard]] std::optional<std::int32_t> withFace(std::int32_t oldStateId, const DecorationPos& position,
                                                       const Direction& direction) const;

private:
    Chunk* chunk_;
    ExternalStateReader externalBlockState_;
    ExternalWrites externalWrites_;
};

struct SpreadPosition {
    DecorationPos position;
    const Direction* face;
};

[[nodiscard]] SpreadPosition spreadPosition(const DecorationPos& source, const Direction& spreadDirection,
                                            const Direction& startingFace, SpreadType type);

[[nodiscard]] bool canSpreadInto(const SculkRegion& region, const DecorationPos& source, const SpreadPosition& spread);

std::int32_t spreadAll(SculkRegion& region, std::int32_t sourceStateId, const DecorationPos& source,
                       bool sameSpaceOnly);

void dischargeVein(SculkRegion& region, const DecorationPos& position, std::int32_t initialStateId);

bool placeMultifaceGrowth(SculkRegion& region, random::RandomSource& random, const DecorationPos& origin);

} // namespace basalt::server::world::terrain::decoration::sculk
