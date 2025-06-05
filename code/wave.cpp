#include "wave.h"

Wave::Wave() {}



int Wave::getWaveNumber()
{
    return waveNumber;
}

void Wave::increaseWave()
{
    waveNumber++;
    numberScout*=1.75;
}

int Wave::getNumberScout()
{
    return numberScout;
}
