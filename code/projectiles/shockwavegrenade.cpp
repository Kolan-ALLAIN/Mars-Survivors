#include "shockwavegrenade.h"
#include "game.h"
#include <cmath> // For std::sqrt
#include <limits> // For std::numeric_limits

/**
 * @brief Constructor for ShockwaveGrenade
 * @param game Pointer to the current game instance
 * @param damage Damage dealt by the grenade
 * @param buildX Initial X coordinate of the grenade
 * @param buildY Initial Y coordinate of the grenade
 * @param width Width of the grenade
 * @param height Height of the grenade
 * @param itsTarget Target enemy the grenade is aimed at
 * @param itsLevel Level of the grenade (affects effects)
 */
ShockwaveGrenade::ShockwaveGrenade(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget, int itsLevel)
    : BuildingProjectile(game, damage, buildX, buildY, width, height, itsTarget)
{
    speed = 150.0;
    level=itsLevel;
    range=50;
    EffectInfo info = game->getDb()->getEffectInfo("shockwave", level);
    force = info.modifier;
}

/**
 * @brief Destructor for ShockwaveGrenade
 */
ShockwaveGrenade::~ShockwaveGrenade() {}

/**
 * @brief Updates the grenade position and applies effects upon impact
 * @param dt Time delta since last update (in seconds)
 */
void ShockwaveGrenade::update(double dt)
{
    if (!target || target->isDead() || touched)
    {
        touched = true;
        return;
    }

    // Get target properties
    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    // Calculate center of grenade
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;

    // Calculate center of target
    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt;

    /**
     * @brief If grenade reaches the target this update,
     *        apply damage and shockwave effects to all enemies within range
     */
    if (distance <= stepDistance + std::numeric_limits<double>::epsilon())
    {
        double impactCenterX = x + w / 2.0;
        double impactCenterY = y + h / 2.0;
        std::vector<Enemy*>* allEnemies = gameRef->getEnemies();

        for (Enemy* enemy : *allEnemies)
        {
            if (!enemy || enemy->isDead())
                continue;

            // Calculate center of the enemy
            double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
            double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

            // Distance from impact center to enemy center
            double dxImpact = enemyCenterX - impactCenterX;
            double dyImpact = enemyCenterY - impactCenterY;
            double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

            if (distanceImpact <= range)
            {
                // Deal damage
                enemy->receiveDamage(dmg);

                // Calculate push force vector for shockwave effect
                double dxPush = enemyCenterX - impactCenterX;
                double dyPush = enemyCenterY - impactCenterY;
                double distanceToEnemyCenter = std::sqrt(dxPush * dxPush + dyPush * dyPush);

                double shockwaveForce = force;
                double shockwaveDuration = 0.5;

                double pushX = 0.0;
                double pushY = 0.0;

                if (distanceToEnemyCenter > std::numeric_limits<double>::epsilon())
                {
                    pushX = (dxPush / distanceToEnemyCenter) * shockwaveForce;
                    pushY = (dyPush / distanceToEnemyCenter) * shockwaveForce;
                }

                Shockwave* newShockwaveEffect = new Shockwave(getGame(),this->level, pushX, pushY);

                enemy->addEffect(newShockwaveEffect);
            }
        }

        touched = true; // Mark grenade as having impacted

        // If the target is dead, add its score value to the game score
        if (target->isDead())
        {
            int gained = gameRef->getGameScore();
            gained += target->getScoreValue();
            gameRef->setScore(gained);
            std::cout << "Enemy killed: +" << gained << " points\n";
        }

        // Add a visual explosion effect
        gameRef->addExplosion(impactCenterX, impactCenterY, range, QColor(230, 6, 240, 100));
    }
    else
    {
        // Move grenade towards target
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
