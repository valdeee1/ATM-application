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
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/rfid/build/release/ -lrfid
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/rfid/build/debug/ -lrfid
else:unix:!macx: LIBS += -L$$PWD/rfid/build/ -lrfid

INCLUDEPATH += $$PWD/rfid
DEPENDPATH += $$PWD/rfid/build

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/rfid/build/Desktop_Qt_6_7_2_MinGW_64_bit-Debug/release/ -lrfid
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/rfid/build/Desktop_Qt_6_7_2_MinGW_64_bit-Debug/debug/ -lrfid
else:unix:!macx: LIBS += -L$$PWD/rfid/build/Desktop_Qt_6_7_2_MinGW_64_bit-Debug/ -lrfid

INCLUDEPATH += $$PWD/rfid/build
DEPENDPATH += $$PWD/rfid/build
