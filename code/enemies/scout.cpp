#include "enemies/scout.h"
#include "buildings/building.h"
#include "game.h"

/**
 * @brief Constructor for Scout enemy.
 *
 * Initializes Scout properties such as health, speed, damage, size, and attack delay
 * based on the enemy information retrieved from the game's database.
 *
 * @param game Pointer to the Game instance.
 * @param startX Starting X position.
 * @param startY Starting Y position.
 */
Scout::Scout(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {
    EnemyInfo info = game->getDb()->getEnemyInfo("scout");
    path = info.path;
    maxHp = info.hp;
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    w = info.size;
    h = w;
}

/**
 * @brief Update function called every frame to update the Scout's state.
 *
 * Handles target acquisition, movement towards the closest valid building, applying
 * active effects (stun, slow, burn, shockwave), and attacking the building if in range.
 *
 * @param dt Delta time since last update (in seconds).
 */
void Scout::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    // Find closest non-broken building that is not a SPADEFLOOR
    if (obstacles->empty()) {
        targetBuilding = nullptr;
    } else {
        for (Obstacle* obs : *obstacles) {
            Building *b = dynamic_cast<Building *>(obs);
            if (b && !b->isBroken() && b->getType() != SPADEFLOOR) {
                double dx = b->getX() - x;
                double dy = b->getY() - y;
                double distSquared = dx * dx + dy * dy;

                if (distSquared < minDistSquared) {
                    minDistSquared = distSquared;
                    newClosestTarget = b;
                }
            }
        }
        targetBuilding = newClosestTarget;
    }

    // Apply active effects and adjust movement factor accordingly
    double factor = 1;
    for (auto it = effects.begin(); it != effects.end(); ) {
        Effect* effect = *it;

        effect->update(dt);

        if (effect->isDurationOver()) {
            delete effect;
            it = effects.erase(it);
        } else {
            Shockwave* shockwaveEffect = dynamic_cast<Shockwave*>(effect);
            Stun* stunEffect = dynamic_cast<Stun*>(effect);
            SlowDown* slowDownEffect = dynamic_cast<SlowDown*>(effect);
            Burn* burnEffect = dynamic_cast<Burn*>(effect);

            // If stunned, stop all actions this frame
            if (stunEffect) {
                return;
            }

            // Shockwave pushes the Scout with a force multiplier
            if (shockwaveEffect) {
                double forceMultiplier = 1.0 + effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }

            // Slow effect reduces movement speed by half
            if (slowDownEffect) {
                factor = 0.5;
            }

            // Burn effect deals damage over time
            if (burnEffect) {
                hp -= burnEffect->getDamage();
            }

            ++it;
        }
    }

    // Move towards target building if valid and not broken
    if (targetBuilding) {
        if (targetBuilding->isBroken()) {
            targetBuilding = nullptr;
        } else {
            double bX = targetBuilding->getX();
            double bY = targetBuilding->getY();
            double bW = targetBuilding->getWidth();
            double bH = targetBuilding->getHeight();

            // Target point is the center of the building
            double targetX = bX + bW / 2.0;
            double targetY = bY + bH / 2.0;
            double dx_move = targetX - x;
            double dy_move = targetY - y;
            double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

            // Check if Scout is touching the building
            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (!touching && distance > 0.0) {
                double stepDistance = spd * dt;
                double normalizedDx = dx_move / distance;
                double normalizedDy = dy_move / distance;

                x += normalizedDx * stepDistance * factor;
                y += normalizedDy * stepDistance * factor;
            }
        }
    }

    // Handle attacking the building if delay is over and touching
    if (atkDelay <= 0) {
        if (targetBuilding) {
            double bX = targetBuilding->getX();
            double bY = targetBuilding->getY();
            double bW = targetBuilding->getWidth();
            double bH = targetBuilding->getHeight();

            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (touching) {
                targetBuilding->receiveDamage(dmg);
                atkDelay += defaultDelay;
                attacking = true;
            }
        }
    } else {
        atkDelay -= dt;
        attacking = false;
    }
}

/**
 * @brief Called when Scout dies.
 *
 * Empty for now, can be extended for death effects or drops.
 */
void Scout::onDeath() {

}

/**
 * @brief Get the score value awarded when Scout is killed.
 *
 * @return int Score value (15).
 */
int Scout::getScoreValue() {
    return 15;
}
