#include "burn.h"

Burn::Burn(int level): duration(time) {
    // BD
    duration = 3.0;
}

Burn::Burn(int level, double time): Effect(level, duration) {
    // BD
}

int Burn::getDamage() {
    if (inflictDmg) {
        return dmg;
    }
    else {
        return 0;
    }
}

void Burn::update(double dt) {
    if (duration <= 0) {
        return;
    }
    duration -= dt;
    delay -= dt;
    if (delay <= 0) {
        inflictDmg = true;
        delay += defaultDelay;
    }
    else {
        inflictDmg = false;
    }
}
