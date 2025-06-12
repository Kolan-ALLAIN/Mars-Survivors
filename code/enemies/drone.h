#ifndef DRONE_H
#define DRONE_H

#include "enemies/enemy.h"
#include "buildings/building.h"

class Drone : public Enemy {
public:
    Drone(Game *game, int startX, int startY);
    void update(double dt) override;
    virtual void onDeath();
    virtual int getScoreValue() override;

private:
    Building* currentTarget;
    double atkDelay = 1;
    double defaultAtkDelay = 1;
    double speed = 50; // Par exemple
    int damage = 10 ;

    bool deathHandled = false;
};

#endif // DRONE_H
