#ifndef WITHDRAW_H
#define WITHDRAW_H

#include <QDialog>
#include "numpad.h"

namespace Ui {
class withdraw;
}

class withdraw : public QDialog
{
    Q_OBJECT

public:
    explicit withdraw(QWidget *parent = nullptr);
    ~withdraw();

private:
    Ui::withdraw *ui;
    Numpad * pNumpad;
};

#endif // WITHDRAW_H
