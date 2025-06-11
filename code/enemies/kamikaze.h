#ifndef KAMIKAZE_H
#define KAMIKAZE_H

#include "enemy.h"

class Kamikaze : public Enemy {
public:
    Kamikaze(Game* game, int startX, int startY);
    void update(double dt) override;
    virtual void onDeath();
private:
    Building* currentTarget = nullptr;
    double atkDelay = 1;
    double defaultAtkDelay = 1;
    double speed = 75; // Par exemple
    int damage = 50;
    bool isAtk = false;
};

#endif // KAMIKAZE_H





/*

for (Obstacle* obs : obstacles) {
    if (obs == currentTarget) continue;
    Building* b = dynamic_cast<Building*>(obs);
    if (!b || b->isBroken()) continue;

    double bX = b->getX();
    double bY = b->getY();
    double bW = b->getWidth();
    double bH = b->getHeight();

    bool overlapping = !(newX + sW < bX || newX > bX + bW || newY + sH < bY || newY > bY + bH);
    if (overlapping) {
        // Que faire quand ya collision
    }
}


*/



