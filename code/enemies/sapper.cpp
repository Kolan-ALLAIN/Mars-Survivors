#include "sapper.h"
#include "buildings/building.h"
#include "buildings/solarpanel.h"   // Production buildings
#include "buildings/extractor.h"    // Production buildings
#include "game.h"
#include <vector>
#include <cmath>
#include <limits>

/**
 * @brief Constructs a Sapper enemy with stats initialized from the game database.
 *
 * @param game Pointer to the current game instance.
 * @param startX Starting X position.
 * @param startY Starting Y position.
 */
Sapper::Sapper(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {
    EnemyInfo info = game->getDb()->getEnemyInfo("sapper");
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
 * @brief Updates the Sapper enemy each frame.
 *
 * The Sapper prioritizes targeting production buildings (SolarPanels, Extractors),
 * moves towards the closest valid target avoiding collisions, and attacks when in contact.
 * Applies ongoing status effects such as stun, burn, slowdown, and shockwave.
 *
 * @param dt Time elapsed since last update (in seconds).
 */
void Sapper::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();

    Building* newClosestProductionTarget = nullptr;
    Building* newClosestOtherTarget = nullptr;
    double minDistProductionSquared = std::numeric_limits<double>::max();
    double minDistOtherSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    if (obstacles->empty()) {
        targetBuilding = nullptr;
    } else {
        // Find closest production building and closest other building
        for (Obstacle* obs : *obstacles) {
            Building *b = dynamic_cast<Building *>(obs);
            if (b && !b->isBroken() && b->getType() != SPADEFLOOR) {
                double dx = b->getX() - x;
                double dy = b->getY() - y;
                double distSquared = dx * dx + dy * dy;

                // Check if building is a production type
                SolarPanel* sp = dynamic_cast<SolarPanel*>(b);
                Extractor* m = dynamic_cast<Extractor*>(b);

                if (sp || m) {
                    if (distSquared < minDistProductionSquared) {
                        minDistProductionSquared = distSquared;
                        newClosestProductionTarget = b;
                    }
                } else {
                    if (distSquared < minDistOtherSquared) {
                        minDistOtherSquared = distSquared;
                        newClosestOtherTarget = b;
                    }
                }
            }
        }

        // Prioritize production buildings as target
        if (newClosestProductionTarget) {
            targetBuilding = newClosestProductionTarget;
        } else {
            targetBuilding = newClosestOtherTarget;
        }
    }

    // Apply status effects to movement and health
    double factor = 1.0;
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
                // Stunned: stop all actions immediately
                return;
            }
            if (shockwaveEffect) {
                double forceMultiplier = 1.0 + effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }
            if (slowDownEffect) {
                factor = 0.5; // Slow movement speed by half
            }
            if (burnEffect) {
                hp -= burnEffect->getDamage(); // Take burn damage
            }

            ++it;
        }
    }

    // Move towards target if valid and no collision, adjusted by effect factor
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

            // Check if touching the building
            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (!touching && distance > 0.0) {
                double stepDistance = spd * dt;
                double normalizedDx = dx_move / distance;
                double normalizedDy = dy_move / distance;

                double newX = x + normalizedDx * stepDistance;
                double newY = y + normalizedDy * stepDistance;

                // Check collisions with other buildings (excluding target)
                bool collision = false;
                for (Obstacle* obs : *obstacles) {
                    if (obs == targetBuilding) continue;
                    Building* b = dynamic_cast<Building*>(obs);
                    if (!b || b->isBroken()) continue;

                    double bX = b->getX();
                    double bY = b->getY();
                    double bW = b->getWidth();
                    double bH = b->getHeight();

                    if (!(newX + sW < bX || newX > bX + bW || newY + sH < bY || newY > bY + bH)) {
                        collision = true;
                        break;
                    }
                }

                if (!collision) {
                    x = newX * factor;
                    y = newY * factor;
                }
                // else: don't move to avoid passing through buildings
            }
        }
    }

    // Attack target if in contact and cooldown expired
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
 * @brief Called when the Sapper enemy dies.
 *
 * Can be used to trigger death effects or cleanup.
 */
void Sapper::onDeath() {
    // No special death behavior yet
}

/**
 * @brief Returns the score value awarded for defeating the Sapper.
 *
 * @return int Score points.
 */
int Sapper::getScoreValue() { return 25; }
