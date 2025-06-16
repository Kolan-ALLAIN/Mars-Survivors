#include "spadefloor.h"
#include "game.h"

/**
 * @brief Constructeur de la classe SpadeFloor.
 *
 * Initialise un bâtiment de type SpadeFloor avec ses caractéristiques initiales
 * récupérées depuis la base de données du jeu.
 *
 * @param game Pointeur vers le jeu.
 * @param buildX Position X du bâtiment.
 * @param buildY Position Y du bâtiment.
 * @param orient Orientation du bâtiment.
 */
SpadeFloor::SpadeFloor(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, SPADEFLOOR, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("spade_floor", 1);
    w = info.width;
    h = info.height;
    atkDmg = info.atk_dmg;
    atkDelay = info.atk_delay;
    defaultDelay = info.atk_delay;
    maxHp = info.hp;
    hp = info.hp;
    level = info.level;
    buildingCost = info.building_cost;
    path = info.path;

    BuildingInfo info2 = game->getDb()->getBuildingInfo("spade_floor", 2);
    upgradeCost = info2.building_cost;
}

/**
 * @brief Destructeur de la classe SpadeFloor.
 */
SpadeFloor::~SpadeFloor() {}

/**
 * @brief Mets à jour le bâtiment et inflige des dégâts aux ennemis situés dessus.
 *
 * Vérifie périodiquement (selon atkDelay) si des ennemis se trouvent dans la zone
 * du bâtiment et leur inflige des dégâts.
 *
 * @param dt Temps écoulé depuis la dernière mise à jour (delta time).
 */
void SpadeFloor::update(double dt) {
    if (!broken && !disabled) {
        atkDelay -= dt;
        if (atkDelay <= 0) {
            std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
            for (Enemy* enemy : *allEnemies) {
                if (enemy && !enemy->isDead() && !enemy->getCategory() == FLYING) {
                    double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                    double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                    double buildingX = this->getX();
                    double buildingY = this->getY();
                    double buildingW = this->getWidth();
                    double buildingH = this->getHeight();

                    // Vérifie si l'ennemi est sur le bâtiment
                    if (enemyCenterX >= buildingX &&
                        enemyCenterX <= buildingX + buildingW &&
                        enemyCenterY >= buildingY &&
                        enemyCenterY <= buildingY + buildingH)
                    {
                        enemy->receiveDamage(atkDmg);
                    }
                }
            }
            atkDelay += defaultDelay;
        }
    }
}

/**
 * @brief Améliore le bâtiment et met à jour ses caractéristiques.
 *
 * Consomme les ressources nécessaires à l'amélioration et applique les nouvelles valeurs
 * récupérées depuis la base de données.
 *
 * @return true si l'amélioration a réussi, false sinon.
 */
bool SpadeFloor::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("spade_floor", level + 1);
        path = info.path;
        defaultDelay = info.atk_delay;
        atkDmg = info.atk_dmg;
        atkDelay = info.atk_delay;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;

        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("spade_floor", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
