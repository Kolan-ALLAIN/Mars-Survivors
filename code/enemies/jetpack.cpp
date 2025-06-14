#include "enemies/jetpack.h"
#include "buildings/building.h"
#include "projectiles/enemybullet.h"
#include "game.h"
#include <cmath>
#include <limits>

JetPack::JetPack(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::FLYING) {
    EnemyInfo info = game->getDb()->getEnemyInfo("jetpack");
    path = info.path;
    maxHp = info.hp;
    hp = maxHp;
    spd = info.speed;
    dmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    w = info.size;
    h = w;
}

void JetPack::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    if (obstacles->empty()) {
        targetBuilding = nullptr;
    } else {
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
    }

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

    if (targetBuilding && !targetBuilding->isBroken()) {
        double bX = targetBuilding->getX();
        double bY = targetBuilding->getY();
        double bW = targetBuilding->getWidth();
        double bH = targetBuilding->getHeight();

        double targetX = bX + bW / 2.0;
        double targetY = bY + bH / 2.0;
        double dx_move = targetX - x;
        double dy_move = targetY - y;
        double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

        // Vérifie s’il touche la cible
        bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

        if (!touching && distance > 0.0) {
            // Se déplace vers la cible
            double stepDistance = spd * dt;
            double normDx = dx_move / distance;
            double normDy = dy_move / distance;

            x += normDx * stepDistance * factor;
            y += normDy * stepDistance * factor;
            attacking = false;
        } else if (touching && atkDelay <= 0.0) {
            // En contact → attaque avec projectile
            double missileX = x + w / 2.0 - 8;
            double missileY = y + h / 2.0 - 8;

            EnemyBullet* bullet = new EnemyBullet(gameRef,dmg, missileX, missileY, 16, 16, targetBuilding);
            gameRef->addProjectile(bullet);

            atkDelay = defaultDelay;
            attacking = true;
        } else {
            // Rechargement de l'attaque"
            atkDelay -= dt;
            if (atkDelay < 0.0) atkDelay = 0.0;
            attacking = false;
        }
    }
}

void JetPack::onDeath() {

}

int JetPack::getScoreValue() { return 30; }

