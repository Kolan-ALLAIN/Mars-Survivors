#include "creditsmenu.h"
#include "maindisplay.h"
#include "ui_creditsmenu.h"

CreditsMenu::CreditsMenu(MainDisplay *parent)
    : QWidget(parent)
    , ui(new Ui::CreditsMenu)
{
    ui->setupUi(this);
    ui->label->setText("<b><span style='font-size:20pt;'>Mars Survivors</b>");
    ui->label_2->setText("<span style='font-size:17pt;'>Credit");
    ui->label_3->setText("<span style='font-size:14pt;'>Idée du projet : Plault Simon + 3 autres");
    ui->label_4->setText("<span style='font-size:14pt;'>maquettes : ALLAIN Kolan + 3 autres");
    ui->label_5->setText("<span style='font-size:14pt;'>Implementation du jeu : COUDRIN Thibauld + 3 autres");
    ui->label_6->setText("<span style='font-size:14pt;'>Diagrammes : LAINE Martin+ 3 autres");
    ui->pushButton->setText("Tableau des scores");
    ui->pushButton_2->setText("Retour");

    // Connexion des signaux et slots
    connect(ui->pushButton, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->pushButton_2, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

CreditsMenu::~CreditsMenu()
{
    delete ui;
}

