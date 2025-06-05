#include "bullet.h"
#include "game.h"


Bullet::Bullet(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget)
: BuildingProjectile(game, buildX, buildY, width, height, itsTarget )
{

}

Bullet::~Bullet() {}

void Bullet::update(double dt)
{
    if (!target || !getGame())
        return; // Sécurité : pas de cible ou pas de contexte de jeu

    // vérifie colision
    // déplace
    // Coordonnées de la cible (ennemi)
    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getW();
    double targetH = target->getH();

    // Calcul direction (vecteur vers le centre de l’ennemi)
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;
    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);

    // Normalisation du vecteur direction
    double dirX = dx / distance;
    double dirY = dy / distance;

    // Simulation position future
    double nextX = x + dirX * speed * dt;
    double nextY = y + dirY * speed * dt;

    bool willCollide =
        nextX < targetX + targetW &&
        nextX + w > targetX &&
        nextY < targetY + targetH &&
        nextY + h > targetY;

    // la bullet à toucher ?
    if (willCollide || distance==0)
    {
        if (target!=nullptr)
        {
            target->receiveDamage(dmg);
        }
        //getGame()->removeBullet(this); // FAIRE LE REMOVEBULLET DANS QUELLE
        //delete this;

    }
    else
    {
        x = nextX;
        y = nextY;
    }
}
