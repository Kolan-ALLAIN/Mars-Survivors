#include "wave.h"
#include "game.h"

using namespace std;
/**
 * @class Wave
 * @brief Manages enemy waves, progression, scaling difficulty, and enemy types.
 */
Wave::Wave()
{
    enemyMultiplicator=1;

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

/**
 * @brief Returns the current wave number.
 * @return The number of the current wave.
 */
int Wave::getWaveNumber()
{
    return waveNumber;
}

/**
 * @brief Increases the wave count, adjusts difficulty and enables new enemy types.
 * Called when a new wave is triggered in the game.
 */
void Wave::increaseWave()
{
    if(waveNumber<=5)
    {
        enemyMultiplicator+=0.05;
    }
    else
    {
        enemyMultiplicator+=0.1;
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
        numberSoldierMin = 2;
        numberSoldierMax = 3;

        enableEnemy.clear();
        enableEnemy.push_back(SOLDIER);

        numberScoutMin=0;
        numberScoutMax=0;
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
        numberSoldierMin = 3;
        numberSoldierMax = 5;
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
        SCOUT,SCOUT,SCOUT,SCOUT,SCOUT,SAPPER,SAPPER,SAPPER,SAPPER, SAPPER, TANK , JETPACK,JETPACK,JETPACK, KAMIKAZE,KAMIKAZE,KAMIKAZE , DRONE,DRONE,DRONE,UFO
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
        numberScoutMax=2;
        numberScoutMin=4;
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

/**
 * @brief Resets all wave parameters and enemy counts to initial state.
 */
void Wave::resetWave()
{
    enemyMultiplicator=1;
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

/**
 * @brief Generates a random number between min and max (inclusive).
 * @param min Minimum value.
 * @param max Maximum value.
 * @return A random integer between min and max.
 */
int Wave::getRandomNumber(int min, int max) {
    random_device rd;
    default_random_engine eng(rd());
    uniform_int_distribution<int> distr(min, max);
    return distr(eng);
}

/**
 * @brief Gets the number of SCOUT enemies for the current wave.
 * @return Number of SCOUT enemies.
 */
int Wave::getNumberScout()
{
    return getRandomNumber(numberScoutMin, numberScoutMax);
}

/**
 * @brief Gets the number of SOLDIER enemies for the current wave.
 * @return Number of SOLDIER enemies.
 */
int Wave::getNumberSoldier()
{
    return getRandomNumber(numberSoldierMin, numberSoldierMax);
}

/**
 * @brief Gets the number of SAPPER enemies for the current wave.
 * @return Number of SAPPER enemies.
 */
int Wave::getNumberSapper()
{
    return getRandomNumber(numberSapperMin, numberSapperMax);
}

/**
 * @brief Gets the number of TANK enemies for the current wave.
 * @return Number of TANK enemies.
 */
int Wave::getNumberTank() {
    return getRandomNumber(numberTankMin, numberTankMax);
}

/**
 * @brief Gets the number of KAMIKAZE enemies for the current wave.
 * @return Number of KAMIKAZE enemies.
 */
int Wave::getNumberKamikaze() {
    return getRandomNumber(numberKamikazeMin, numberKamikazeMax);
}

/**
 * @brief Gets the number of JETPACK enemies for the current wave.
 * @return Number of JETPACK enemies.
 */
int Wave::getNumberJetPack() {
    return getRandomNumber(numberJetPackMin, numberJetPackMax);
}

/**
 * @brief Gets the number of DRONE enemies for the current wave.
 * @return Number of DRONE enemies.
 */
int Wave::getNumberDrone() {
    return getRandomNumber(numberDroneMin, numberDroneMax);
}

/**
 * @brief Gets the number of UFO enemies for the current wave.
 * @return Number of UFO enemies.
 */
int Wave::getNumberUFO() {
    return getRandomNumber(numberUFOMin, numberUFOMax);
}

/**
 * @brief Gets the number of KRAKEN enemies (boss type).
 * @return Number of KRAKEN enemies.
 */
int Wave::getNumberKraken() {
    return numberKraken;
}

/**
 * @brief Gets the number of ROBOT enemies.
 * @return Number of ROBOT enemies.
 */
int Wave::getNumberRobot() {
    return numberRobot;
}

/**
 * @brief Gets the number of GENERAL enemies (mini-boss).
 * @return Number of GENERAL enemies.
 */
int Wave::getNumberGeneral() {
    return numberGeneral;
}

/**
 * @brief Gets the current difficulty multiplier for the enemies.
 * @return Enemy difficulty multiplier.
 */
double Wave::getEnemyMultiplicator()
{
    return enemyMultiplicator;
}
