#include "victoryscreen.h"
#include "ui_victoryscreen.h"

VictoryScreen::VictoryScreen(QWidget *parent): QWidget(parent), ui(new Ui::VictoryScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;
    alreadyAdded = false;

    // connect(ui->btnAddLeaderboard, SIGNAL(clicked(bool)), this, SLOT(addToLeaderboard()));
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
}

VictoryScreen::~VictoryScreen() {
    delete ui;
}

void VictoryScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(score);
    time = newTime;
    ui->lcdTime->display(time);
    alreadyAdded = false;
}
