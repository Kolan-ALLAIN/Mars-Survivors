#include "gamedisplay.h"
#include "ui_gamedisplay.h"

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);

    game = new Game();

    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));
    connect(ui->pushButton_2, SIGNAL(clicked(bool)), parent, SLOT(goToGameOver()));
}

GameDisplay::~GameDisplay() {
    delete ui;
    delete game;
}

Game *GameDisplay::getGame() {
    return game;
}

int GameDisplay::getScore() {
    return 69;
}

void GameDisplay::draw() {

}
