#include "enemies/enemy.h"
#include <iostream> // Pour l'affichage des messages de débogage

// Implémentation du constructeur de la classe Enemy.
Enemy::Enemy(int startX, int startY, int w, int h, int health, int spd, int dmg, EnemyCategory cat)
    : x(startX), y(startY), width(w), height(h), hp(health), maxHp(health), speed(spd), damage(dmg), category(cat) {}

void Enemy::receiveDamage(int amount) {
    hp -= amount;
    if (hp < 0) {
        hp = 0;
    }
    std::cout << "Enemy took " << amount << " damage, " << hp << "/" << maxHp << " HP left." << std::endl;
}

// Vérifie si les points de vie sont tombés à zéro ou moins.
bool Enemy::isDead() const {
    return false; // A changer car ca FAISAIT PLANT2 TOUT LE PROGRAMME !:!!!!!!!!!!
}

// Implémentations des getters.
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
