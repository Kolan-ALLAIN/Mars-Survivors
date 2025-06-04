#include "solarpanel.h"
#include "game.h"

SolarPanel::SolarPanel(Game* game , int buildX,int buildY,int width,int height)
: Production(game, buildX, buildY, width, height )
{
    // BD

}

SolarPanel::~SolarPanel() {}


void SolarPanel::update(double dt)
{

}

int SolarPanel::upgrade(int matter)
{
    if (upgradeCost>matter)
    {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        energyProd = static_cast<int>(energyProd * factor);
        int temp=maxHp;
        maxHp = static_cast<int>(maxHp * factor);
        hp+=maxHp-temp;

        level += 1;

        return matter-upgradeCost;
    }
    else
    {
        return matter;
    }
}

