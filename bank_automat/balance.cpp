#include "balance.h"
#include "ui_balance.h"

Balance::Balance(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Balance)
{
    ui->setupUi(this);
    connect(ui->returnButton,&QPushButton::clicked,this, &Balance::returnHandler);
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
    ui->BalanceLine->setText("Luottoraja: " + luottoraja + " €");
}



void Balance::returnHandler()
{
    this->reject();
    this->deleteLater();
}



