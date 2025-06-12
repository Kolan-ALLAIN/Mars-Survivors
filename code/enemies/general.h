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
    QString getPath();

private:
    void healNearbyMartians(double dt);
    double healRange;
    double healAmount;
    double healCooldown;
    double currentHealCooldown;
    QString path;
};

#endif
