#include "mainwindow.h"
#include "keyboard.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.setWindowIcon(QIcon(":/resources/pankkiautomaatti.png"));
    w.show();
    return a.exec();
}

