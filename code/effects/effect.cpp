#include "effect.h"

Effect::Effect(double time, int level) {
    duration = time;
    lvl = level;
}

bool Effect::isDurationOver() {
    return duration <= 0;
}

int Effect::getLevel() {
    return lvl;
}
