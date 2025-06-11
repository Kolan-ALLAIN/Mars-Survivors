#include "sapper.h"
#include "buildings/building.h"
#include "buildings/solarpanel.h" // Assurez-vous d'inclure les en-têtes des bâtiments
#include "buildings/extractor.h"    // de production
#include "game.h"
#include <vector>
#include <cmath>
#include <limits>

Sapper::Sapper(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, 16, 16, 30, 120, 1, EnemyCategory::NORMAL) { // Adjusted stats for Sapper
    defaultDelay = 1;
    currentTarget = nullptr;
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
        currentTarget = nullptr;
    } else {
        for (Obstacle* obs : *obstacles) {
            Building *b = dynamic_cast<Building *>(obs);
            if (b && !b->isBroken()) {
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

        // Set currentTarget based on priority
        if (newClosestProductionTarget) {
            currentTarget = newClosestProductionTarget;
        } else {
            currentTarget = newClosestOtherTarget;
        }
    }


    if (currentTarget) {
        if (currentTarget->isBroken()) {
            currentTarget = nullptr;
        } else {
            double bX = currentTarget->getX();
            double bY = currentTarget->getY();
            double bW = currentTarget->getWidth();
            double bH = currentTarget->getHeight();

            double targetX = bX + bW / 2.0;
            double targetY = bY + bH / 2.0;
            double dx_move = targetX - x;
            double dy_move = targetY - y;
            double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (!touching && distance > 0.0) {
                double step = speed * dt;
                double dx = (dx_move / distance) * step;
                double dy = (dy_move / distance) * step;

                double newX = x + dx;
                double newY = y + dy;

                auto checkCollision = [&](double testX, double testY) {
                    for (Obstacle* obs : *obstacles) {
                        if (obs == currentTarget) continue;
                        Building* b = dynamic_cast<Building*>(obs);
                        if (!b || b->isBroken()) continue;
                        if (!(testX + sW < b->getX() || testX > b->getX() + b->getWidth() ||
                              testY + sH < b->getY() || testY > b->getY() + b->getHeight())) {
                            return true;
                        }
                    }
                    return false;
                };

                if (!checkCollision(newX, newY)) {
                    x = newX;
                    y = newY;
                } else if (!checkCollision(x + dx, y)) {
                    x += dx;
                } else if (!checkCollision(x, y + dy)) {
                    y += dy;
                }
            }
                // Sinon, ne bouge pas pour éviter de traverser un bâtiment
            }
        }


    if (atkDelay <= 0) {
        if (currentTarget) {
            double bX = currentTarget->getX();
            double bY = currentTarget->getY();
            double bW = currentTarget->getWidth();
            double bH = currentTarget->getHeight();

            bool touching = !(x + sW < bX || x > bX + bW || y + sH < bY || y > bY + bH);

            if (touching) {
                currentTarget->receiveDamage(damage);
                atkDelay += defaultAtkDelay;
                isAtk = true;
            }
        }
    } else {
        atkDelay -= dt;
        isAtk = false;
    }
}
