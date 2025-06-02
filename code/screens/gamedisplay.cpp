#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "maindisplay.h"

GameDisplay::GameDisplay(MainDisplay* parent)
    : QWidget(parent)
    , ui(new Ui::GameDisplay)
{
    ui->setupUi(this);
    // Connexion des boutons et etc
    connect(ui->pushButton, SIGNAL(clicked), parent, SLOT(goToVictory()));
    connect(ui->pushButton_2, SIGNAL(clicked), parent, SLOT(goToGameOver()));
}

GameDisplay::~GameDisplay()
{
    delete ui;
}

