#include "enemies/kamikaze.h"
#include "buildings/building.h"
#include "game.h"

/**
 * @brief Constructs a Kamikaze enemy with stats from the game database.
 *
 * @param game Pointer to the current game instance.
 * @param startX Starting X position.
 * @param startY Starting Y position.
 */
Kamikaze::Kamikaze(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {

    EnemyInfo info = game->getDb()->getEnemyInfo("kamikaze");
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

    deathDmg = info.death_dmg;
    deathRange = info.death_radius;
}

/**
 * @brief Updates the Kamikaze enemy's state each frame.
 *
 * The enemy seeks the closest building target and moves toward it,
 * applying status effects such as stun, slow, burn, or shockwave.
 * Upon contact, it explodes dealing direct damage and area damage.
 *
 * @param dt Delta time since last update (in seconds).
 */
void Kamikaze::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    if (obstacles->empty()) {
        targetBuilding = nullptr;
    } else {
        // Find closest valid building target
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

    // Apply status effects and modify movement factor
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
                // Enemy is stunned; skip further updates
                return;
            }
            if (shockwaveEffect)
            {
                // Apply shockwave displacement
                double forceMultiplier = 1.0 + effect->getLevel();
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
        double bX = targetBuilding->getX();
        double bY = targetBuilding->getY();
        double bW = targetBuilding->getWidth();
        double bH = targetBuilding->getHeight();

        double targetX = bX + bW / 2.0;
        double targetY = bY + bH / 2.0;
        double dx_move = targetX - x;
        double dy_move = targetY - y;
        double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

        // Check if touching the target building
        bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

        if (!touching && distance > 0.0) {
            // Move towards the target
            double stepDistance = spd * dt;
            double normalizedDx = dx_move / distance;
            double normalizedDy = dy_move / distance;

            x += normalizedDx * stepDistance * factor;
            y += normalizedDy * stepDistance * factor;
        } else if (touching) {
            // On contact: explode and deal damage

            // Direct damage to target building
            targetBuilding->receiveDamage(dmg);

            // Explosion center coordinates
            double impactCenterX = x + sW / 2.0;
            double impactCenterY = y + sH / 2.0;
            double explosionRadius = 125.0; // Explosion radius, can be adjusted
            int areaDamage = dmg / 2;       // Reduced area damage

            // Damage other enemies within explosion radius
            std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
            for (Enemy* enemy : *allEnemies) {
                if (!enemy || enemy == this || enemy->isDead()) continue;

                double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                double dxImpact = enemyCenterX - impactCenterX;
                double dyImpact = enemyCenterY - impactCenterY;
                double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

                if (distanceImpact <= explosionRadius) {
                    enemy->receiveDamage(areaDamage);
                }
            }

            // Damage other buildings within explosion radius
            std::vector<Obstacle *>* allObstacles = gameRef->getObstacles();
            for (Obstacle* obs : *allObstacles) {
                Building* b = dynamic_cast<Building*>(obs);
                if (b && b != targetBuilding && !b->isBroken()) {
                    double buildingCenterX = b->getX() + b->getWidth() / 2.0;
                    double buildingCenterY = b->getY() + b->getHeight() / 2.0;

                    double dxImpact = buildingCenterX - impactCenterX;
                    double dyImpact = buildingCenterY - impactCenterY;
                    double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

                    if (distanceImpact <= explosionRadius) {
                        b->receiveDamage(areaDamage);
                    }
                }
            }

            // Add visual explosion effect
            gameRef->addExplosion(impactCenterX, impactCenterY, explosionRadius, QColor(255, 0, 0, 100));

            // Mark this enemy as dead
            this->hp = 0;
        }
    }
}

/**
 * @brief Called when the Kamikaze enemy dies.
 *
 * Deals area damage to buildings within the death radius.
 */
void Kamikaze::onDeath() {
    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();
    int deathRangeSquared = deathRange * deathRange;
    int centerX = x + w / 2.0;
    int centerY = y + h / 2.0;

    for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
        if (Building *b = dynamic_cast<Building *>(*it)) {
            int dx = b->getX() + b->getWidth() / 2 - centerX;
            int dy = b->getY() + b->getHeight() / 2 - centerY;
            if (dx * dx + dy * dy <= deathRangeSquared) {
                b->receiveDamage(deathDmg);
            }
        }
    }
}

/**
 * @brief Returns the score value given when this enemy is defeated.
 *
 * @return int Score points.
 */
int Kamikaze::getScoreValue() { return 20; }
