#ifndef VICTORYSCEEN_H
#define VICTORYSCEEN_H

#include <QDialog>

namespace Ui {
class VictorySceen;
}

class VictorySceen : public QDialog
{
    Q_OBJECT

public:
    explicit VictorySceen(QWidget *parent = nullptr);
    ~VictorySceen();

private:
    Ui::VictorySceen *ui;
};

#endif // VICTORYSCEEN_H
