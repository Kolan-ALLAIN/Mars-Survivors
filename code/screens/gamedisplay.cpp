#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "maindisplay.h"
#include "enemies/soldier.h"
#include "enemies/enemies.h"
#include <QPainter>
#include <iostream>

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);

    connect(ui->pushButton, SIGNAL(clicked(bool)), parent, SLOT(goToVictory()));
    connect(ui->pushButton_2, SIGNAL(clicked(bool)), parent, SLOT(goToGameOver()));

    // On crée une instance de notre soldat
    m_soldier = new Soldier(400, 300); // Position initiale au centre

    // On crée et configure le minuteur
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &GameDisplay::updateGame);
    m_timer->start(16); // Vise environ 60 FPS (1000ms / 16ms ≈ 62.5 FPS)
}

GameDisplay::~GameDisplay() {
    delete m_soldier;
    delete ui;
}

// La fonction de dessin
void GameDisplay::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event); // Pour éviter un avertissement de variable non utilisée

    // QPainter est l'outil de dessin de Qt
    QPainter painter(this);

    // Fond noir
    painter.fillRect(rect(), Qt::black);

    // On dessine le soldat
    painter.setBrush(Qt::green); // On choisit la couleur de remplissage
    // On dessine un rectangle à la position de notre soldat
    painter.drawRect((int)m_soldier->getX(), (int)m_soldier->getY(), 32, 32);
}

// La fonction de mise à jour de la logique
void GameDisplay::updateGame() {
    // On met à jour la logique du soldat.
    // Le delta time est fixe ici (0.016s), ce qui est une simplification.
    m_soldier->update(0.016);

    // On demande à Qt de redessiner le widget.
    // Cela provoquera un appel à paintEvent().
    update();
}
