#include "enemies/soldier.h"
#include <iostream> // Pour l'affichage

// Le constructeur du soldat appelle le constructeur de la classe de base "Enemy"
// avec les valeurs spécifiques au soldat tirées du cahier des charges.
// PV: 60, Dégâts: 10, Vitesse: 1 case/s (valeur arbitraire de 50 pixels/s ici).
Soldier::Soldier(int startX, int startY)
    : Enemy(startX, startY, 32, 32, 60, 50, 10, EnemyCategory::NORMAL) {
    std::cout << "A Soldier has spawned at (" << x << ", " << y << ")!" << std::endl;
}

// Logique de mise à jour pour le soldat.
// Pour cet exemple simple, il se déplace vers la gauche.
void Soldier::update(double dt) {
    // dt est le temps écoulé, ce qui garantit un mouvement fluide
    // quelle que soit la vitesse de rafraîchissement de l'image.
    // x -= speed * dt;
    // On pourrait ajouter ici la logique d'attaque, d'animation, etc.
}
