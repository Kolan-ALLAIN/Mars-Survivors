#include "enemymissile.h"
#include "game.h"
#include <cmath> // Pour std::sqrt
#include <limits> // Pour std::numeric_limits

EnemyMissile::EnemyMissile(Game* game, double buildX, double buildY, int width, int height, Building* itsTarget, int damage)
    : EnemyProjectile(game, buildX, buildY, width, height, itsTarget )
{
    speed = 150.0;
    dmg = damage;
    range=50;
}
EnemyMissile::~EnemyMissile() {}

void EnemyMissile::update(double dt)
{
    Building* closestBuilding = nullptr;
    double minDistanceSq = std::numeric_limits<double>::max();

    if (gameRef && gameRef->getObstacles()) {
        std::vector<Obstacle*>* obstacles = gameRef->getObstacles();
        for (Obstacle* obs : *obstacles) {
            Building* b = dynamic_cast<Building*>(obs);
            if (b && !b->isBroken() && b->getType() != SPADEFLOOR) {
                double dx = b->getX() - this->getX();
                double dy = b->getY() - this->getY();
                double distanceSq = dx * dx + dy * dy;

                if (distanceSq < minDistanceSq) {
                    minDistanceSq = distanceSq;
                    closestBuilding = b;
                }
            }
        }
    }

    this->target = closestBuilding;

    if (!target || target->isBroken() || touched) {
        touched = true;
        return;
    }

    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    double centerMissileX = x + w / 2.0;
    double centerMissileY = y + h / 2.0;

    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerMissileX;
    double dy = centerTargetY - centerMissileY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon()) {
        double impactCenterX = x + w / 2.0;
        double impactCenterY = y + h / 2.0;

        std::vector<Obstacle*>* obstacles = gameRef->getObstacles();
        for (Obstacle* obs : *obstacles) {
            Building* b = dynamic_cast<Building*>(obs);
            if (!b || b->isBroken()) continue;

            double bCenterX = b->getX() + b->getWidth() / 2.0;
            double bCenterY = b->getY() + b->getHeight() / 2.0;

            double dxImpact = bCenterX - impactCenterX;
            double dyImpact = bCenterY - impactCenterY;
            double distImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

            if (distImpact <= range) {
                b->receiveDamage(dmg);
            }
        }
        std::vector<Enemy*>* enemies = gameRef->getEnemies(); // Assure-toi que cette méthode existe
        if (enemies) {
            for (Enemy* enemy : *enemies) {
                if (!enemy || enemy->isDead()) continue;

                double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                double dxEnemy = enemyCenterX - impactCenterX;
                double dyEnemy = enemyCenterY - impactCenterY;
                double distEnemy = std::sqrt(dxEnemy * dxEnemy + dyEnemy * dyEnemy);

                if (distEnemy <= range) {
                    enemy->receiveDamage(dmg);
                }
            }
        }

        touched = true;

        if (target->isBroken()) {
            int gained = gameRef->getGameScore();
            gained += 10;
            gameRef->setScore(gained);
            std::cout << "Enemy killed: +" << gained << " points\n";
        }

        gameRef->addExplosion(impactCenterX, impactCenterY, range, QColor(255, 0, 0, 100));
    }
    else {
        if (distance > std::numeric_limits<double>::epsilon()) {
            double dirX = dx / distance;
            double dirY = dy / distance;
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        }
        else {
            touched = true;
        }
    }
}
