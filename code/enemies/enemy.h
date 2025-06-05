// enemy.h
#ifndef ENEMIES_H
#define ENEMIES_H

#include <vector> // Required for std::vector

// Forward declaration for Building to avoid circular dependencies
// The full definition of Building will be included in enemy.cpp and soldier.cpp
class Building;

enum class EnemyCategory {
    NORMAL,
    FLYING,
    BOSS
};

class Enemy {
protected:
    double x, y;          // Position
    int width, height;    // Dimensions
    int hp;               // Points de vie actuels
    int maxHp;            // Points de vie maximum
    int speed;            // Vitesse de déplacement
    int damage;           // Dégâts infligés par l'ennemi
    EnemyCategory category; // Catégorie de l'ennemi
    Building* currentTarget; // Pointer to the current target building

public:
    Enemy(int startX, int startY, int w, int h, int health, int spd, int dmg, EnemyCategory cat);
    virtual ~Enemy() = default;

    // dt = deltaTime, potentialTargets is a list of all possible buildings
    // This list would typically be supplied by your Game class
    virtual void update(double dt, const std::vector<Building*>& potentialTargets) = 0;

    void receiveDamage(int amount);
    bool isDead() const;

    // Getters
    int getHp() const;
    int getMaxHp() const;
    double getX() const;
    double getY() const;
    int getW() const;
    int getH() const;
    Building* getCurrentTarget() const;
    void update();
};

#endif // ENEMIES_H
