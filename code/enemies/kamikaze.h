#ifndef KAMIKAZE_H
#define KAMIKAZE_H

#include "enemy.h"

class Kamikaze: public Enemy {
    public:
        Kamikaze(Game* game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
        QString getPath();

    private:
        int deathDmg;
        int deathRange;
        QString path;
};

#endif // KAMIKAZE_H
