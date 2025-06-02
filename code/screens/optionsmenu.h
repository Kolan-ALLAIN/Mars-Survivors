#ifndef OPTIONSMENU_H
#define OPTIONSMENU_H

#include "ui_optionsmenu.h"
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QSpacerItem>

class MainDisplay;

namespace Ui {
class OptionsMenu;
}

QT_BEGIN_NAMESPACE
namespace Ui {
    class OptionsMenu;
}
QT_END_NAMESPACE


class OptionsMenu : public QWidget
{
    Q_OBJECT
public:
    OptionsMenu(MainDisplay *parent = nullptr);
    ~OptionsMenu();

private:
    Ui::OptionsMenu *ui;
    MainDisplay * display;


};

#endif // OPTIONSMENU_H
