#include "numpad.h"
#include "ui_numpad.h"
#include "mainwindow.h"

Numpad::Numpad(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Numpad)
{

    ui->setupUi(this);
    timer = new QTimer(this);
    timer->setSingleShot(true);
    connect(timer, &QTimer::timeout, this, &Numpad::handleTimeout);
    timer->start(10000);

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
    qDebug()<<"Numpad tuhottu";
}

void Numpad::setLabel(QString teksti)
{
    ui->ohjeteksti->setText(teksti);
}

void Numpad::disableTimer()
{
    timer->stop();
    timer->deleteLater();
}

void Numpad::closeEvent(QCloseEvent *event)
{
    pin = ui->lineEdit->text();
    ui->lineEdit->clear();
    emit setPIN(pin);
    disableTimer();
    this->reject();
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
    ui->lineEdit->clear();
    emit setPIN(pin);
    disableTimer();
    this->reject();
}

void Numpad::handleTimeout()
{
   int reply = QMessageBox::information(this, "Virhe", "Sinun täytyy syöttää pin-koodi 10 sekunnin aikana"
                          ,QMessageBox::Ok);
    if(reply == QMessageBox::Ok){
       this->close();
    }
}


