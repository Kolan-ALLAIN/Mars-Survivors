#include "screens/maindisplay.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //MainDisplay w;
    OptionsMenu w;
    w.show();
    //w.goToOptions();
    return a.exec();
}
