#ifndef SAPPER_H
#define SAPPER_H

#include "enemies/enemy.h"
#include <vector>
#include <cmath>
#include <limits>

class Sapper : public Enemy {
public:
    Sapper(Game *game, int startX, int startY);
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

#endif // SAPPER_H
