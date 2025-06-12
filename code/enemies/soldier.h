#ifndef SOLDIER_H
#define SOLDIER_H

#include "enemies/enemy.h"
#include <vector>
#include <cmath>
#include <limits>

class Soldier: public Enemy {
    public:
        Soldier(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
    private:
};

#endif // SOLDIER_H
