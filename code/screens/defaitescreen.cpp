#include "defaitescreen.h"
#include "ui_defaitescreen.h"

Defaitescreen::Defaitescreen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Defaitescreen)
{
    ui->setupUi(this);
}

Defaitescreen::~Defaitescreen()
{
    delete ui;
}
