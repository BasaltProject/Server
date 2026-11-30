#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/FoxGoals.hpp>
#include <basalt/server/runtime/entity/ai/GoalSelector.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/MobContext.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <cmath>
#include <cstdint>
#include <string_view>

namespace basalt::server::runtime::entity::ai {
namespace {

constexpr double kEyeShare = 0.85;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

/// parity: `AABB.intersects` of this box inflated and the other one.
[[nodiscard]] bool within(const ServerEntity& mob, const ServerEntity& other, double sideways, double upwards) {
    const double reach = ((mob.width() + other.width()) / 2.0) + sideways;
    return std::abs(other.x - mob.x) < reach && std::abs(other.z - mob.z) < reach &&
           other.y < mob.y + mob.height() + upwards && other.y + other.height() > mob.y - upwards;
}

/// parity: `Mob.isPanicking`, a panic goal running.
[[nodiscard]] bool panicking(const ServerEntity& mob) {
    return mob.goals != nullptr && mob.goals->isRunning([](const Goal& goal) { return goal.panics(); });
}

/// parity: `Fox.clearStates`.
void clearFoxStates(ServerEntity& mob) {
    if (mob.type().path() != "fox") {
        return;
    }
    mob.foxFlags = static_cast<std::uint8_t>(
        mob.foxFlags & ~(foxFlags::kCrouching | foxFlags::kInterested | foxFlags::kPouncing | foxFlags::kDefending));
    mob.sleeping = false;
}

[[nodiscard]] bool defending(const ServerEntity& mob) {
    return mob.type().path() == "fox" && (mob.foxFlags & foxFlags::kDefending) != 0;
}

} // namespace

BreedGoal::BreedGoal(double speedModifier) : speedModifier_(speedModifier) {}

bool BreedGoal::canUse(MobContext& mob) {
    if (mob.mob.loveTicks <= 0) {
        return false;
    }
    constexpr double kRange = breeding::kPartnerRange;
    partner_ = nullptr;
    double bestDistance = 0.0;
    for (ServerEntity* candidate : mob.entities) {
        if (candidate == nullptr || !within(mob.mob, *candidate, kRange, kRange) ||
            !breeding::canMate(mob.mob, *candidate) || panicking(*candidate)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        if (distance <= kRange * kRange && (partner_ == nullptr || distance < bestDistance)) {
            partner_ = candidate;
            bestDistance = distance;
        }
    }
    return partner_ != nullptr && (mob.mob.type().path() != "panda" || pandaHasBamboo(mob));
}

/// parity: `PandaBreedGoal.canUse`: no young without bamboo within seven blocks, level or two above.
bool BreedGoal::pandaHasBamboo(MobContext& mob) {
    constexpr std::int32_t kReach = 7;
    constexpr std::int32_t kUnhappy = 32;
    constexpr std::int32_t kSulk = 600;
    if (mob.mob.pandaUnhappy > 0) {
        return false;
    }
    for (std::int32_t y = 0; y < 3; ++y) {
        for (std::int32_t x = -kReach; x <= kReach; ++x) {
            for (std::int32_t z = -kReach; z <= kReach; ++z) {
                const std::optional<std::int32_t> state =
                    mob.world.blockState(blockOf(mob.mob.x) + x, blockOf(mob.mob.y) + y, blockOf(mob.mob.z) + z);
                const wire::common::Identifier* block =
                    state.has_value() ? server::registry::blockStateDefinitions::blockOf(*state) : nullptr;
                if (block != nullptr && block->path() == "bamboo") {
                    return true;
                }
            }
        }
    }
    if (sulkOver_ <= mob.mob.tickCount) {
        mob.mob.pandaUnhappy = kUnhappy;
        sulkOver_ = mob.mob.tickCount + kSulk;
    }
    return false;
}

bool BreedGoal::canContinueToUse(MobContext& /*mob*/) {
    return partner_ != nullptr && !partner_->removed && !partner_->dying && partner_->loveTicks > 0 &&
           loveTime_ < breeding::kCourtshipTicks && !panicking(*partner_);
}

void BreedGoal::start(MobContext& mob) { clearFoxStates(mob.mob); }

void BreedGoal::stop(MobContext& /*mob*/) {
    partner_ = nullptr;
    loveTime_ = 0;
}

void BreedGoal::tick(MobContext& mob) {
    if (partner_ == nullptr) {
        return;
    }
    lookControl::lookAt(mob.mob, partner_->x, partner_->y + (partner_->height() * kEyeShare), partner_->z, 10.0F);
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, partner_->x, partner_->y, partner_->z, speedModifier_));
    if (++loveTime_ >= breeding::kCourtshipTicks &&
        mob.distanceSquaredTo(partner_->x, partner_->y, partner_->z) < breeding::kBreedDistanceSquared) {
        mob.actions.breed(mob.mob, *partner_);
    }
}

FollowParentGoal::FollowParentGoal(double speedModifier) : speedModifier_(speedModifier) {}

bool FollowParentGoal::canUse(MobContext& mob) {
    constexpr double kScan = 8.0;
    constexpr double kScanUp = 4.0;
    constexpr double kTooClose = 9.0;
    if (mob.mob.age >= 0 || defending(mob.mob)) {
        return false;
    }
    parent_ = nullptr;
    double bestDistance = 0.0;
    // parity: `getEntitiesOfClass`, which counts a trader llama as a llama.
    const bool llama = mob.mob.type().path() == "llama";
    for (ServerEntity* candidate : mob.entities) {
        if (candidate == nullptr || candidate == &mob.mob || candidate->age < 0 || candidate->removed ||
            (candidate->type() != mob.mob.type() && !(llama && candidate->type().path() == "trader_llama")) ||
            !within(mob.mob, *candidate, kScan, kScanUp)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        if (parent_ == nullptr || distance <= bestDistance) {
            bestDistance = distance;
            parent_ = candidate;
        }
    }
    return parent_ != nullptr && bestDistance >= kTooClose;
}

bool FollowParentGoal::canContinueToUse(MobContext& mob) {
    constexpr double kTooClose = 9.0;
    constexpr double kTooFar = 256.0;
    if (parent_ == nullptr || mob.mob.age >= 0 || parent_->removed || parent_->dying || defending(mob.mob)) {
        return false;
    }
    const double distance = mob.distanceSquaredTo(parent_->x, parent_->y, parent_->z);
    return distance >= kTooClose && distance <= kTooFar;
}

void FollowParentGoal::start(MobContext& mob) {
    clearFoxStates(mob.mob);
    repathCooldown_ = 0;
}

void FollowParentGoal::stop(MobContext& /*mob*/) { parent_ = nullptr; }

void FollowParentGoal::tick(MobContext& mob) {
    if (parent_ == nullptr || --repathCooldown_ > 0) {
        return;
    }
    repathCooldown_ = adjustedTickDelay(10);
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, parent_->x, parent_->y, parent_->z, speedModifier_));
}

} // namespace basalt::server::runtime::entity::ai
