#ifndef SAPPER_H
#define SAPPER_H

#include "enemies/enemy.h"
#include <vector>
#include <cmath>
#include <limits>

class Sapper: public Enemy {
    public:
        Sapper(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
    private:
};

#endif // SAPPER_H
