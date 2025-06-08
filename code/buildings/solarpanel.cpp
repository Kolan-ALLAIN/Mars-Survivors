#include "solarpanel.h"
#include "game.h"

SolarPanel::SolarPanel(Game* game, int buildX, int buildY)
    : Production(game, SOLAR, buildX, buildY, 40, 40)
{
    // BD
    hp = 40;
    maxHp = 40;
    energyProd = 20;
    level=1;
    type=SOLAR;
    upgradeCost=150;
}

SolarPanel::~SolarPanel() {}

void SolarPanel::update(double dt) {}

bool SolarPanel::upgrade() {
    if (gameRef->consumeMatter(upgradeCost)) {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        int temp = maxHp;
        maxHp += 10;
        hp += maxHp - temp;
        level += 1;
        upgradeCost*=factor;
        energyProd += 5;
        return true;
    }
    return false;
}

