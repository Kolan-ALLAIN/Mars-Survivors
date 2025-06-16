#include "enemies/ufo.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemybullet.h"
#include <cmath>
#include <limits>

/**
 * @brief Constructs a UFO enemy.
 *
 * Initializes the UFO with default stats obtained from the game's enemy database.
 *
 * @param game Pointer to the current Game instance.
 * @param startX Initial X position of the UFO.
 * @param startY Initial Y position of the UFO.
 */
Ufo::Ufo(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {
    EnemyInfo info = game->getDb()->getEnemyInfo("ufo");
    path = info.path;
    maxHp = info.hp;
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    atkRange = info.atk_range;
    w = info.size;
    h = w;
}

/**
 * @brief Updates the UFO's state.
 *
 * Finds the closest valid building target, applies effects,
 * moves towards the target if out of attack range,
 * and fires bullets when in range and attack delay has elapsed.
 *
 * @param dt Delta time since the last update (in seconds).
 */
void Ufo::update(double dt) {
    Building* bestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle*>* obstacles = gameRef->getObstacles();
    // Find closest building target excluding broken, spade floor, and wall types
    for (Obstacle* obs : *obstacles) {
        Building* b = dynamic_cast<Building*>(obs);
        if (b && !b->isBroken() && b->getType() != SPADEFLOOR && b->getType() != WALL) {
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
                // Stunned: skip movement and attack update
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
                factor = 0.5;  // Movement speed halved
            }
            if (burnEffect)
            {
                hp -= burnEffect->getDamage();  // Damage over time from burn
            }

            ++it;
        }
    }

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
            if (distance > atkRange) {
                // Too far: move closer to target
                double stepDistance = spd * dt;
                double normDx = dx_move / distance;
                double normDy = dy_move / distance;
                x += normDx * stepDistance * factor;
                y += normDy * stepDistance * factor;

                attacking = false; // Not attacking yet
            } else if (atkDelay <= 0.0) {
                // In range and ready to shoot
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;
                qDebug() << dmg;
                EnemyBullet* missile = new EnemyBullet(gameRef, dmg, missileX, missileY, 16, 16, targetBuilding);
                gameRef->addProjectile(missile);

                atkDelay = defaultDelay;
                attacking = true;

            } else {
                // Waiting for attack cooldown
                atkDelay -= dt;
                if (atkDelay < 0.0) atkDelay = 0.0;
                attacking = false;
            }
        }
    }
}

/**
 * @brief Called when the UFO dies.
 *
 * Currently empty but can be used for death effects or item drops.
 */
void Ufo::onDeath() {

}

/**
 * @brief Returns the score value awarded for killing the UFO.
 *
 * @return int Score points.
 */
int Ufo::getScoreValue() { return 35; }
