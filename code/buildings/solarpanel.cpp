#include "solarpanel.h"
#include "game.h"

SolarPanel::SolarPanel(Game* game,BuildingType type, int buildX, int buildY, int width, int height)
    : Production(game,type, buildX, buildY, width, height)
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
        energyProd = static_cast<int>(energyProd * factor);
        int temp = maxHp;
        maxHp = static_cast<int>(maxHp * factor);
        hp += maxHp - temp;
        level += 1;
        return true;
    }
    return false;
}

