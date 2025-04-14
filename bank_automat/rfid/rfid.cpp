#include "rfid.h"

Rfid::Rfid(QObject * parent) : QObject(parent)
{
    qDebug() << "Kirjasto toimii";
    pRfidDetect = new rfidDetect("detectRfid");
    pConn = new QSerialPort(this);
    pRfidDetect->start();
    connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    connect(this,SIGNAL(search(bool)),pRfidDetect,SLOT(setSearch(bool)));
}

void Rfid::initiateConnection(const QSerialPortInfo &portInfo)
{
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
    qDebug() << "Avataan sarjayhteys" << "\n";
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
        const auto serialPortInfos = QSerialPortInfo::availablePorts();
        for (const QSerialPortInfo &portInfo : serialPortInfos)
        {
            if(portInfo.productIdentifier() == device)
            {
                qDebug() << "Laite vielä yhdistettynä";
            }
        else {
                pConn->close();
                connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
                emit search(true);
            }
        }
    //connect(pRfidDetect,&rfidDetect::signalFound,this,&Rfid::initiateConnection);
    //emit search(true);

}









