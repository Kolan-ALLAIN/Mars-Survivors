#ifndef TANK_H
#define TANK_H

#include "enemy.h"

class Tank : public Enemy {
public:
    Tank(Game *game, int startX, int startY);
    void update(double dt) override;
    virtual void onDeath();
    virtual int getScoreValue() override;

private:
    Building* currentTarget = nullptr;
    double atkDelay = 0.5;
    double defaultAtkDelay = 0.6;
    double speed = 50; // Par exemple
    int damage = 2;

    double range;
};

#endif // TANK_H
