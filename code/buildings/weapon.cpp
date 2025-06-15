#include "weapon.h"
#include "game.h"

Weapon::Weapon(Game* game, BuildingType type, int buildX, int buildY, Orientation orient)
    : Building(game, type, buildX, buildY),orientation(orient)
{}

Weapon::~Weapon() {}

/**
 * @brief Weapon::setTarget
 *
 * Définit l'ennemi à attaquer.
 *
 * @param enemy Un pointeur vers l'ennemi à cibler
 */
void Weapon::setTarget(Enemy *enemy) {
    targetEnemy = enemy;
}

/**
 * @brief Weapon::rotate
 *
 * Tourne le bâtiment de 90° dans le sens des aiguilles d'une montre.
 */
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
/**
 * @brief Weapon::getAtkDmg
 * @return Les dégâts infligés à chaque attaque
 */
int Weapon::getAtkDmg() const {
    return atkDmg;
}

/**
 * @brief Weapon::getFiringCost
 * @return Renvoie le coût en matière de chaque tir
 */
int Weapon::getFiringCost() const {
    return firingCost;
}

/**
 * @brief Weapon::getAtkRange
 * @return La distance maximale d'attaque du bâtiment
 */
double Weapon::getAtkRange() const {
    return atkRange;
}

/**
 * @brief Weapon::getAtkDelay
 * @return Le délai avant la prochaine attaque
 */
double Weapon::getAtkDelay() const {
    return atkDelay;
}

/**
 * @brief Weapon::getDefaultDelay
 * @return Le délai entre les attaques
 */
double Weapon::getDefaultDelay() const {
    return defaultDelay;
}

/**
 * @brief Weapon::getAtkAngle
 * @return L'angle d'attaque du bâtiment
 */
int Weapon::getAtkAngle() const {
    return atkAngle;
}

/**
 * @brief Weapon::getTargetEnemy
 * @return Un pointeur vers l'ennemi ciblé (nullptr si aucun ennemi ciblé)
 */
Enemy* Weapon::getTargetEnemy() const {
    return targetEnemy;
}

/**
 * @brief Weapon::getOrientation
 * @return L'orientation du bâtiment
 */
Orientation Weapon::getOrientation() const {
    return orientation;
}

/**
 * @brief Weapon::locateNearestEnemy
 *
 * Localise l'ennemi le plus proche qui est dans la zone d'attaque du bâtiment.
 *
 * @return Un booléen indiquant si un ennemi a été trouvé
 */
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

