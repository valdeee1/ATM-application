#include "rfid.h"

Rfid::Rfid(QObject * parent) : QObject(parent)
{
    qDebug() << "Kirjasto toimii";
    connect(this,SIGNAL(signalFound(QString)),this,SLOT(initiateConnection(QString)));
    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos)
    {
        if(portInfo.manufacturer() == "Olimex Ltd.")
        {
            qDebug() << "Laite löytyi";
            port = portInfo.portName();
            qDebug() << "portista " << port << "\n";
            emit signalFound(port);
        }
    }
}

void Rfid::initiateConnection(QString passedPort)
{
    qDebug() << "Yhdistetään porttiin " << passedPort << "\n";
    pConn = new QSerialPort(this);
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
    const QByteArray data = pConn->readAll();
    qDebug() << data;
}

Rfid::~Rfid()
{
    qDebug() << "Kirjasto tuhottu";
    delete pConn;
}




