#include "projectiles/enemybullet.h"
#include "game.h"
#include "buildings/building.h"
#include <cmath>
#include <limits>

// Constructeur
EnemyBullet::EnemyBullet(Game* game, int damage, double buildX, double buildY, double width, double height, Building* itsTarget)
    : EnemyProjectile(game, damage, buildX, buildY, width, height, itsTarget)
{
    qDebug() << "EnemyBullet constructed with dmg = " << damage;
    speed = 150.0;
}

// Destructeur
EnemyBullet::~EnemyBullet() {}

void EnemyBullet::update(double dt)
{
    if (!target || target->isBroken() || touched) {
        // std::cout << "No valid target or already touched." << std::endl;
        touched = true;
        return;
    }

    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;
    double centerTargetX = target->getX() + target->getWidth() / 2.0;
    double centerTargetY = target->getY() + target->getHeight() / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);
    double stepDistance = speed * dt;

    //std::cout << "Updating bullet: dist = " << distance << ", step = " << stepDistance << std::endl;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon()) {
        //std::cout << "Bullet hit target, applying " << dmg << " damage." << std::endl;
        target->receiveDamage(dmg);
        touched = true;

        if (target->isBroken()) {
            //std::cout << "Target is broken!" << std::endl;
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
