#ifndef MAINDISPLAY_H
#define MAINDISPLAY_H

#include <QWidget>
#include <QStackedWidget>
#include <QObjectList>
#include "screens/homemenu.h"
#include "screens/optionsmenu.h"

class MainDisplay: public QWidget {
    Q_OBJECT

    private:
        QStackedWidget *screens;
        int previous;

    public:
        MainDisplay(QWidget *parent = nullptr);
        ~MainDisplay();
        void goToPrevious();
        void goToHome();
        void goToOptions();
        void goToLeaderboard();
};

#endif // MAINDISPLAY_H
