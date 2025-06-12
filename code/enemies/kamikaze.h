#ifndef KAMIKAZE_H
#define KAMIKAZE_H

#include "enemy.h"

class Kamikaze : public Enemy {
public:
    Kamikaze(Game* game, int startX, int startY);
    void update(double dt) override;
    virtual void onDeath();
    virtual int getScoreValue() override;
private:
    Building* currentTarget = nullptr;
    double atkDelay = 1;
    double defaultAtkDelay = 1;
    double speed = 75; // Par exemple
    int damage = 50;

};

#endif // KAMIKAZE_H
