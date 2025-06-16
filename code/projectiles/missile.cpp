#include "missile.h"
#include "game.h"
#include <cmath> // For std::sqrt
#include <limits> // For std::numeric_limits

/**
 * @brief Constructor for the Missile class, projectile fired by buildings targeting enemies.
 *
 * @param game Pointer to the game instance.
 * @param damage Damage dealt by the missile.
 * @param buildX Initial X position of the missile.
 * @param buildY Initial Y position of the missile.
 * @param width Width of the missile.
 * @param height Height of the missile.
 * @param itsTarget Pointer to the targeted enemy.
 * @param itsLevel Level of the missile.
 */
Missile::Missile(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel)
    : BuildingProjectile(game,damage, buildX, buildY, width, height, itsTarget )
{
    speed = 150.0;
    level = itsLevel;
    range = 75;
}

Missile::~Missile() {}

/**
 * @brief Updates the missile's position and handles collisions and damage in an area.
 *
 * @param dt Time elapsed since the last update (in seconds).
 *
 * Moves the missile towards its target. If it reaches the target or within range,
 * it deals damage to all enemies within the explosion radius.
 * Updates the score if any enemy is killed.
 */
void Missile::update(double dt)
{
    if (!target || target->isDead() || touched)
    {
        touched = true;
        return;
    }

    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    // Calculate the center of the missile
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;

    // Calculate the center of the target
    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon())
    {
        double impactCenterX = x + w / 2.0;
        double impactCenterY = y + h / 2.0;

        std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
        for (Enemy* enemy : *allEnemies)
        {
            if (!enemy || enemy->isDead())
                continue;

            // Calculate the center of the enemy
            double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
            double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

            // Distance between impact and enemy
            double dxImpact = enemyCenterX - impactCenterX;
            double dyImpact = enemyCenterY - impactCenterY;
            double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

            if (distanceImpact <= range)
            {
                enemy->receiveDamage(dmg);
            }
        }
        touched = true; // Mark the missile as having hit

        // Update score for enemies killed within the explosion range
        for (Enemy* enemy : *allEnemies)
        {
            if (!enemy || enemy->isDead())
                continue;

            double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
            double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

            double dxImpact = enemyCenterX - impactCenterX;
            double dyImpact = enemyCenterY - impactCenterY;
            double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

            if (distanceImpact <= range)
            {
                bool wasAlive = !enemy->isDead();
                enemy->receiveDamage(dmg);
                if (wasAlive && enemy->isDead()) {
                    int gained = gameRef->getGameScore();
                    gained += enemy->getScoreValue(); // Score based on enemy type
                    gameRef->setScore(gained);
                    std::cout << "Enemy killed: +" << gained << " points\n";
                }
            }
        }

        // Add an explosion effect at impact location with transparency
        gameRef->addExplosion(impactCenterX, impactCenterY, range, QColor(255, 0, 0, 100));
    }
    else
    {
        if (distance > std::numeric_limits<double>::epsilon())
        {
            double dirX = dx / distance;
            double dirY = dy / distance;
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        }
        else
        {
            touched = true;
        }
    }
}
