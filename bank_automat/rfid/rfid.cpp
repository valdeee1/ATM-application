#include "rfid.h"

Rfid::Rfid(QObject * parent) : QObject(parent)
{
    qDebug() << "Kirjasto toimii";
    pRfidDetect = new rfidDetect("detectRfid");
    connect(this,&Rfid::search,pRfidDetect,&rfidDetect::setSearch);
    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos)
    {
        if(portInfo.productIdentifier() == device)
        {
            qDebug() << "Laite löytyi";
            qDebug() << "portista " << portInfo.portName() << "\n";
            pConn = new QSerialPort(this);
            connect(pConn,&QSerialPort::readyRead,this,&Rfid::startRead);
            qDebug() << "Yhdistetään porttiin " << portInfo.portName() << "\n";
            pConn->setPort(portInfo);
            pConn->setBaudRate(QSerialPort::Baud9600);
            pConn->setDataBits(QSerialPort::Data8);
            pConn->setParity(QSerialPort::NoParity);
            pConn->setStopBits(QSerialPort::OneStop);
            pConn->setFlowControl(QSerialPort::NoFlowControl);
            pConn->open(QIODevice::ReadOnly);
        }
    else {
    connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    pRfidDetect->start();
    emit search(true);
    }
  }
}

void Rfid::initiateConnection(const QSerialPortInfo &portInfo)
{
    pConn = new QSerialPort(this);
    connect(pConn,&QSerialPort::readyRead,this,&Rfid::startRead);
    disconnect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    emit search(false);
    qDebug() << "Yhdistetään porttiin " << portInfo.portName() << "\n";
    pConn->setPort(portInfo);
    pConn->setBaudRate(QSerialPort::Baud9600);
    pConn->setDataBits(QSerialPort::Data8);
    pConn->setParity(QSerialPort::NoParity);
    pConn->setStopBits(QSerialPort::OneStop);
    pConn->setFlowControl(QSerialPort::NoFlowControl);
    pConn->open(QIODevice::ReadOnly);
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
    pRfidDetect->terminate();
    delete pConn;
    delete pRfidDetect;
}

void Rfid::handleLogout()
{
    if(pConn->isOpen())
    {
      qDebug() << "Laite vielä yhdistettynä";
    }
        else {
                //pConn->close();
                pConn->close();
                pConn->deleteLater();
                pConn = nullptr;
                connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
                emit search(true);
            }
    //connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    //emit search(true);

}









