#include "withdraw.h"
#include "ui_withdraw.h"

withdraw::withdraw(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::withdraw)
{
    ui->setupUi(this);
    connect(ui->tenButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->twentyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->fiftyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->sixtyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->eightyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->hundredButton, &QPushButton::clicked,this,&withdraw::sumHandler);
}

withdraw::~withdraw()
{
    delete ui;
    qDebug()<<"withdraw tuhottu";
}

void withdraw::sumHandler()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button) return;

    QString value = button->text();  // esim. "10", "50", "100"
    qDebug() << "Painettu nappi, arvo:" << value;
    emit setSum(value);
    this->reject();
}



void withdraw::otherHandler()
{

}

void withdraw::withdrawValue(QString s)
{
    emit setSum(s);
}


