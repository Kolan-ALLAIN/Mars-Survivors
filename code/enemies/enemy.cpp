#include "enemies/enemy.h"
#include "buildings/building.h" // Include the full Building definition
#include "game.h"
// No need for <vector>, <cmath>, <limits> here as they are used in derived class (Soldier) or not directly by base Enemy logic

// Implémentation du constructeur de la classe Enemy.
Enemy::Enemy(Game *game, int startX, int startY, EnemyCategory cat)
    : x(startX), y(startY), category(cat), targetBuilding(nullptr) {
    gameRef = game;
}

void Enemy::receiveDamage(int amount) {
    hp -= amount;
    if (hp < 0) {
        hp = 0;
        onDeath();
    }
    // std::cout << "Enemy took " << amount << " damage, " << hp << "/" << maxHp << " HP left." << std::endl; // Debugging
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

int Enemy::getWidth() const {
    return w;
}

int Enemy::getHeight() const {
    return h;
}

bool Enemy::isAttacking() {
    return attacking;
}

Building* Enemy::getTargetBuilding() const {
    return targetBuilding;
}

double Enemy::getPercentHp()
{
    return static_cast<double>(hp) / maxHp;
}

std::vector<Effect*> Enemy::getEffects()
{
    return effects;
}

void Enemy::addEffect(Effect * aEffect)
{
    effects.push_back(aEffect);
}

void Enemy::onDeath() {

}

EnemyCategory Enemy::getCategory() const {
    return category;
}

int Enemy::getScoreValue(){
    return 0;
}

void Enemy::receiveHealing(double amount) {
    if (hp < maxHp) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }
}


QString Enemy::getPath()
{
    return path;
}
