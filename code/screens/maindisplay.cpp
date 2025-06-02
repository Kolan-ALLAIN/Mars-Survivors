#include "maindisplay.h"

MainDisplay::MainDisplay(QWidget *parent): QWidget(parent) {
    setWindowTitle("Mars Survivor");

    screens = new QStackedWidget(this);
    screens->addWidget(new HomeMenu(this));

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
