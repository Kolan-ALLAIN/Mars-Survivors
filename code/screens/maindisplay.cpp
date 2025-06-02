#include "maindisplay.h"

class OptionsMenu;

MainDisplay::MainDisplay(QWidget *parent): QWidget(parent) {
    setWindowTitle("Mars Survivor");

    screens = new QStackedWidget(this);
    screens->addWidget(new HomeMenu(this));
    screens->addWidget(new OptionsMenu(this));

    previous = 0;
}

MainDisplay::~MainDisplay() {
     while (screens->count() > 0) {
         QWidget *w = screens->widget(0);
         screens->removeWidget(w);
         delete w;
     }
     delete screens;
}

void MainDisplay::goToPrevious() {
    screens->setCurrentIndex(previous);
}


void MainDisplay::goToHome() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(0);
}

void MainDisplay::goToOptions() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(1);
}

void MainDisplay::goToLeaderboard ()
{

}
