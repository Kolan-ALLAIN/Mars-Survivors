#include "enemies/ufo.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemybullet.h"
#include <cmath>
#include <limits>

Ufo::Ufo(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {
    w = 48;
    h = 48;
    hp = 120;
    maxHp = 120;
    spd = 20;
    defaultDelay = 1.5; // Lente attaque
    atkDelay = defaultDelay;
    atkRange = 80; // Portée de tir
    dmg = 15;
    targetBuilding = nullptr;
}

void Ufo::update(double dt) {
    Building* bestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle*>* obstacles = gameRef->getObstacles();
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
                // Trop loin → déplacement vers la cible
                double stepDistance = spd * dt;
                double normDx = dx_move / distance;
                double normDy = dy_move / distance;
                x += normDx * stepDistance;
                y += normDy * stepDistance;

                attacking = false; // Pas encore en train d'attaquer
            } else if (atkDelay <= 0.0) {
                // En portée et prêt à tirer
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;

                EnemyBullet* missile = new EnemyBullet(gameRef, missileX, missileY, 16, 16, targetBuilding, 15);
                gameRef->addProjectile(missile);

                atkDelay = defaultDelay;
                attacking = true;
            } else {
                // En portée mais rechargement en cours → attendre
                atkDelay -= dt;
                if (atkDelay < 0.0) atkDelay = 0.0;
                attacking = false;
            }
        }
    }
}

void Ufo::onDeath() {}
