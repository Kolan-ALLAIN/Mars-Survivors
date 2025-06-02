#ifndef MAINDISPLAY_H
#define MAINDISPLAY_H

#include <QWidget>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QObjectList>
#include "screens/homemenu.h"
#include "screens/creditsmenu.h"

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
};

#endif // MAINDISPLAY_H
