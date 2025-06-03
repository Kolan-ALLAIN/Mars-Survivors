#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQueryModel>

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
    void selecttest();
    QString lastError() const;
    QSqlQueryModel* getQueryModelScore();
    QSqlQueryModel* getQueryModelTime();
};

#endif // DATABASE_H
