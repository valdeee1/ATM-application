#ifndef RFID_H
#define RFID_H

#include "rfid_global.h"
#include "rfiddetect.h"
#include <QtSerialPort/QSerialPort>
#include <QObject>
#include <QDebug>

class RFID_EXPORT Rfid : public QObject
{
    Q_OBJECT
public:
    Rfid(QObject * parent = nullptr);
    ~Rfid();

private:
    //QString port;
    QSerialPort * pConn;
    rfidDetect * pRfidDetect;
    quint16 device = 0x0016;
    QString connectedPort;

public slots:
    void handleLogout();
    void initiateConnection(const QSerialPortInfo &portInfo);

signals:
    //void signalFound(QString);
    void tagFound(QString);
    void deviceConnected();
    void search(bool);

private slots:
    void startRead();
};

#endif // RFID_H

