#ifndef GAMEOVERSCREEN_H
#define GAMEOVERSCREEN_H

#include <QWidget>
#include "database/database.h"


QT_BEGIN_NAMESPACE
namespace Ui {
    class GameOverScreen;
}
QT_END_NAMESPACE

class GameOverScreen: public QWidget {
    Q_OBJECT

    private:
        Ui::GameOverScreen *ui;
        int score;
        double time;
        bool alreadyAdded;
        Database* d;

    signals:
        void dataAdded();

    public:
        GameOverScreen(QWidget *parent = nullptr);
        ~GameOverScreen();
        void setValues(int newScore, double newTime);
        void addToLeaderboard();
};

#endif // GAMEOVERSCREEN_H
