#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "maindisplay.h"

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);

    connect(ui->pushButton, SIGNAL(clicked(bool)), parent, SLOT(goToVictory()));
    connect(ui->pushButton_2, SIGNAL(clicked(bool)), parent, SLOT(goToGameOver()));
}

GameDisplay::~GameDisplay() {
    delete ui;
}

int GameDisplay::getScore() {
    return 69;
}

double GameDisplay::getTime() {
    return 420.0;
}
