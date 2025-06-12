#include "shockwavegrenadelauncher.h"
#include "game.h"


ShockwaveGrenadeLauncher::ShockwaveGrenadeLauncher(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, SHOCKWAVEGRENADELAUNCHER, buildX, buildY,orient)
{
    d = new Database();

    BuildingInfo info = d->getBuildingInfo("shockwave_launcher",1);
    w = info.width;
    h = info.height;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = d->getBuildingInfo("shockwave_launcher",2);
    upgradeCost = info2.building_cost;
    level = info.level;
    locateNearestEnemy();
    path = info.path;
}

const double Building::DEFAULT_SHOCKWAVE_DELAY = 2.0;
const double Building::DEFAULT_SHOCKWAVE_ATK_DELAY = 2.0;
const double Building::DEFAULT_SHOCKWAVE_ATK_RANGE = 300;
const int Building::DEFAULT_SHOCKWAVE_ATK_ANGLE = 90;
const int Building::DEFAULT_SHOCKWAVE_FIRING_COST = 10;
const int Building::DEFAULT_SHOCKWAVE_BUILDING_COST = 220;
const int Building::DEFAULT_SHOCKWAVE_ENERGY_CONSUMPTION = 15;
const int Building::DEFAULT_SHOCKWAVE_MAX_HP = 380;
const int Building::DEFAULT_SHOCKWAVE_HP = 380;
const int Building::DEFAULT_SHOCKWAVE_UPGRADE_COST = 400;
const int Building::DEFAULT_SHOCKWAVE_LEVEL = 1;

ShockwaveGrenadeLauncher::~ShockwaveGrenadeLauncher() {
    delete d;
}

void ShockwaveGrenadeLauncher::update(double dt) {
    if (!broken && !disabled) {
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

void ShockwaveGrenadeLauncher::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu

    int bulletW = 8;
    int bulletH = 8;

    int bulletX = x + w / 2 - bulletW / 2; // Par défaut : centre horizontal
    int bulletY = y + h / 2 - bulletH / 2; // Par défaut : centre vertical

    // Ajouter au jeu
    ShockwaveGrenade * aShockwaveGrenade = new ShockwaveGrenade(gameRef, bulletX, bulletY, 10, 10, targetEnemy,level);
    gameRef->addProjectile(aShockwaveGrenade);
}

bool ShockwaveGrenadeLauncher::upgrade() {
    if (gameRef->consumeMatter(upgradeCost)) {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        atkDmg +=5;
        atkRange+=10;
        int temp = maxHp;
        maxHp += 20;
        hp += maxHp-temp;
        level += 1;
        upgradeCost*=factor;
        return true;
    }
    return false;
}

bool ShockwaveGrenadeLauncher::locateNearestEnemy() {
    Enemy *tmpEnemy = nullptr;
    float tmpDist = atkRange * atkRange;
    float centerX = x + w / 2.0, centerY = y + h / 2.0;

    // Récupère les ennemis dans la portée
    std::vector<Enemy *> *enemies = gameRef->getEnemies(centerX, centerY, atkRange);

    for (Enemy* enemy : *enemies) {
        if (!enemy || enemy->isDead()) continue;

        float enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
        float enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;
        float dx = enemyCenterX - centerX;
        float dy = enemyCenterY - centerY;
        float dist = dx * dx + dy * dy;

        if (dist < tmpDist) {
            tmpDist = dist;
            tmpEnemy = enemy;
        }
    }

    delete enemies;

    if (tmpEnemy) {
        targetEnemy = tmpEnemy;
        return true;
    }

    return false;
}
