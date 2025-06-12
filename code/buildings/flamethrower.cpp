#include "flamethrower.h"
#include "game.h"

Flamethrower::Flamethrower(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, FLAMETHROWER, buildX, buildY,orient)
{
    d = new Database();

    BuildingInfo info = d->getBuildingInfo("flamethrower",1);
    path = info.path;
    w = info.width;
    h = info.height;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    atkDmg = info.atk_dmg;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = d->getBuildingInfo("flamethrower",2);
    upgradeCost=info2.building_cost;
    level = info.level;

    locateNearestEnemy();

}

Flamethrower::~Flamethrower()
{
    delete d;
}

void Flamethrower::update(double dt)
{
    if (!broken && !disabled)
    {
        if (targetEnemy == nullptr || targetEnemy->isDead()) {
            locateNearestEnemy();
        }
        if (atkDelay - dt <= 0) {
            if (targetEnemy != nullptr && !targetEnemy->isDead() && gameRef->consumeMatter(firingCost)) {
                atkDelay = defaultDelay;
                shoot();
            }
        }
        else {
            atkDelay -= dt;
        }
    }



}

void Flamethrower::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu
    double range = 25.0;

    double impactCenterX = targetEnemy->getX() + targetEnemy->getWidth() / 2.0;
    double impactCenterY = targetEnemy->getY() + targetEnemy->getHeight() / 2.0;
    std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
    for (Enemy* enemy : *allEnemies)
    {
        if (!enemy || enemy->isDead())
            continue;

        // Calcul du centre de l'ennemi
        double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
        double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

        // Distance entre impact et ennemi
        double dxImpact = enemyCenterX - impactCenterX;
        double dyImpact = enemyCenterY - impactCenterY;
        double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

        if (distanceImpact <= range)
        {
            bool alreadyBurning = false;
            std::vector<Effect*> enemyEffects = enemy->getEffects();
            for (Effect* effect : enemyEffects) {
                if (dynamic_cast<Burn*>(effect)) {
                    alreadyBurning = true;
                    break;
                }
            }

            if (!alreadyBurning)
            {
                // Pensée à changer le temp (5)
                Burn* newBurnEffect = new Burn(this->level, 5.0);
                enemy->addEffect(newBurnEffect);
            }

            enemy->receiveDamage(atkDmg);
        }
    }
    if (targetEnemy->isDead()){
        int temp = gameRef->getGameScore();
        temp +=10;
        gameRef->setScore(temp);
    }
    double originX = this->getX() + this->getWidth() / 2.0;
    double originY = this->getY() + this->getHeight() / 2.0;
    gameRef->addFire(originX, originY, impactCenterX, impactCenterY, range);
    gameRef->addExplosion(impactCenterX,impactCenterY, range, QColor(252, 124, 10, 100) );

}

bool Flamethrower::upgrade()
{
    if (gameRef->consumeMatter(upgradeCost) and level <= 3) {

        return true;
    }
    return false;
}
bool Flamethrower::isfiring()
{
    return fire;
}

void Flamethrower::setFire(bool state)
{
    fire = state;
}

