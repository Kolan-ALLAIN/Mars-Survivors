#include "maindisplay.h"

class OptionsMenu;

MainDisplay::MainDisplay(QWidget *parent): QWidget(parent) {
    setWindowTitle("Mars Survivor");
    setMaximumSize(1080, 720);
    previous = 0;

    screens = new QStackedWidget(this);
    screens->addWidget(new HomeMenu(this));
    screens->addWidget(new CreditsMenu(this));
    screens->addWidget(new OptionsMenu(this));
    screens->addWidget(new Leaderboard(this));
    screens->addWidget(new GameDisplay(this));
    screens->addWidget(new VictoryScreen(this));
    screens->addWidget(new GameOverScreen(this));
    screens->setCurrentIndex(0);

    layout = new QVBoxLayout(this);
    layout->addWidget(screens);
}

MainDisplay::~MainDisplay() {
    while (screens->count() > 0) {
        QWidget *w = screens->widget(0);
        screens->removeWidget(w);
        delete w;
    }
    delete screens;
}

/**
 * @brief MainDisplay::goToPrevious
 *
 * Ramène à l'écran précédent.
 * Seul un écran est enregistré dans l'historique. Exécuter cette méthode plusieurs fois d'affilée n'a aucun effet.
 */
void MainDisplay::goToPrevious() {
    screens->setCurrentIndex(previous);
}

/**
 * @brief MainDisplay::goToHome
 *
 * Affiche l'écran d'accueil.
 */
void MainDisplay::goToHome() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(0);
}

/**
 * @brief MainDisplay::goToCredits
 *
 * Affiche les crédits.
 */
void MainDisplay::goToCredits() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(1);
}

/**
 * @brief MainDisplay::goToOptions
 *
 * Affiche l'écran des options et contrôles.
 */
void MainDisplay::goToOptions() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(2);
}

/**
 * @brief MainDisplay::goToLeaderboard
 *
 * Affiche l'écran des classements.
 */
void MainDisplay::goToLeaderboard () {
    previous = screens->currentIndex();
    screens->setCurrentIndex(3);
}

/**
 * @brief MainDisplay::goToGame
 *
 * Affiche et lance le jeu.
 */
void MainDisplay::goToGame() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(4);
    GameDisplay *gd = dynamic_cast<GameDisplay *>(screens->widget(4));
    gd->getGame()->startGame();
    gd->startDrawing();
}

/**
 * @brief MainDisplay::goToVictory
 *
 * Sélectionne le score et le temps du joueur et affiche l'écran de victoire.
 */
void MainDisplay::goToVictory() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(5);
    GameDisplay *gd = dynamic_cast<GameDisplay *>(screens->widget(4));
    gd->getGame()->endTimers();
    gd->stopDrawing();
    VictoryScreen *vs = dynamic_cast<VictoryScreen *>(screens->widget(5));
    vs->setValues(gd->getGame()->getGameScore(), gd->getGame()->getGameTime());
}

/**
 * @brief MainDisplay::goToGameOver
 *
 * Sélectionne le score et le temps du joueur et affiche l'écran de défaite.
 */
void MainDisplay::goToGameOver() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(6);
    GameDisplay *gd = dynamic_cast<GameDisplay *>(screens->widget(4));
    gd->getGame()->endTimers();
    gd->stopDrawing();
    GameOverScreen *gos = dynamic_cast<GameOverScreen *>(screens->widget(6));
    gos->setValues(gd->getGame()->getGameScore(), gd->getGame()->getGameTime());
}
