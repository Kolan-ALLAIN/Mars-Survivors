#include "enemies/drone.h"
#include "buildings/building.h"
#include "projectiles/enemybullet.h"
#include "projectiles/enemymissile.h"
#include "game.h"
#include <cmath>
#include <limits>
#include <iostream>
#include <QDebug>

Drone::Drone(Game *game, int startX, int startY)
<<<<<<< HEAD
    : Enemy(game, startX, startY, 16, 16, 25, 30, 10, EnemyCategory::FLYING) {

=======
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {
    w = 16;
    h = 16;
    maxHp = 25;
    hp = maxHp;
    spd = 30;
    dmg = 10;
>>>>>>> kolan
    defaultDelay = 1.3;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
}

void Drone::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    for (Obstacle* obs : *obstacles) {
        Building *b = dynamic_cast<Building *>(obs);
        if (b && !b->isBroken() && b->getType() != SPADEFLOOR && b->getType() != WALL) {
            double dx = b->getX() - x;
            double dy = b->getY() - y;
            double distSquared = dx * dx + dy * dy;

            if (distSquared < minDistSquared) {
                minDistSquared = distSquared;
                newClosestTarget = b;
            }
        }
    }
    targetBuilding = newClosestTarget;

    // LES EFFETS PS : ajout * factor dans le mouvement !
    double factor = 1;
    for (auto it = effects.begin(); it != effects.end(); )
    {
        Effect* effect = *it;

        effect->update(dt);

        if (effect->isDurationOver())
        {
            delete effect;
            it = effects.erase(it);
        }
        else
        {
            Shockwave* shockwaveEffect = dynamic_cast<Shockwave*>(effect);
            Stun* stunEffect = dynamic_cast<Stun*>(effect);
            SlowDown* slowDownEffect = dynamic_cast<SlowDown*>(effect);
            Burn* burnEffect = dynamic_cast<Burn*>(effect);
            if (stunEffect)
            {
                return;
            }
            if (shockwaveEffect)
            {

                double forceMultiplier = 1.0 + effect->getLevel();
                this->x += static_cast<double>(shockwaveEffect->getSpeedX()) * dt * forceMultiplier;
                this->y += static_cast<double>(shockwaveEffect->getSpeedY()) * dt * forceMultiplier;
            }
            if (slowDownEffect)
            {
                factor = 0.5;
            }
            if (burnEffect)
            {
                hp -= burnEffect->getDamage();
            }

            ++it;
        }
    }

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

        if (distance > 50) { // trop loin → on s'approche
            double stepDistance = spd * dt;
            double normDx = dx_move / distance;
            double normDy = dy_move / distance;
            x += normDx * stepDistance * factor;
            y += normDy * stepDistance * factor;
            attacking = false;
        } else if (atkDelay <= 0.0) {
            // En portée et prêt à tirer
            double missileX = x + w / 2.0 - 8;
            double missileY = y + h / 2.0 - 8;

            EnemyBullet* missile = new EnemyBullet(gameRef, missileX, missileY, 16, 16, targetBuilding, 10);
            gameRef->addProjectile(missile);

            atkDelay = defaultDelay;
            attacking = true;
        } else {
            atkDelay -= dt;
            if (atkDelay < 0.0) atkDelay = 0.0;
            attacking = false;
        }
    }
}

void Drone::onDeath() {
        double impactCenterX = x + w / 2.0;
        double impactCenterY = y + h / 2.0;
        double explosionRadius = 100.0; // rayon de l'explosion
        int areaDamage = dmg * 3;    // dégâts en zone

        // Dégâts aux ennemis
        std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
        for (Enemy* enemy : *allEnemies) {
            if (!enemy || enemy == this || enemy->isDead()) continue;

            double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
            double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

            double dx = enemyCenterX - impactCenterX;
            double dy = enemyCenterY - impactCenterY;
            double dist = std::sqrt(dx * dx + dy * dy);

            if (dist <= explosionRadius) {
                enemy->receiveDamage(areaDamage);
            }
        }
        // Dégâts aux bâtiments
        std::vector<Obstacle*>* allObstacles = gameRef->getObstacles();
        for (Obstacle* obs : *allObstacles) {
            Building* b = dynamic_cast<Building*>(obs);
            if (b && !b->isBroken()) {
                double centerX = b->getX() + b->getWidth() / 2.0;
                double centerY = b->getY() + b->getHeight() / 2.0;

                double dx = centerX - impactCenterX;
                double dy = centerY - impactCenterY;
                double dist = std::sqrt(dx * dx + dy * dy);

                if (dist <= explosionRadius) {
                    b->receiveDamage(areaDamage);
                }
            }
        }
        // Affiche une explosion rouge semi-transparente
        gameRef->addExplosion(impactCenterX, impactCenterY, explosionRadius, QColor(255, 0, 0, 100));
}

int Drone::getScoreValue() { return 25; }
