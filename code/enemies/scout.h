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
    virtual void onDeath();
private:
    Building* currentTarget = nullptr;
    double atkDelay = 1;
    double defaultAtkDelay = 1;
    double speed = 100; // Par exemple
    int damage = 1;
    bool isAtk = false;
};

#endif // SCOUT_H
