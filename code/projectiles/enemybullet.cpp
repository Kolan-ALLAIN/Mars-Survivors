#include "projectiles/enemybullet.h"
#include "game.h"
#include "buildings/building.h"
#include <cmath>
#include <limits>

// Constructeur
EnemyBullet::EnemyBullet(Game* game, double buildX, double buildY, double width, double height, Building* itsTarget, int damage)
    : EnemyProjectile(game, buildX, buildY, width, height, itsTarget), dmg(damage)
{
    speed = 150.0;
}

// Destructeur
EnemyBullet::~EnemyBullet() {}

void EnemyBullet::update(double dt)
{
    // Recherche du bâtiment le plus proche
    Building* currentClosestBuilding = nullptr;
    double minDistanceSq = std::numeric_limits<double>::max();

    if (gameRef && gameRef->getObstacles()) {
        std::vector<Obstacle*>* allObstacles = gameRef->getObstacles();
        for (Obstacle* obs : *allObstacles) {
            Building* building = dynamic_cast<Building*>(obs);
            if (building && !building->isBroken() && building->getType() != SPADEFLOOR) {
                double dx = building->getX() - this->getX();
                double dy = building->getY() - this->getY();
                double distanceSq = dx * dx + dy * dy;

                if (distanceSq < minDistanceSq) {
                    minDistanceSq = distanceSq;
                    currentClosestBuilding = building;
                }
            }
        }
    }

    // Mise à jour de la cible
    this->target = currentClosestBuilding;

    // Si aucune cible valide ou déjà touché
    if (!target || target->isBroken() || touched) {
        touched = true;
        return;
    }

    // Coordonnées centre des objets
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;

    double centerTargetX = target->getX() + target->getWidth() / 2.0;
    double centerTargetY = target->getY() + target->getHeight() / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);
    double stepDistance = speed * dt;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon()) {
        // Collision : applique les dégâts
        target->receiveDamage(dmg);
        touched = true;

        if (target->isBroken()) {
            int temp = gameRef->getGameScore();
            gameRef->setScore(temp + 10);
        }

    } else {
        if (distance > std::numeric_limits<double>::epsilon()) {
            double dirX = dx / distance;
            double dirY = dy / distance;
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        } else {
            touched = true;
        }
    }
}
