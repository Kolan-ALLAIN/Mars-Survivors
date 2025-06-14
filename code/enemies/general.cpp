#include "enemies/general.h"
#include "enemies/enemy.h"
#include "game.h"
#include "buildings/building.h"
#include <cmath>
#include <limits>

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

    healRange = 100.0; // Rayon de soin
    healAmount = 15; // PV restaurés
    healCooldown = 2.0; // Temps entre deux soins
    currentHealCooldown = 0.0;
}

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

    // Attaque si en contact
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

    // Capacité spéciale : soin des alliés proches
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


void General::onDeath() {
    // Comportement à la mort (effets visuels, sons, etc.)
}

int General::getScoreValue() { return 50; }
