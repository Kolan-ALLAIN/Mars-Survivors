#ifndef KRAKEN_H
#define KRAKEN_H

#include "enemies/enemy.h"

class Kraken: public Enemy {
    private:
        double atkRange;
        QString path;

    public:
        Kraken(Game* game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
        QString getPath();
};

#endif // KRAKEN_H
