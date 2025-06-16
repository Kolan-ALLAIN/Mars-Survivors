#include "enemies/jetpack.h"
#include "buildings/building.h"
#include "projectiles/enemybullet.h"
#include "game.h"
#include <cmath>
#include <limits>

/**
 * @brief Constructor for the JetPack enemy (flying type).
 *
 * Initializes JetPack stats from the enemy database.
 *
 * @param game Pointer to the main Game instance.
 * @param startX Starting X position.
 * @param startY Starting Y position.
 */
JetPack::JetPack(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {
    EnemyInfo info = game->getDb()->getEnemyInfo("jetpack");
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
 * @brief Update the JetPack enemy state each frame.
 *
 * Finds the closest valid target building and moves towards it.
 * Applies active effects that may alter movement, cause damage, or stun.
 * Attacks by firing a projectile if in contact with the target and attack cooldown allows.
 *
 * @param dt Time elapsed since last update in seconds.
 */
void JetPack::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    if (obstacles->empty()) {
        targetBuilding = nullptr;
    } else {
        // Find closest building that is valid target (not broken, not floor or wall)
        for (Obstacle* obs : *obstacles) {
            Building *b = dynamic_cast<Building *>(obs);
            if (b && !b->isBroken() && b->getType() != SPADEFLOOR && b->getType() != WALL) {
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

    // Apply status effects with potential movement modification or damage
    double factor = 1; // Movement speed factor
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
            // Check effect types
            Shockwave* shockwaveEffect = dynamic_cast<Shockwave*>(effect);
            Stun* stunEffect = dynamic_cast<Stun*>(effect);
            SlowDown* slowDownEffect = dynamic_cast<SlowDown*>(effect);
            Burn* burnEffect = dynamic_cast<Burn*>(effect);

            if (stunEffect)
            {
                // Stunned: no action this frame
                return;
            }
            if (shockwaveEffect)
            {
                // Shockwave effect pushes the enemy
                double forceMultiplier = 1.0 + effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }
            if (slowDownEffect)
            {
                // Slowdown effect halves speed
                factor = 0.5;
            }
            if (burnEffect)
            {
                // Burn effect damages HP each update
                hp -= burnEffect->getDamage();
            }

            ++it;
        }
    }

    if (targetBuilding && !targetBuilding->isBroken()) {
        double bX = targetBuilding->getX();
        double bY = targetBuilding->getY();
        double bW = targetBuilding->getWidth();
        double bH = targetBuilding->getHeight();

        double targetX = bX + bW / 2.0;
        double targetY = bY + bH / 2.0;
        double dx_move = targetX - x;
        double dy_move = targetY - y;
        double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

        // Check if touching target building
        bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

        if (!touching && distance > 0.0) {
            // Move towards the target building, adjusted by effects factor
            double stepDistance = spd * dt;
            double normDx = dx_move / distance;
            double normDy = dy_move / distance;

            x += normDx * stepDistance * factor;
            y += normDy * stepDistance * factor;
            attacking = false;
        } else if (touching && atkDelay <= 0.0) {
            // In contact and attack ready: fire projectile at building

            // Position projectile near center of JetPack
            double missileX = x + w / 2.0 - 8;
            double missileY = y + h / 2.0 - 8;

            EnemyBullet* bullet = new EnemyBullet(gameRef, dmg, missileX, missileY, 16, 16, targetBuilding);
            gameRef->addProjectile(bullet);

            atkDelay = defaultDelay;
            attacking = true;
        } else {
            // Attack cooldown countdown
            atkDelay -= dt;
            if (atkDelay < 0.0) atkDelay = 0.0;
            attacking = false;
        }
    }
}

/**
 * @brief Logic executed on JetPack death.
 *
 * Override to add death effects or sounds.
 */
void JetPack::onDeath() {
    // No special death behavior defined
}

/**
 * @brief Returns the score value for killing the JetPack.
 *
 * @return Score value (30).
 */
int JetPack::getScoreValue() { return 30; }
