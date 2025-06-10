#include "bullet.h"
#include "game.h"
#include <cmath> // Pour std::sqrt
#include <limits> // Pour std::numeric_limits

Bullet::Bullet(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget)
    : BuildingProjectile(game, buildX, buildY, width, height, itsTarget )
{
    // Initialisation des propriétés spécifiques à la balle
    speed = 150.0; // Vitesse de la balle en pixels/seconde
    dmg = 10;      // Dégâts de la balle
}

Bullet::~Bullet() {}

void Bullet::update(double dt)
{
    // 1. Trouver l'ennemi le plus proche si le gameRef est valide
    // La balle va continuellement chercher l'ennemi le plus proche.
    Enemy* currentClosestEnemy = nullptr;
    double minDistanceSq = std::numeric_limits<double>::max();

    if (gameRef && gameRef->getEnemies()) { // Assurez-vous que gameRef et le vecteur d'ennemis sont valides
        std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
        if (!allEnemies->empty()) {
            for (Enemy* enemy : *allEnemies) {
                if (enemy && !enemy->isDead()) { // Vérifier si l'ennemi est valide et non mort
                    // Calcul de la distance au carré entre la balle et l'ennemi
                    double dx_enemy = enemy->getX() - this->getX();
                    double dy_enemy = enemy->getY() - this->getY();
                    double distanceSq = dx_enemy * dx_enemy + dy_enemy * dy_enemy;

                    if (distanceSq < minDistanceSq) {
                        minDistanceSq = distanceSq;
                        currentClosestEnemy = enemy;
                    }
                }
            }
        }
    }

    // Mettre à jour la cible du projectile avec l'ennemi le plus proche trouvé
    this->target = currentClosestEnemy;

    // Sécurité : si la cible est invalide ou morte (après la recherche), marquez le projectile comme touché pour le nettoyage
    if (!target || target->isDead() || touched) {
        touched = true; // Marquez le projectile comme touché pour qu'il soit nettoyé
        return;
    }

    // Coordonnées de la cible (centre de l'ennemi pour le calcul de direction)
    double targetX = target->getX();
    double targetY = target->getY();
    double targetW = target->getWidth();
    double targetH = target->getHeight();

    // Calcul du centre de la balle
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;

    // Calcul du centre de la cible
    double centerTargetX = targetX + targetW / 2.0;
    double centerTargetY = targetY + targetH / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);

    double stepDistance = speed * dt; // La distance que la balle peut parcourir en un pas de temps

    // Si la balle va atteindre ou dépasser la cible dans ce pas de temps, il y a collision
    // Utiliser une petite marge (epsilon) pour gérer les imprécisions des flottants
    if (distance <= stepDistance + std::numeric_limits<double>::epsilon())
    {
        // Collision : la balle touche la cible
        target->receiveDamage(dmg);
        touched = true; // Marque la balle comme ayant touché
        if (target->isDead()){
            int temp = gameRef->getGameScore();
            temp +=10;
            gameRef->setScore(temp);
        }
        // Optionnel: ajustez la position pour qu'elle "frappe" exactement la cible si vous voulez éviter le dépassement
        // x = centerTargetX - w / 2.0;
        // y = centerTargetY - h / 2.0;
    }
    else // Sinon, déplacez la balle normalement vers la cible
    {
        // Normalisation du vecteur direction (seulement si la distance n'est pas nulle pour éviter division par zéro)
        if (distance > std::numeric_limits<double>::epsilon()) { // Éviter la division par zéro
            double dirX = dx / distance;
            double dirY = dy / distance;

            // Déplacez la balle
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        } else {
            // La balle est déjà sur la cible ou très très proche, marquez-la comme touchée
            touched = true; // Si la distance est 0, c'est comme si elle avait touché
        }
    }
}

//#include "bullet.h"
// #include "game.h"


// Bullet::Bullet(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget)
// : BuildingProjectile(game, buildX, buildY, width, height, itsTarget )
// {
//      speed=1000.0;
// }

// Bullet::~Bullet() {}

// void Bullet::update(double dt)
// {
//     if (!target || !getGame())
//         return; // Sécurité : pas de cible ou pas de contexte de jeu

//     // vérifie colision
//     // déplace
//     // Coordonnées de la cible (ennemi)
//     double targetX = target->getX();
//     double targetY = target->getY();
//     double targetW = target->getW();
//     double targetH = target->getH();

//     // Calcul direction (vecteur vers le centre de l’ennemi)
//     double centerBulletX = x + w / 2.0;
//     double centerBulletY = y + h / 2.0;
//     double centerTargetX = targetX + targetW / 2.0;
//     double centerTargetY = targetY + targetH / 2.0;

//     double dx = centerTargetX - centerBulletX;
//     double dy = centerTargetY - centerBulletY;
//     double hypothenuse = std::sqrt(dx * dx + dy * dy);

//     // Normalisation du vecteur direction
//     double dirX = dx / hypothenuse;
//     double dirY = dy / hypothenuse;

//     // Simulation position future
//     double nextX = x + dirX * speed * dt;
//     double nextY = y + dirY * speed * dt;

//     bool willCollide =
//         nextX < targetX + targetW &&
//         nextX + w > targetX &&
//         nextY < targetY + targetH &&
//         nextY + h > targetY;

//     // le bullet a touché ?
//     if (willCollide)
//     {
//         if (target!=nullptr)
//         {
//             target->receiveDamage(dmg);
//             touched = true;
//         }
//     }
//     else
//     {
//         x = nextX;
//         y = nextY;
//     }
// }
