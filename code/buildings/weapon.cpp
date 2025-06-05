#include "weapon.h"

<<<<<<< HEAD
Weapon::Weapon( Game* game,BuildingType type, int buildX, int buildY, int width, int height)
    : Building(game,type, buildX, buildY, width, height )
{}
=======
Weapon::Weapon(Game* game, int buildX, int buildY, int width, int height)
    : Building(game, buildX, buildY, width, height) {}
>>>>>>> dev

Weapon::~Weapon() {}

void Weapon::setTarget(Enemy *enemy) {
    targetEnemy = enemy;
}

// tourne le battiment dans le sens des aiguiles d'une montre
void Weapon::rotate() {
    switch (orientation) {
    case UP:
        orientation=RIGHT;
        break;
    case RIGHT:
        orientation=DOWN;
        break;
    case DOWN:
        orientation=LEFT;
        break;
    case LEFT:
        orientation=UP;
        break;
    default:
        break;
    }
}

int Weapon::getAtkDmg() const {
    return atkDmg;
}

int Weapon::getFiringCost() const {
    return firingCost;
}

double Weapon::getAtkRange() const {
    return atkRange;
}

double Weapon::getAtkDelay() const {
    return atkDelay;
}

double Weapon::getDefaultDelay() const {
    return defaultDelay;
}

Enemy* Weapon::getTargetEnemy() const {
    return targetEnemy;
}

Orientation Weapon::getOrientation() const {
    return orientation;
}

// Temporaire, à remplacer par la BD
void Weapon::setRange(int range) {
    atkRange = range;
}


