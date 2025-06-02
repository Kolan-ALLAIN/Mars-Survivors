#include "screens/maindisplay.h"
#include "screens/victorysceen.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    VictorySceen V;
    V.show();
    // MainDisplay w;
    // w.show();
    return a.exec();
}
