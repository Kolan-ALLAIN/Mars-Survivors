#include "creditsmenu.h"
#include "maindisplay.h"
#include "ui_creditsmenu.h"

CreditsMenu::CreditsMenu(MainDisplay *parent)
    : QWidget(parent)
    , ui(new Ui::CreditsMenu)
    , display(parent)  // Initialisation du pointeur display
{
    ui->setupUi(this);
    ui->label->setText("<b><span style='font-size:20pt;'>Mars Survivors</b>");
    ui->label_2->setText("<span style='font-size:17pt;'>Credit");
    ui->label_3->setText("<span style='font-size:14pt;'>Idée du projet : Plault Simon + 3 autres");
    ui->label_4->setText("<span style='font-size:14pt;'>maquettes : ALLAIN Kolan + 3 autres");
    ui->label_5->setText("<span style='font-size:14pt;'>Implementation du jeu : COUDRIN Thibauld + 3 autres");
    ui->label_6->setText("<span style='font-size:14pt;'>Diagrammes : LAINE Martin+ 3 autres");
    ui->pushButton->setText("Tableau des scores");
    ui->pushButton_2->setText("Quitter");

    // Connexion des signaux et slots
    connect(ui->pushButton, &QPushButton::clicked, this, &CreditsMenu::onScoreboardClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &CreditsMenu::onQuitClicked);
}

CreditsMenu::~CreditsMenu()
{
    delete ui;
}

void CreditsMenu::onScoreboardClicked()
{
    if (display) {
    }
}

void CreditsMenu::onQuitClicked()
{
    if (display) {
        display->goToPrevious();
    }
}
