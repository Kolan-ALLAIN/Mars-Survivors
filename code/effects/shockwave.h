#ifndef SHOCKWAVE_H
#define SHOCKWAVE_H

#include "effect.h"

class Shockwave: public Effect {
    private:
        int xSpeed;
        int ySpeed;

    public:
        Shockwave(double aDuration, int aLevel, int x, int y);
        ~Shockwave();
        int getSpeedX();
        int getSpeedY();
        void update(double dt) override;
};

#endif // SHOCKWAVE_H
