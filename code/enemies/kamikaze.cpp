#include "enemies/kamikaze.h"
#include "buildings/building.h"
#include "game.h"

Kamikaze::Kamikaze(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) {

    EnemyInfo info = game->getDb()->getEnemyInfo("kamikaze");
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

    deathDmg = info.death_dmg;
    deathRange = info.death_radius;
}

void Kamikaze::update(double dt) {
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
            if (b && !b->isBroken() && b->getType() != SPADEFLOOR) {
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

        bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

        if (!touching && distance > 0.0) {
            double stepDistance = spd * dt;
            double normalizedDx = dx_move / distance;
            double normalizedDy = dy_move / distance;

            x += normalizedDx * stepDistance * factor;
            y += normalizedDy * stepDistance * factor;
        } else if (touching) {
            // Explosion : dégâts à la cible
            targetBuilding->receiveDamage(dmg);

            double impactCenterX = x + sW / 2.0;
            double impactCenterY = y + sH / 2.0;
            double explosionRadius = 125.0; // rayon de l'explosion, ajustable
            int areaDamage = dmg / 2;   // dégâts réduits en zone

            std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
            for (Enemy* enemy : *allEnemies) {
                if (!enemy || enemy == this || enemy->isDead()) continue;

                double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                double dxImpact = enemyCenterX - impactCenterX;
                double dyImpact = enemyCenterY - impactCenterY;
                double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

                if (distanceImpact <= explosionRadius) {
                    enemy->receiveDamage(areaDamage);
                }
            }
            std::vector<Obstacle *>* allObstacles = gameRef->getObstacles();
            for (Obstacle* obs : *allObstacles) {
                Building* b = dynamic_cast<Building*>(obs);
                // Ensure it's a building, not the current target (already damaged), and not broken
                if (b && b != targetBuilding && !b->isBroken()) {
                    double buildingCenterX = b->getX() + b->getWidth() / 2.0;
                    double buildingCenterY = b->getY() + b->getHeight() / 2.0;

                    double dxImpact = buildingCenterX - impactCenterX;
                    double dyImpact = buildingCenterY - impactCenterY;
                    double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

                    if (distanceImpact <= explosionRadius) {
                        b->receiveDamage(areaDamage); // Buildings take the same area damage
                    }
                }
            }
            gameRef->addExplosion(impactCenterX,impactCenterY, explosionRadius, QColor(255, 0, 0, 100) );
            this->hp = 0; // Meurt après l’explosion
        }
    }
}

void Kamikaze::onDeath() {
    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();
    int deathRangeSquared = deathRange * deathRange, centerX = x + w / 2.0, centerY = y + h / 2;
    for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
        if (Building *b = dynamic_cast<Building *>(*it)) {
            int dx = b->getX() + b->getWidth() / 2 - centerX, dy = b->getY() + b->getHeight() / 2 - centerY;
            if (dx * dx + dy * dy <= deathRangeSquared) {
                b->receiveDamage(deathDmg);
            }
        }
    }
}

int Kamikaze::getScoreValue() { return 20; }
