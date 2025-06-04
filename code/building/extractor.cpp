#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game , int buildX,int buildY,int width,int height)
: Production(game, buildX, buildY, width, height )
{
    // BD

}

Extractor::~Extractor() {}


void Extractor::update(double dt)
{
    if(isBroken()==false && isDisabled()==false )
    {
        double Delay=1;
        if (Delay-dt<=0 )
        {
            Delay=1;
            matterStock+=matterProd;
        }
        else
        {
            Delay-=dt;
        }
    }
}

int Extractor::upgrade(int matter)
{
    if (upgradeCost>matter)
    {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        matterProd = static_cast<int>(matterProd * factor);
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

