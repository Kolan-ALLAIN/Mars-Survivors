#include "stun.h"

Stun::Stun(int level, double time)
: Effect(level, time)
{}

Stun::~Stun() {}

void Stun::update(double dt) {
    if (duration < 0) {
        return;
    }
    duration -= dt;
}
