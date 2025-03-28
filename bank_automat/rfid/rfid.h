#ifndef RFID_H
#define RFID_H

#include "rfid_global.h"
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>

class RFID_EXPORT Rfid
{
public:
    Rfid();
    void readRfid();
    ~Rfid();

private:
  QSerialPort *rfidPort;
};

#endif // RFID_H

