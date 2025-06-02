#include "screens/maindisplay.h"
#include "screens/victorysceen.h"
#include "screens/defaitescreen.h"
#include "screens/leaderboard.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    Leaderboard L;
    L.show();

    // Defaitescreen D;
    // D.show();

    // VictorySceen V;
    // V.show();

    // MainDisplay w;
    // w.show();
    return a.exec();
}
