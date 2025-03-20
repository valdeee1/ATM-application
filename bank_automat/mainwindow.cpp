#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton,&QPushButton::clicked,this,&MainWindow::spawnWindow);
    connect(pNumpad,&Numpad::setToken,this,&MainWindow::handleToken);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleToken(QString passed)
{
    passed = webtoken;
    qDebug() << "Token is:" + webtoken;
}

void MainWindow::spawnWindow()
{
    qDebug() << "toimii";
    pNumpad = new Numpad(this);
    pNumpad->card_id = "12345";
    pNumpad->open();
}




