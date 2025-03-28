#ifndef RFID_GLOBAL_H
#define RFID_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(RFID_LIBRARY)
#define RFID_EXPORT Q_DECL_EXPORT
#else
#define RFID_EXPORT Q_DECL_IMPORT
#endif

extern "C" RFID_EXPORT void readRfid();

#endif // RFID_GLOBAL_H
