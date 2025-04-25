#include "rfiddetect.h"

rfidDetect::rfidDetect()
{
    thread = new QThread(this);
    pInterval = new QTimer(this);
    pInterval->setInterval(1000);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    connect(thread, &QThread::started, this, &rfidDetect::startThread);
    connect(pInterval, &QTimer::timeout, this, &rfidDetect::searchDevice);
    this->moveToThread(thread);
    thread->start();
}

rfidDetect::~rfidDetect()
{
    if (pInterval) {
        pInterval->stop();
        pInterval->deleteLater();
        pInterval = nullptr;
    }

    if (thread && thread->isRunning()) {
           thread->quit();
           thread->wait();
       }

    delete thread;
    thread = nullptr;
}

void rfidDetect::searchDevice()
{
    if(search)
    {
        qDebug() << "etsitään...";
            const auto serialPortInfos = QSerialPortInfo::availablePorts();
            for (const QSerialPortInfo &portInfo : serialPortInfos)
            {
                if(portInfo.productIdentifier() == device)
                {
                    qDebug() << "Laite löytyi";
                    qDebug() << "portista " << portInfo.portName() << "\n";
                    emit signalFound(portInfo);
                }

            }
    }
}

void rfidDetect::startThread()
{
    pInterval->start();
}

void rfidDetect::setSearch(bool receivedBool)
{
    search = receivedBool;
}
