#include "buildingprojectile.h"

/**
 * @brief Constructs a projectile launched by a building targeting an enemy.
 *
 * @param game Pointer to the current Game instance.
 * @param damage Damage dealt by the projectile.
 * @param buildX Initial X position of the projectile.
 * @param buildY Initial Y position of the projectile.
 * @param width Width of the projectile's hitbox.
 * @param height Height of the projectile's hitbox.
 * @param itsTarget Pointer to the Enemy target.
 */
BuildingProjectile::BuildingProjectile(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget)
    : Projectile(game, damage, buildX, buildY, width, height)
{
    target = itsTarget;
}
