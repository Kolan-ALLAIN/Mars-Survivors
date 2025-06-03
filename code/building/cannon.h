#ifndef CANNON_H
#define CANNON_H

#include <QWidget>

#include "weapon.h"
#include <vector>

// ====================================================================
// à supprimer quand les bullet setont fait et ajoutée le include !!!
// ====================================================================
class Bullet;



class Cannon : public Weapon
{

public:
    explicit Cannon(Game* game, int buildX, int buildY, int width, int height);
    ~Cannon();
    void update(double dt);
    int upgrade(int matter);


protected:
    std::vector<Bullet*> itsBullet;

private:
    void shoot();
    bool isEnemyInDirection(double enemyCenterX, double enemyCenterY, double cannonCenterX, double cannonCenterY);

signals:
};

#endif // CANNON_H
