#include "Database.h"
#include <QCoreApplication>
#include <QSqlQuery>
#include <QSqlError>
#include <QFile>
#include <QDebug>

Database::Database() {
    // Créer une connexion unique avec un nom spécifique
    static int connectionCounter = 0;
    QString connectionName = QString("DatabaseConnection_%1").arg(connectionCounter++);

    db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    modelScore = nullptr;
    modelTime = nullptr;
    QString path = QCoreApplication::applicationDirPath() + "/../../../database/database_of_all.db";
    db.setDatabaseName(path);

    // Debug : vérifier les drivers disponibles
    qDebug() << "Drivers disponibles:" << QSqlDatabase::drivers();
}

Database::~Database() {
    if (db.isOpen()) {
        db.close();
    }
    delete modelScore;
    delete modelTime;

    // Supprimer la connexion de la liste des connexions
    QString connectionName = db.connectionName();
    QSqlDatabase::removeDatabase(connectionName);
}

bool Database::open() {
    // Vérifier si SQLite est disponible
    if (!QSqlDatabase::drivers().contains("QSQLITE")) {
        qDebug() << "Driver QSQLITE non disponible !";
        qDebug() << "Drivers disponibles:" << QSqlDatabase::drivers();
        return false;
    }

    if (!QFile::exists(db.databaseName())) {
        qDebug() << "Le fichier n'existe pas :" << db.databaseName();
        return false;
    }

    if (!db.open()) {
        qDebug() << "Échec de connexion :" << db.lastError().text();
        qDebug() << "Type d'erreur :" << db.lastError().type();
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

void Database::selecttest() {
    if (!open()) {
        qDebug() << "Impossible d'ouvrir la base de données.";
        return;
    }

    QSqlQuery query(db);
    query.prepare("SELECT Player, Score FROM LeaderBoardScore ORDER BY Score DESC");

    if (!query.exec()) {
        qDebug() << "Erreur SELECT :" << query.lastError().text();
        close();
        return;
    }

    qDebug() << "Classement des Scores :";

    while (query.next()) {
        QString Player = query.value("Player").toString();
        int Score = query.value("Score").toInt();
        qDebug() << " - " << Player << ":" << Score;
    }

    close();
}

QString Database::lastError() const {
    return db.lastError().text();
}

QSqlQueryModel* Database::getQueryModelScore() {
    if (!open()) {
        qDebug() << "Impossible d'ouvrir la base pour le modèle Score";
        return nullptr;
    }

    if (modelScore) delete modelScore;
    modelScore = new QSqlQueryModel();
    modelScore->setQuery("SELECT Player, Score FROM LeaderBoardScore ORDER BY Score DESC", db);

    if (modelScore->lastError().isValid()) {
        qDebug() << "Erreur modèle Score :" << modelScore->lastError().text();
    }

    return modelScore;
}

QSqlQueryModel* Database::getQueryModelTime() {
    if (!open()) {
        qDebug() << "Impossible d'ouvrir la base pour le modèle Time";
        return nullptr;
    }

    if (modelTime) delete modelTime;
    modelTime = new QSqlQueryModel();
    modelTime->setQuery("SELECT Player, Time FROM LeaderBoardTime ORDER BY Time ASC", db);

    if (modelTime->lastError().isValid()) {
        qDebug() << "Erreur modèle Time :" << modelTime->lastError().text();
    }

    return modelTime;
}

void Database::insertScoreandTime(QString player, int score, float time) {
    if (!open()) {
        qDebug() << "La base de données ne peut pas être ouverte pour l'insertion.";
        return;
    }

    QSqlQuery query(db);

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

    close();
}


void Database::deleteScoreandTime()
{
    QSqlQuery query(db);
    query.prepare("delete from leaderboardScore");
    if (!query.exec()) {
        qDebug() << "Erreur de suppréssion dans LeaderBoardScore:" << query.lastError().text();
    } else {
        qDebug() << "Score Supprimé";
    }
    query.prepare("delete from leaderboardTime");
    if (!query.exec()) {
        qDebug() << "Erreur de suppréssion dans LeaderBoardTime:" << query.lastError().text();
    } else {
        qDebug() << "Temps Supprimé";
    }
    insertScoreandTime("Expert",2000,50.0);
    insertScoreandTime("Intermédiaire",1000,150.0);
    insertScoreandTime("Novice",500,500.0);
}
