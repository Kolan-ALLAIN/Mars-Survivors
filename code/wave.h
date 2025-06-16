#ifndef WAVE_H
#define WAVE_H

#include <iostream>
#include <random>
#include <algorithm>

enum EnemyType
{
    SCOUT,
    SOLDIER,
    SAPPER,
    TANK,
    JETPACK,
    KAMIKAZE,
    DRONE,
    UFO,
    KRAKEN,
    GENERAL,
    ROBOT
};

class Wave
{

private:
    int waveNumber = 0;
    int numberScoutMin = 2;
    int numberScoutMax = 4;
    int numberSoldierMin = 0;
    int numberSoldierMax = 0;
    int numberSapperMin = 0;
    int numberSapperMax = 0;
    int numberTankMin = 0;
    int numberTankMax = 0;
    int numberKamikazeMin = 0;
    int numberKamikazeMax = 0;
    int numberJetPackMin = 0;
    int numberJetPackMax = 0;
    int numberDroneMin = 0;
    int numberDroneMax = 0;
    int numberUFOMin = 0;
    int numberUFOMax = 0;
    int numberKraken = 0;
    int numberRobot = 0;
    int numberGeneral = 0;
    int getRandomNumber(int min, int max);
    std::vector<EnemyType> enableEnemy;
    double enemyMultiplicator = 1.0 ;

public:
    Wave();
    int getWaveNumber();
    int getNumberScout();
    int getNumberSoldier();
    int getNumberSapper();
    int getNumberTank();
    int getNumberKamikaze();
    int getNumberJetPack();
    int getNumberDrone();
    int getNumberUFO();
    int getNumberKraken();
    int getNumberRobot();
    int getNumberGeneral();
    void increaseWave();
    void resetWave();
    double getEnemyMultiplicator();

};

#endif // WAVE_H
