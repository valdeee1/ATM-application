#include "balance.h"
#include "ui_balance.h"

Balance::Balance(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Balance)
{
    this->setWindowTitle("Saldo");
    ui->setupUi(this);
    connect(ui->returnButton,&QPushButton::clicked,this, &Balance::returnHandler);
    ui->luottorajaLine->setVisible(false);
}

Balance::~Balance()
{
    delete ui;
    qDebug()<<"Balance tuhottu";
}

void Balance::showBalance(QString balance)
{
   ui->BalanceLine->setText("Saldo: " + balance + " €");
}

void Balance::showLuottoraja(QString luottoraja)
{
    ui->luottorajaLine->setText("Luottoraja: " + luottoraja + " €");
}

void Balance::Luottoraja(bool b)
{
    if(b){
        ui->luottorajaLine->setVisible(true);
    }
}

void Balance::returnHandler()
{
    this->reject();
    this->deleteLater();
}



