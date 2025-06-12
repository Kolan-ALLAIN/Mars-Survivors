#include "wave.h"
#include "game.h"

using namespace std;

Wave::Wave()
{
    waveNumber = 0;
    numberScoutMin=0;
    numberScoutMax=0;
    numberSoldierMin = 0;
    numberSoldierMax = 0;
    numberSapperMin = 0;
    numberSapperMax = 0;
    numberTankMin = 0;
    numberTankMax = 0;
    numberKamikazeMin = 0;
    numberKamikazeMax = 0;
    numberJetPackMin = 0;
    numberJetPackMax = 0;
    numberDroneMin = 0;
    numberDroneMax = 0;
    numberUFOMin = 0;
    numberUFOMax = 0;
    numberKraken = 0;
    numberRobot = 0;
    numberGeneral = 0;
    enableEnemy.clear();
}

int Wave::getWaveNumber()
{
    return waveNumber;
}

void Wave::increaseWave()
{
    if(waveNumber<=5)
    {
        enemyMultiplicator+=0.1;
    }
    else
    {
        enemyMultiplicator+=0.2;
    }


    waveNumber++;
    numberGeneral = 0;
    numberKraken = 0;
    numberRobot = 0;

    if (waveNumber%10==0)
    {
        numberKraken = 1;
    }
    else if (waveNumber%5==0 )
    {
        numberGeneral = 1;
    }


    if (waveNumber==1)
    {
        numberScoutMin=2;
        numberScoutMax=3;
        enableEnemy.clear();
        enableEnemy.push_back(SCOUT);

        numberSoldierMin = numberSoldierMax = 0;
        numberSapperMin = numberSapperMax = 0;
        numberTankMin = numberTankMax = 0;
        numberKamikazeMin = numberKamikazeMax = 0;
        numberJetPackMin = numberJetPackMax = 0;
        numberDroneMin = numberDroneMax = 0;
        numberUFOMin = numberUFOMax = 0;
        numberKraken = 0;
        numberRobot = 0;
        numberGeneral = 0;
    }
    else if (waveNumber==2)
    {
        numberScoutMin=3;
        numberScoutMax=5;

        numberSoldierMin = numberSoldierMax = 0;
        numberSapperMin = numberSapperMax = 0;
        numberTankMin = numberTankMax = 0;
        numberKamikazeMin = numberKamikazeMax = 0;
        numberJetPackMin = numberJetPackMax = 0;
        numberDroneMin = numberDroneMax = 0;
        numberUFOMin = numberUFOMax = 0;
        numberKraken = 0;
        numberRobot = 0;
        numberGeneral = 0;
    }
    else
    {
        if (numberScoutMin!=0) numberScoutMin = static_cast<int>(numberScoutMin * 1.25 +1);
        if (numberScoutMin!=0) numberScoutMax = static_cast<int>(numberScoutMax * 1.25+1);
        if (numberSoldierMin!=0) numberSoldierMin = static_cast<int>(numberSoldierMin * 1.15 +1 );
        if (numberSoldierMin!=0) numberSoldierMax = static_cast<int>(numberSoldierMax * 1.15 +1);
        if (numberSapperMin!=0) numberSapperMin = static_cast<int>(numberSapperMin * 1.15 +1);
        if (numberSapperMin!=0) numberSapperMax = static_cast<int>(numberSapperMax * 1.15 +1);
        if (numberTankMin!=0)numberTankMin = static_cast<int>(numberTankMin * 1.05 +1);
        if (numberTankMin!=0) numberTankMax = static_cast<int>(numberTankMax * 1.05 +1);
        if (numberKamikazeMin!=0) numberKamikazeMin = static_cast<int>(numberKamikazeMin * 1.09 +1);
        if (numberKamikazeMin!=0) numberKamikazeMax = static_cast<int>(numberKamikazeMax * 1.09 +1);
        if (numberJetPackMin!=0) numberJetPackMin = static_cast<int>(numberJetPackMin * 1.20 +1);
        if (numberJetPackMin!=0) numberJetPackMax = static_cast<int>(numberJetPackMax * 1.20 +1);
        if (numberDroneMin!=0) numberDroneMin = static_cast<int>(numberDroneMin * 1.35 +1);
        if (numberDroneMin!=0) numberDroneMax = static_cast<int>(numberDroneMax * 1.35 +1);
        if (numberUFOMin!=0) numberUFOMin = static_cast<int>(numberUFOMin * 1.08 +1);
        if (numberUFOMin!=0) numberUFOMax = static_cast<int>(numberUFOMax * 1.08 +1);
}

    if (waveNumber > 1 && waveNumber%3==0)
    {
        std::vector<EnemyType> availableEnemies =
    {
        SOLDIER,SOLDIER,SOLDIER,SOLDIER,SOLDIER,SAPPER,SAPPER,SAPPER,SAPPER, SAPPER, TANK , JETPACK,JETPACK,JETPACK, KAMIKAZE,KAMIKAZE,KAMIKAZE , DRONE,DRONE,DRONE,UFO
    };

    for (const auto& enemy : enableEnemy)
    {
        availableEnemies.erase(
            std::remove(availableEnemies.begin(), availableEnemies.end(), enemy),
            availableEnemies.end());
    }
    if (!availableEnemies.empty())
    {
        random_device rd;
        default_random_engine eng(rd());
        uniform_int_distribution<int> distr(0, availableEnemies.size() - 1);
        enableEnemy.push_back(availableEnemies[distr(eng)]);
    }
}

    if (numberSoldierMin==0 && std::find(enableEnemy.begin(), enableEnemy.end(), SOLDIER) != enableEnemy.end() )
    {
        numberSoldierMin=2;
        numberSoldierMax=4;
    }

    if (numberSapperMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), SAPPER) != enableEnemy.end())
    {
        numberSapperMin = 1;
        numberSapperMax = 3;
    }

    if (numberTankMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), TANK) != enableEnemy.end())
    {
        numberTankMin = 1;
        numberTankMax = 1;
    }

    if (numberJetPackMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), JETPACK) != enableEnemy.end())
    {
        numberJetPackMin = 1;
        numberJetPackMax = 3;
    }

    if (numberKamikazeMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), KAMIKAZE) != enableEnemy.end())
    {
        numberKamikazeMin = 2;
        numberKamikazeMax = 4;
    }

    if (numberDroneMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), DRONE) != enableEnemy.end())
    {
        numberDroneMin = 2;
        numberDroneMax = 4;
    }

    if (numberUFOMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), UFO) != enableEnemy.end())
    {
        numberUFOMin = 1;
        numberUFOMax = 1;
    }

}

void Wave::resetWave()
{
    waveNumber=0;
    numberScoutMin=0;
    numberScoutMax=0;
    numberSoldierMin = 0;
    numberSoldierMax = 0;
    numberSapperMin = 0;
    numberSapperMax = 0;
    numberTankMin = 0;
    numberTankMax = 0;
    numberKamikazeMin = 0;
    numberKamikazeMax = 0;
    numberJetPackMin = 0;
    numberJetPackMax = 0;
    numberDroneMin = 0;
    numberDroneMax = 0;
    numberUFOMin = 0;
    numberUFOMax = 0;
    numberKraken = 0;
    numberRobot = 0;
    numberGeneral = 0;

    enableEnemy.clear();

}

int Wave::getRandomNumber(int min, int max) {
    random_device rd;
    default_random_engine eng(rd());
    uniform_int_distribution<int> distr(min, max);
    return distr(eng);
}

int Wave::getNumberScout()
{
    return getRandomNumber(numberScoutMin, numberScoutMax);
}

int Wave::getNumberSoldier()
{
    return getRandomNumber(numberSoldierMin, numberSoldierMax);
}

int Wave::getNumberSapper()
{
    return getRandomNumber(numberSapperMin, numberSapperMax);
}

int Wave::getNumberTank() {
    return getRandomNumber(numberTankMin, numberTankMax);
}

int Wave::getNumberKamikaze() {
    return getRandomNumber(numberKamikazeMin, numberKamikazeMax);
}

int Wave::getNumberJetPack() {
    return getRandomNumber(numberJetPackMin, numberJetPackMax);
}

int Wave::getNumberDrone() {
    return getRandomNumber(numberDroneMin, numberDroneMax);
}

int Wave::getNumberUFO() {
    return getRandomNumber(numberUFOMin, numberUFOMax);
}

int Wave::getNumberKraken() {
    return numberKraken;
}

int Wave::getNumberRobot() {
    return numberRobot;
}

int Wave::getNumberGeneral() {
    return numberGeneral;
}

double Wave::getEnemyMultiplicator()
{
    return enemyMultiplicator;
}
