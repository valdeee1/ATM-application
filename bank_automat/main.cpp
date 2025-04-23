#include "mainwindow.h"
#include "keyboard.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CreateUser w;
    w.show();
    return a.exec();
}

