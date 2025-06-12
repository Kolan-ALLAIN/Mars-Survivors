#ifndef GENERAL_H
#define GENERAL_H

#include "enemies/enemy.h"
#include <vector>

class General : public Enemy {
public:
    General(Game* game, int startX, int startY);
    void update(double dt) override;
    void onDeath() override;
    double getHealRange() const { return healRange; }
    virtual int getScoreValue() override;

private:
    void healNearbyMartians(double dt);
    double healRange;
    double healAmount;
    double healCooldown;
    double currentHealCooldown;

    double atkDelay = 3;
    double defaultAtkDelay = 3;
    double speed = 30; // Par exemple
    int damage = 50;
};

#endif
