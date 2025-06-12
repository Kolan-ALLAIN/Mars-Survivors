#ifndef KRAKEN_H
#define KRAKEN_H

#include "enemies/enemy.h"

class Kraken: public Enemy {
    private:
        double atkRange;

    public:
        Kraken(Game* game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
};

#endif // KRAKEN_H
