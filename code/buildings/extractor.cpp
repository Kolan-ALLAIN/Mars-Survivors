#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game,BuildingType type, int buildX, int buildY, int width, int height)
    : Production(game,type, buildX, buildY, width, height) {
    // BD
    delay = 1.0;
    defaultDelay = 1.0;
    matterProd = 10;
    energyConsumption = 5;
    hp = 50;
    maxHp = 50;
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
        maxHp = static_cast<int>(maxHp * factor);
        hp += maxHp - temp;
        level += 1;
        return true;
    }
    return false;
}

BuildingType Building::getType()
{
    return type;
}
