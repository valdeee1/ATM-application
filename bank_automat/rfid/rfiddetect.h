#ifndef RFIDDETECT_H
#define RFIDDETECT_H

#include <QThread>
#include <QDebug>
#include <QtSerialPort/QSerialPortInfo>
#include <QTimer>

class rfidDetect : public QObject
{
    Q_OBJECT
public:
    rfidDetect();
    ~rfidDetect();

private:
    quint16 device = 0x0016;
    QTimer * pInterval;
    QThread * thread;
    QString detectedPort;
    bool search = true;

signals:
    void signalFound(const QSerialPortInfo &portInfo);

public slots:
    void setSearch (bool);

private slots:
    void searchDevice();
    void startThread();
};

#endif // RFIDDETECT_H
