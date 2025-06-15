#include "weapon.h"
#include "game.h"

/**
 * @brief Constructeur de la classe Weapon (arme).
 *
 * Initialise le bâtiment de type arme avec sa position et son orientation.
 *
 * @param game Pointeur vers le contexte de jeu.
 * @param type Type de bâtiment (Weapon, ici).
 * @param buildX Position X de construction.
 * @param buildY Position Y de construction.
 * @param orient Orientation initiale de l’arme.
 */
Weapon::Weapon(Game* game, BuildingType type, int buildX, int buildY, Orientation orient)
    : Building(game, type, buildX, buildY), orientation(orient)
{}

/**
 * @brief Destructeur.
 */
Weapon::~Weapon() {}

/**
 * @brief Définit l’ennemi ciblé par l’arme.
 *
 * @param enemy Pointeur vers l’ennemi à attaquer.
 */
void Weapon::setTarget(Enemy *enemy) {
    targetEnemy = enemy;
}

/**
 * @brief Effectue une rotation de 90° dans le sens horaire.
 *
 * Modifie l’orientation de l’arme (UP -> RIGHT -> DOWN -> LEFT -> UP).
 */
void Weapon::rotate() {
    switch (orientation) {
    case UP:    orientation = RIGHT; break;
    case RIGHT: orientation = DOWN;  break;
    case DOWN:  orientation = LEFT;  break;
    case LEFT:
    default:    orientation = UP;    break;
    }
}

/**
 * @brief Obtient les dégâts d’attaque de l’arme.
 * @return Dégâts infligés par attaque.
 */
int Weapon::getAtkDmg() const {
    return atkDmg;
}

/**
 * @brief Obtient le coût en matière pour chaque tir.
 * @return Coût en matière.
 */
int Weapon::getFiringCost() const {
    return firingCost;
}

/**
 * @brief Obtient la portée d’attaque maximale.
 * @return Portée en unités de distance.
 */
double Weapon::getAtkRange() const {
    return atkRange;
}

/**
 * @brief Obtient le délai restant avant la prochaine attaque.
 * @return Délai en secondes.
 */
double Weapon::getAtkDelay() const {
    return atkDelay;
}

/**
 * @brief Obtient le délai par défaut entre deux attaques.
 * @return Délai par défaut en secondes.
 */
double Weapon::getDefaultDelay() const {
    return defaultDelay;
}

/**
 * @brief Obtient l’angle d’attaque (champ de tir) de l’arme.
 * @return Angle en degrés.
 */
int Weapon::getAtkAngle() const {
    return atkAngle;
}

/**
 * @brief Obtient la cible actuelle.
 * @return Pointeur vers l’ennemi ciblé ou nullptr s’il n’y en a pas.
 */
Enemy* Weapon::getTargetEnemy() const {
    return targetEnemy;
}

/**
 * @brief Obtient l’orientation actuelle de l’arme.
 * @return Orientation (UP, RIGHT, DOWN, LEFT).
 */
Orientation Weapon::getOrientation() const {
    return orientation;
}

/**
 * @brief Recherche l’ennemi le plus proche dans la zone d’attaque.
 *
 * La zone d’attaque est un cône défini par la portée (atkRange)
 * et l’angle (atkAngle), orienté selon l’orientation actuelle.
 *
 * @return true si un ennemi valide a été trouvé, false sinon.
 */
bool Weapon::locateNearestEnemy() {
    Enemy *tmpEnemy = nullptr;
    float tmpDist = atkRange * atkRange; // distance au carré max
    float atkAngle2 = atkAngle / 2.0;    // demi-angle du cône
    float centerX = x + w / 2.0;
    float centerY = y + h / 2.0;

    // Récupération des ennemis à proximité
    std::vector<Enemy *> *enemies = gameRef->getEnemies(centerX, centerY, atkRange);

    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end(); ++it) {
        float enemyCenterX = (**it).getX() + (**it).getWidth() / 2.0;
        float enemyCenterY = (**it).getY() + (**it).getHeight() / 2.0;
        float dx = enemyCenterX - centerX;
        float dy = enemyCenterY - centerY;
        float dist = dx * dx + dy * dy;

        if (dist < tmpDist && !(**it).isDead()) {
            float angle;
            switch (orientation) {
            case UP:
                // 0° est vers le haut (axe Y négatif)
                angle = std::fabs(std::atan2(dx, -dy) * 180.0 / M_PI);
                break;
            case RIGHT:
                // 0° est vers la droite (axe X positif)
                angle = std::fabs(std::atan2(dy, dx) * 180.0 / M_PI);
                break;
            case DOWN:
                // 0° est vers le bas (axe Y positif)
                angle = std::fabs(std::atan2(-dx, dy) * 180.0 / M_PI);
                break;
            case LEFT:
            default:
                // 0° est vers la gauche (axe X négatif)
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
