#include "sapper.h"
#include "buildings/building.h"
#include "buildings/solarpanel.h" // Assurez-vous d'inclure les en-têtes des bâtiments
#include "buildings/extractor.h"    // de production
#include "game.h"
#include <vector>
#include <cmath>
#include <limits>

Sapper::Sapper(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, EnemyCategory::NORMAL) { // Adjusted stats for Sapper
    EnemyInfo info = game->getDb()->getEnemyInfo("sapper");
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

void Sapper::update(double dt) {
    double sW = getWidth();
    double sH = getHeight();
    Building* newClosestProductionTarget = nullptr;
    Building* newClosestOtherTarget = nullptr;
    double minDistProductionSquared = std::numeric_limits<double>::max();
    double minDistOtherSquared = std::numeric_limits<double>::max();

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

                // Prioritize production buildings
                SolarPanel* sp = dynamic_cast<SolarPanel*>(b);
                Extractor* m = dynamic_cast<Extractor*>(b);

                if (sp || m) { // It's a production building
                    if (distSquared < minDistProductionSquared) {
                        minDistProductionSquared = distSquared;
                        newClosestProductionTarget = b;
                    }
                } else { // It's another type of building
                    if (distSquared < minDistOtherSquared) {
                        minDistOtherSquared = distSquared;
                        newClosestOtherTarget = b;
                    }
                }
            }
        }

        // Set targetBuilding based on priority
        if (newClosestProductionTarget) {
            targetBuilding = newClosestProductionTarget;
        } else {
            targetBuilding = newClosestOtherTarget;
        }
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
        if (targetBuilding->isBroken()) {
            targetBuilding = nullptr;
        } else {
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

                double newX = x + normalizedDx * stepDistance;
                double newY = y + normalizedDy * stepDistance;

                // Vérifie s'il y aurait collision avec un autre bâtiment (non cible)
                bool collision = false;
                for (Obstacle* obs : *obstacles) {
                    if (obs == targetBuilding) continue;
                    Building* b = dynamic_cast<Building*>(obs);
                    if (!b || b->isBroken()) continue;

                    double bX = b->getX();
                    double bY = b->getY();
                    double bW = b->getWidth();
                    double bH = b->getHeight();

                    if (!(newX + sW < bX || newX > bX + bW || newY + sH < bY || newY > bY + bH)) {
                        collision = true;
                        break;
                    }
                }

                if (!collision) {
                    x = newX * factor;
                    y = newY * factor;
                }
                // Sinon, ne bouge pas pour éviter de traverser un bâtiment
            }
        }
    }

    if (atkDelay <= 0) {
        if (targetBuilding) {
            double bX = targetBuilding->getX();
            double bY = targetBuilding->getY();
            double bW = targetBuilding->getWidth();
            double bH = targetBuilding->getHeight();

            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (touching) {
                targetBuilding->receiveDamage(dmg);
                atkDelay += defaultDelay;
                attacking = true;
            }
        }
    } else {
        atkDelay -= dt;
        attacking = false;
    }
}
void Sapper::onDeath() {

}

int Sapper::getScoreValue() { return 25; }
