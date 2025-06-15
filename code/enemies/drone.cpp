#include "enemies/drone.h"
#include "buildings/building.h"
#include "projectiles/enemybullet.h"
#include "projectiles/enemymissile.h"
#include "game.h"
#include <cmath>
#include <limits>
#include <iostream>
#include <QDebug>

/**
 * @brief Constructs a Drone enemy.
 *
 * Initializes the drone's stats and attributes based on database info.
 *
 * @param game Pointer to the game instance.
 * @param startX Initial X position.
 * @param startY Initial Y position.
 */
Drone::Drone(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {

    EnemyInfo info = game->getDb()->getEnemyInfo("drone");
    path = info.path;
    maxHp = info.hp;
    w = info.size;
    h = w;
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    range = info.atk_range;
}

/**
 * @brief Updates the drone state every frame.
 *
 * Finds the closest valid target building, applies active effects,
 * handles movement towards the target, and manages attack timing.
 *
 * @param dt Delta time since last update (seconds).
 */
void Drone::update(double dt) {
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    // Find closest valid target building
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

    // Apply effects that influence movement and behavior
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

            if (stunEffect) {
                // If stunned, skip further updates this frame
                return;
            }
            if (shockwaveEffect) {
                double forceMultiplier = 1.0 + effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }
            if (slowDownEffect) {
                factor = 0.5; // Slow movement by half
            }
            if (burnEffect) {
                hp -= burnEffect->getDamage(); // Take burn damage
            }
            ++it;
        }
    }

    // Move toward and attack target building if present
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

        if (distance > range) {
            // Too far, move closer
            double stepDistance = spd * dt;
            double normDx = dx_move / distance;
            double normDy = dy_move / distance;
            x += normDx * stepDistance * factor;
            y += normDy * stepDistance * factor;
            attacking = false;
        } else if (atkDelay <= 0.0) {
            // In range and attack cooldown finished, fire a projectile
            double missileX = x + w / 2.0 - 8;
            double missileY = y + h / 2.0 - 8;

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

/**
 * @brief Handles the drone's death event.
 *
 * Triggers an area-of-effect explosion that damages nearby enemies and buildings,
 * then displays a red semi-transparent explosion effect.
 */
void Drone::onDeath() {
    double impactCenterX = x + w / 2.0;
    double impactCenterY = y + h / 2.0;
    double explosionRadius = 100.0; // Explosion radius
    int areaDamage = dmg * 3;       // Area damage value

    // Damage nearby enemies
    std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
    for (Enemy* enemy : *allEnemies) {
        if (!enemy || enemy == this || enemy->isDead()) continue;

        double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
        double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

        double dx = enemyCenterX - impactCenterX;
        double dy = enemyCenterY - impactCenterY;
        double dist = std::sqrt(dx * dx + dy * dy);

        if (dist <= explosionRadius) {
            enemy->receiveDamage(areaDamage);
        }
    }

    // Damage nearby buildings
    std::vector<Obstacle*>* allObstacles = gameRef->getObstacles();
    for (Obstacle* obs : *allObstacles) {
        Building* b = dynamic_cast<Building*>(obs);
        if (b && !b->isBroken()) {
            double centerX = b->getX() + b->getWidth() / 2.0;
            double centerY = b->getY() + b->getHeight() / 2.0;

            double dx = centerX - impactCenterX;
            double dy = centerY - impactCenterY;
            double dist = std::sqrt(dx * dx + dy * dy);

            if (dist <= explosionRadius) {
                b->receiveDamage(areaDamage);
            }
        }
    }

    // Add a red semi-transparent explosion effect
    gameRef->addExplosion(impactCenterX, impactCenterY, explosionRadius, QColor(255, 0, 0, 100));
}

/**
 * @brief Returns the score value awarded for killing this drone.
 *
 * @return int Score value (25).
 */
int Drone::getScoreValue() { return 25; }
