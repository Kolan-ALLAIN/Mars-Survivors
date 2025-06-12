#include "projectiles/robotdisablingmissile.h"
#include "game.h"
#include "buildings/building.h"
#include <cmath>
#include <limits>
#include <QDebug>

// Constructeur
RobotDisablingMissile::RobotDisablingMissile(Game* game, double buildX, double buildY, double width, double height, Building* itsTarget)
    : EnemyProjectile(game, buildX, buildY, width, height, itsTarget)
{
    speed = 100.0;  // Un peu plus lent que EnemyBullet
}

// Destructeur
RobotDisablingMissile::~RobotDisablingMissile() {}



void RobotDisablingMissile::update(double dt)
{
    if (finished) return;

    // Si déjà touché et bâtiment désactivé → compte le temps et réactive si 4s écoulées
    if (touched) {
        if (disabledTarget && disabledTarget->isDisabled()) {
            disableTimer += dt;
            if (disableTimer >= 4.0) {
                disabledTarget->setDisabledState(false);
                disabledTarget = nullptr;
                finished = true;
            }
        }else{
            finished = true;
        }
        return;
    }

    // Vérifie que la cible est encore valide
    if (!target || target->isBroken()) {
        touched = true;
        finished = true;
        return;
    }

    // Calcule la position centrale du missile et de la cible
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;
    double centerTargetX = target->getX() + target->getWidth() / 2.0;
    double centerTargetY = target->getY() + target->getHeight() / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);
    double stepDistance = speed * dt;

    if (distance <= stepDistance) {
        qDebug() << "MISSILE A TOUCHÉ UN BÂTIMENT MAGALLLLLLLLL";
        // Collision → désactive le bâtiment
        target->setDisabledState(true);
        disabledTarget = target;
        touched = true;
        disableTimer = 0.0;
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

bool RobotDisablingMissile::isFinished() const {
    // Il est "fini" uniquement après 5 secondes post-impact
    return touched && (!disabledTarget || disableTimer >= 5.0);
}

