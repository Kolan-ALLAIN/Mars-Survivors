#ifndef GAMEDISPLAY_H
#define GAMEDISPLAY_H

#include <QWidget>
#include <QTimer>
#include "enemies/soldier.h" // On réutilise notre classe Soldier

QT_BEGIN_NAMESPACE
namespace Ui {
    class GameDisplay;
}
QT_END_NAMESPACE

class GameDisplay: public QWidget {
    Q_OBJECT

    public:
        GameDisplay(QWidget *parent = nullptr);
        ~GameDisplay();

    protected:
        // Cette fonction est appelée automatiquement par Qt chaque fois que le widget
        // a besoin d'être redessiné. C'est ici que nous dessinerons notre soldat.
        void paintEvent(QPaintEvent *event) override;

    private slots:
        // Ce "slot" sera appelé à chaque fois que notre QTimer expirera.
        // C'est ici que nous mettrons à jour la logique du jeu.
        void updateGame();

    private:
        Ui::GameDisplay *ui;
        Soldier *m_soldier; // Un pointeur vers notre objet Soldier
        QTimer *m_timer;    // Le minuteur qui dictera la vitesse de rafraîchissement
};


#endif // GAMEDISPLAY_H
