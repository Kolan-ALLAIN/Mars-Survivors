#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "maindisplay.h"

GameDisplay::GameDisplay(MainDisplay* parent)
    : QWidget(parent)
    , ui(new Ui::GameDisplay)
{
    ui->setupUi(this);
}

GameDisplay::~GameDisplay()
{
    delete ui;
}
