#ifndef KRAKEN_H
#define KRAKEN_H

#include "enemies/enemy.h"

class Kraken : public Enemy {
public:
    Kraken(Game* game, int startX, int startY);
    void update(double dt) override;
    void onDeath() override;
    virtual int getScoreValue() override;
private:
    Building* currentTarget = nullptr;
    double atkDelay = 0.5;
    double defaultAtkDelay = 0.6;
    double speed = 50; // Par exemple
    int damage = 40;
    double range;
};

#endif // KRAKEN_H
