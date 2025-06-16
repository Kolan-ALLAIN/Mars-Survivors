#include "enemies/robot.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/robotdisablingmissile.h"
#include <cmath>
#include <limits>

/**
 * @brief Constructs a Robot enemy with stats scaled by the game's wave multiplier.
 *
 * @param game Pointer to the current game instance.
 * @param startX Starting X position.
 * @param startY Starting Y position.
 */
Robot::Robot(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {
    EnemyInfo info = game->getDb()->getEnemyInfo("giant_robot");
    path = info.path;
    maxHp = info.hp * game->getWave().getEnemyMultiplicator();
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg * game->getWave().getEnemyMultiplicator();
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    range = info.atk_range;
    w = info.size;
    h = w;
}

/**
 * @brief Updates the Robot enemy each frame.
 *
 * Selects the closest valid building target, moves towards it,
 * and fires a disabling missile if in range and the target is not already disabled.
 *
 * @param dt Delta time since last update (seconds).
 */
void Robot::update(double dt) {

    Building* bestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle*>* obstacles = gameRef->getObstacles();

    // Find closest valid building target
    for (Obstacle* obs : *obstacles) {
        Building* b = dynamic_cast<Building*>(obs);
        if (b && !b->isBroken() && b->getType() != SPADEFLOOR) {
            double dx = b->getX() - x;
            double dy = b->getY() - y;
            double distSquared = dx * dx + dy * dy;

            if (distSquared < minDistSquared) {
                minDistSquared = distSquared;
                bestTarget = b;
            }
        }
    }

    currentTarget = bestTarget;

    if (currentTarget) {
        // Compute vector to target center and distance
        double dx = (currentTarget->getX() + currentTarget->getWidth() / 2.0) - (x + w / 2.0);
        double dy = (currentTarget->getY() + currentTarget->getHeight() / 2.0) - (y + h / 2.0);
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance > 0.0) {
            if (distance > range) {
                // Move towards target
                double step = spd * dt;
                double normDx = dx / distance;
                double normDy = dy / distance;
                x += normDx * step;
                y += normDy * step;
            } else if (atkDelay <= 0.0) {
                // Check if last disabled target is no longer disabled or broken
                if (!lastDisabledTarget || !lastDisabledTarget->isDisabled() || lastDisabledTarget->isBroken()) {
                    // Fire disabling missile at target
                    double missileX = x + w / 2.0 - 8;
                    double missileY = y + h / 2.0 - 8;

                    RobotDisablingMissile* missile = new RobotDisablingMissile(gameRef, dmg, missileX, missileY, 16, 16, currentTarget);
                    gameRef->addProjectile(missile);

                    lastDisabledTarget = currentTarget;  // remember the disabled target
                    atkDelay = defaultDelay;
                    attacking = true;
                } else {
                    attacking = false;
                }
            } else {
                // Countdown attack cooldown
                atkDelay -= dt;
                attacking = false;
            }
        }
    }
}

/**
 * @brief Called when the Robot enemy dies.
 *
 * Can be used for destruction effects, animations, etc.
 */
void Robot::onDeath() {
    // Destruction effects, animations, etc.
}

/**
 * @brief Returns the score value awarded for defeating the Robot.
 *
 * @return int Score points.
 */
int Robot::getScoreValue() { return 60; }
