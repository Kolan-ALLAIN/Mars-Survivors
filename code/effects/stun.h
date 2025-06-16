#ifndef STUN_H
#define STUN_H

#include "effect.h"

class Stun : public Effect {
    public:
        Stun(Game* game, int level);
        ~Stun();
        void update(double dt) override;
};

#endif // STUN_H
