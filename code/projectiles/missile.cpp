#include "missile.h"
#include "game.h"
#include <cmath> // Pour std::sqrt
#include <limits> // Pour std::numeric_limits

Missile::Missile(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel)
    : BuildingProjectile(game, buildX, buildY, width, height, itsTarget )
{
    // Initialisation des propriétés spécifiques à la balle
    //speed = 150.0; // Vitesse de la balle en pixels/seconde
    //dmg = 10 + (level-1)*5;      // Dégâts de la balle
    //level=itsLevel;
}
