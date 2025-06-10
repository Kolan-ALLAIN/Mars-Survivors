// soldier.cpp
#include "enemies/soldier.h"
#include "buildings/building.h"      // For the definition of Building and its methods like getX(), getY(), isBroken(), isDisabled()
#include "game.h"

// Le constructeur du soldat appelle le constructeur de la classe de base "Enemy".
Soldier::Soldier(Game *game, int startX, int startY)
    : Enemy(game, startX, startY, 32, 32, 60, 50, 1, EnemyCategory::NORMAL) { // Default stats
    // std::cout << "A Soldier has spawned at (" << getX() << ", " << getY() << ")!" << std::endl;
    defaultDelay = 0.6;
}
// Logique de mise à jour pour le soldat.
void Soldier::update(double dt) {
    // 1. Find the closest, operational target building

    Building* newClosestTarget = nullptr;
    double minDistSquared = std::numeric_limits<double>::max();

    std::vector<Obstacle *> *obstacles = gameRef->getObstacles();

    if (gameRef->getObstacles()->empty()) {
        targetBuilding = nullptr; // No targets available
    }
    else {
        for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
            Building *b = dynamic_cast<Building *>(*it);
            if (b && !b->isBroken()) {
                double dx = b->getX() - x;
                double dy = b->getY() - y;
                double distSquared = dx * dx + dy * dy;

                if (distSquared < minDistSquared) {
                    minDistSquared = distSquared;
                    newClosestTarget = b;
                }
            }
        }
        targetBuilding = newClosestTarget; // Update the current target
    }

    // 2. Move towards the current target if it exists and is valid
    if (targetBuilding) { // targetBuilding could be null if all buildings were broken
        // Ensure target is still valid (it might have been destroyed/disabled by another source between target acquisition and movement)
        if (targetBuilding->isBroken()) {
            if (!dynamic_cast<Rocket *>(targetBuilding)) {
                targetBuilding = nullptr; // Invalidate target
            }
            // Optionally, re-scan for a new target immediately or wait for next update cycle
        } else {
            double targetX = targetBuilding->getX();
            double targetY = targetBuilding->getY();

            double targetCenterX = currentTarget->getX() + currentTarget->getWidth() / 2.0;
            double targetCenterY = currentTarget->getY() + currentTarget->getHeight() / 2.0;;
            double dx_move = targetCenterX - x;
            double dy_move = targetCenterY - y;

            double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

            // Check if already at/near target (e.g., within half a step) to prevent jittering or overshooting
            double stepDistance = speed * dt;
            if (distance > stepDistance / 2.0) {
                double normalizedDx = dx_move / distance;
                double normalizedDy = dy_move / distance;
                x += normalizedDx * stepDistance;
                y += normalizedDy * stepDistance;
            } else {
                x = targetCenterX;
                y = targetCenterY;
            }
            // std::cout << "Soldier at (" << this->getX() << ", " << this->getY() << ") moving towards Building at (" << targetX << ", " << targetY << ")" << std::endl;
        }
    } else {
        // No target, soldier could stand still, patrol, or have other default behavior
        // std::cout << "Soldier at (" << this->getX() << ", " << this->getY() << ") has no target or target is invalid." << std::endl;
    }
    // On pourrait ajouter ici la logique d'attaque, d'animation, etc.

    if (atkDelay <= 0) {
<<<<<<< HEAD
        double targetCenterX = currentTarget->getX() + currentTarget->getWidth() / 2.0;
        double targetCenterY = currentTarget->getY() + currentTarget->getHeight() / 2.0;

        if (currentTarget && x == targetCenterX && y == targetCenterY){

            qDebug() << currentTarget->getHp();
            currentTarget->receiveDamage(damage);
            atkDelay += defaultAtkDelay;
            isAtk=true;
=======
        if (targetBuilding && x == targetBuilding->getX() && y == targetBuilding->getY()) {
            qDebug() << targetBuilding->getHp();
            targetBuilding->receiveDamage(dmg);
            atkDelay += defaultDelay;
            attacking = true;
>>>>>>> dev
        }
    }
else {
        atkDelay -= dt;
        attacking = false;
    }
}

