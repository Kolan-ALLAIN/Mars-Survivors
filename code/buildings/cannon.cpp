#include "cannon.h"
#include "game.h"

Cannon::Cannon(Game* game, int buildX, int buildY, int width, int height )
    : Weapon(game, buildX, buildY, width, height)
{
    // chauper les infos de la BD !!!


}

bool Cannon::isEnemyInDirection(double enemyX, double enemyY, double cannonX, double cannonY)
{
    // Calcul des vecteurs relatifs (ennemi par rapport au canon)
    double deltaX = enemyX - cannonX;
    double deltaY = enemyY - cannonY;

    // Déterminez si l'ennemi est dans la "tranche" angulaire de l'orientation du canon
    // On peut utiliser des seuils ou des vérifications de signes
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

Cannon::~Cannon() {}

void Cannon::update(double dt)
{
    if(isBroken()==false && isDisabled()==false )
    {
        // Coordonnées du centre du canon
        double cannonCenterX = x + w / 2.0;
        double cannonCenterY = y + h / 2.0;

        if (targetEnemy==nullptr or targetEnemy->isDead())
        {
            Enemy* closestEnemy = nullptr;
            double minDistance = std::numeric_limits<double>::max();
            for (Enemy* e : getGame()->getEnemies())
            {
                if(! e->isDead() /*and*/ )
                {
                    // Coordonnées du centre de l'ennemi
                    double enemyCenterX = e->getX() + e->getW() / 2.0;
                    double enemyCenterY = e->getY() + e->getH() / 2.0;

                    // Calcul de la distance
                    double distance = std::sqrt(std::pow(enemyCenterX - cannonCenterX, 2) + std::pow(enemyCenterY - cannonCenterY, 2));
                    if (distance < minDistance && distance < atkRange && isEnemyInDirection(enemyCenterX, enemyCenterY, cannonCenterX, cannonCenterY))
                    {
                        minDistance = distance;       // Met à jour la distance minimale
                        closestEnemy = e;             // Met à jour l'ennemi le plus proche
                    }
                }
            }
            targetEnemy = closestEnemy;
        }

        if (atkDelay-dt<=0 )
        {
            if(firingCost < getGame()->getCurrentMatter() )
            {
                getGame()->reduceMatter(firingCost);
                atkDelay=defaultDelay;
                shoot();
            }

        }
        else
        {
            atkDelay-=dt;
        }
    }

}
void Cannon::shoot()
{
    Game* theGame=getGame();
    if (!targetEnemy || !getGame())
        return; // Sécurité : pas de cible ou pas de contexte de jeu


    // !!! J'ai mis 10 mais c'est ajustable !!!
    int bulletW = 10;
    int bulletH = 10;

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

// matter est TOUT la matter et renvoie la matter restante !
int Cannon::upgrade(int matter)
{
    if (upgradeCost>matter)
    {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        atkDmg = static_cast<int>(atkDmg * factor);
        int temp=maxHp;
        maxHp = static_cast<int>(maxHp * factor);
        hp+=maxHp-temp;

        level += 1;

        return matter-upgradeCost;
    }
    else
    {
        return matter;
    }
}
