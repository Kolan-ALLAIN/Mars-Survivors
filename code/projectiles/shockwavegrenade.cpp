#include "shockwavegrenade.h"
#include "game.h"
#include <cmath> // Pour std::sqrt
#include <limits> // Pour std::numeric_limits

ShockwaveGrenade::ShockwaveGrenade(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel)
    : BuildingProjectile(game, buildX, buildY, width, height, itsTarget )
{
    speed = 150.0;
    dmg = 5 ;
    level=itsLevel;
    range=50;
}
ShockwaveGrenade::~ShockwaveGrenade() {}

void ShockwaveGrenade::update(double dt)
{
    Enemy* currentClosestEnemy = nullptr;
    double minDistanceSq = std::numeric_limits<double>::max();

    if (gameRef && gameRef->getEnemies()) {
        std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
        if (!allEnemies->empty()) {
            for (Enemy* enemy : *allEnemies) {
                if (enemy && !enemy->isDead())
                {
                    double dx_enemy = enemy->getX() - this->getX();
                    double dy_enemy = enemy->getY() - this->getY();
                    double distanceSq = dx_enemy * dx_enemy + dy_enemy * dy_enemy;

                    if (distanceSq < minDistanceSq) {
                        minDistanceSq = distanceSq;
                        currentClosestEnemy = enemy;
                    }
                }
            }
        }
    }
    this->target = currentClosestEnemy;
    if (!target || target->isDead() || touched)
    {
        touched = true;
        return;
    }
    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    // Calcul du centre de la balle
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;

    // Calcul du centre de la cible
    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt;

    if (distance <= stepDistance + std::numeric_limits<double>::epsilon())
    {
        double impactCenterX = x + w / 2.0;
        double impactCenterY = y + h / 2.0;
        std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
        for (Enemy* enemy : *allEnemies)
        {
            if (!enemy || enemy->isDead())
                continue;
            double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
            double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;
            double dxImpact = enemyCenterX - impactCenterX;
            double dyImpact = enemyCenterY - impactCenterY;
            double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

            if (distanceImpact <= range)
            {
                enemy->receiveDamage(dmg);

                double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                double dxPush = enemyCenterX - impactCenterX;
                double dyPush = enemyCenterY - impactCenterY;
                double distanceToEnemyCenter = std::sqrt(dxPush * dxPush + dyPush * dyPush);

                double shockwaveForce = 200.0;
                double shockwaveDuration = 0.5;

                double pushX = 0.0;
                double pushY = 0.0;

                if (distanceToEnemyCenter > std::numeric_limits<double>::epsilon())
                {
                    pushX = (dxPush / distanceToEnemyCenter) * shockwaveForce;
                    pushY = (dyPush / distanceToEnemyCenter) * shockwaveForce;
                }
                Shockwave* newShockwaveEffect = new Shockwave(this->level, shockwaveDuration, pushX, pushY);
                enemy->addEffect(newShockwaveEffect);
            }
        }
        touched = true; // Marque la balle comme ayant touché
        if (target->isDead()){
            if (target->isDead()) {
                int gained = gameRef->getGameScore();
                gained += target->getScoreValue(); // Score spécifique à l'ennemi
                gameRef->setScore(gained);
                std::cout << "Enemy killed: +" << gained << " points\n";
            }
        }
        gameRef->addExplosion(impactCenterX,impactCenterY, range, QColor(230, 6, 240, 100) );
    }
    else
    {
        if (distance > std::numeric_limits<double>::epsilon())
        {
            double dirX = dx / distance;
            double dirY = dy / distance;
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        }
        else
        {
            touched = true;
        }
    }
}
