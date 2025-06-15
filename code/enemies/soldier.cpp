#include "enemies/soldier.h"
#include "buildings/building.h"      // For the definition of Building and its methods like getX(), getY(), isBroken(), isDisabled()
#include "game.h"

/**
 * @brief Constructs a Soldier enemy.
 *
 * Initializes the Soldier with default stats obtained from the game's enemy database.
 *
 * @param game Pointer to the current Game instance.
 * @param startX Initial X position of the Soldier.
 * @param startY Initial Y position of the Soldier.
 */
Soldier::Soldier(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) { // Default stats
    EnemyInfo info = game->getDb()->getEnemyInfo("soldier");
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
 * @brief Updates the Soldier's state.
 *
 * Handles targeting the closest valid building, applying effects (such as stun, slow, burn),
 * movement towards the target, and attacking when in contact.
 *
 * @param dt Delta time since the last update (in seconds).
 */
void Soldier::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    if (obstacles->empty()) {
        targetBuilding = nullptr;
    } else {
        // Find the closest valid building to target
        for (Obstacle* obs : *obstacles) {
            Building *b = dynamic_cast<Building *>(obs);
            if (b && !b->isBroken() && b->getType()!=SPADEFLOOR) {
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

    // Apply effects and adjust movement factor accordingly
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
                // If stunned, skip all other updates and movement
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
                hp -= burnEffect->getDamage();  // Apply burn damage over time
            }

            ++it;
        }
    }

    if (targetBuilding) {
        if (targetBuilding->isBroken()) {
            targetBuilding = nullptr;
        } else {
            // Get building position and size
            double bX = targetBuilding->getX();
            double bY = targetBuilding->getY();
            double bW = targetBuilding->getWidth();
            double bH = targetBuilding->getHeight();

            // Calculate vector towards building center
            double targetX = bX + bW / 2.0;
            double targetY = bY + bH / 2.0;
            double dx_move = targetX - x;
            double dy_move = targetY - y;
            double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

            // Check if Soldier is touching the building
            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            // Move towards the building if not touching it
            if (!touching && distance > 0.0) {
                double stepDistance = spd * dt;
                double normalizedDx = dx_move / distance;
                double normalizedDy = dy_move / distance;

                x += normalizedDx * stepDistance * factor;
                y += normalizedDy * stepDistance * factor;
            }
        }
    }

    // Attack if in contact with the target building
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
 * @brief Called when the Soldier dies.
 *
 * Currently empty but can be used for death animations or drops.
 */
void Soldier::onDeath() {

}

/**
 * @brief Returns the score value granted when the Soldier is killed.
 *
 * @return int Score points for the Soldier.
 */
int Soldier::getScoreValue() {
    return 10;
}
