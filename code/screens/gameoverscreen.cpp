#include "gameoverscreen.h"
#include "ui_gameoverscreen.h"

GameOverScreen::GameOverScreen(QWidget *parent): QWidget(parent), ui(new Ui::GameOverScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;
    alreadyAdded = false;

    // connect(ui->btnAddLeaderboard, SIGNAL(clicked(bool)), this, SLOT(addToLeaderboard()));
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
}

GameOverScreen::~GameOverScreen() {
    delete ui;
}

void GameOverScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(score);
    time = newTime;
    ui->lcdTime->display(time);
    alreadyAdded = false;
}
