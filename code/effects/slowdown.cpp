#include "slowdown.h"

SlowDown::SlowDown(int level, double time)
: Effect(level, time)
{}

SlowDown::~SlowDown() {}

void SlowDown::update(double dt) {
    if (duration < 0) {
        return;
    }
    duration -= dt;
}

double SlowDown::getSpeedModifier() {
    return speedModifier;
}
