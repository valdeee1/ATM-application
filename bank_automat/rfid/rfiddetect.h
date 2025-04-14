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
    quint16 device = 0x0016;
    QString detectedPort;
    bool search = true;

protected:
    virtual void run() override;
    void exec();


signals:
    void signalFound(const QSerialPortInfo &portInfo);

public slots:
    void setSearch(bool);
};

#endif // RFIDDETECT_H
