#include "enemies/ufo.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemybullet.h"
#include <cmath>
#include <limits>

Ufo::Ufo(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, 48, 48, 120, 20, dmg, EnemyCategory::FLYING) {
    defaultAtkDelay = 1.5; // Lente attaque
    atkDelay = defaultAtkDelay;
    currentTarget = nullptr;
    range = 80; // Portée de tir
    damage=dmg;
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

    currentTarget = bestTarget;

    if (currentTarget) {
        double bX = currentTarget->getX();
        double bY = currentTarget->getY();
        double bW = currentTarget->getWidth();
        double bH = currentTarget->getHeight();

        double targetX = bX + bW / 2.0;
        double targetY = bY + bH / 2.0;
        double dx_move = targetX - x;
        double dy_move = targetY - y;
        double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

        if (distance > 0.0) {
            if (distance > range) {
                // Trop loin → déplacement vers la cible
                std::cout << "dt=" << dt << ", speed=" << speed << std::endl;
                double stepDistance = speed * dt;
                double normDx = dx_move / distance;
                double normDy = dy_move / distance;
                x += normDx * stepDistance;
                y += normDy * stepDistance;

                isAtk = false; // Pas encore en train d'attaquer
                std::cout << "Ufo moving to target: dx=" << normDx << ", dy=" << normDy << ", x=" << x << ", y=" << y << std::endl;
            } else if (atkDelay <= 0.0) {
                // En portée et prêt à tirer
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;

                EnemyBullet* missile = new EnemyBullet(gameRef, missileX, missileY, 16, 16, currentTarget, 15);
                gameRef->addProjectile(missile);

                atkDelay = defaultAtkDelay;
                isAtk = true;
            } else {
                // En portée mais rechargement en cours → attendre
                atkDelay -= dt;
                if (atkDelay < 0.0) atkDelay = 0.0;
                isAtk = false;
            }
        }
    }
}

void Ufo::onDeath() {

}
