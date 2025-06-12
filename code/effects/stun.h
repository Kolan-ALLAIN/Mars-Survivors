#ifndef STUN_H
#define STUN_H

#include "effect.h"

class Stun : public Effect {
    public:
        Stun(int level, double time);
        ~Stun();
        void update(double dt) override;
};

#endif // STUN_H
