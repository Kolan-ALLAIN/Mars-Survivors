// soldier.h
#ifndef SOLDIER_H
#define SOLDIER_H

#include "enemies/enemy.h"
#include <vector> // For std::vector in the update method signature
#include <cmath>           // For std::sqrt
#include <limits>          // For std::numeric_limits

// Forward declaration of Building is handled by enemy.h including it or forward declaring
// No, enemy.h forward declares. If Soldier methods here needed Building details,
// we might need a forward declare here too, but it's fine since it's just in parameter list.

class Soldier : public Enemy {
public:
    // Constructeur spécifique pour le Soldat.
    Soldier(Game *game, int startX, int startY);

    // Implémentation de la méthode de mise à jour pour le Soldat.
    // Takes a list of potential Building targets.
    void update(double dt) override;
};

#endif // SOLDIER_H
