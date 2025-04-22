#include "createuser.h"
#include "ui_createuser.h"

CreateUser::CreateUser(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CreateUser)
{
    ui->setupUi(this);
    pkeyboard = new Keyboard(this);
}

CreateUser::~CreateUser()
{
    delete ui;
    delete pkeyboard;
}

void CreateUser::openKeyboard()
{
    pkeyboard->exec();
}
