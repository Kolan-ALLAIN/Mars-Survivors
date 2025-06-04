#ifndef GAMEOVERSCREEN_H
#define GAMEOVERSCREEN_H

#include <QWidget>
#include "database/database.h"
#include <QPainter>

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

    protected:
        void paintEvent(QPaintEvent *event) override;

    public:
        GameOverScreen(QWidget *parent = nullptr);
        ~GameOverScreen();
        void setValues(int newScore, double newTime);
        void addToLeaderboard();
};

#endif // GAMEOVERSCREEN_H
