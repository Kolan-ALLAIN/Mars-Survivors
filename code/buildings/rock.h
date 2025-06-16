#ifndef ROCK_H
#define ROCK_H

#include "obstacle.h"
#include "building.h"

class Rock : public Obstacle
{
private:
    QString imagePath;
public:
    Rock(Game* game, BuildingType buildType, int buildX, int buildY);
    QString getPath() const { return imagePath; }
};

#endif // ROCK_H
