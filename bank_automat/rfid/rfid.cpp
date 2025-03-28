#include "rfid.h"

Rfid::Rfid()
{
    rfidPort = new QSerialPort(this);
    rfidPort->baudRate(baud9600);
}

void Rfid::readRfid()
{
    QSerialPortInfo portInfo;
    portInfo.
}

Rfid::~Rfid()
{

}


