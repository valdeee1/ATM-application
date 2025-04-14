#include "rfiddetect.h"

rfidDetect::rfidDetect(QString paramString) : threadName(paramString)
{
    qDebug() << "Threadikirjasto luotu";
    paramString = threadName;
}

rfidDetect::~rfidDetect()
{
    qDebug() << "threadikirjasto tuhottu";
}

void rfidDetect::run()
{
    exec();
}


void rfidDetect::exec()
{
    while(search != false)
    {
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
        sleep(10);
    }
}

void rfidDetect::setSearch(bool receivedBool)
{
    search = receivedBool;
}
