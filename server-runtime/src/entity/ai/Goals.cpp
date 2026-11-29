#include <basalt/server/registry/BlockFluids.hpp>
#include <basalt/server/registry/BlockShapes.hpp>
#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/runtime/config/MobsConfig.hpp>
#include <basalt/server/runtime/entity/Breeding.hpp>
#include <basalt/server/runtime/entity/FoxTrust.hpp>
#include <basalt/server/runtime/entity/LivingMovement.hpp>
#include <basalt/server/runtime/entity/MobBrain.hpp>
#include <basalt/server/runtime/entity/MobMisc.hpp>
#include <basalt/server/runtime/entity/Pandas.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/ai/Controls.hpp>
#include <basalt/server/runtime/entity/ai/Goals.hpp>
#include <basalt/server/runtime/entity/ai/RandomPos.hpp>
#include <basalt/server/runtime/world/WorldState.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <optional>
#include <utility>

namespace basalt::server::runtime::entity::ai {
namespace {

namespace reg = server::registry;

constexpr double kPlayerEye = 1.62;
constexpr double kEyeShare = 0.85;

[[nodiscard]] std::int32_t blockOf(double coordinate) { return static_cast<std::int32_t>(std::floor(coordinate)); }

[[nodiscard]] std::string_view blockPathAt(world::WorldState& world, std::int32_t x, std::int32_t y, std::int32_t z) {
    const std::optional<std::int32_t> state = world.blockState(x, y, z);
    if (!state.has_value()) {
        return {};
    }
    const wire::common::Identifier* block = reg::blockStateDefinitions::blockOf(*state);
    return block == nullptr ? std::string_view{} : std::string_view{block->path()};
}

/// parity: `LivingEntity.aiStep` jumping: `jumpInLiquid` unless it stands in a shallow one.
void swimUpOrJump(MobContext& mob) {
    const auto fluidAt = [&mob](double y) {
        const std::string_view path = blockPathAt(mob.world, blockOf(mob.mob.x), blockOf(y), blockOf(mob.mob.z));
        return path == "water" || path == "lava";
    };
    constexpr double kShallow = 0.4;
    if (fluidAt(mob.mob.y) && (!mob.mob.onGround || fluidAt(mob.mob.y + kShallow + 0.6))) {
        mob.mob.velocityY += static_cast<double>(0.04F);
        return;
    }
    livingMovement::jump(mob.world, mob.mob);
}

} // namespace

std::optional<TargetView> targetOf(const MobContext& mob) {
    if (!mob.mob.targetId.has_value()) {
        return std::nullopt;
    }
    const std::int32_t id = *mob.mob.targetId;
    if (const PlayerView* player = mob.playerById(id); player != nullptr) {
        if (!player->targetable) {
            return std::nullopt;
        }
        return TargetView{.playerId = player->entityId,
                          .x = player->x,
                          .y = player->y,
                          .z = player->z,
                          .width = player->width,
                          .height = player->height};
    }
    ServerEntity* entity = mob.entityById(id);
    if (entity == nullptr || entity->removed) {
        return std::nullopt;
    }
    return TargetView{.entity = entity,
                      .x = entity->x,
                      .y = entity->y,
                      .z = entity->z,
                      .width = entity->width(),
                      .height = entity->height()};
}

bool FloatGoal::canUse(MobContext& mob) {
    const std::string_view path = blockPathAt(mob.world, blockOf(mob.mob.x), blockOf(mob.mob.y), blockOf(mob.mob.z));
    return path == "water" || path == "lava";
}

void FloatGoal::tick(MobContext& mob) {
    // parity: `FloatGoal.tick`, four times out of five.
    if (mob.random.nextFloat() < 0.8F) {
        swimUpOrJump(mob);
    }
}

RandomStrollGoal::RandomStrollGoal(double speedModifier, std::int32_t interval, bool defaultPos)
    : speedModifier_(speedModifier), interval_(interval), defaultPos_(defaultPos) {}

bool RandomStrollGoal::canUse(MobContext& mob) {
    const mobMisc::State* held = mobMisc::peek(mob.mob);
    const bool triggered = held != nullptr && held->strollTriggered;
    // parity: a mob nobody has been near for five seconds stops wandering.
    if (!triggered && (mob.mob.idleTicks >= 100 || mob.random.nextInt(reducedTickDelay(interval_)) != 0)) {
        return false;
    }
    if (triggered) {
        mobMisc::of(mob.mob).strollTriggered = false;
    }
    wanted_ = defaultPos_ ? randomPos::defaultPos(mob.world, mob.mob, mob.random, 10, 7)
                          : mobBrain::strollTarget(mob.world, mob.mob, mob.random);
    return wanted_.has_value();
}

bool RandomStrollGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void RandomStrollGoal::start(MobContext& mob) {
    if (wanted_.has_value()) {
        static_cast<void>(
            navigation::moveTo(mob.world, mob.mob, (*wanted_)[0], (*wanted_)[1], (*wanted_)[2], speedModifier_));
    }
}

void RandomStrollGoal::stop(MobContext& mob) { navigation::stop(mob.mob); }

LookAtPlayerGoal::LookAtPlayerGoal(double lookDistance, float probability)
    : lookDistance_(lookDistance), probability_(probability) {}

bool LookAtPlayerGoal::canUse(MobContext& mob) {
    if (mob.random.nextFloat() >= probability_) {
        return false;
    }
    // parity: `LookAtPlayerGoal.lookAtContext`: any player in sight but a spectator.
    lookAt_.reset();
    double best = lookDistance_ * lookDistance_;
    for (const PlayerView& player : mob.players) {
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (!player.spectator && distance <= best && mob.canSee(player)) {
            best = distance;
            lookAt_ = player.entityId;
        }
    }
    return lookAt_.has_value();
}

bool LookAtPlayerGoal::canContinueToUse(MobContext& mob) {
    const PlayerView* player = lookAt_.has_value() ? mob.playerById(*lookAt_) : nullptr;
    if (player == nullptr || mob.distanceSquaredTo(player->x, player->y, player->z) > lookDistance_ * lookDistance_) {
        return false;
    }
    return lookTime_ > 0;
}

void LookAtPlayerGoal::start(MobContext& mob) { lookTime_ = adjustedTickDelay(40 + mob.random.nextInt(40)); }

void LookAtPlayerGoal::stop(MobContext& /*mob*/) { lookAt_.reset(); }

void LookAtPlayerGoal::tick(MobContext& mob) {
    const PlayerView* player = lookAt_.has_value() ? mob.playerById(*lookAt_) : nullptr;
    if (player == nullptr) {
        return;
    }
    lookControl::lookAt(mob.mob, player->x, player->y + kPlayerEye, player->z);
    lookTime_--;
}

bool RandomLookAroundGoal::canUse(MobContext& mob) { return mob.random.nextFloat() < 0.02F; }

bool RandomLookAroundGoal::canContinueToUse(MobContext& /*mob*/) { return lookTime_ >= 0; }

void RandomLookAroundGoal::start(MobContext& mob) {
    const double angle = 2.0 * std::numbers::pi * mob.random.nextDouble();
    relX_ = std::cos(angle);
    relZ_ = std::sin(angle);
    lookTime_ = 20 + mob.random.nextInt(20);
}

void RandomLookAroundGoal::tick(MobContext& mob) {
    lookTime_--;
    lookControl::lookAt(mob.mob, mob.mob.x + relX_, mob.mob.y + mob.mob.height() * kEyeShare, mob.mob.z + relZ_);
}

namespace {

[[nodiscard]] double temptRangeOf(const ServerEntity& mob) {
    constexpr double kTemptRange = 10.0;
    return mob.tuning != nullptr ? mob.attributeWithModifiers("minecraft:tempt_range") : kTemptRange;
}

[[nodiscard]] bool temptedBy(const std::set<std::string, std::less<>>& items, const ServerEntity& mob,
                             const wire::common::Identifier& held) {
    if (mob.tuning == nullptr || !mob.tuning->breedingItems.has_value()) {
        return items.contains(held.path());
    }
    return std::ranges::find(*mob.tuning->breedingItems, held.toString()) != mob.tuning->breedingItems->end();
}

} // namespace

TemptGoal::TemptGoal(double speedModifier, std::set<std::string, std::less<>> items, double stopDistance)
    : speedModifier_(speedModifier), items_(std::move(items)), stopDistance_(stopDistance) {}

bool TemptGoal::canUse(MobContext& mob) {
    if (calmDown_ > 0) {
        --calmDown_;
        return false;
    }
    // parity: `Attributes.TEMPT_RANGE`, ten blocks for everything that has it.
    const double kTemptRange = temptRangeOf(mob.mob);
    player_.reset();
    double bestDistance = kTemptRange * kTemptRange;
    for (const PlayerView& player : mob.players) {
        // parity: `TemptGoal.TEMPT_TARGETING` is not combat, so a creative player tempts too.
        if (player.spectator || !player.heldItem.has_value() || !temptedBy(items_, mob.mob, *player.heldItem)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
        if (distance > bestDistance) {
            continue;
        }
        bestDistance = distance;
        player_ = player.entityId;
    }
    return player_.has_value();
}

bool TemptGoal::canContinueToUse(MobContext& mob) {
    const double kTemptRange = temptRangeOf(mob.mob);
    const PlayerView* holder = player_.has_value() ? mob.playerById(*player_) : nullptr;
    if (holder == nullptr || !holder->heldItem.has_value() || !temptedBy(items_, mob.mob, *holder->heldItem)) {
        return false;
    }
    return mob.distanceSquaredTo(holder->x, holder->y, holder->z) <= kTemptRange * kTemptRange;
}

void TemptGoal::stop(MobContext& mob) {
    // parity: `TemptGoal.stop`, a hundred ticks of `calmDown`.
    calmDown_ = reducedTickDelay(100);
    player_.reset();
    navigation::stop(mob.mob);
}

void TemptGoal::tick(MobContext& mob) {
    const PlayerView* holder = player_.has_value() ? mob.playerById(*player_) : nullptr;
    if (holder == nullptr) {
        return;
    }
    lookControl::lookAt(mob.mob, holder->x, holder->y + kPlayerEye, holder->z, 40.0F);
    if (mob.distanceSquaredTo(holder->x, holder->y, holder->z) < stopDistance_ * stopDistance_) {
        navigation::stop(mob.mob);
    } else {
        static_cast<void>(navigation::moveTo(mob.world, mob.mob, holder->x, holder->y, holder->z, speedModifier_));
    }
}

BreedGoal::BreedGoal(double speedModifier) : speedModifier_(speedModifier) {}

bool BreedGoal::canUse(MobContext& mob) {
    if (mob.mob.loveTicks <= 0) {
        return false;
    }
    partner_ = nullptr;
    double bestDistance = 0.0;
    for (ServerEntity* candidate : mob.entities) {
        if (candidate == nullptr || !breeding::canMate(mob.mob, *candidate)) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        if (partner_ == nullptr || distance < bestDistance) {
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
                if (blockPathAt(mob.world, blockOf(mob.mob.x) + x, blockOf(mob.mob.y) + y, blockOf(mob.mob.z) + z) ==
                    "bamboo") {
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

bool BreedGoal::canContinueToUse(MobContext& mob) {
    return partner_ != nullptr && !partner_->removed && mob.mob.loveTicks > 0 && partner_->loveTicks > 0;
}

void BreedGoal::start(MobContext& /*mob*/) { loveTime_ = 0; }

void BreedGoal::stop(MobContext& mob) {
    partner_ = nullptr;
    loveTime_ = 0;
    navigation::stop(mob.mob);
}

void BreedGoal::tick(MobContext& mob) {
    if (partner_ == nullptr) {
        return;
    }
    lookControl::lookAt(mob.mob, partner_->x, partner_->y + partner_->height() * kEyeShare, partner_->z, 10.0F);
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, partner_->x, partner_->y, partner_->z, speedModifier_));
    loveTime_++;
}

FollowParentGoal::FollowParentGoal(double speedModifier) : speedModifier_(speedModifier) {}

bool FollowParentGoal::canUse(MobContext& mob) {
    constexpr double kFollowRange = 8.0;
    if (mob.mob.age >= 0) {
        return false;
    }
    parent_ = nullptr;
    double bestDistance = kFollowRange * kFollowRange;
    for (ServerEntity* candidate : mob.entities) {
        if (candidate == nullptr || candidate == &mob.mob || candidate->type() != mob.mob.type() ||
            candidate->age < 0 || candidate->removed) {
            continue;
        }
        const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
        if (distance > bestDistance) {
            continue;
        }
        bestDistance = distance;
        parent_ = candidate;
    }
    return parent_ != nullptr;
}

bool FollowParentGoal::canContinueToUse(MobContext& mob) {
    constexpr double kFollowRange = 8.0;
    constexpr double kStopRange = 3.0;
    if (parent_ == nullptr || mob.mob.age >= 0 || parent_->removed) {
        return false;
    }
    const double distance = mob.distanceSquaredTo(parent_->x, parent_->y, parent_->z);
    return distance >= kStopRange * kStopRange && distance <= kFollowRange * kFollowRange;
}

void FollowParentGoal::start(MobContext& /*mob*/) { repathCooldown_ = 0; }

void FollowParentGoal::stop(MobContext& mob) {
    parent_ = nullptr;
    navigation::stop(mob.mob);
}

void FollowParentGoal::tick(MobContext& mob) {
    bool gate1 = parent_ == nullptr;
    if (!gate1) {
        gate1 = --repathCooldown_ > 0;
    }
    if (gate1) {
        return;
    }
    repathCooldown_ = adjustedTickDelay(10);
    static_cast<void>(navigation::moveTo(mob.world, mob.mob, parent_->x, parent_->y, parent_->z, speedModifier_));
}

bool EatBlockGoal::canUse(MobContext& mob) {
    // parity: `EatBlockGoal`, one roll in a thousand for a grown sheep and fifty for a lamb.
    if (mob.random.nextInt(mob.mob.age < 0 ? 50 : 1000) != 0) {
        return false;
    }
    const std::int32_t x = blockOf(mob.mob.x);
    const std::int32_t y = blockOf(mob.mob.y);
    const std::int32_t z = blockOf(mob.mob.z);
    return blockPathAt(mob.world, x, y - 1, z) == "grass_block" || blockPathAt(mob.world, x, y, z) == "short_grass";
}

bool EatBlockGoal::canContinueToUse(MobContext& /*mob*/) { return eatTicks_ > 0; }

void EatBlockGoal::start(MobContext& mob) {
    eatTicks_ = 40;
    navigation::stop(mob.mob);
}

void EatBlockGoal::stop(MobContext& /*mob*/) { eatTicks_ = 0; }

void EatBlockGoal::tick(MobContext& mob) {
    eatTicks_ = std::max(0, eatTicks_ - 1);
    if (eatTicks_ != 4) {
        return;
    }
    mob.actions.eatGrass(mob.mob);
}

AvoidEntityGoal::AvoidEntityGoal(std::set<std::string, std::less<>> avoided, double distance, double walkSpeed,
                                 double sprintSpeed)
    : avoided_(std::move(avoided)), distance_(distance), walkSpeed_(walkSpeed), sprintSpeed_(sprintSpeed) {
    for (const std::string& name : avoided_) {
        key_ += name;
        key_ += ',';
    }
}

AvoidEntityGoal::AvoidEntityGoal(PlayersTag rules, double distance, double walkSpeed, double sprintSpeed)
    : distance_(distance), walkSpeed_(walkSpeed), sprintSpeed_(sprintSpeed), players_(true), playerRules_(rules) {}

bool AvoidEntityGoal::canUse(MobContext& mob) {
    threat_ = nullptr;
    playerThreat_.reset();
    double bestDistance = distance_ * distance_;
    if (playerRules_.worriedPandaOnly && (pandas::variant(mob.mob) != "worried" || !pandas::canAct(mob.mob))) {
        return false;
    }
    if (playerRules_.onlyWild && mob.mob.owner.has_value()) {
        return false;
    }
    if (players_) {
        // parity: `Level.getNearestPlayer` with `NO_SPECTATORS`, which a creative player still is.
        for (const PlayerView& player : mob.players) {
            if (player.spectator || (playerRules_.survivalOnly && (!player.targetable || !mob.canSee(player))) ||
                (playerRules_.foxStrangersOnly && foxTrust::trusts(mob.mob, player.uuid))) {
                continue;
            }
            const double distance = mob.distanceSquaredTo(player.x, player.y, player.z);
            if (distance > bestDistance) {
                continue;
            }
            bestDistance = distance;
            playerThreat_ = std::array<double, 3>{player.x, player.y, player.z};
        }
    } else {
        const world::EntityRegistry::Matches avoidable =
            mob.world.entitySnapshotMatching(mob.entities, key_, [this](const ServerEntity& candidate) {
                return avoided_.contains(candidate.type().path());
            });
        for (ServerEntity* candidate : *avoidable) {
            if (candidate == nullptr || candidate->removed) {
                continue;
            }
            const double distance = mob.distanceSquaredTo(candidate->x, candidate->y, candidate->z);
            if (distance > bestDistance) {
                continue;
            }
            bestDistance = distance;
            threat_ = candidate;
        }
    }
    if (threat_ == nullptr && !playerThreat_.has_value()) {
        return false;
    }
    // parity: `DefaultRandomPos.getPosAway(mob, 16, 7, threatPos)`.
    const std::optional<std::array<double, 3>> away = randomPos::defaultPosAway(
        mob.world, mob.mob, mob.random, 16, 7,
        threat_ != nullptr ? std::array<double, 3>{threat_->x, threat_->y, threat_->z} : *playerThreat_);
    if (!away.has_value()) {
        return false;
    }
    // parity: `AvoidEntityGoal.canUse`, no spot that would leave it nearer the threat than it stands.
    const std::array<double, 3> threat =
        threat_ != nullptr ? std::array<double, 3>{threat_->x, threat_->y, threat_->z} : *playerThreat_;
    const auto apart = [&threat](double x, double y, double z) {
        return ((x - threat[0]) * (x - threat[0])) + ((y - threat[1]) * (y - threat[1])) +
               ((z - threat[2]) * (z - threat[2]));
    };
    if (apart((*away)[0], (*away)[1], (*away)[2]) < apart(mob.mob.x, mob.mob.y, mob.mob.z)) {
        return false;
    }
    wanted_ = away;
    return true;
}

bool AvoidEntityGoal::canContinueToUse(MobContext& mob) { return !navigation::isDone(mob.mob); }

void AvoidEntityGoal::start(MobContext& mob) {
    if (wanted_.has_value()) {
        static_cast<void>(
            navigation::moveTo(mob.world, mob.mob, (*wanted_)[0], (*wanted_)[1], (*wanted_)[2], walkSpeed_));
    }
}

void AvoidEntityGoal::tick(MobContext& mob) {
    constexpr double kSprintRange = 7.0;
    std::optional<std::array<double, 3>> at = playerThreat_;
    if (threat_ != nullptr) {
        at = std::array<double, 3>{threat_->x, threat_->y, threat_->z};
    }
    if (!at.has_value()) {
        return;
    }
    // parity: it breaks into a run once whatever it is avoiding is close.
    mob.mob.moveSpeed =
        mob.distanceSquaredTo((*at)[0], (*at)[1], (*at)[2]) < kSprintRange * kSprintRange ? sprintSpeed_ : walkSpeed_;
}

void AvoidEntityGoal::stop(MobContext& mob) {
    threat_ = nullptr;
    playerThreat_.reset();
    navigation::stop(mob.mob);
}

LeapAtTargetGoal::LeapAtTargetGoal(double height) : height_(height) {}

bool LeapAtTargetGoal::canUse(MobContext& mob) {
    constexpr double kMinRange = 4.0;
    constexpr double kMaxRange = 16.0;
    if (!mob.mob.onGround) {
        return false;
    }
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return false;
    }
    const double distance = mob.distanceSquaredTo(target->x, target->y, target->z);
    if (distance < kMinRange || distance > kMaxRange) {
        return false;
    }
    return mob.random.nextInt(reducedTickDelay(5)) == 0;
}

bool LeapAtTargetGoal::canContinueToUse(MobContext& mob) { return !mob.mob.onGround; }

void LeapAtTargetGoal::start(MobContext& mob) {
    constexpr double kLeapSpeed = 0.4;
    constexpr double kKeptSpeed = 0.2;
    const std::optional<TargetView> target = targetOf(mob);
    if (!target.has_value()) {
        return;
    }
    double dx = target->x - mob.mob.x;
    double dz = target->z - mob.mob.z;
    const double length = std::sqrt(dx * dx + dz * dz);
    if (length < 1.0e-4) {
        return;
    }
    dx = dx / length * kLeapSpeed + mob.mob.velocityX * kKeptSpeed;
    dz = dz / length * kLeapSpeed + mob.mob.velocityZ * kKeptSpeed;
    mob.mob.velocityX = dx;
    mob.mob.velocityZ = dz;
    // parity: `LeapAtTargetGoal` keeps it grounded for this move, whose friction cuts the leap short.
    mob.mob.velocityY = height_;
}

namespace {

/// parity: `Creeper.isIgnited`, which swells it whatever it targets.
[[nodiscard]] bool ignited(const ServerEntity& creeper) {
    const mobMisc::State* misc = mobMisc::peek(creeper);
    return misc != nullptr && misc->creeperIgnited;
}

} // namespace

bool SwellGoal::canUse(MobContext& mob) {
    constexpr double kSwellRange = 9.0;
    if (mob.mob.swell > 0 || ignited(mob.mob)) {
        return true;
    }
    const std::optional<TargetView> target = targetOf(mob);
    return target.has_value() && mob.distanceSquaredTo(target->x, target->y, target->z) < kSwellRange;
}

void SwellGoal::start(MobContext& mob) { navigation::stop(mob.mob); }

void SwellGoal::tick(MobContext& mob) {
    // parity: `Creeper`'s own three blocks to start, seven to stop, and thirty ticks of fuse.
    constexpr double kStopRange = 49.0;
    constexpr std::int32_t kMaxSwell = 30;
    const std::optional<TargetView> target = targetOf(mob);
    // parity: `SwellGoal.tick`, which also lets the fuse die when the target is out of sight.
    const bool lost =
        !target.has_value() || mob.distanceSquaredTo(target->x, target->y, target->z) > kStopRange ||
        !(target->playerId.has_value() ? mob.canSee(*mob.playerById(*target->playerId)) : mob.canSee(*target->entity));
    const std::int32_t direction = !ignited(mob.mob) && lost ? -1 : 1;
    if (direction > 0 && mob.mob.swell == 0) {
        mob.actions.primeCreeper(mob.mob);
    }
    mob.mob.swell = std::max(0, mob.mob.swell + direction);
    if (mob.mob.swell < kMaxSwell) {
        return;
    }
    mob.mob.swell = kMaxSwell;
    mob.actions.explodeCreeper(mob.mob);
}

SwimAboutGoal::SwimAboutGoal(double push, bool claimsFlags) : push_(push), claimsFlags_(claimsFlags) {}

bool SwimAboutGoal::canUse(MobContext& mob) {
    // parity: `AbstractSchoolingFish.canRandomSwim`, which a follower does not.
    return !mobMisc::isSchooling(mob.mob) ||
           !mobMisc::isFollower(mob.mob, [&mob](std::int32_t id) { return mob.entityById(id); });
}

void SwimAboutGoal::tick(MobContext& mob) {
    // parity: the tenth of a block up or down a squid picks, and the ten blocks ahead it looks.
    constexpr double kRise = 0.1;
    constexpr std::int32_t kChangeInterval = 50;
    constexpr std::int32_t kIdleLimit = 100;
    constexpr double kLookAhead = 10.0;
    // parity: `Squid.aiStep` only pushes along its vector `isInWater`, which is the fluid state, so seagrass and kelp
    // count; out of it the mob just falls.
    const std::optional<std::int32_t> feetState = mob.world.blockState(
        static_cast<std::int32_t>(std::floor(mob.mob.x)), static_cast<std::int32_t>(std::floor(mob.mob.y)),
        static_cast<std::int32_t>(std::floor(mob.mob.z)));
    const bool wet = feetState.has_value() && reg::blockFluids::hasWaterFluid(*feetState);
    if (!wet && claimsFlags_) {
        mob.mob.velocityX = 0.0;
        mob.mob.velocityZ = 0.0;
        return;
    }
    if (!wet) {
        // Squid: `MobActionSystem::travelMob` owns its out-of-water physics.
        return;
    }
    if (mob.mob.idleTicks > kIdleLimit) {
        mob.mob.squidVectorX = 0.0;
        mob.mob.squidVectorY = 0.0;
        mob.mob.squidVectorZ = 0.0;
    } else if (mob.random.nextInt(reducedTickDelay(kChangeInterval)) == 0 ||
               (mob.mob.squidVectorX == 0.0 && mob.mob.squidVectorZ == 0.0)) {
        const auto angle = mob.random.nextFloat() * 2.0F * static_cast<float>(std::numbers::pi);
        mob.mob.squidVectorX = static_cast<double>(std::cos(angle)) * push_;
        mob.mob.squidVectorY = -kRise + static_cast<double>(mob.random.nextFloat()) * (2 * kRise);
        mob.mob.squidVectorZ = static_cast<double>(std::sin(angle)) * push_;
    }
    // The tadpole (`claimsFlags_`) swims on the vector itself; a squid only jets with it, see `travelMob`.
    if (claimsFlags_) {
        mob.mob.velocityX = mob.mob.squidVectorX;
        mob.mob.velocityY = mob.mob.squidVectorY;
        mob.mob.velocityZ = mob.mob.squidVectorZ;
    }
    // parity: `Squid.aiStep`'s own turn towards where it is going.
    lookControl::lookAt(mob.mob, mob.mob.x + mob.mob.squidVectorX * kLookAhead, mob.mob.y + mob.mob.squidVectorY,
                        mob.mob.z + mob.mob.squidVectorZ * kLookAhead);
}

bool SquidFleeGoal::canUse(MobContext& mob) {
    // parity: `SquidFleeGoal.canUse`, in water with an attacker from the last hundred ticks within ten blocks.
    constexpr std::int32_t kHurtMemoryTicks = 100;
    constexpr double kFleeRange = 10.0;
    const ServerEntity& self = mob.mob;
    if (!self.lastHurtByMob.has_value() || self.tickCount - self.lastHurtByMobTimestamp > kHurtMemoryTicks) {
        return false;
    }
    const std::optional<std::int32_t> feetState = mob.world.blockState(static_cast<std::int32_t>(std::floor(self.x)),
                                                                       static_cast<std::int32_t>(std::floor(self.y)),
                                                                       static_cast<std::int32_t>(std::floor(self.z)));
    if (!feetState.has_value() || !reg::blockFluids::hasWaterFluid(*feetState)) {
        return false;
    }
    if (const ServerEntity* attacker = mob.entityById(*self.lastHurtByMob); attacker != nullptr) {
        return mob.distanceSquaredTo(attacker->x, attacker->y, attacker->z) < kFleeRange * kFleeRange;
    }
    // parity: a player attacker is a `PlayerView`, not a `ServerEntity`.
    if (const PlayerView* attacker = mob.playerById(*self.lastHurtByMob); attacker != nullptr) {
        return mob.distanceSquaredTo(attacker->x, attacker->y, attacker->z) < kFleeRange * kFleeRange;
    }
    return false;
}

void SquidFleeGoal::tick(MobContext& mob) {
    constexpr double kFleeSpeed = 3.0;
    constexpr double kFalloffStart = 5.0;
    constexpr double kVectorDivisor = 20.0;
    std::array<double, 3> from{};
    if (const ServerEntity* attacker =
            mob.mob.lastHurtByMob.has_value() ? mob.entityById(*mob.mob.lastHurtByMob) : nullptr;
        attacker != nullptr) {
        from = {attacker->x, attacker->y, attacker->z};
    } else if (const PlayerView* player =
                   mob.mob.lastHurtByMob.has_value() ? mob.playerById(*mob.mob.lastHurtByMob) : nullptr;
               player != nullptr) {
        from = {player->x, player->y, player->z};
    } else {
        return;
    }
    double fleeX = mob.mob.x - from[0];
    double fleeY = mob.mob.y - from[1];
    double fleeZ = mob.mob.z - from[2];
    const std::optional<std::int32_t> state =
        mob.world.blockState(static_cast<std::int32_t>(std::floor(mob.mob.x + fleeX)),
                             static_cast<std::int32_t>(std::floor(mob.mob.y + fleeY)),
                             static_cast<std::int32_t>(std::floor(mob.mob.z + fleeZ)));
    if (!state.has_value()) {
        return;
    }
    const bool air = reg::blocks::isAir(*state);
    if (!reg::blockFluids::hasWaterFluid(*state) && !air) {
        return;
    }
    const double length = std::sqrt(fleeX * fleeX + fleeY * fleeY + fleeZ * fleeZ);
    if (length > 0.0) {
        // parity: vanilla calls `fleeTo.normalize()` and discards it, so the vector keeps its length.
        double scale = kFleeSpeed;
        if (length > kFalloffStart) {
            scale -= (length - kFalloffStart) / kFalloffStart;
        }
        if (scale > 0.0) {
            fleeX *= scale;
            fleeY *= scale;
            fleeZ *= scale;
        }
    }
    if (air) {
        fleeY = 0.0;
    }
    mob.mob.squidVectorX = fleeX / kVectorDivisor;
    mob.mob.squidVectorY = fleeY / kVectorDivisor;
    mob.mob.squidVectorZ = fleeZ / kVectorDivisor;
    // parity: the bubble particle every tenth tick is drawn client-side in vanilla.
}

bool HopAboutGoal::canUse(MobContext& mob) {
    const mobMisc::State* misc = mobMisc::peek(mob.mob);
    return misc == nullptr || misc->cubeWanders;
}

void HopAboutGoal::tick(MobContext& mob) {
    constexpr std::int32_t kTurnInterval = 40;
    constexpr float kTurnRate = 90.0F;
    constexpr float kTurnSpeed = 10.0F;
    constexpr std::int32_t kJumpDelayMin = 10;
    constexpr std::int32_t kJumpDelaySpread = 20;
    constexpr std::int32_t kAggressiveShare = 3;
    /// parity: `setWantedMovement(1.0)`, which is the whole of its speed and nothing more.
    constexpr double kForwardShare = 1.0;

    const std::optional<TargetView> target = targetOf(mob);
    if (target.has_value()) {
        lookControl::lookAt(mob.mob, target->x, target->y, target->z, kTurnSpeed);
        heading_ = mob.mob.headYaw;
    } else if (--nextTurn_ <= 0) {
        // parity: `CubeMobRandomDirectionGoal`, a new heading every few seconds.
        nextTurn_ = kTurnInterval + mob.random.nextInt(kTurnInterval);
        heading_ = mob.random.nextFloat() * 360.0F;
    }
    mob.mob.yaw = moveControl::rotlerp(mob.mob.yaw, heading_, kTurnRate);
    mob.mob.headYaw = mob.mob.yaw;
    // parity: `CubeMobFloatGoal`, up through water or lava.
    if (inWater(mob.world, mob.mob) && mob.random.nextFloat() < 0.8F) {
        mob.mob.velocityY += static_cast<double>(0.04F);
    }
    // parity: `CubeMobMoveControl.tick`.
    if (!mob.mob.onGround) {
        moveControl::setForward(mob.mob, kForwardShare);
        return;
    }
    if (--jumpDelay_ > 0) {
        return;
    }
    jumpDelay_ = kJumpDelayMin + mob.random.nextInt(kJumpDelaySpread);
    if (target.has_value()) {
        jumpDelay_ /= kAggressiveShare;
    }
    livingMovement::jump(mob.world, mob.mob);
    moveControl::setForward(mob.mob, kForwardShare);
}

} // namespace basalt::server::runtime::entity::ai
