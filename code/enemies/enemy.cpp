// enemy.cpp
#include "enemies/enemy.h"
#include "buildings/building.h" // Include the full Building definition
#include <iostream>
// No need for <vector>, <cmath>, <limits> here as they are used in derived class (Soldier) or not directly by base Enemy logic

// Implémentation du constructeur de la classe Enemy.
Enemy::Enemy(Game *game, int startX, int startY, int w, int h, int health, int spd, int dmg, EnemyCategory cat)
    : x(startX), y(startY), width(w), height(h), hp(health), maxHp(health), speed(spd), damage(dmg), category(cat), currentTarget(nullptr) {
    gameRef = game;
}

void Enemy::receiveDamage(int amount) {
    hp -= amount;
    if (hp < 0) {
        hp = 0;
    }
    // std::cout << "Enemy took " << amount << " damage, " << hp << "/" << maxHp << " HP left." << std::endl; // Debugging
}


void Enemy::hit()
{
    if(x == currentTarget->getX() and y == currentTarget->getY())
    {
        qDebug()<<currentTarget->getHp();
        currentTarget->receiveDamage(damage);
    }
}



bool Enemy::isDead() const {
    return hp <= 0;
}

int Enemy::getHp() const {
    return hp;
}

int Enemy::getMaxHp() const {
    return maxHp;
}

double Enemy::getX() const {
    return x;
}

double Enemy::getY() const {
    return y;
}

int Enemy::getW() const {
    return width;
}

int Enemy::getH() const {
    return height;
}

Building* Enemy::getCurrentTarget() const {
    return currentTarget;
}
