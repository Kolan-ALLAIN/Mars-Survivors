#include "Database.h"
#include <QCoreApplication>
#include <QSqlQuery>
#include <QSqlError>
#include <QFile>
#include <QDebug>


Database::Database() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    modelScore = nullptr;
    modelTime = nullptr;
    QString path = QCoreApplication::applicationDirPath() + "/../../../database/database_of_all.db";
    db.setDatabaseName(path);
}


Database::~Database() {
    if (db.isOpen()) {

        db.close();
    }
    delete modelScore;
    delete modelTime;
}

bool Database::open() {
    if (!QFile::exists(db.databaseName())) {
        qDebug() << "Le fichier n'existe pas :" << db.databaseName();
        return false;
    }

    if (!db.open()) {
        qDebug() << "Échec de connexion :" << db.lastError().text();
        return false;
    }

    qDebug() << "Connexion réussie à :" << db.databaseName();
    return true;
}

void Database::close() {
    if (db.isOpen()) {
        db.close();
        qDebug() << "🔒 Base fermée.";
    }
}

void Database::selecttest()
{
    if (!db.isOpen()) {
        qDebug() << "La base n'est pas ouverte.";
        return;
    }

    QSqlQuery query("SELECT Player, Score FROM LeaderBoardScore ORDER BY Score DESC");

    if (!query.exec()) {
        qDebug() << "Erreur SELECT :" << query.lastError().text();
        return;
    }

    qDebug() << "Classement des Scores :";

    while (query.next()) {
        QString Player = query.value("Player").toString();
        int Score = query.value("Score").toInt();
        qDebug() << " - " << Player << ":" << Score;
    }
}

QString Database::lastError() const {
    return db.lastError().text();
}



QSqlQueryModel* Database::getQueryModelScore()
{
    if (modelScore) delete modelScore;
    modelScore = new QSqlQueryModel();

    modelScore->setQuery("SELECT Player, Score FROM LeaderBoardScore ORDER BY Score DESC");

    if (modelScore->lastError().isValid()) {
        qDebug() << "Erreur modèle :" << modelScore->lastError().text();
    }

    return modelScore;
}


QSqlQueryModel* Database::getQueryModelTime()
{
    if (modelTime) delete modelTime;
    modelTime = new QSqlQueryModel();

    modelTime->setQuery("SELECT Player, Time FROM LeaderBoardTime ORDER BY Time ASC");

    if (modelTime->lastError().isValid()) {
        qDebug() << "Erreur modèle :" << modelTime->lastError().text();
    }

    return modelTime;
}




void Database::insertScoreandTime(QString player, int score, float time)
{
    db.open();
    if (!db.isOpen()) {
        qDebug() << "La base de données n'est pas ouverte.";
        return;
    }

    QSqlQuery query;

    // Insertion dans LeaderBoardScore
    query.prepare("INSERT INTO LeaderBoardScore (Player, Score) VALUES (:player, :score)");
    query.bindValue(":player", player);
    query.bindValue(":score", score);
    if (!query.exec()) {
        qDebug() << "Erreur d'insertion dans LeaderBoardScore:" << query.lastError().text();
    } else {
        qDebug() << "Score inséré pour:" << player;
    }

    // Insertion dans LeaderBoardTime
    query.prepare("INSERT INTO LeaderBoardTime (Player, Time) VALUES (:player, :time)");
    query.bindValue(":player", player);
    query.bindValue(":time", time);
    if (!query.exec()) {
        qDebug() << "Erreur d'insertion dans LeaderBoardTime:" << query.lastError().text();
    } else {
        qDebug() << "Temps inséré pour:" << player;
    }

    db.close();
}
