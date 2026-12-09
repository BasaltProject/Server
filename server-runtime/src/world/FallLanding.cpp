#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/runtime/world/FallLanding.hpp>
#include <basalt/server/runtime/world/Fluids.hpp>

#include <algorithm>
#include <cmath>
#include <map>
#include <string>

namespace basalt::server::runtime::world::fallLanding {
namespace {

/// parity: `BlockBehaviour.Properties.fallDistanceReduction`.
constexpr double kHalfReduction = 0.5;

/// parity: `HayBlock.fallOn` and `HoneyBlock.fallOn`, a fifth of the damage.
constexpr float kSoftLanding = 0.2F;

/// parity: `PointedDripstoneBlock.fallOn`.
constexpr double kSpikeExtra = 2.5;
constexpr float kSpikeMultiplier = 2.0F;

/// parity: `calculateFallPower`'s epsilon.
constexpr double kEpsilon = 1.0E-6;

} // namespace

Passage
crossed(const std::function<std::optional<std::int32_t>(std::int32_t x, std::int32_t y, std::int32_t z)>& blockAt,
        double x, double z, double fromY, double toY) {
    Passage passage;
    const auto blockX = static_cast<std::int32_t>(std::floor(x));
    const auto blockZ = static_cast<std::int32_t>(std::floor(z));
    const auto top = static_cast<std::int32_t>(std::floor(std::max(fromY, toY)));
    for (auto y = static_cast<std::int32_t>(std::floor(std::min(fromY, toY))); y <= top; ++y) {
        const std::optional<std::int32_t> state = blockAt(blockX, y, blockZ);
        if (!state.has_value()) {
            continue;
        }
        const Submersion fluid = fluids::of(*state);
        passage.water = passage.water || fluid == Submersion::Water;
        passage.lava = passage.lava || fluid == Submersion::Lava;
        const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(*state);
        if (block == nullptr) {
            continue;
        }
        const std::string_view path = block->path();
        passage.resetting = passage.resetting || path == "cobweb" || path == "sweet_berry_bush" || path == "ladder" ||
                            path == "scaffolding" || path.ends_with("vine") || path.ends_with("vines") ||
                            path.ends_with("vines_plant");
    }
    return passage;
}

bool isSilentBouncer(const wire::common::Identifier& entityType) {
    return entityType.path() == "item" || entityType.path() == "tnt";
}

Landing of(std::int32_t stateId, bool suppressingBounce) {
    const wire::common::Identifier* block = registry::blockStateDefinitions::blockOf(stateId);
    if (block == nullptr) {
        return {};
    }
    const std::string_view path = block->path();
    if ((path.ends_with("_bed") && path != "straw_bed") || path == "shelf_mushroom") {
        return Landing{.distanceScale = 1.0 - kHalfReduction};
    }
    if (path == "hay_block" || path == "honey_block") {
        return Landing{.damageMultiplier = kSoftLanding};
    }
    // parity: `SlimeBlock.fallOn`.
    if (path == "slime_block") {
        return suppressingBounce ? Landing{} : Landing{.damageMultiplier = 0.0F};
    }
    if (path == "pointed_dripstone" || path == "icicle") {
        const std::map<std::string, std::string> properties = registry::blockStateDefinitions::propertiesOf(stateId);
        const auto direction = properties.find("vertical_direction");
        const auto thickness = properties.find("thickness");
        if (direction != properties.end() && direction->second == "up" && thickness != properties.end() &&
            thickness->second == "tip") {
            return Landing{.extraDistance = kSpikeExtra, .damageMultiplier = kSpikeMultiplier, .stalagmite = true};
        }
    }
    return {};
}

std::int32_t damage(double fallDistance, const Landing& landing, double safeFallDistance, double fallDamageMultiplier) {
    const double distance = (fallDistance * landing.distanceScale) + landing.extraDistance;
    const double power = distance + kEpsilon - safeFallDistance;
    return static_cast<std::int32_t>(
        std::floor(power * static_cast<double>(landing.damageMultiplier) * fallDamageMultiplier));
}

} // namespace basalt::server::runtime::world::fallLanding
