#include "createuser.h"
#include "ui_createuser.h"

CreateUser::CreateUser(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CreateUser)
{
    ui->setupUi(this);
    pKeyboard = new Keyboard(this);
    connect(ui->etunimiLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->sukunimiLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->spostiLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->puhLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->pin1Line,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->pin2Line,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->okButton,&QDialogButtonBox::clicked,this,&CreateUser::okButtonClickHandler);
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

void CreateUser::openKeyboard()
{
    pKeyboard->clearClicked();
    CustomLineEdit * button = qobject_cast<CustomLineEdit *>(sender());
    connect(pKeyboard,&Keyboard::sendWord,button,&CustomLineEdit::setText);
    pKeyboard->exec();
    disconnect(pKeyboard,&Keyboard::sendWord,button,&CustomLineEdit::setText);
}

void CreateUser::okButtonClickHandler()
{
    bool filled =
        !ui->etunimiLine->text().isEmpty() &&
        !ui->sukunimiLine->text().isEmpty() &&
        !ui->spostiLine->text().isEmpty() &&
        !ui->puhLine->text().isEmpty() &&
        !ui->pin1Line->text().isEmpty() &&
        !ui->pin2Line->text().isEmpty();

    if(filled){

    }

}
