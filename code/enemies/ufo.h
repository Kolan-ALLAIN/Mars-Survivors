#ifndef UFO_H
#define UFO_H

#include "enemy.h"

class Ufo : public Enemy {
public:
    Ufo(Game *game, int startX, int startY);
    void update(double dt) override;
    virtual void onDeath();
    virtual int getScoreValue() override;

private:
    Building* currentTarget = nullptr;
    double atkDelay = 0.5;
    double defaultAtkDelay = 1;
    double speed = 50 ; // Par exemple
    int damage;

    double range;
};

#endif // UFO_H
