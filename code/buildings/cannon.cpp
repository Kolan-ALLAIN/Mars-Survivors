#include "cannon.h"
#include "game.h"

Cannon::Cannon(Game* game,BuildingType type, int buildX, int buildY, int width, int height )
    : Weapon(game,type, buildX, buildY, width, height)
{
    // choper les infos de la BD !!!
    defaultDelay = 0.8;
    atkDelay = 0.8;
    atkRange = 150;
    firingCost = 1;
    buildingCost = 50;
    maxHp = 100;
    hp = 100;

    double cannonCenterX = x + w / 2.0;
    double cannonCenterY = y + h / 2.0;
    Enemy* closestEnemy = nullptr;
    double minDistance = std::numeric_limits<double>::max();
    for (Enemy* e : *(getGame()->getEnemies()))
    {
        if (!e->isDead())
        {
            // Coordonnées du centre de l'ennemi
            double enemyCenterX = e->getX() + e->getW() / 2.0;
            double enemyCenterY = e->getY() + e->getH() / 2.0;

            // Calcul de la distance
            double distance = std::sqrt(std::pow(enemyCenterX - cannonCenterX, 2) + std::pow(enemyCenterY - cannonCenterY, 2));
            if (distance < minDistance && distance < atkRange && isEnemyInDirection(enemyCenterX, enemyCenterY, cannonCenterX, cannonCenterY)) {
                minDistance = distance;       // Met à jour la distance minimale
                closestEnemy = e;             // Met à jour l'ennemi le plus proche
            }
        }
    }
    targetEnemy = closestEnemy;

}

Cannon::~Cannon() {}

bool Cannon::isEnemyInDirection(double enemyX, double enemyY, double cannonX, double cannonY)
{
    // Calcul des vecteurs relatifs (ennemi par rapport au canon)
    double deltaX = enemyX - cannonX;
    double deltaY = enemyY - cannonY;

    // Déterminez si l'ennemi est dans la "tranche" angulaire de l'orientation du canon
    // On peut utiliser des seuils ou des vérifications de signes

    // AFAC CAR POUR TESTER !!!
    return true;

    switch (orientation)
    {
    case UP:
        // L'ennemi doit être au-dessus du canon (deltaY négatif, car Y augmente vers le bas)
        // On peut ajouter une petite marge (ex: abs(deltaX) < some_threshold) pour un cône
        return deltaY < 0;
    case DOWN:
        // L'ennemi doit être en-dessous du canon
        return deltaY > 0;
    case LEFT:
        // L'ennemi doit être à gauche du canon
        return deltaX < 0;
    case RIGHT:
        // L'ennemi doit être à droite du canon
        return deltaX > 0;
    default:
        return false; // Cas non géré ou orientation invalide
    }
}

void Cannon::update(double dt) {
    if (!broken && !disabled)
    {
        // Coordonnées du centre du canon
        double cannonCenterX = x + w / 2.0;
        double cannonCenterY = y + h / 2.0;

        if (targetEnemy == nullptr || targetEnemy->isDead()) {
            Enemy* closestEnemy = nullptr;
            double minDistance = std::numeric_limits<double>::max();
            for (Enemy* e : *(getGame()->getEnemies()))
            {
                if (!e->isDead())
                {
                    // Coordonnées du centre de l'ennemi
                    double enemyCenterX = e->getX() + e->getW() / 2.0;
                    double enemyCenterY = e->getY() + e->getH() / 2.0;

                    // Calcul de la distance
                    double distance = std::sqrt(std::pow(enemyCenterX - cannonCenterX, 2) + std::pow(enemyCenterY - cannonCenterY, 2));
                    if (distance < minDistance && isEnemyInDirection(enemyCenterX, enemyCenterY, cannonCenterX, cannonCenterY) && distance < atkRange  )
                    {

                        minDistance = distance;
                        closestEnemy = e;

                    }
                }
            }
            targetEnemy = closestEnemy;
        }
        // C'est moche mais sa empêche de crash donc pas touche !
        if (atkDelay - dt <= 0 )
        {
            if (targetEnemy != nullptr )
            {
                if( targetEnemy->isDead()==false)
                {
                    if (getGame()->consumeMatter(firingCost)) {
                        atkDelay = defaultDelay;
                        shoot();
                    }
                }
            }
        }
        else {
            atkDelay -= dt;
        }

    }


}
void Cannon::shoot()
{
    Game* theGame=getGame();
    if (!targetEnemy || !getGame())
        return; // Sécurité : pas de cible ou pas de contexte de jeu


    // !!! J'ai mis 10 mais c'est ajustable !!!
    int bulletW = 5;
    int bulletH = 5;

    int bulletX = x + w / 2 - bulletW / 2; // Par défaut : centre horizontal
    int bulletY = y + h / 2 - bulletH / 2; // Par défaut : centre vertical

    switch (orientation) {
    case UP:
        bulletY = y - bulletH;
        break;
    case DOWN:
        bulletY = y + h;
        break;
    case LEFT:
        bulletX = x - bulletW;
        break;
    case RIGHT:
        bulletX = x + w;
        break;
    }

    Bullet* bullet = new Bullet(theGame, bulletX, bulletY, 10, 10, targetEnemy);

    // Ajouter au jeu
    theGame->addProjectile(bullet);
}

bool Cannon::upgrade() {
    if (gameRef->consumeMatter(upgradeCost)) {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        atkDmg = static_cast<int>(atkDmg * factor);
        int temp = maxHp;
        maxHp = static_cast<int>(maxHp * factor);
        hp += maxHp-temp;
        level += 1;
        return true;
    }
    return false;
}


