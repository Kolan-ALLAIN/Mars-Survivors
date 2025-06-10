#ifndef SCOUT_H
#define SCOUT_H

#include "enemies/enemy.h"
#include <vector>
#include <cmath>
#include <limits>


class Scout : public Enemy {
public:
    Scout(Game *game, int startX, int startY);
    void update(double dt) override;
private:
    Building* currentTarget = nullptr;
    double atkDelay = 0.4;
    double defaultAtkDelay = 0.4;
    double speed = 100; // Par exemple
    int damage = 2;
    bool isAtk = false;
};

#endif // SCOUT_H
