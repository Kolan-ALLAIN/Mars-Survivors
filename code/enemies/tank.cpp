#include "enemies/tank.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemymissile.h"
#include <cmath>
#include <limits>


    Tank::Tank(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, 48, 48, 130, 20, 0.5, EnemyCategory::NORMAL) {
    defaultAtkDelay = 2.6; // Attaque lente
    currentTarget = nullptr;
    range = 200 ; // 20$ cases de portée (en pixels si 1 case = 10px)
}

    void Tank::update(double dt) {
        Building* bestTarget = nullptr;
        double minDistSquared = std::numeric_limits<double>::max();

        std::vector<Obstacle*>* obstacles = gameRef->getObstacles();

        for (Obstacle* obs : *obstacles) {
            Building* b = dynamic_cast<Building*>(obs);
            if (b && !b->isBroken() && b->getType() != SPADEFLOOR) {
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
                    // Trop loin → déplacement
                    double stepDistance = speed * dt;
                    double normDx = dx_move / distance;
                    double normDy = dy_move / distance;
                    x += normDx * stepDistance;
                    y += normDy * stepDistance;
                } else if (atkDelay <= 0.0) {
                    // En portée → tirer un missile
                    double missileX = x + w / 2.0 - 8;  // Centrage du missile (w = 48, missile = 16)
                    double missileY = y + h / 2.0 - 8;

                    EnemyMissile* missile = new EnemyMissile(gameRef, missileX, missileY, 16, 16, currentTarget,30);
                    gameRef->addProjectile(missile);


                    atkDelay = defaultAtkDelay;
                    attacking = true;
                } else {
                    atkDelay -= dt;
                    attacking = false;
                }
            }
        }
    }

    void Tank::onDeath() {

    }


