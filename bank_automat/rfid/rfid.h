#ifndef RFID_H
#define RFID_H

#include "rfid_global.h"
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QObject>
#include <QDebug>

class RFID_EXPORT Rfid : public QObject
{
    Q_OBJECT
public:
    Rfid(QObject * parent = nullptr);
    ~Rfid();

private:
    QString port;
    QSerialPort * pConn;

signals:
    void signalFound(QString);
    void tagFound(QString);

private slots:
    void initiateConnection(QString);
    void startRead();
};

#endif // RFID_H

