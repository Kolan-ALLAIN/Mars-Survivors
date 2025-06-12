#ifndef TANK_H
#define TANK_H

#include "enemy.h"

class Tank: public Enemy {
    private:
        double range;
        QString path;

    public:
        Tank(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
        QString getPath();
};

#endif // TANK_H
