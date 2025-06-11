#include "solarpanel.h"
#include "game.h"

SolarPanel::SolarPanel(Game* game, int buildX, int buildY)
    : Production(game, SOLAR, buildX, buildY)
{

    d = new Database();

    BuildingInfo info = d->getBuildingInfo("solar_panel",1);
    matterProd = info.matter_prod;
    energyConsumption = info.energy_consumption;
    w = info.width;
    h = info.height;
    hp = info.hp;
    maxHp = info.hp;
    level=info.level;
    type= info.type;
    BuildingInfo info2 = d->getBuildingInfo("solar_panel",2);
    upgradeCost=info2.building_cost;
    energyProd = info.energy_prod;
    path = info.path;

}

const int Building::DEFAULT_SOLAR_PANEL_HP = 40;
const int Building::DEFAULT_SOLAR_PANEL_MAX_HP = 40;
const int Building::DEFAULT_SOLAR_PANEL_ENERGY_PROD = 20;
const int Building::DEFAULT_SOLAR_PANEL_LEVEL = 1;
const int Building::DEFAULT_SOLAR_PANEL_UPGRADE_COST = 150;
const int Building::DEFAULT_SOLAR_PANEL_BUILDING_COST = 100;

SolarPanel::~SolarPanel() {
    delete d;
}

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

