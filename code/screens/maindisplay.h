#ifndef MAINDISPLAY_H
#define MAINDISPLAY_H

#include <QWidget>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QObjectList>
#include "screens/homemenu.h"
#include "screens/creditsmenu.h"
#include "screens/optionsmenu.h"
#include "screens/leaderboard.h"
#include "screens/gamedisplay.h"
#include "screens/victoryscreen.h"
#include "screens/gameoverscreen.h"

Game *game;

class MainDisplay: public QWidget {
    Q_OBJECT

    private:
        QVBoxLayout *layout;
        QStackedWidget *screens;
        int previous;

    public:
        MainDisplay(QWidget *parent = nullptr);
        ~MainDisplay();

    public slots:
        void goToPrevious();
        void goToHome();
        void goToCredits();
        void goToOptions();
        void goToLeaderboard();
        void goToGame();
        void goToVictory();
        void goToGameOver();
};

#endif // MAINDISPLAY_H
