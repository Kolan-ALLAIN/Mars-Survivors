#ifndef SOLDIER_H
#define SOLDIER_H

#include "enemies/enemies.h"

class Soldier : public Enemy {
public:
    // Constructeur spécifique pour le Soldat.
    // Il appelle le constructeur de la classe Enemy avec les stats du cahier des charges.
    Soldier(int startX, int startY);

    // Implémentation de la méthode de mise à jour pour le Soldat.
    void update(double dt) override;
};

#endif // SOLDIER_H
