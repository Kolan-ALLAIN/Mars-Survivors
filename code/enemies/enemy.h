#ifndef ENEMIES_H
#define ENEMIES_H

#include <vector>
#include "effects/shockwave.h"
#include "effects/stun.h"
#include "effects/slowdown.h"
#include "effects/burn.h"

// Forward declaration for Building to avoid circular dependencies
// The full definition of Building will be included in enemy.cpp and soldier.cpp
#include <qDebug>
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
        int w;
        int h;
        int hp;
        int maxHp;
        int spd; // Vitesse de déplacement
        double atkDelay;
        double defaultDelay;
        int dmg;           // Dégâts infligés par l'ennemi
        EnemyCategory category; // Catégorie de l'ennemi
        Building* targetBuilding;
        Game *gameRef;
        bool attacking = false;
        std::vector<Effect*> effects;

    public:
        Enemy(Game *game, int startX, int startY, int width, int height, int health, int speed, int damage, EnemyCategory cat);
        virtual ~Enemy() {}
        virtual void update(double dt) = 0;
        void receiveDamage(int amount);
        bool isDead() const;
        int getHp() const;
        int getMaxHp() const;
        double getX() const;
        double getY() const;
        int getWidth() const;
        int getHeight() const;
        double getPercentHp();
        bool isAttacking();
        Building* getTargetBuilding() const;
        std::vector<Effect*> getEffects();
        void addEffect(Effect * aEffect);
        virtual void onDeath();
        virtual void receiveHealing(double amount) {
            if (hp < maxHp) {
                hp += amount;
                if (hp > maxHp) hp = maxHp;
            }
        }
        EnemyCategory getCategory() const;
        Building* currentTarget;
        virtual int getScoreValue();
};

#endif // ENEMIES_H
