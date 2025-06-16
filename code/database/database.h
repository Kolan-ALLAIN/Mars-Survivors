#ifndef DATABASE_H
#define DATABASE_H

#include "buildings/building.h"
#include "wave.h"
#include <QString>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <iostream>
#include <map>
#include <string>
#include <QString>

using namespace std;


struct BuildingInfo {
    BuildingType type;
    int level;
    int hp;
    int width;
    int height;
    int building_cost;
    int energy_consumption;
    int atk_dmg;
    double atk_delay;
    int atk_range;
    int atk_angle;
    double atk_radius;
    int atk_cost;
    int matter_prod;
    int energy_prod;
    QString path;
};

struct EnemyInfo
{
    EnemyType type;
    int hp;
    int size;
    double speed;
    int atk_dmg;
    double atk_delay;
    int atk_range;
    int atk_angle;
    double atk_radius;
    int death_dmg;
    double death_radius;
    QString path;
};


struct EffectInfo
{
    string type;
    int level;
    double default_duration;
    double modifier;
    int dmg;
    double delay;
};


class Database
{

private:
    QSqlDatabase db;
    QSqlQueryModel *modelScore;
    QSqlQueryModel *modelTime;

public:
    Database();
    ~Database();
    bool open();
    void close();
    QString lastError() const;
    QSqlQueryModel* getQueryModelScore();
    QSqlQueryModel* getQueryModelTime();
    void insertScoreandTime(QString player, int score, float time);
    void deleteScoreandTime();
    BuildingInfo getBuildingInfo(string type,int level);
    EnemyInfo getEnemyInfo(string type);
    EffectInfo getEffectInfo(string type,int level);
};

#endif // DATABASE_H

