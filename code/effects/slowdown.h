#ifndef SLOWDOWN_H
#define SLOWDOWN_H

#include "effect.h"

class SlowDown: public Effect {
    private:
        double speedModifier;
    
    public:
        SlowDown(int level, double time);
        ~SlowDown();
        void update(double dt) override;
        double getSpeedModifier();
};

#endif // SLOWDOWN_H
