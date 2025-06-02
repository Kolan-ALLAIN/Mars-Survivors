#include "optionsmenu.h"

OptionsMenu::OptionsMenu(QWidget *parent)
    : QWidget{parent}
{
    ui->setupUi(this);
    QLabel *titre = new QLabel("Options du Jeu", this);
    titre->setAlignment(Qt::AlignCenter);
    QFont font;
    font.setPointSize(18);
    font.setBold(true);
    titre->setFont(font);

}




void OptionsMenu::ButtonExit()
{

}


void OptionsMenu::ButtonScores()
{

}
