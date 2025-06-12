#ifndef UFO_H
#define UFO_H

#include "enemy.h"

class Ufo : public Enemy {
    public:
        Ufo(Game *game, int startX, int startY);
        void update(double dt) override;
        virtual void onDeath();
        virtual int getScoreValue() override;
    private:
        int atkRange;
};

#endif // UFO_H
