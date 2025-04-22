#include "rfid.h"

Rfid::Rfid(QObject * parent) : QObject(parent)
{
    qDebug() << "Kirjasto toimii";
    pRfidDetect = new rfidDetect();
    connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    connect(this,&Rfid::search,pRfidDetect,&rfidDetect::setSearch);
    //pRfidDetect->start();
}

void Rfid::initiateConnection(const QSerialPortInfo &portInfo)
{
    pConn = new QSerialPort(this);
    // connect(pConn,&QSerialPort::readyRead,this,&Rfid::startRead);
    disconnect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    qDebug() << "Yhdistetään porttiin " << portInfo.portName() << "\n";
    connectedPort = portInfo.portName();
    emit search(false);
    pConn->setPort(portInfo);
    pConn->setBaudRate(QSerialPort::Baud9600);
    pConn->setDataBits(QSerialPort::Data8);
    pConn->setParity(QSerialPort::NoParity);
    pConn->setStopBits(QSerialPort::OneStop);
    pConn->setFlowControl(QSerialPort::NoFlowControl);
    if (!pConn->open(QIODevice::ReadOnly)) {
        qDebug() << "Failed to open port:" << portInfo.portName();
        qDebug() << "Error:" << pConn->errorString();
    }
    //pConn->open(QIODevice::ReadOnly);
    connect(pConn,&QSerialPort::readyRead,this,&Rfid::startRead);
}

void Rfid::startRead()
{
    qDebug() << "Avataan sarjayhteys" << "\n";
    QString data = pConn->readAll();
    data.chop(3);
    data = data.right(10);
    qDebug() << data;
    emit tagFound(data);
}

Rfid::~Rfid()
{
    qDebug() << "Kirjasto tuhottu";
    pConn->close();
    pConn->deleteLater();
    pRfidDetect->deleteLater();
}

void Rfid::handleLogout()
{

    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos)
    {
        if(portInfo.portName() == connectedPort)
        {
            qDebug() << "Laite vielä yhdistettynä";
        }
    }
    pConn->close();
    pConn->deleteLater();
    pConn = nullptr;
    connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    emit search(true);
}









