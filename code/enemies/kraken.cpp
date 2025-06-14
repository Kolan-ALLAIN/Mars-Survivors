#include "enemies/kraken.h"
#include "buildings/building.h"
#include "game.h"
#include "projectiles/enemymissile.h"
#include "projectiles/robotdisablingmissile.h"
#include <cmath>
#include <limits>

Kraken::Kraken(Game* game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::BOSS) {
    EnemyInfo info = game->getDb()->getEnemyInfo("kraken");
    path = info.path;
    maxHp = info.hp * game->getWave().getEnemyMultiplicator();
    hp = maxHp ;
    spd = info.speed;
    dmg = info.atk_dmg * game->getWave().getEnemyMultiplicator();
    defaultDelay = info.atk_delay;
    atkDelay = defaultDelay;
    targetBuilding = nullptr;
    atkRange = info.atk_range;
    w = info.size;
    h = w;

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

                double forceMultiplier = 0.25 * effect->getLevel();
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
        double dx = (targetBuilding->getX() + targetBuilding->getWidth() / 2.0) - (x + w / 2.0);
        double dy = (targetBuilding->getY() + targetBuilding->getHeight() / 2.0) - (y + h / 2.0);
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance > 0.0) {
            if (distance > atkRange) {
                // Déplacement vers la cible
                double step = spd * dt;
                double normDx = dx / distance;
                double normDy = dy / distance;
                x += normDx * step * factor;
                y += normDy * step * factor;
            } else if (atkDelay <= 0.0) {
                // En portée → Attaque
                double missileX = x + w / 2.0 - 8;
                double missileY = y + h / 2.0 - 8;

                EnemyMissile* missile = new EnemyMissile(gameRef,dmg, missileX, missileY, 16, 16, targetBuilding);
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

int Kraken::getScoreValue() { return 100; }
