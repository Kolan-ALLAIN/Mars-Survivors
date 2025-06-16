#ifndef SCOUT_H
#define SCOUT_H

#include <vector>
#include <cmath>
#include <limits>
#include "enemies/enemy.h"


class Scout: public Enemy {
    public:
        Scout(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
    private:
};

#endif // SCOUT_H
