#include "enemyprojectile.h"
#include <QDebug>

/**
 * @brief Constructor for the EnemyProjectile class, projectile fired by enemies targeting a building.
 *
 * @param game Pointer to the game instance.
 * @param damage Damage dealt by the projectile.
 * @param buildX Initial X position of the projectile.
 * @param buildY Initial Y position of the projectile.
 * @param width Width of the projectile.
 * @param height Height of the projectile.
 * @param itsTarget Pointer to the targeted building.
 */
EnemyProjectile::EnemyProjectile(Game* game, int damage, double buildX, double buildY, double width, double height, Building* itsTarget)
    : Projectile(game, damage, buildX, buildY, width, height )
{
    target = itsTarget;
    qDebug() << "EnemyProjectile constructor, dmg = " << damage;
}
