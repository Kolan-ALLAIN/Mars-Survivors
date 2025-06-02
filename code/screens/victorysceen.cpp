#include "victorysceen.h"
#include "ui_victorysceen.h"

VictorySceen::VictorySceen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::VictorySceen)
{
    ui->setupUi(this);
}

VictorySceen::~VictorySceen()
{
    delete ui;
}
