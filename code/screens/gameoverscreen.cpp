#include "gameoverscreen.h"
#include "ui_gameoverscreen.h"

GameOverScreen::GameOverScreen(QWidget *parent): QWidget(parent), ui(new Ui::GameOverScreen) {
    ui->setupUi(this);
    int score = 0;
    double time = 0.0;
    alreadyAdded = false;

    // connect(ui->btnAddLeaderboard, SIGNAL(clicked(bool)), this, SLOT(addToLeaderboard()));
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
    connect(ui->btnAddLeaderboard, &QPushButton::clicked, this, &GameOverScreen::addToLeaderboard);
}

GameOverScreen::~GameOverScreen() {
    delete ui;
}

void GameOverScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(newScore);
    time = newTime;
    ui->lcdTime->display(newTime);
    alreadyAdded = false;
}

void GameOverScreen::addToLeaderboard()
{
    d = new Database();
    d->insertScoreandTime(ui->inputName->text(),score,time);
}
