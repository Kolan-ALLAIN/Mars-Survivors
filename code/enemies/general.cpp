#include "enemies/general.h"
#include "enemies/enemy.h"
#include "game.h"
#include "buildings/building.h"
#include <cmath>
#include <limits>

/**
 * @brief Constructor for the General enemy (boss).
 *
 * Initializes the General's attributes based on database info and current wave multiplier.
 * Sets healing parameters and dimensions.
 *
 * @param game Pointer to the main Game instance.
 * @param startX Starting X coordinate.
 * @param startY Starting Y coordinate.
 */
General::General(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::BOSS) {
    EnemyInfo info = game->getDb()->getEnemyInfo("martian_general");
    path = info.path;
    maxHp = info.hp * game->getWave().getEnemyMultiplicator();
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg * game->getWave().getEnemyMultiplicator();
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    w = info.size;
    h = w;

    healRange = 100.0;        ///< Healing radius for allies
    healAmount = 15;          ///< Amount of HP restored per heal
    healCooldown = 2.0;       ///< Time in seconds between heals
    currentHealCooldown = 0.0;
}

/**
 * @brief Update the General's state each frame.
 *
 * Handles movement towards the closest valid building, attacking if in contact,
 * and healing nearby allied normal enemies on a cooldown.
 *
 * @param dt Delta time (seconds) since last update call.
 */
void General::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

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

    if (targetBuilding) {
        if (targetBuilding->isBroken()) {
            targetBuilding = nullptr;
        } else {
            double bX = targetBuilding->getX();
            double bY = targetBuilding->getY();
            double bW = targetBuilding->getWidth();
            double bH = targetBuilding->getHeight();

            double targetX = bX + bW / 2.0;
            double targetY = bY + bH / 2.0;
            double dx_move = targetX - x;
            double dy_move = targetY - y;
            double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (!touching && distance > 0.0) {
                double stepDistance = spd * dt;
                double normalizedDx = dx_move / distance;
                double normalizedDy = dy_move / distance;

                x += normalizedDx * stepDistance;
                y += normalizedDy * stepDistance;
            }
        }
    }

    // Attack the building if touching and attack cooldown elapsed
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

    // Special ability: heal nearby allied normal enemies periodically
    currentHealCooldown -= dt;
    if (currentHealCooldown <= 0.0) {
        std::vector<Enemy*>* enemies = gameRef->getEnemies();

        for (Enemy* e : *enemies) {
            if (e != this && e->getCategory() == EnemyCategory::NORMAL) {
                double dx = e->getX() - x;
                double dy = e->getY() - y;
                double distSquared = dx * dx + dy * dy;

                if (distSquared <= healRange * healRange) {
                    e->receiveHealing(healAmount);
                }
            }
        }
        currentHealCooldown = healCooldown;
    }
}

/**
 * @brief Behavior triggered when the General dies.
 *
 * Override to add visual effects, sounds, or other death-related logic.
 */
void General::onDeath() {
    // Death behavior (visual effects, sounds, etc.)
}

/**
 * @brief Get the score value awarded for killing the General.
 *
 * @return Fixed score value of 50.
 */
int General::getScoreValue() { return 50; }
