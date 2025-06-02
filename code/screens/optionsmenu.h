#ifndef OPTIONSMENU_H
#define OPTIONSMENU_H

#include "ui_optionmenu.h"

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QSpacerItem>

class OptionsMenu : public QWidget
{
    Q_OBJECT
public:
    explicit OptionsMenu(QWidget *parent = nullptr);

private:
    Ui::optionmenu  *ui;

private slots:
    void ButtonExit();
    void ButtonScores();
};

#endif // OPTIONSMENU_H
