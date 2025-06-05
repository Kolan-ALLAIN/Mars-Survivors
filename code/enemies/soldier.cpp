// soldier.cpp
#include "enemies/soldier.h"
#include "buildings/building.h"      // For the definition of Building and its methods like getX(), getY(), isBroken(), isDisabled()
#include "buildings/obstacle.h"      // Included via building.h, provides getX(), getY()
#include <iostream>
#include <vector>
#include <cmath>           // For std::sqrt
#include <limits>          // For std::numeric_limits

// Le constructeur du soldat appelle le constructeur de la classe de base "Enemy".
Soldier::Soldier(int startX, int startY)
    : Enemy(startX, startY, 32, 32, 60, 50, 10, EnemyCategory::NORMAL) { // Default stats
    // std::cout << "A Soldier has spawned at (" << getX() << ", " << getY() << ")!" << std::endl;
}

// Logique de mise à jour pour le soldat.
void Soldier::update(double dt, const std::vector<Building*>& potentialTargets) {
    // 1. Find the closest, operational target building

    Building* newClosestTarget = nullptr;
    double minDistanceSq = std::numeric_limits<double>::max();

    if (potentialTargets.empty()) {
        this->currentTarget = nullptr; // No targets available
    } else {
        for (Building* building : potentialTargets) {
            if (building && !building->isBroken() && !building->isDisabled()) { // Check if building is valid and operational
                // Building coordinates are from Obstacle class
                double dx_building = building->getX() - this->getX();
                double dy_building = building->getY() - this->getY();
                double distanceSq = dx_building * dx_building + dy_building * dy_building;

                if (distanceSq < minDistanceSq) {
                    minDistanceSq = distanceSq;
                    newClosestTarget = building;
                }
            }
        }
        this->currentTarget = newClosestTarget; // Update the current target
    }

    // 2. Move towards the current target if it exists and is valid
    if (this->currentTarget) { // currentTarget could be null if all buildings were broken/disabled
        // Ensure target is still valid (it might have been destroyed/disabled by another source between target acquisition and movement)
        if (this->currentTarget->isBroken() || this->currentTarget->isDisabled()) {
            this->currentTarget = nullptr; // Invalidate target
            // Optionally, re-scan for a new target immediately or wait for next update cycle
        } else {
            double targetX = this->currentTarget->getX();
            double targetY = this->currentTarget->getY();

            double dx_move = targetX - this->getX();
            double dy_move = targetY - this->getY();

            double distance = std::sqrt(dx_move * dx_move + dy_move * dy_move);

            // Check if already at/near target (e.g., within half a step) to prevent jittering or overshooting
            double stepDistance = this->speed * dt;
            if (distance > stepDistance / 2.0) { // Move if not too close
                // Normalize the direction vector
                double normalizedDx = dx_move / distance;
                double normalizedDy = dy_move / distance;

                // Move the soldier
                this->x += normalizedDx * stepDistance;
                this->y += normalizedDy * stepDistance;
            } else {
                // Optionally, snap to target or just stop
                this->x = targetX; // Snap to target X
                this->y = targetY; // Snap to target Y
            }
            // std::cout << "Soldier at (" << this->getX() << ", " << this->getY() << ") moving towards Building at (" << targetX << ", " << targetY << ")" << std::endl;
        }
    } else {
        // No target, soldier could stand still, patrol, or have other default behavior
        // std::cout << "Soldier at (" << this->getX() << ", " << this->getY() << ") has no target or target is invalid." << std::endl;
    }
    // On pourrait ajouter ici la logique d'attaque, d'animation, etc.
}
