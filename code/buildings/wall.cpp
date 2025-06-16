#include "wall.h"
#include "game.h"
#include "global.h"

/**
 * @brief Constructeur du bâtiment Wall (Mur).
 *
 * Initialise le mur avec les caractéristiques du niveau 1
 * récupérées depuis la base de données du jeu.
 *
 * @param game Pointeur vers le contexte du jeu.
 * @param buildX Position X où construire le mur.
 * @param buildY Position Y où construire le mur.
 */
Wall::Wall(Game* game, int buildX, int buildY)
    : Building(game, WALL, buildX, buildY)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("wall", 1);
    w = info.width;
    h = info.height;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("wall", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    path = info.path;
}

/**
 * @brief Destructeur.
 */
Wall::~Wall() {}

/**
 * @brief Mise à jour du mur.
 *
 * Comme le mur n'a pas de comportement dynamique, cette méthode est vide.
 *
 * @param dt Temps écoulé depuis la dernière mise à jour (non utilisé).
 */
void Wall::update(double dt) {}

/**
 * @brief Améliore le mur.
 *
 * Vérifie que le joueur dispose des ressources nécessaires pour
 * payer l'amélioration ainsi que le coût de réparation.
 * Met à jour les caractéristiques du mur selon le nouveau niveau.
 *
 * @return true si l'amélioration a été effectuée avec succès, false sinon.
 */
bool Wall::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("wall", level + 1);
        path = info.path;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("wall", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
