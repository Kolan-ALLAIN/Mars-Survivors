#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game, int buildX, int buildY)
    : Production(game, EXTRACTOR, buildX, buildY, 40, 40) {
    // BD
    delay = 1.0;
    defaultDelay = 1.0;
    matterProd = 10;
    energyConsumption = 5;
    hp = 40;
    maxHp = 40;
    level=1;
    type=EXTRACTOR;
    upgradeCost=150;
}

Extractor::~Extractor() {}

void Extractor::update(double dt) {
    if (broken || disabled) {
        return;
    }
    delay -= dt;
    if (delay <= 0) {
        delay += defaultDelay;
        matterStock += matterProd;
    }
}

bool Extractor::upgrade() {
    if (gameRef->consumeMatter(upgradeCost)) {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        matterProd = static_cast<int>(matterProd * factor);
        int temp = maxHp;
        maxHp += 10 ;
        hp += maxHp - temp;
        level += 1;
        upgradeCost*=factor;
        matterProd += 5;
        return true;
    }
    return false;
}
