#ifndef MAINDISPLAY_H
#define MAINDISPLAY_H

#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QObjectList>

#include "homemenu.h"
#include "creditsmenu.h"
#include "optionsmenu.h"
#include "leaderboard.h"
#include "gamedisplay.h"
#include "victoryscreen.h"
#include "gameoverscreen.h"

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
