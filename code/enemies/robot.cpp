#include "enemies/robot.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/robotdisablingmissile.h"
#include <cmath>
#include <limits>

Robot::Robot(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {
    w = 16;
    h = 16;
    maxHp = 25;
    hp = maxHp;
    spd = 50;
    dmg = 5;
    spd = 30;
    defaultDelay = 0.0;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;

}

void Robot::update(double dt) {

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
        double dx = (currentTarget->getX() + currentTarget->getWidth() / 2.0) - (x + w / 2.0);
        double dy = (currentTarget->getY() + currentTarget->getHeight() / 2.0) - (y + h / 2.0);
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance > 0.0) {
            if (distance > range) {
                // Déplacement vers la cible
                double step = spd * dt;
                double normDx = dx / distance;
                double normDy = dy / distance;
                x += normDx * step;
                y += normDy * step;
            } else if (atkDelay <= 0.0) {
                // Vérifie si le bâtiment précédent est encore désactivé
                if (!lastDisabledTarget || !lastDisabledTarget->isDisabled() || lastDisabledTarget->isBroken()) {
                    // En portée → Attaque
                    double missileX = x + w / 2.0 - 8;
                    double missileY = y + h / 2.0 - 8;

                    RobotDisablingMissile* missile = new RobotDisablingMissile(gameRef, missileX, missileY, 16, 16, currentTarget);
                    gameRef->addProjectile(missile);

                    lastDisabledTarget = currentTarget;  // mémorise la cible désactivée
                    atkDelay = defaultDelay;
                    attacking = true;
                } else {
                    attacking = false;
                }
            } else {
                atkDelay -= dt;
                attacking = false;
            }
        }
    }
}

void Robot::onDeath() {
    // Effets de destruction, animations, etc.
}

int Robot::getScoreValue() { return 60; }
