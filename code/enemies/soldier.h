#ifndef SOLDIER_H
#define SOLDIER_H

#include "enemies/enemy.h"
#include <vector>
#include <cmath>
#include <limits>

// Forward declaration of Building is handled by enemy.h including it or forward declaring
// No, enemy.h forward declares. If Soldier methods here needed Building details,
// we might need a forward declare here too, but it's fine since it's just in parameter list.

class Soldier: public Enemy {
    public:
        Soldier(Game *game, int startX, int startY);
        void update(double dt) override;
        virtual void onDeath();
        virtual int getScoreValue() override;
    private:
        Building* targetBuilding = nullptr;
        double atkDelay = 0.5;
        double defaultAtkDelay = 0.6;
        double speed = 50; // Par exemple
        int damage = 2;
};

#endif // SOLDIER_H
