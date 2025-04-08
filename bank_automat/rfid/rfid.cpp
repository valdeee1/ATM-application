#include "rfid.h"

Rfid::Rfid(QObject * parent) : QObject(parent)
{
    qDebug() << "Kirjasto toimii";
    pRfidDetect = new rfidDetect("detectRfid");
    pConn = new QSerialPort(this);
    pRfidDetect->start();
    connect(pRfidDetect,SIGNAL(signalFound(QString)),this,SLOT(initiateConnection(QString)));
}

void Rfid::initiateConnection(QString passedPort)
{
    pRfidDetect->terminate();
    qDebug() << "Yhdistetään porttiin " << passedPort << "\n";
    pConn->setPortName(passedPort);
    pConn->setBaudRate(QSerialPort::Baud9600);
    pConn->setDataBits(QSerialPort::Data8);
    pConn->setParity(QSerialPort::NoParity);
    pConn->setStopBits(QSerialPort::OneStop);
    pConn->setFlowControl(QSerialPort::NoFlowControl);
    connect(pConn,&QSerialPort::readyRead,this,&Rfid::startRead);
    pConn->open(QIODevice::ReadOnly);
}

void Rfid::startRead()
{
    QString data = pConn->readAll();
    data.chop(3);
    data = data.right(10);
    qDebug() << data;
    emit tagFound(data);
}

Rfid::~Rfid()
{
    qDebug() << "Kirjasto tuhottu";
    pRfidDetect->terminate();
    delete pConn;
    delete pRfidDetect;
}

void Rfid::handleLogout()
{
    disconnect(pConn,&QSerialPort::readyRead,this,&Rfid::startRead);
    pRfidDetect->start();
}








