#ifndef SLOWDOWN_H
#define SLOWDOWN_H

#include "effect.h"

class SlowDown : public Effect
{
public:
    SlowDown(double aDuration,int aLevel);
    void update(double dt) override;
    double getSpeedModifier();
private:
    double speedModifier;
};

#endif // SLOWDOWN_H
