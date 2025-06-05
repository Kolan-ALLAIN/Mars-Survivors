#ifndef WAVE_H
#define WAVE_H



class Wave
{

private:
    int waveNumber = 0;
    int numberScout = 3;
public:
    Wave();
    int getWaveNumber();
    int getNumberScout();
    void increaseWave();
    void resetWave();
};

#endif // WAVE_H
