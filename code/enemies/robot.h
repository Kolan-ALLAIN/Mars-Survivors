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
    QString getPath();

private:
    Building* lastDisabledTarget = nullptr;
    int range = 100;
    QString path;
};

#endif // ROBOT_H
