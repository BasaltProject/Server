#include "DispenserSteps.hpp"

#include <basalt/server/registry/BlockStateDefinitions.hpp>
#include <basalt/server/registry/Blocks.hpp>
#include <basalt/server/registry/Entities.hpp>
#include <basalt/server/runtime/entity/DragonNavigation.hpp>
#include <basalt/server/runtime/entity/Horses.hpp>
#include <basalt/server/runtime/entity/Projectiles.hpp>
#include <basalt/server/runtime/entity/ServerEntity.hpp>
#include <basalt/server/runtime/entity/SulfurCubes.hpp>
#include <basalt/server/runtime/world/Buckets.hpp>
#include <basalt/server/runtime/world/MobBuckets.hpp>
#include <basalt/server/runtime/world/Rails.hpp>

namespace basalt::server::runtime::world::dispensers::detail {
namespace {

/// parity: `BoatDispenseItemBehavior`'s own `0.5625` clear of the block.
constexpr double kBoatClearance = 0.5625;
constexpr double kBoatLift = 1.125;

/// parity: `MinecartDispenseItemBehavior`'s `1.125`, an eighth past the square in front.
constexpr double kMinecartReach = 1.125;

/// parity: `Direction.toYRot`.
[[nodiscard]] float yawOf(BlockFace face) {
    switch (face) {
    case BlockFace::North:
        return 180.0F;
    case BlockFace::South:
        return 0.0F;
    case BlockFace::West:
        return 90.0F;
    case BlockFace::East:
    case BlockFace::Down:
    case BlockFace::Up:
        break;
    }
    return 270.0F;
}

[[nodiscard]] Outcome brush(const Shot& shot, const ItemStack& stack) {
    for (entity::ServerEntity* armadillo : shot.context.world.entities()) {
        if (!armadillo->removed && armadillo->type().path() == "armadillo" && inFront(shot, *armadillo) &&
            shot.hooks.brushArmadillo && shot.hooks.brushArmadillo(*armadillo)) {
            return success(wornOnce(stack, 16, shot.context.random));
        }
    }
    return {};
}

[[nodiscard]] Outcome placeArmorStand(const Shot& shot, const ItemStack& stack) {
    const wire::common::Identifier type = entityTypeFor(stack);
    const std::optional<std::int32_t> protocolType = protocolTypeOf(shot.hooks, type);
    if (!protocolType.has_value()) {
        return success(stack);
    }
    auto stand = std::make_unique<entity::ServerEntity>(nextEntityId(shot.hooks), wire::common::Uuid::random(), type,
                                                        *protocolType, shot.tx + 0.5, shot.ty, shot.tz + 0.5);
    stand->yaw = yawOf(shot.out);
    static_cast<void>(shot.context.world.spawnEntity(std::move(stand)));
    Outcome done = success(minusOne(stack));
    // parity: `PlaceArmorStandDispenseBehavior` is no `DefaultDispenseItemBehavior`, so no click nor smoke.
    done.silent = true;
    done.sounds.emplace_back(blockEffect::Sound{.name = "entity.armor_stand.place", .volume = 0.75F, .pitch = 0.8F});
    return done;
}

[[nodiscard]] Outcome placeBoat(const Shot& shot, const ItemStack& stack) {
    WorldState& world = shot.context.world;
    const std::optional<std::int32_t> front = world.blockState(shot.tx, shot.ty, shot.tz);
    const std::optional<std::int32_t> under = world.blockState(shot.tx, shot.ty - 1, shot.tz);
    double lift = 0.0;
    if (front.has_value() && fluidFlow::kindOf(*front) == FluidKind::Water) {
        lift = 1.0;
    } else if (!front.has_value() || !registry::blocks::isAir(*front) || !under.has_value() ||
               fluidFlow::kindOf(*under) != FluidKind::Water) {
        return {};
    }
    const wire::common::Identifier type = entityTypeFor(stack);
    const std::optional<std::int32_t> protocolType = protocolTypeOf(shot.hooks, type);
    if (!protocolType.has_value()) {
        return {};
    }
    const double reach = kBoatClearance + (registry::entityTypeShapes::widthOf(type) / 2.0);
    auto boat =
        std::make_unique<entity::ServerEntity>(nextEntityId(shot.hooks), wire::common::Uuid::random(), type,
                                               *protocolType, shot.x + 0.5 + (registry::stepX(shot.out) * reach),
                                               shot.y + 0.5 + (registry::stepY(shot.out) * kBoatLift) + lift,
                                               shot.z + 0.5 + (registry::stepZ(shot.out) * reach));
    boat->yaw = yawOf(shot.out);
    static_cast<void>(world.spawnEntity(std::move(boat)));
    return success(minusOne(stack));
}

[[nodiscard]] Outcome placeMinecart(const Shot& shot, const ItemStack& stack) {
    WorldState& world = shot.context.world;
    const std::optional<std::int32_t> front = world.blockState(shot.tx, shot.ty, shot.tz);
    if (!front.has_value()) {
        return {};
    }
    const auto slopes = [](std::int32_t stateId) {
        return registry::blockStateDefinitions::propertiesOf(stateId)["shape"].starts_with("ascending");
    };
    double lift = 0.0;
    if (rails::isRail(*front)) {
        lift = slopes(*front) ? 0.6 : 0.1;
    } else {
        const std::optional<std::int32_t> below = world.blockState(shot.tx, shot.ty - 1, shot.tz);
        if (*front != registry::blocks::air().stateId || !below.has_value() || !rails::isRail(*below)) {
            return {};
        }
        lift = shot.out != BlockFace::Down && slopes(*below) ? -0.4 : -0.9;
    }
    const wire::common::Identifier type = entityTypeFor(stack);
    const std::optional<std::int32_t> protocolType = protocolTypeOf(shot.hooks, type);
    if (!protocolType.has_value()) {
        return {};
    }
    // parity: the cart lands an eighth of a block past the square in front, which is what puts it on the rail.
    auto cart = std::make_unique<entity::ServerEntity>(
        nextEntityId(shot.hooks), wire::common::Uuid::random(), type, *protocolType,
        shot.x + 0.5 + (registry::stepX(shot.out) * kMinecartReach), shot.y + registry::stepY(shot.out) + lift,
        shot.z + 0.5 + (registry::stepZ(shot.out) * kMinecartReach));
    static_cast<void>(world.spawnEntity(std::move(cart)));
    return success(minusOne(stack));
}

[[nodiscard]] Outcome spawnMob(const Shot& shot, const ItemStack& stack) {
    wire::common::Identifier type = entityTypeFor(stack);
    if (const std::string_view path = type.path(); path.ends_with("_spawn_egg")) {
        type = wire::common::Identifier::vanilla(std::string{path.substr(0, path.size() - 10)});
    }
    const std::optional<std::int32_t> protocolType = protocolTypeOf(shot.hooks, type);
    if (!protocolType.has_value()) {
        return {};
    }
    if (shot.hooks.spawnEgg) {
        shot.hooks.spawnEgg(type, shot.tx + 0.5, static_cast<double>(shot.ty), shot.tz + 0.5);
    } else {
        static_cast<void>(shot.context.world.spawnEntity(std::make_unique<entity::ServerEntity>(
            nextEntityId(shot.hooks), wire::common::Uuid::random(), type, *protocolType, shot.tx + 0.5,
            static_cast<double>(shot.ty), shot.tz + 0.5)));
    }
    // parity: the `ENTITY_PLACE` of this one comes from the dispenser's square.
    heard(shot.context.world, "entity_place", shot.x, shot.y, shot.z, shot.hooks.gameTime);
    return success(minusOne(stack));
}

/// parity: `MobBucketItem`.
[[nodiscard]] Outcome releaseFromBucket(const Shot& shot, const ItemStack& stack) {
    const mobBuckets::Kind* caught = mobBuckets::ofItem(stack.item);
    if (caught == nullptr) {
        return {};
    }
    WorldState& world = shot.context.world;
    if (caught->water) {
        const auto face = static_cast<wire::protocol::play::Direction>(static_cast<std::uint8_t>(shot.out));
        if (!buckets::useOn(shot.context, buckets::waterBucket(), shot.tx, shot.ty, shot.tz, face, false)) {
            return {};
        }
        heard(world, "fluid_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
    }
    const wire::common::Identifier animal = wire::common::Identifier::vanilla(std::string{caught->entity});
    if (const std::optional<std::int32_t> protocolType = protocolTypeOf(shot.hooks, animal); protocolType.has_value()) {
        // parity: `EntityType.create(..., shouldOffsetY = true)` drops it a block onto whatever is there.
        auto spawned =
            mobBuckets::spawnFrom(*caught, stack.components, nextEntityId(shot.hooks), *protocolType, shot.tx + 0.5,
                                  static_cast<double>(shot.ty), shot.tz + 0.5,
                                  entity::enderDragon::wrapDegrees(shot.context.random.nextFloat() * 360.0F));
        if (spawned != nullptr) {
            static_cast<void>(world.spawnEntity(std::move(spawned)));
        }
        heard(world, "entity_place", shot.tx, shot.ty, shot.tz, shot.hooks.gameTime);
    }
    Outcome done = success(minusOne(stack));
    done.remainder = ItemStack{.item = buckets::emptyBucket(), .count = 1};
    return done;
}

[[nodiscard]] float sample(const DispenseSound& sound, random::RandomSource& random) {
    const float range = sound.pitchMax - sound.pitchMin;
    if (range <= 0.0F) {
        return sound.pitchMin;
    }
    if (sound.trapezoid) {
        const float first = random.nextFloat();
        return sound.pitchMin + ((range / 2.0F) * (first + random.nextFloat()));
    }
    return sound.pitchMin + (random.nextFloat() * range);
}

/// parity: `ShootProjectileDispenseBehavior`.
[[nodiscard]] Outcome shootProjectile(const Shot& shot, const DispenseStep& step, const ItemStack& stack) {
    const auto along = [&step](std::int32_t block, std::int32_t direction, std::size_t axis) {
        return block + 0.5 + (step.scale * direction) + step.offset[axis];
    };
    const double x = along(shot.x, registry::stepX(shot.out), 0);
    const double y = along(shot.y, registry::stepY(shot.out), 1);
    const double z = along(shot.z, registry::stepZ(shot.out), 2);
    if (stack.item.path() == "firework_rocket") {
        if (!shot.hooks.launchFirework) {
            return {};
        }
        shot.hooks.launchFirework(x, y, z, registry::stepX(shot.out), registry::stepY(shot.out),
                                  registry::stepZ(shot.out), stack);
    } else {
        const std::optional<entity::projectiles::DispenseShot> config = entity::projectiles::dispensed(stack.item);
        const std::optional<std::int32_t> protocolType =
            config.has_value() ? protocolTypeOf(shot.hooks, config->kind->type) : std::nullopt;
        if (!protocolType.has_value()) {
            return {};
        }
        entity::ServerEntity& projectile =
            entity::projectiles::spawn(shot.context.world, *config->kind, nextEntityId(shot.hooks), *protocolType, x, y,
                                       z, registry::stepX(shot.out), registry::stepY(shot.out),
                                       registry::stepZ(shot.out), step.power, step.uncertainty, shot.context.random);
        entity::projectiles::arm(projectile, *config, stack);
    }
    Outcome done = success(minusOne(stack));
    if (step.sound.has_value()) {
        done.sounds.emplace_back(blockEffect::Sound{
            .name = step.sound->name, .volume = step.sound->volume, .pitch = sample(*step.sound, shot.context.random)});
    } else {
        done.sounds.emplace_back(blockEffect::Effect{.type = blockEffect::Effect::kDispenserShoot, .data = 0});
    }
    return done;
}

} // namespace

Outcome actOnEntity(const Shot& shot, const DispenseStep& step, const ItemStack& stack) {
    switch (step.type) {
    case DispenseType::BrushArmadillo:
        return brush(shot, stack);
    case DispenseType::PlaceArmorStand:
        return placeArmorStand(shot, stack);
    case DispenseType::PlaceBoat:
        return placeBoat(shot, stack);
    case DispenseType::PlaceMinecart:
        return placeMinecart(shot, stack);
    case DispenseType::SpawnMob:
        return spawnMob(shot, stack);
    case DispenseType::EmptyBucket:
        return releaseFromBucket(shot, stack);
    case DispenseType::ShootProjectile:
        return shootProjectile(shot, step, stack);
    case DispenseType::Equip:
        return shot.hooks.equipEntity && shot.hooks.equipEntity(shot.tx, shot.ty, shot.tz, stack)
                   ? success(minusOne(stack))
                   : Outcome{};
    case DispenseType::EquipSulfurCube:
        for (entity::ServerEntity* cube : shot.context.world.entities()) {
            if (!cube->removed && entity::sulfurCubes::isSulfurCube(*cube) && inFront(shot, *cube) &&
                shot.hooks.sulfurCube && shot.hooks.sulfurCube(*cube, stack)) {
                return success(minusOne(stack));
            }
        }
        return {};
    case DispenseType::EquipChest:
        for (entity::ServerEntity* horse : shot.context.world.entities()) {
            if (horse->removed || horse->dying || !entity::horses::isChested(horse->type()) || !inFront(shot, *horse) ||
                !entity::horses::tamed(*horse) || entity::horses::hasChest(*horse)) {
                continue;
            }
            entity::horses::setChest(*horse, true);
            Outcome done = success(minusOne(stack));
            const float pitch = (shot.context.random.nextFloat() - shot.context.random.nextFloat()) * 0.2F;
            const std::string name = "entity." + std::string{horse->type().path()} + ".chest";
            done.sounds.emplace_back(blockEffect::Sound{.name = name, .pitch = pitch + 1.0F});
            return done;
        }
        return {};
    default:
        return {};
    }
}

} // namespace basalt::server::runtime::world::dispensers::detail
