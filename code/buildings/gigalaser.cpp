#include "gigalaser.h"
#include "game.h"

/**
 * @brief Constructeur de la classe GigaLaser.
 *
 * Initialise un GigaLaser avec les caractéristiques du niveau 1
 * selon les données de la base, et définit ses dimensions selon
 * l'orientation.
 *
 * @param game Pointeur vers le jeu auquel appartient le bâtiment.
 * @param buildX Position X de construction.
 * @param buildY Position Y de construction.
 * @param orient Orientation initiale du bâtiment.
 */
GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("gigalaser", 1);
    w = (orient == LEFT || orient == RIGHT) ? info.height: info.width;
    h = (orient == LEFT || orient == RIGHT) ? info.width: info.height;
    atkDmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkRange = info.atk_range;
    fire = false;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;

    BuildingInfo info2 = game->getDb()->getBuildingInfo("gigalaser", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    path = info.path;
}

/**
 * @brief Destructeur de la classe GigaLaser.
 */
GigaLaser::~GigaLaser() {}

/**
 * @brief Indique si le GigaLaser est en train de tirer.
 *
 * @return true si le GigaLaser tire actuellement, false sinon.
 */
bool GigaLaser::isFiring() {
    return fire;
}

/**
 * @brief Définit l'état de tir du GigaLaser.
 *
 * @param state true pour activer le tir, false pour le désactiver.
 */
void GigaLaser::setFire(bool state) {
    fire = state;
}

/**
 * @brief Met à jour l'état du GigaLaser.
 *
 * Cette méthode est appelée à chaque frame et gère :
 * - la détection des ennemis dans la zone d'attaque du laser,
 * - l'infligeance de dégâts si le laser est en état de tir,
 * - la gestion du cooldown entre tirs,
 * - l'activation ou désactivation du tir selon la présence d'ennemis,
 * - la création des effets visuels du laser.
 *
 * @param dt Le temps écoulé depuis la dernière mise à jour (en secondes).
 */
void GigaLaser::update(double dt) {
    if (broken || disabled) {
        return;
    }

    int laserBeamStartX = 0, laserBeamStartY = 0;
    int beamExtentX = 0, beamExtentY = 0; // Dimensions du faisceau laser
    bool enemyInArea = false; // Indique si au moins un ennemi est dans la zone

    switch (orientation) {
    case UP:
        laserBeamStartX = x;
        laserBeamStartY = y - atkRange;
        beamExtentX = w;
        beamExtentY = atkRange;
        break;
    case RIGHT:
        laserBeamStartX = x + w;
        laserBeamStartY = y;
        beamExtentX = atkRange;
        beamExtentY = h;
        break;
    case DOWN:
        laserBeamStartX = x;
        laserBeamStartY = y + h;
        beamExtentX = w;
        beamExtentY = atkRange;
        break;
    case LEFT:
        laserBeamStartX = x - atkRange;
        laserBeamStartY = y;
        beamExtentX = atkRange;
        beamExtentY = h;
        break;
    }

    QRect laserDetectionRect(laserBeamStartX, laserBeamStartY, beamExtentX, beamExtentY);
    for (auto enemy : *gameRef->getEnemies()) {
        if (!enemy || enemy->isDead()) continue;

        QRect enemyRect(enemy->getX(), enemy->getY(), enemy->getWidth(), enemy->getHeight());
        if (laserDetectionRect.intersects(enemyRect)) {
            enemyInArea = true;
            if (fire) {
                enemy->receiveDamage(atkDmg);
            }
        }
    }

    if (atkDelay > 0.0) {
        atkDelay -= dt;
    }
    else if (!enemyInArea) {
        fire = false;
    }
    else {
        fire = !fire;
        atkDelay += defaultDelay;
        if (orientation == RIGHT || orientation == LEFT) {
            gameRef->addLaser(laserDetectionRect.translated(-10, 10), atkDelay);
        }
        else {
            gameRef->addLaser(laserDetectionRect, atkDelay);
        }
    }
}

/**
 * @brief Améliore le GigaLaser vers le niveau supérieur.
 *
 * Cette méthode consomme les ressources nécessaires pour
 * réaliser l'amélioration, met à jour les caractéristiques
 * et les coûts, et augmente le niveau du bâtiment.
 *
 * @return true si l'amélioration a été effectuée avec succès,
 *         false sinon (manque de ressources ou niveau max atteint).
 */
bool GigaLaser::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("gigalaser", level+1);
        path = info.path;
        atkDmg = info.atk_dmg;
        defaultDelay = info.atk_delay;
        atkDelay = info.atk_delay;
        atkRange = info.atk_range;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("gigalaser", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
