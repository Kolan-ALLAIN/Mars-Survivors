#include "enemies/tank.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemymissile.h"
#include <cmath>
#include <limits>

/**
 * @brief Constructs a Tank enemy.
 *
 * Initializes the Tank with default stats obtained from the game's enemy database.
 *
 * @param game Pointer to the current Game instance.
 * @param startX Initial X position of the Tank.
 * @param startY Initial Y position of the Tank.
 */
Tank::Tank(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {
    EnemyInfo info = game->getDb()->getEnemyInfo("tank");
    path = info.path;
    maxHp = info.hp;
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    range = info.atk_range;
    w = info.size;
    h = w;
}

/**
 * @brief Updates the Tank's state.
 *
 * Finds the closest valid building, applies status effects,
 * moves towards the target if out of attack range,
 * and fires a missile when in range and attack delay has elapsed.
 *
 * @param dt Delta time since the last update (in seconds).
 */
void Tank::update(double dt) {
    Building* bestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle*>* obstacles = gameRef->getObstacles();

    // Find the closest valid building target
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

    // Apply effects and modify movement factor accordingly
    double factor = 1;
    for (auto it = effects.begin(); it != effects.end(); )
    {
        Effect* effect = *it;

        effect->update(dt);

        if (effect->isDurationOver())
        {
            delete effect;
            it = effects.erase(it);
        }
        else
        {
            Shockwave* shockwaveEffect = dynamic_cast<Shockwave*>(effect);
            Stun* stunEffect = dynamic_cast<Stun*>(effect);
            SlowDown* slowDownEffect = dynamic_cast<SlowDown*>(effect);
            Burn* burnEffect = dynamic_cast<Burn*>(effect);
            if (stunEffect)
            {
                // Stunned: skip movement and action update
                return;
            }
            if (shockwaveEffect)
            {
                double forceMultiplier = 1.0 + effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }
            if (slowDownEffect)
            {
                factor = 0.5;  // Movement speed reduced by half
            }
            if (burnEffect)
            {
                hp -= burnEffect->getDamage();  // Apply burn damage over time
            }

            ++it;
        }
    }

    targetBuilding = bestTarget;

    if (targetBuilding) {
        double bX = targetBuilding->getX();
        double bY = targetBuilding->getY();
        double bW = targetBuilding->getWidth();
        double bH = targetBuilding->getHeight();

        double targetX = bX + bW / 2.0;
        double targetY = bY + bH / 2.0;
        double dx_move = targetX - x;
        double dy_move = targetY - y;
        double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

        if (distance > 0.0) {
            if (distance > range) {
                // Too far: move closer to the target building
                double stepDistance = spd * dt;
                double normDx = dx_move / distance;
                double normDy = dy_move / distance;
                x += normDx * stepDistance * factor;
                y += normDy * stepDistance * factor;
            } else if (atkDelay <= 0.0) {
                // Within range and attack delay elapsed: fire missile
                double missileX = x + w / 2.0 - 8;  // Center missile spawn point (missile size 16)
                double missileY = y + h / 2.0 - 8;

                EnemyMissile* missile = new EnemyMissile(gameRef, dmg, missileX, missileY, 16, 16, targetBuilding);
                gameRef->addProjectile(missile);

                atkDelay = defaultDelay;
                attacking = true;
            } else {
                atkDelay -= dt;
                attacking = false;
            }
        }
    }
}

/**
 * @brief Called when the Tank dies.
 *
 * Currently empty but can be used for death animations or drops.
 */
void Tank::onDeath() {

}

/**
 * @brief Returns the score value granted when the Tank is killed.
 *
 * @return int Score points for the Tank.
 */
int Tank::getScoreValue() { return 40; }
