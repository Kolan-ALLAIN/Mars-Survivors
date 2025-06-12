#ifndef ROBOT_H
#define ROBOT_H

#include "enemies/enemy.h"

class Building;
class Game;

class Robot : public Enemy {
public:
    Robot(Game* game, int startX, int startY);
    void update(double dt) override;
    void onDeath() override;
    virtual int getScoreValue() override;

private:
    Building* currentTarget = nullptr;
    double atkDelay = 0.0;
    double defaultAtkDelay = 2.8;
    double speed = 50.0;
    double range = 100.0;
    Building* lastDisabledTarget = nullptr;
};

#endif // ROBOT_H
