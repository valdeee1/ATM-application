#include "typechoose.h"
#include "qevent.h"
#include "ui_typechoose.h"

TypeChoose::TypeChoose(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TypeChoose)
{
    qDebug() << "Typechoose luotu";
    ui->setupUi(this);
    this->setWindowTitle("Credit vai Debit");
    ui->bothButton->setVisible(false);
    connect(ui->creditButton,&QPushButton::clicked,this,&TypeChoose::SelectionHandler);
    connect(ui->debitButton,&QPushButton::clicked,this,&TypeChoose::SelectionHandler);
    connect(ui->bothButton,&QPushButton::clicked,this,&TypeChoose::SelectionHandler);
}

TypeChoose::~TypeChoose()
{
    delete ui;
    qDebug()<<"TypeChoose tuhottu";
}

void TypeChoose::creatingUser(bool state)
{
    if(state){
        ui->bothButton->setVisible(true);
    }
    else{
        ui->bothButton->setVisible(false);
    }
}

void TypeChoose::SelectionHandler()
{
     QObject* senderObj = sender();
    if(senderObj == ui->creditButton)
    {
         emit creditSignal();
         this->accept();
    }
    else if(senderObj == ui->debitButton)
    {
        emit debitSignal();
        this->accept();
    }
    else if(senderObj == ui->bothButton)
    {
        emit bothSignal();
        this->accept();
    }
    this->deleteLater();
}

void TypeChoose::closeEvent(QCloseEvent *event)
{
    event->ignore();
}
