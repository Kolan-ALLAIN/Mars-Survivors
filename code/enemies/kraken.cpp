#include "enemies/kraken.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemymissile.h"
#include "projectiles/robotdisablingmissile.h"
#include <cmath>
#include <limits>

/**
 * @brief Constructs a Kraken boss enemy with stats scaled by the game's wave multiplier.
 *
 * @param game Pointer to the current game instance.
 * @param startX Starting X position.
 * @param startY Starting Y position.
 */
Kraken::Kraken(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::BOSS) {
    EnemyInfo info = game->getDb()->getEnemyInfo("kraken");
    path = info.path;
    maxHp = info.hp * game->getWave().getEnemyMultiplicator();
    hp = maxHp ;
    spd = info.speed;
    dmg = info.atk_dmg * game->getWave().getEnemyMultiplicator();
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    atkRange = info.atk_range;
    w = info.size;
    h = w;
}

/**
 * @brief Updates the Kraken enemy each frame.
 *
 * Finds the closest target building, applies status effects, moves toward the target,
 * and attacks by launching missiles if within range and cooldown allows.
 *
 * @param dt Delta time since last update (seconds).
 */
void Kraken::update(double dt) {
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

    targetBuilding = bestTarget;

    // Apply status effects and adjust movement factor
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
                // Stunned: skip update
                return;
            }
            if (shockwaveEffect)
            {
                // Apply shockwave displacement with reduced force multiplier
                double forceMultiplier = 0.25 * effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }
            if (slowDownEffect)
            {
                // Movement slowed
                factor = 0.5;
            }
            if (burnEffect)
            {
                // Apply burn damage over time
                hp -= burnEffect->getDamage();
            }

            ++it;
        }
    }

    if (targetBuilding) {
        // Compute direction and distance to target building center
        double dx = (targetBuilding->getX() + targetBuilding->getWidth() / 2.0) - (x + w / 2.0);
        double dy = (targetBuilding->getY() + targetBuilding->getHeight() / 2.0) - (y + h / 2.0);
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance > 0.0) {
            if (distance > atkRange) {
                // Move towards target
                double step = spd * dt;
                double normDx = dx / distance;
                double normDy = dy / distance;
                x += normDx * step * factor;
                y += normDy * step * factor;
            } else if (atkDelay <= 0.0) {
                // In attack range and cooldown ready: fire missile
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;

                EnemyMissile* missile = new EnemyMissile(gameRef, dmg, missileX, missileY, 16, 16, targetBuilding);
                gameRef->addProjectile(missile);

                atkDelay = defaultDelay;
                attacking = true;
            } else {
                // Cooldown countdown
                atkDelay -= dt;
                attacking = false;
            }
        }
    }
}

/**
 * @brief Called when the Kraken enemy dies.
 *
 * Currently empty, can be used for visual or sound effects.
 */
void Kraken::onDeath() {
    // Optional: add visual destruction effects here
}

/**
 * @brief Returns the score value awarded for defeating the Kraken.
 *
 * @return int Score points.
 */
int Kraken::getScoreValue() { return 100; }
