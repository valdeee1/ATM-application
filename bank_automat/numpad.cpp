#include "numpad.h"
#include "ui_numpad.h"
#include "mainwindow.h"

Numpad::Numpad(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Numpad)
{
    ui->setupUi(this);

    /* Yhteydet numeronäppäimille */
        connect(ui->N0,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N1,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N2,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N3,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N4,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N5,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N6,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N7,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N8,&QPushButton::clicked,this,&Numpad::numberClickHandler);
        connect(ui->N9,&QPushButton::clicked,this,&Numpad::numberClickHandler);

    /* Yhteydet CLR- ja OK-napeille */
        connect(ui->CLR,&QPushButton::clicked,this,&Numpad::clrClickHandler);
        connect(ui->OK,&QPushButton::clicked,this,&Numpad::okClickHandler);


}

Numpad::~Numpad()
{
    delete ui;
}

void Numpad::numberClickHandler()
{
    QPushButton * button = qobject_cast<QPushButton *>(sender());
        QString numberName = button->objectName();
        qDebug()<<numberName.at(1);

        QString showNumber = ui->lineEdit->text();
        showNumber = showNumber + numberName.at(1);
        ui->lineEdit->setText(showNumber);
}

void Numpad::clrClickHandler()
{
    ui->lineEdit->clear();
}

void Numpad::okClickHandler()
{
    pin = ui->lineEdit->text();
    qDebug()<< "palautettu PIN: " + pin;
    qDebug()<< "Korttinumero: " + card_id;
    QString token = "testi";
    emit setToken(token);
    this->accept();
}


