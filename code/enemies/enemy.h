// enemy.h
#ifndef ENEMIES_H
#define ENEMIES_H

#include <vector>

// Forward declaration for Building to avoid circular dependencies
// The full definition of Building will be included in enemy.cpp and soldier.cpp
class Building;
class Game;

enum EnemyCategory {
    NORMAL,
    FLYING,
    BOSS
};

class Enemy {
    protected:
        double x;
        double y;
        int width;
        int height;
        int hp;
        int maxHp;
        int speed; // Vitesse de déplacement
        double atkDelay;
        double defaultAtkDelay;
        int damage;           // Dégâts infligés par l'ennemi
        EnemyCategory category; // Catégorie de l'ennemi
        Building* currentTarget;
        Game *gameRef;
        bool isAtk=false;

    public:
        Enemy(Game *game, int startX, int startY, int w, int h, int health, int spd, int dmg, EnemyCategory cat);
        virtual ~Enemy() {}
        virtual void update(double dt) = 0;
        void receiveDamage(int amount);
        bool isDead() const;
        int getHp() const;
        int getMaxHp() const;
        double getX() const;
        double getY() const;
        int getW() const;
        int getH() const;
        bool getIsAtk();
        Building* getCurrentTarget() const;
        double getPercentHp();
};

#endif // ENEMIES_H
