#ifndef CANNON_H
#define CANNON_H

#include <QWidget>

#include "building/weapon.h"
#include <vector>

// ====================================================================
// à supprimer quand les bullet setont fait et ajoutée le include !!!
// ====================================================================
class Bullet;



class Cannon : public Weapon
{
    Q_OBJECT
public:
    explicit Cannon(QWidget *parent = nullptr);
    ~Cannon();
    void update(double dt);
    int upgrade(int matter);

protected:
    std::vector<Bullet*> itsBullet;

signals:
};

#endif // CANNON_H
