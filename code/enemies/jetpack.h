#ifndef JETPACK_H
#define JETPACK_H

#include "enemies/enemy.h"
#include "buildings/building.h"

class JetPack : public Enemy {
public:
    JetPack(Game *game, int startX, int startY);
    void update(double dt) override;
    virtual void onDeath();
    virtual int getScoreValue() override;

private:
    Building* currentTarget;
    double atkDelay = 1;
    double defaultAtkDelay = 1;
    double speed = 50; // Par exemple
    int damage ;

};

#endif // JETPACK_H
