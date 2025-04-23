#include "rfiddetect.h"

rfidDetect::rfidDetect()
{
    qDebug() << "Threadikirjasto luotu";
    thread = new QThread(this);
    pInterval = new QTimer(this);
    pInterval->setInterval(10000);
    // connect(this, &rfidDetect::destroyed, thread, &QThread::quit);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    connect(thread, &QThread::started, this, &rfidDetect::startThread);
    connect(pInterval, &QTimer::timeout, this, &rfidDetect::searchDevice);
    this->moveToThread(thread);
    // pInterval->moveToThread(thread);
    thread->start();
}

rfidDetect::~rfidDetect()
{
    qDebug() << "threadikirjasto tuhottu";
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
    else
    {
    qDebug() << "Odotetaan" << search;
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
