#include "wave.h"
#include "game.h"

using namespace std;

Wave::Wave()
{
    numberScoutMin=2;
    numberScoutMax=4;

    enableEnemy.push_back(SCOUT);
}

int Wave::getWaveNumber()
{
    return waveNumber;
}

void Wave::increaseWave()
{
    waveNumber++;

    numberScoutMin = static_cast<int>(numberScoutMin * 1.75);
    numberScoutMax = static_cast<int>(numberScoutMax * 1.75);
    numberSoldierMin = static_cast<int>(numberSoldierMin * 1.75);
    numberSoldierMax = static_cast<int>(numberSoldierMax * 1.75);
    numberSapperMin = static_cast<int>(numberSapperMin * 1.75);
    numberSapperMax = static_cast<int>(numberSapperMax * 1.75);
    numberTankMin = static_cast<int>(numberTankMin * 1.75);
    numberTankMax = static_cast<int>(numberTankMax * 1.75);
    numberKamikazeMin = static_cast<int>(numberKamikazeMin * 1.75);
    numberKamikazeMax = static_cast<int>(numberKamikazeMax * 1.75);
    numberJetPackMin = static_cast<int>(numberJetPackMin * 1.75);
    numberJetPackMax = static_cast<int>(numberJetPackMax * 1.75);
    numberDroneMin = static_cast<int>(numberDroneMin * 1.75);
    numberDroneMax = static_cast<int>(numberDroneMax * 1.75);
    numberUFOMin = static_cast<int>(numberUFOMin * 1.75);
    numberUFOMax = static_cast<int>(numberUFOMax * 1.75);

    if (waveNumber%3==0)
    {
        std::vector<EnemyType> availableEnemies = {
            SOLDIER, SAPPER, TANK, JETPACK, KAMIKAZE, DRONE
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
    if (numberSoldierMin==0 && std::find(enableEnemy.begin(), enableEnemy.end(), SCOUT) != enableEnemy.end() )
    {
        numberSoldierMin=2;
        numberSoldierMax=4;
    }

    if (numberSapperMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), SAPPER) != enableEnemy.end())
    {
        numberSapperMin = 2;
        numberSapperMax = 4;
    }

    if (numberTankMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), TANK) != enableEnemy.end())
    {
        numberTankMin = 2;
        numberTankMax = 4;
    }

    if (numberJetPackMin == 0 && std::find(enableEnemy.begin(), enableEnemy.end(), JETPACK) != enableEnemy.end())
    {
        numberJetPackMin = 2;
        numberJetPackMax = 4;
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
        numberUFOMin = 2;
        numberUFOMax = 4;
    }

}

void Wave::resetWave()
{
    waveNumber=0;
    numberScoutMin=2;
    numberScoutMax=4;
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
