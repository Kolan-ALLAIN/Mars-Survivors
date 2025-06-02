#ifndef VICTORYSCREEN_H
#define VICTORYSCREEN_H

#include <QWidget>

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

    public:
        VictoryScreen(QWidget *parent = nullptr);
        ~VictoryScreen();
        void setValues(int newScore, double newTime);

    // public slots:
    //     void addToLeaderboard();
};

#endif // VICTORYSCREEN_H
