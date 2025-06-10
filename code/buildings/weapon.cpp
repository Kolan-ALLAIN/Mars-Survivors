#include "weapon.h"
#include "game.h"

Weapon::Weapon(Game* game, BuildingType type, int buildX, int buildY, int width, int height, Orientation orient)
    : Building(game, type, buildX, buildY, width, height), orientation(orient)
{}

Weapon::~Weapon() {}

void Weapon::setTarget(Enemy *enemy) {
    targetEnemy = enemy;
}

// tourne le battiment dans le sens des aiguiles d'une montre
void Weapon::rotate() {
    switch (orientation) {
    case UP:
        orientation = RIGHT;
        break;
    case RIGHT:
        orientation = DOWN;
        break;
    case DOWN:
        orientation = LEFT;
        break;
    case LEFT:
    default:
        orientation = UP;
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

int Weapon::getAtkAngle() const {
    return atkAngle;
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

bool Weapon::locateNearestEnemy() {
    Enemy *tmpEnemy = nullptr;
    float tmpDist = atkRange * atkRange;
    float atkAngle2 = atkAngle / 2.0;
    float centerX = x + w / 2.0, centerY = y + h / 2.0;
    std::vector<Enemy *> *enemies = gameRef->getEnemies(centerX, centerY, atkRange);
    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end(); ++it) {
        float enemyCenterX = (**it).getX() + (**it).getWidth() / 2.0,
              enemyCenterY = (**it).getY() + (**it).getHeight() / 2.0;
        float dx = enemyCenterX - centerX, dy = enemyCenterY - centerY;
        float angle, dist = dx * dx + dy * dy;
        if (dist < tmpDist && !(**it).isDead()) {
            // Angle in degrees, 0 points to orientation
            switch (orientation) {
                case UP:
                    // 0° is up (negative Y axis)
                    angle = std::fabs(std::atan2(dx, -dy) * 180.0 / M_PI);
                    break;
                case RIGHT:
                    // 0° is right (positive X axis)
                    angle = std::fabs(std::atan2(dy, dx) * 180.0 / M_PI);
                    break;
                case DOWN:
                    // 0° is down (positive Y axis)
                    angle = std::fabs(std::atan2(-dx, dy) * 180.0 / M_PI);
                    break;
                case LEFT:
                default:
                    // 0° is left (negative X axis)
                    angle = std::fabs(std::atan2(-dy, -dx) * 180.0 / M_PI);
                    break;
            }
            if (angle <= atkAngle2) {
                tmpDist = dist;
                tmpEnemy = *it;
            }
        }
    }
    delete enemies;
    if (tmpEnemy) {
        targetEnemy = tmpEnemy;
        return true;
    }
    return false;
}
