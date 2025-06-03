#include "gameoverscreen.h"
#include "ui_gameoverscreen.h"

GameOverScreen::GameOverScreen(QWidget *parent): QWidget(parent), ui(new Ui::GameOverScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;
    alreadyAdded = false;
    d = new Database();  // Créer une seule fois

    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
    connect(ui->btnAddLeaderboard, &QPushButton::clicked, this, &GameOverScreen::addToLeaderboard);
}

GameOverScreen::~GameOverScreen() {
    delete ui;
    delete d;  // Nettoyer la base de données
}

void GameOverScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(newScore);
    time = newTime;
    ui->lcdTime->display(newTime);
    alreadyAdded = false;

    // Réactiver le bouton et remettre le texte original
    ui->btnAddLeaderboard->setEnabled(true);
    ui->btnAddLeaderboard->setText("Ajouter au classement");

    // Vider le champ de nom pour la nouvelle partie
    ui->inputName->clear();
}

void GameOverScreen::addToLeaderboard() {
    if (!alreadyAdded && !ui->inputName->text().isEmpty()) {
        d->insertScoreandTime(ui->inputName->text(), score, time);
        alreadyAdded = true;

        // Feedback visuel pour cette partie seulement
        ui->btnAddLeaderboard->setEnabled(false);
        ui->btnAddLeaderboard->setText("Ajouté !");

        qDebug() << "Score ajouté pour:" << ui->inputName->text();
    } else if (ui->inputName->text().isEmpty()) {
        qDebug() << "Nom vide, impossible d'ajouter au classement";
        // Optionnel : afficher un message à l'utilisateur
    } else {
        qDebug() << "Déjà ajouté pour cette partie";
    }
}
