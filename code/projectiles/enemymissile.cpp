#include "enemymissile.h"
#include "game.h"
#include <cmath>      // For std::sqrt
#include <limits>     // For std::numeric_limits

/**
 * @brief Constructor for the EnemyMissile class, a missile projectile targeting a building.
 *
 * @param game Pointer to the game instance.
 * @param damage Damage dealt by the missile.
 * @param buildX Initial X position of the missile.
 * @param buildY Initial Y position of the missile.
 * @param width Width of the missile.
 * @param height Height of the missile.
 * @param itsTarget Pointer to the targeted building.
 */
EnemyMissile::EnemyMissile(Game* game, int damage, double buildX, double buildY, int width, int height, Building* itsTarget)
    : EnemyProjectile(game, damage, buildX, buildY, width, height, itsTarget)
{
    speed = 150.0;  ///< Speed in pixels per second.
    range = 50;     ///< Explosion radius.
}

/**
 * @brief Destructor of the EnemyMissile class.
 */
EnemyMissile::~EnemyMissile() {}

/**
 * @brief Updates the missile position and handles explosion and damage.
 *
 * @param dt Time elapsed since the last update (in seconds).
 *
 * Moves the missile toward its target. When close enough, it explodes,
 * dealing area damage to buildings and enemies within the explosion radius.
 * Also triggers a visual explosion effect and updates the score if the target is destroyed.
 */
void EnemyMissile::update(double dt)
{
    // If no valid target, target is broken, or missile already hit, mark as touched and return
    if (!target || target->isBroken() || touched) {
        touched = true;
        return;
    }

    // Get target center coordinates
    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    double centerMissileX = x + w / 2.0;
    double centerMissileY = y + h / 2.0;

    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerMissileX;
    double dy = centerTargetY - centerMissileY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon()) {
        // Impact point (center of missile)
        double impactCenterX = x + w / 2.0;
        double impactCenterY = y + h / 2.0;

        // Area damage to nearby buildings
        std::vector<Obstacle*>* obstacles = gameRef->getObstacles();
        for (Obstacle* obs : *obstacles) {
            Building* b = dynamic_cast<Building*>(obs);
            if (!b || b->isBroken()) continue;

            double bCenterX = b->getX() + b->getWidth() / 2.0;
            double bCenterY = b->getY() + b->getHeight() / 2.0;

            double dxImpact = bCenterX - impactCenterX;
            double dyImpact = bCenterY - impactCenterY;
            double distImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

            if (distImpact <= range) {
                b->receiveDamage(dmg);
            }
        }

        // Area damage to nearby enemies
        std::vector<Enemy*>* enemies = gameRef->getEnemies();
        if (enemies) {
            for (Enemy* enemy : *enemies) {
                if (!enemy || enemy->isDead()) continue;

                double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                double dxEnemy = enemyCenterX - impactCenterX;
                double dyEnemy = enemyCenterY - impactCenterY;
                double distEnemy = std::sqrt(dxEnemy * dxEnemy + dyEnemy * dyEnemy);

                if (distEnemy <= range) {
                    enemy->receiveDamage(dmg);
                }
            }
        }

        touched = true;

        // Update score if target building destroyed
        if (target->isBroken()) {
            int gained = gameRef->getGameScore();
            gained += 10;
            gameRef->setScore(gained);
            std::cout << "Enemy killed: +" << gained << " points\n";
        }

        // Add explosion effect at impact location with specified color and transparency
        gameRef->addExplosion(impactCenterX, impactCenterY, range, QColor(255, 0, 0, 100));
    }
    else {
        // Move missile towards target if distance is not zero
        if (distance > std::numeric_limits<double>::epsilon()) {
            double dirX = dx / distance;
            double dirY = dy / distance;
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        }
        else {
            // Already at target or extremely close
            touched = true;
        }
    }
}
