#include "obstacle.h"

Obstacle::Obstacle(Game* game , int buildX, int buildY)
    :  gameRef(game)
{
    x = buildX;
    y = buildY;
}

/**
 * @brief Obstacle::setGame
 *
 * Connecte l'obstacle au jeu.
 *
 * @param g Un pointeur vers le jeu actuel
 */
void Obstacle::setGame(Game* g) {
    gameRef = g;
}

/**
 * @brief Obstacle::getGame
 * @return Un pointeur vers le jeu auquele l'obstacle appartient
 */
Game* Obstacle::getGame() {
    return gameRef;
}

/**
 * @brief Obstacle::getX
 * @return L'abscisse (x) de l'obstacle
 */
int Obstacle::getX() {
    return x;
}

/**
 * @brief Obstacle::getY
 * @return L'ordonnée (y) de l'obstacle
 */
int Obstacle::getY() {
    return y;
}

/**
 * @brief Obstacle::getHeight
 * @return La hauteur de l'obstacle
 */
int Obstacle::getHeight() {
    return h;
}

/**
 * @brief Obstacle::getWidth
 * @return La largeur de l'obstacle
 */
int Obstacle::getWidth() {
    return w;
}
