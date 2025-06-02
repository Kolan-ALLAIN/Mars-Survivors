#ifndef DEFAITESCREEN_H
#define DEFAITESCREEN_H

#include <QDialog>

namespace Ui {
class Defaitescreen;
}

class Defaitescreen : public QDialog
{
    Q_OBJECT

public:
    explicit Defaitescreen(QWidget *parent = nullptr);
    ~Defaitescreen();

private:
    Ui::Defaitescreen *ui;
};

#endif // DEFAITESCREEN_H
