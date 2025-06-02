#include "defaitescreen.h"
#include "ui_defaitescreen.h"

Defaitescreen::Defaitescreen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Defaitescreen)
{


    ui->setupUi(this);

    // Appliquer une image de fond à tout le widget
    this->setStyleSheet("background-image: url(:/images/backgroundDefaite.png);"
                        "background-position: center;"
                        "background-repeat: no-repeat;"
                        "background-attachment: fixed;");
    QString buttonStyle = R"(
    QPushButton {
        border: 2px solid orange;
        background-color: rgba(255, 255, 255, 0.75);
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }

    QPushButton:hover {
        background-color: rgba(255, 165, 0, 30);  /* orange clair */
    }

    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 80);  /* orange un peu plus vif */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }
}

Defaitescreen::~Defaitescreen()
{
    delete ui;
}
