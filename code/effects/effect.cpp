#include "effect.h"

Effect::Effect(int level, double time) {
    duration = time;
    lvl = level;
}

Effect::~Effect() {}

bool Effect::isDurationOver() {
    return duration <= 0;
}

int Effect::getLevel() {
    return lvl;
}
