QT       += core gui
QT += network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    balance.cpp \
    createuser.cpp \
    dashboard.cpp \
    environment.cpp \
    keyboard.cpp \
    main.cpp \
    mainwindow.cpp \
    numpad.cpp \
    showcardprompt.cpp \
    transactions.cpp \
    typechoose.cpp \
    withdraw.cpp

HEADERS += \
    balance.h \
    createuser.h \
    customlineedit.h \
    dashboard.h \
    environment.h \
    keyboard.h \
    mainwindow.h \
    numpad.h \
    showcardprompt.h \
    transactions.h \
    typechoose.h \
    withdraw.h

FORMS += \
    balance.ui \
    createuser.ui \
    dashboard.ui \
    keyboard.ui \
    mainwindow.ui \
    numpad.ui \
    showcardprompt.ui \
    transactions.ui \
    typechoose.ui \
    withdraw.ui

RESOURCES += resources.qrc

# Default rules for deployment.
win32 {
    # Release-tilassa
    release {
        # Määritetään polku rfid.dll-tiedostolle
        LIBS += -L$$PWD/rfid/build/release/ -lrfid
    }

    # Debug-tilassa
    debug {
        # Määritetään polku rfid.dll-tiedostolle
        LIBS += -L$$PWD/rfid/build/debug/ -lrfid
    }
}

else:unix:!macx {
    LIBS += -L$$PWD/rfid/build/ -lrfid
}

# Asetetaan INCLUDE- ja DEPEND-polut rfid-kirjastolle
INCLUDEPATH += $$PWD/rfid
DEPENDPATH += $$PWD/rfid/build

# Varmistetaan, että oikeat DLL-tiedostot löytyvät suorituksessa
# Windowsissa varmistamme, että DLL löytyy ajon aikana
win32 {
    # Asetetaan polku rfid.dll-tiedostolle suorituksessa
    DESTDIR = $$PWD/release
    DEPENDPATH += $$PWD/rfid/build/release/
}
