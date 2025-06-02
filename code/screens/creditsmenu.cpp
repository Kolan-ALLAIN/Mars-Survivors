#include "creditsmenu.h"
#include "maindisplay.h"
#include "ui_creditsmenu.h"

CreditsMenu::CreditsMenu(QWidget *parent): QWidget(parent), ui(new Ui::CreditsMenu) {
    ui->setupUi(this);

    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

CreditsMenu::~CreditsMenu() {
    delete ui;
}

