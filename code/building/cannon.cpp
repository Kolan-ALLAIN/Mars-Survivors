#include "cannon.h"

Cannon::Cannon(Game* game, int buildX, int buildY, int width, int height )
    : Weapon(game, buildX, buildY, width, height)
{
    // chauper les infos de la BD !!!


}

Cannon::~Cannon() {}

void Cannon::update(double dt)
{

    if (targetEnemy!=nullptr)
    {
        if (targetEnemy->isDead())
        {

        }
    }

/*
void Cannon::fire() {
    if (!getGame()) return;

    for (Enemy* e : getGame()->getEnemies()) {
        if (isInRange(e)) {
            // tirer sur e
        }
    }
}
*/

    // change de cible ?
    // peut tiré ?
    //
    //game

}

// matter est TOUT la matter et renvoie la matter restante !
int Cannon::upgrade(int matter)
{
    if (upgradeCost>matter)
    {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        atkDmg = static_cast<int>(atkDmg * factor);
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
