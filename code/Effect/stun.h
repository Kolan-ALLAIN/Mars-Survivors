#ifndef STUN_H
#define STUN_H

#include "effect.h"

class Stun : public Effect
{
public:
    Stun(double aDuration,int aLevel);
    void update(double dt) override;
};

#endif // STUN_H
