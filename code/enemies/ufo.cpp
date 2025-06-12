#include "enemies/ufo.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemybullet.h"
#include <cmath>
#include <limits>

Ufo::Ufo(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {
     // Portée de tir

    EnemyInfo info = game->getDb()->getEnemyInfo("drone");
    path = info.path;
    maxHp = info.hp;
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    atkRange = info.atk_range;
    w = info.size;
    h = w;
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

    targetBuilding = bestTarget;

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

        if (distance > 0.0) {
            if (distance > atkRange) {
                // Trop loin → déplacement vers la cible
                double stepDistance = spd * dt;
                double normDx = dx_move / distance;
                double normDy = dy_move / distance;
                x += normDx * stepDistance * factor;
                y += normDy * stepDistance * factor;

                attacking = false; // Pas encore en train d'attaquer
            } else if (atkDelay <= 0.0) {
                // En portée et prêt à tirer
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;

                EnemyBullet* missile = new EnemyBullet(gameRef, missileX, missileY, 16, 16, targetBuilding, 15);
                gameRef->addProjectile(missile);

                atkDelay = defaultDelay;
                attacking = true;
            } else {
                // En portée mais rechargement en cours → attendre
                atkDelay -= dt;
                if (atkDelay < 0.0) atkDelay = 0.0;
                attacking = false;
            }
        }
    }
}

void Ufo::onDeath() {

}

int Ufo::getScoreValue() { return 35; }
