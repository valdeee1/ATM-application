#ifndef RFIDDETECT_H
#define RFIDDETECT_H

#include <QThread>
#include <QDebug>
#include <QtSerialPort/QSerialPortInfo>

class rfidDetect : public QThread
{
    Q_OBJECT
public:
    rfidDetect(QString paramString);
    ~rfidDetect();

private:
    QString threadName;
    QString detectedPort;

protected:
    virtual void run() override;
    int exec();


signals:
    void signalFound(QString);

};

#endif // RFIDDETECT_H
