#include "maindisplay.h"

class OptionsMenu;

MainDisplay::MainDisplay(QWidget *parent): QWidget(parent) {
    setWindowTitle("Mars Survivor");
    previous = 0;

    screens = new QStackedWidget(this);
    screens->addWidget(new HomeMenu(this));
    screens->addWidget(new CreditsMenu(this));
    screens->addWidget(new OptionsMenu(this));
    screens->addWidget(new Leaderboard(this));
    screens->setCurrentIndex(0);

    layout = new QVBoxLayout(this);
    layout->addWidget(screens);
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

void MainDisplay::goToCredits() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(1);
}

void MainDisplay::goToOptions() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(2);
}

void MainDisplay::goToLeaderboard () {
    previous = screens->currentIndex();
    screens->setCurrentIndex(3);
}
