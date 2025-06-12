#include "database.h"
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
    delete modelScore;
    delete modelTime;
    if (db.isOpen()) {
        db.close();
    }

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
    if (!open())
    {
        qDebug() << "La base de données ne peut pas être ouverte pour l'insertion.";
        return;
    }

    QSqlQuery query(db);

    // Insertion dans LeaderBoardScore
    query.prepare("INSERT INTO LeaderBoardScore (Player, Score) VALUES (:player, :score)");
    query.bindValue(":player", player);
    query.bindValue(":score", score);
    if (!query.exec())
    {
        qDebug() << "Erreur d'insertion dans LeaderBoardScore:" << query.lastError().text();
    }
    else
    {
        qDebug() << "Score inséré pour:" << player;
    }

    // Insertion dans LeaderBoardTime
    query.prepare("INSERT INTO LeaderBoardTime (Player, Time) VALUES (:player, :time)");
    query.bindValue(":player", player);
    query.bindValue(":time", time);
    if (!query.exec())
    {
        qDebug() << "Erreur d'insertion dans LeaderBoardTime:" << query.lastError().text();
    }
    else
    {
        qDebug() << "Temps inséré pour:" << player;
    }

    close();
}


void Database::deleteScoreandTime()
{
    QSqlQuery query(db);
    query.prepare("delete from leaderboardScore");
    if (!query.exec())
    {
        qDebug() << "Erreur de suppréssion dans LeaderBoardScore:" << query.lastError().text();
    }
    else
    {
        qDebug() << "Score Supprimé";
    }
    query.prepare("delete from leaderboardTime");
    if (!query.exec())
    {
        qDebug() << "Erreur de suppréssion dans LeaderBoardTime:" << query.lastError().text();
    }
    else
    {
        qDebug() << "Temps Supprimé";
    }
    close();
    insertScoreandTime("Expert",2000,50.0);
    insertScoreandTime("Intermédiaire",1000,150.0);
    insertScoreandTime("Novice",500,500.0);
}




BuildingInfo Database::getBuildingInfo(string type, int level)
{
    BuildingInfo info;

    if (!open())
    {
        qDebug() << "Impossible d'ouvrir la base.";
        return info;
    }

    QSqlQuery query(db);

    query.prepare("SELECT * FROM \"Building\" WHERE type = :type AND level = :level");
    query.bindValue(":type", QString::fromStdString(type));
    query.bindValue(":level", level);

    if (!query.exec())
    {
        qDebug() << "Erreur SQL : " << query.lastError().text();
        close();
        return info;
    }

    if (query.next())
    {
        // Remplir la structure avec les données SQL

        //change le type de string à BuildingType
        QString tmptype = query.value("type").toString();

        if(tmptype=="cannon")
        {
            info.type = CANNON;
        }
        else if(tmptype =="rocket")
        {
            info.type = ROCKET;
        }
        else if(tmptype =="minigun")
        {
            info.type = MINIGUN;
        }
        else if(tmptype =="solar_panel")
        {
            info.type = SOLAR;
        }
        else if(tmptype =="extractor")
        {
            info.type = EXTRACTOR;
        }
        else if(tmptype =="wall")
        {
            info.type = WALL;
        }
        else if(tmptype =="spade_floor")
        {
            info.type = SPADEFLOOR;
        }
        else if(tmptype =="tesla")
        {
            info.type = TESLA;
        }
        else if(tmptype =="shockwave_launcher")
        {
            info.type = SHOCKWAVEGRENADELAUNCHER;
        }
        else if(tmptype =="rocket_launcher")
        {
            info.type = ROCKETLAUNCHER;
        }
        else if(tmptype =="flamethrower")
        {
            info.type = FLAMETHROWER;
        }
        else if(tmptype =="gigalaser")
        {
            info.type = GIGALASER;
        }

        info.level = query.value("level").toInt();
        info.hp = query.value("hp").toInt();
        info.width = query.value("width").toInt();
        info.height = query.value("height").toInt();
        info.building_cost = query.value("building_cost").toInt();
        info.energy_consumption = query.value("energy_consumption").toInt();
        info.atk_dmg = query.value("atk_dmg").toInt();
        info.atk_delay = query.value("atk_delay").toDouble();
        info.atk_range = query.value("atk_range").toInt();
        info.atk_angle = query.value("atk_angle").toInt();
        info.atk_radius = query.value("atk_radius").toDouble();
        info.atk_cost = query.value("atk_cost").toInt();
        info.matter_prod = query.value("matter_prod").toInt();
        info.energy_prod = query.value("energy_prod").toInt();
        info.path = query.value("path").toString();
    }
    else
    {
        qDebug() << "Aucun bâtiment trouvé pour type =" << QString::fromStdString(type) << " et level =" << level;
    }

    close();
    return info;
}


EnemyInfo Database::getEnemyInfo(string type)
{
    EnemyInfo info;

    if (!open())
    {
        qDebug() << "Impossible d'ouvrir la base.";
        return info;
    }

    QSqlQuery query(db);

    query.prepare("SELECT * FROM \"Enemy\" WHERE type = :type");
    query.bindValue(":type", QString::fromStdString(type));

    if (!query.exec())
    {
        qDebug() << "Erreur SQL : " << query.lastError().text();
        close();
        return info;
    }

    if (query.next())
    {
        // Remplir la structure avec les données SQL

        //change le type de string à BuildingType
        QString tmptype = query.value("type").toString();

        if(tmptype=="scout")
        {
            info.type = SCOUT;
        }
        else if(tmptype =="soldier")
        {
            info.type = SOLDIER;
        }
        else if(tmptype =="kamikaze")
        {
            info.type = KAMIKAZE;
        }
        else if(tmptype =="sapper")
        {
            info.type = SAPPER;
        }
        else if(tmptype =="tank")
        {
            info.type = TANK;
        }
        else if(tmptype =="ufo")
        {
            info.type = UFO;
        }
        else if(tmptype =="jetpack")
        {
            info.type = JETPACK;
        }
        else if(tmptype =="drone")
        {
            info.type = DRONE;
        }
        else if(tmptype =="martian_general")
        {
            info.type = GENERAL;
        }
        else if(tmptype =="kraken")
        {
            info.type = KRAKEN;
        }
        else if(tmptype =="giant_robot")
        {
            info.type = ROBOT;
        }


        info.hp = query.value("hp").toInt();
        info.size = query.value("size").toInt();
        info.speed = query.value("speed").toDouble();

        info.atk_dmg = query.value("atk_dmg").toInt();
        info.atk_delay = query.value("atk_delay").toDouble();
        info.atk_range = query.value("atk_range").toInt();
        info.atk_angle = query.value("atk_angle").toInt();
        info.atk_radius = query.value("atk_radius").toDouble();
        info.path = query.value("path").toString();
    }
    else
    {
        qDebug() << "Aucun Ennemie trouvé pour type =" << QString::fromStdString(type);
    }

    close();
    return info;
}

