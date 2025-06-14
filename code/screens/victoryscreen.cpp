#include "victoryscreen.h"
#include "ui_victoryscreen.h"

VictoryScreen::VictoryScreen(QWidget *parent): QWidget(parent), ui(new Ui::VictoryScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;
    alreadyAdded = false;

    //basse de donnée
    d = new Database();

    QPalette lcdPalette;
    lcdPalette.setColor(QPalette::Window, Qt::black);         // Fond noir
    lcdPalette.setColor(QPalette::WindowText, Qt::white);     // Chiffres verts

    for (QLCDNumber* lcd : {ui->lcdScore, ui->lcdTime}) {
        lcd->setAutoFillBackground(true);                     // Appliquer la palette
        lcd->setPalette(lcdPalette);
        lcd->setSegmentStyle(QLCDNumber::Flat);               // Style plat (lisible, moderne)
        lcd->setFrameStyle(QFrame::Box | QFrame::Plain);      // Cadre noir
        lcd->setLineWidth(2);                                 // Épaisseur du cadre
    }

    // Style des boutons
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

    QList<QLabel*> labels = this->findChildren<QLabel*>();
    for (QLabel* label : labels) {
        label->setStyleSheet("background-color: rgba(255, 255, 255, 0);"); // fond transparent
    }

    // connect(ui->btnAddLeaderboard, SIGNAL(clicked(bool)), this, SLOT(addToLeaderboard()));
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
    connect(ui->btnAddLeaderboard, &QPushButton::clicked, this, &VictoryScreen::addToLeaderboard);
}

VictoryScreen::~VictoryScreen() {
    delete ui;
}

/**
 * @brief VictoryScreen::setValues
 *
 * Fixe le score et le temps du joueur une fois que la partie terminée.
 * Ces valeurs seront affichées sur l'écran.
 *
 * @param newScore Le score réalisé par le joueur
 * @param newTime Le temps que le joueur a pris pour terminer le jeu
 */
void VictoryScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(score);
    time = newTime;
    ui->lcdTime->display(time);
    alreadyAdded = false;
}

/**
 * @brief GameOverScreen::paintEvent
 *
 * Méthode héritée de Qt Widgets.
 * Affiche l'arrière-plan.
 *
 * @param event
 */
void VictoryScreen::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/backgroundVictoire.png");

    // Dessiner l'image à la taille du widget (scalée proprement)
    if (!background.isNull()) {
        QPixmap scaled = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaled);
    }

    QWidget::paintEvent(event);
}

/**
 * @brief VictoryScreen::addToLeaderboard
 *
 * Ajoute le score et le temps du joueur dans leurs classements respectifs.
 */
void VictoryScreen::addToLeaderboard() {
    if (!alreadyAdded && !ui->inputName->text().isEmpty()) {
        d->insertScoreandTime(ui->inputName->text(), score, time);
        alreadyAdded = true;

        // Feedback visuel pour cette partie seulement
        ui->btnAddLeaderboard->setEnabled(false);
        ui->btnAddLeaderboard->setText("Ajouté !");

        qDebug() << "Score ajouté pour:" << ui->inputName->text();
    }
    else if (ui->inputName->text().isEmpty()) {
        qDebug() << "Nom vide, impossible d'ajouter au classement";
        // Optionnel : afficher un message à l'utilisateur
    }
    else {
        qDebug() << "Déjà ajouté pour cette partie";
    }
}
