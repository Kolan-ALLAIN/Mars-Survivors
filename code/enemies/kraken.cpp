#include "enemies/kraken.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemymissile.h"
#include <cmath>
#include <limits>

Kraken::Kraken(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::BOSS) {
    w = 96;
    h = 96;
    maxHp = 5000;
    hp = maxHp;
    spd = 55;
    dmg = 40;
    defaultDelay = 2.8; // Attaque lente
    targetBuilding = nullptr;
    atkRange = 100;
}

void Kraken::update(double dt) {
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

    targetBuilding = bestTarget;

    if (targetBuilding) {
        double dx = (targetBuilding->getX() + targetBuilding->getWidth() / 2.0) - (x + w / 2.0);
        double dy = (targetBuilding->getY() + targetBuilding->getHeight() / 2.0) - (y + h / 2.0);
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance > 0.0) {
            if (distance > atkRange) {
                // Déplacement vers la cible
                double step = spd * dt;
                double normDx = dx / distance;
                double normDy = dy / distance;
                x += normDx * step;
                y += normDy * step;
            } else if (atkDelay <= 0.0) {
                // En portée → Attaque
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;

                EnemyMissile* missile = new EnemyMissile(gameRef, missileX, missileY, 16, 16, targetBuilding, dmg);
                gameRef->addProjectile(missile);

                atkDelay = defaultDelay;
                attacking = true;
            } else {
                atkDelay -= dt;
                attacking = false;
            }
        }
    }
}

void Kraken::onDeath() {
    // Optionnel : effets visuels de destruction
}
