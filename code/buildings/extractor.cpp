#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game, int buildX, int buildY)
    : Production(game, EXTRACTOR, buildX, buildY, 40, 40) {
    // BD
    delay = DEFAULT_EXTRACTOR_DELAY;
    defaultDelay = DEFAULT_EXTRACTOR_ATK_DELAY;
    matterProd = DEFAULT_EXTRACTOR_MATTER_PROD;
    energyConsumption = DEFAULT_EXTRACTOR_ENERGY_CONSUMPTION;
    hp = DEFAULT_EXTRACTOR_HP;
    maxHp = DEFAULT_EXTRACTOR_MAX_HP;
    level=DEFAULT_EXTRACTOR_LEVEL;
    type=EXTRACTOR;
    upgradeCost=DEFAULT_EXTRACTOR_UPGRADE_COST;
}

const double Building::DEFAULT_EXTRACTOR_DELAY = 1.0;
const double Building::DEFAULT_EXTRACTOR_ATK_DELAY = 1.0;
const int Building::DEFAULT_EXTRACTOR_MATTER_PROD = 10;
const int Building::DEFAULT_EXTRACTOR_ENERGY_CONSUMPTION = 5;
const int Building::DEFAULT_EXTRACTOR_HP = 40;
const int Building::DEFAULT_EXTRACTOR_MAX_HP = 40;
const int Building::DEFAULT_EXTRACTOR_LEVEL = 1;
const int Building::DEFAULT_EXTRACTOR_UPGRADE_COST = 150;
const int Building::DEFAULT_EXTRACTOR_BUILDING_COST = 120;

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
