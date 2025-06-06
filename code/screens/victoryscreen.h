#ifndef VICTORYSCREEN_H
#define VICTORYSCREEN_H

#include "database/database.h"
#include <QWidget>
#include <QPainter>

QT_BEGIN_NAMESPACE
namespace Ui {
    class VictoryScreen;
}
QT_END_NAMESPACE

class VictoryScreen: public QWidget {
    Q_OBJECT

    private:
        Ui::VictoryScreen *ui;
        int score;
        double time;
        bool alreadyAdded;
        Database* d;

    protected:
        void paintEvent(QPaintEvent *event) override;

    public:
        VictoryScreen(QWidget *parent = nullptr);
        ~VictoryScreen();
        void setValues(int newScore, double newTime);
        void addToLeaderboard();
    // public slots:
    //     void addToLeaderboard();
};

#endif // VICTORYSCREEN_H
