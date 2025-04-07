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


int rfidDetect::exec()
{
    while(1)
    {
        quint16 device = 0x0016;
            const auto serialPortInfos = QSerialPortInfo::availablePorts();
            for (const QSerialPortInfo &portInfo : serialPortInfos)
            {
                if(portInfo.productIdentifier() == device)
                {
                    qDebug() << "Laite löytyi";
                    detectedPort = portInfo.portName();
                    qDebug() << "portista " << detectedPort << "\n";
                    emit signalFound(detectedPort);
                }
                if(portInfo.productIdentifier() != device)
                {
                    qDebug() << "Laitetta ei löydy";
                    break;
                }
            }
        sleep(10);
    }
}
