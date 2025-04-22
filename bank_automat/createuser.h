#ifndef CREATEUSER_H
#define CREATEUSER_H

#include "keyboard.h"
#include <QDialog>

namespace Ui {
class CreateUser;
}

class CreateUser : public QDialog
{
    Q_OBJECT

public:
    explicit CreateUser(QWidget *parent = nullptr);
    ~CreateUser();

private:
    Ui::CreateUser *ui;
    Keyboard * pkeyboard;
    void openKeyboard();
};

#endif // CREATEUSER_H
