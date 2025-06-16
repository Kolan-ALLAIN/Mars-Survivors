#include "rock.h"
#include <QRandomGenerator>

Rock::Rock(Game* game, BuildingType buildType, int buildX, int buildY)
: Obstacle(game, buildX, buildY)
{
    int randomChoice = QRandomGenerator::global()->bounded(3);
    switch (randomChoice) {
    case 0:
        w=20;
        h=20;
        imagePath = ":/images/obstacle/obstacle1.png";
        break;
    case 1:
        w=10;
        h=10;
        imagePath = ":/images/obstacle/obstacle2.png";
        break;
    case 2:
        w=40;
        h=20;
        imagePath = ":/images/obstacle/obstacle3.png";
        break;
    default:
        w=30;
        h=20;
        imagePath = ":/images/obstacle/obstacle3.png";
        break;
    }
}
