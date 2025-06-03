#ifndef GAMEOVERSCREEN_H
#define GAMEOVERSCREEN_H

#include <QWidget>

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

    public:
        GameOverScreen(QWidget *parent = nullptr);
        ~GameOverScreen();
        void setValues(int newScore, double newTime);

    // public slots:
    //    void addToLeaderboard();
};

#endif // GAMEOVERSCREEN_H
