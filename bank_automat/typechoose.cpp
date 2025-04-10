#include "typechoose.h"
#include "ui_typechoose.h"

TypeChoose::TypeChoose(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TypeChoose)
{
    ui->setupUi(this);
    connect(ui->creditButton,&QPushButton::clicked,this,&TypeChoose::SelectionHandler);
    connect(ui->debitButton,&QPushButton::clicked,this,&TypeChoose::SelectionHandler);
}

TypeChoose::~TypeChoose()
{
    delete ui;
}

void TypeChoose::SelectionHandler()
{
     QObject* senderObj = sender();
    if(senderObj == ui->creditButton)
    {
         this->close();
         this->deleteLater();
    }
        else if(senderObj == ui->debitButton)
        {
        this->close();
        this->deleteLater();
        }
}
