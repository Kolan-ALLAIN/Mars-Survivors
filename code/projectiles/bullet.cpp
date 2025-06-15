#include "bullet.h"
#include "game.h"
#include <cmath>       // For std::sqrt
#include <limits>      // For std::numeric_limits

/**
 * @brief Constructor of the Bullet class, a projectile fired by a building targeting an enemy.
 *
 * @param game Pointer to the game instance.
 * @param damage Damage inflicted by the bullet.
 * @param buildX Initial X position of the bullet.
 * @param buildY Initial Y position of the bullet.
 * @param width Width of the projectile.
 * @param height Height of the projectile.
 * @param itsTarget Pointer to the targeted enemy.
 * @param itsLevel Level of the projectile.
 */
Bullet::Bullet(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget, int itsLevel)
    : BuildingProjectile(game, damage, buildX, buildY, width, height, itsTarget)
{
    speed = 150.0; ///< Movement speed in pixels per second.
    level = itsLevel;
}

/**
 * @brief Destructor of the Bullet class.
 */
Bullet::~Bullet() {}

/**
 * @brief Updates the projectile's position and handles collisions with the target.
 *
 * @param dt Time elapsed since the last update (in seconds).
 *
 * This method moves the bullet towards the target. If the bullet reaches or passes the target's position,
 * it deals damage and is marked as hit to be removed.
 * The game score is updated if the target is killed.
 */
void Bullet::update(double dt)
{
    if (!target || target->isDead() || touched) {
        touched = true;
        return;
    }

    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;

    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon())
    {
        target->receiveDamage(dmg);
        touched = true;

        if (target->isDead()) {
            int gained = gameRef->getGameScore();
            gained += target->getScoreValue();
            gameRef->setScore(gained);
            std::cout << "Enemy killed: +" << gained << " points\n";
        }
    }
    else
    {
        if (distance > std::numeric_limits<double>::epsilon()) {
            double dirX = dx / distance;
            double dirY = dy / distance;

            x += dirX * stepDistance;
            y += dirY * stepDistance;
        } else {
            // Bullet is already on or extremely close to the target
            touched = true;
        }
    }
}
