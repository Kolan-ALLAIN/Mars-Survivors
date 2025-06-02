#include "homemenu.h"
#include "ui_homemenu.h"

HomeMenu::HomeMenu(QWidget *parent): QWidget(parent), ui(new Ui::HomeMenu) {
    ui->setupUi(this);

    connect(ui->btnCredits, SIGNAL(clicked(bool)), parent, SLOT(goToCredits()));
}

HomeMenu::~HomeMenu() {
    delete ui;
}
