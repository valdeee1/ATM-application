#ifndef CREATEUSER_H
#define CREATEUSER_H

#include "keyboard.h"
#include <QDialog>
#include "keyboard.h"
#include <QFocusEvent>

namespace Ui {
class CreateUser;
}

class CreateUser : public QDialog
{
    Q_OBJECT

public:
    explicit CreateUser(QWidget *parent = nullptr);
    ~CreateUser();

private slots:
    void openKeyboard();
    void okButtonClickHandler();

private:
    Ui::CreateUser *ui;
    Keyboard *pKeyboard;

};

#endif // CREATEUSER_H
