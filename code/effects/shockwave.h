#ifndef SHOCKWAVE_H
#define SHOCKWAVE_H

#include "effect.h"

class Shockwave: public Effect {
    private:
        int xSpeed;
        int ySpeed;
        double modifier;

    public:
        Shockwave(Game* game, int level, int x, int y);
        ~Shockwave();
        int getSpeedX();
        int getSpeedY();
        void update(double dt) override;
        double getModifier();
};

#endif // SHOCKWAVE_H
