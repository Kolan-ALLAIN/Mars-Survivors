#include "enemies/enemy.h"
#include "buildings/building.h" ///< Include the full Building definition
#include "game.h"
// No need for <vector>, <cmath>, <limits> here as they are used in derived class (Soldier) or not directly by base Enemy logic

/**
 * @brief Constructor for the Enemy class.
 *
 * Initializes an enemy with a game reference, starting coordinates, and enemy category.
 *
 * @param game Pointer to the main game instance.
 * @param startX Starting X coordinate of the enemy.
 * @param startY Starting Y coordinate of the enemy.
 * @param cat Enemy category (e.g. ground, flying).
 */
Enemy::Enemy(Game *game, int startX, int startY, EnemyCategory cat)
    : x(startX), y(startY), category(cat), targetBuilding(nullptr) {
    gameRef = game;
}

/**
 * @brief Apply damage to the enemy.
 *
 * Decreases the enemy's health points by the given amount.
 * If health falls below zero, it is clamped to zero and onDeath() is called.
 *
 * @param amount Amount of damage to apply.
 */
void Enemy::receiveDamage(int amount) {
    hp -= amount;
    if (hp < 0) {
        hp = 0;
        onDeath();
    }
    // Debug: std::cout << "Enemy took " << amount << " damage, " << hp << "/" << maxHp << " HP left." << std::endl;
}

/**
 * @brief Check if the enemy is dead.
 *
 * @return true if health is zero or below, false otherwise.
 */
bool Enemy::isDead() const {
    return hp <= 0;
}

/**
 * @brief Get the current health points of the enemy.
 *
 * @return Current HP.
 */
int Enemy::getHp() const {
    return hp;
}

/**
 * @brief Get the maximum health points of the enemy.
 *
 * @return Maximum HP.
 */
int Enemy::getMaxHp() const {
    return maxHp;
}

/**
 * @brief Get the X coordinate of the enemy.
 *
 * @return Current X position.
 */
double Enemy::getX() const {
    return x;
}

/**
 * @brief Get the Y coordinate of the enemy.
 *
 * @return Current Y position.
 */
double Enemy::getY() const {
    return y;
}

/**
 * @brief Get the width of the enemy's bounding box.
 *
 * @return Width in units.
 */
int Enemy::getWidth() const {
    return w;
}

/**
 * @brief Get the height of the enemy's bounding box.
 *
 * @return Height in units.
 */
int Enemy::getHeight() const {
    return h;
}

/**
 * @brief Check if the enemy is currently attacking.
 *
 * @return true if attacking, false otherwise.
 */
bool Enemy::isAttacking() {
    return attacking;
}

/**
 * @brief Get the building currently targeted by the enemy.
 *
 * @return Pointer to the targeted Building, or nullptr if none.
 */
Building* Enemy::getTargetBuilding() const {
    return targetBuilding;
}

/**
 * @brief Get the enemy's health as a percentage of its maximum health.
 *
 * @return Health percentage in the range [0.0, 1.0].
 */
double Enemy::getPercentHp()
{
    return static_cast<double>(hp) / maxHp;
}

/**
 * @brief Get the list of active effects on the enemy.
 *
 * @return Vector of pointers to Effect objects.
 */
std::vector<Effect*> Enemy::getEffects()
{
    return effects;
}

/**
 * @brief Add a new effect to the enemy.
 *
 * @param aEffect Pointer to the Effect to add.
 */
void Enemy::addEffect(Effect * aEffect)
{
    effects.push_back(aEffect);
}

/**
 * @brief Called when the enemy dies.
 *
 * Override in derived classes to implement death behavior.
 */
void Enemy::onDeath() {

}

/**
 * @brief Get the category of the enemy.
 *
 * @return EnemyCategory enum value.
 */
EnemyCategory Enemy::getCategory() const {
    return category;
}

/**
 * @brief Get the score value awarded for killing the enemy.
 *
 * @return Score points, default is 0.
 */
int Enemy::getScoreValue(){
    return 0;
}

/**
 * @brief Heal the enemy by a specified amount.
 *
 * The enemy's health will not exceed its maximum health.
 *
 * @param amount Amount of health to restore.
 */
void Enemy::receiveHealing(double amount) {
    if (hp < maxHp) {
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }
}

/**
 * @brief Get the movement path identifier for the enemy.
 *
 * @return QString representing the path name or ID.
 */
QString Enemy::getPath()
{
    return path;
}
