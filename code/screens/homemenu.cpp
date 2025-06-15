#include "homemenu.h"
#include "ui_homemenu.h"

HomeMenu::HomeMenu(QWidget *parent): QWidget(parent), ui(new Ui::HomeMenu) {
    ui->setupUi(this);

    QString buttonStyle = R"(
    QPushButton {
        border: 2px solid orange;
        background-color: rgb(255, 165, 0); /* orange normal */
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }

    QPushButton:hover {
        background-color: white; /* fond blanc au survol */
        color: rgb(255, 165, 0);  /* texte orange au survol */
        border: 2px solid rgb(255, 165, 0); /* garde la bordure orange */
    }

    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 0.6); /* orange plus clair pressé */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    // Rendre tous les enfants transparents (labels, boutons, etc.)
    QList<QLabel*> labels = this->findChildren<QLabel*>();
    for (QLabel* label : labels) {
        label->setAttribute(Qt::WA_TranslucentBackground);
        label->setStyleSheet("background: transparent;");
    }

    connect(ui->btnPlay, SIGNAL(clicked(bool)), parent, SLOT(goToGame()));
    connect(ui->btnCredits, SIGNAL(clicked(bool)), parent, SLOT(goToCredits()));
    connect(ui->btnOptions, SIGNAL(clicked(bool)), parent, SLOT(goToOptions()));
    connect(ui->btnLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(close()));
}

HomeMenu::~HomeMenu() {
    delete ui;
}

/**
 * @brief HomeMenu::paintEvent
 *
 * Méthode héritée de Qt Widgets.
 * Affiche l'arrière-plan.
 *
 * @param event
 */
void HomeMenu::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/PlaneteMars.png");

    if (!background.isNull()) {
        QPixmap scaled = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaled);
    }

    QWidget::paintEvent(event);
}
