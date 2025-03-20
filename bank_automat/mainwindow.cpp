#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton,&QPushButton::clicked,this,&MainWindow::spawnWindow);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleToken(QString token)
{
    webtoken = token;
    qDebug() << "Token is:" + webtoken;
}

void MainWindow::spawnWindow()
{
    qDebug() << "toimii";
    pNumpad = new Numpad(this);
    connect(pNumpad,SIGNAL(setToken(QString)),this,SLOT(handleToken(QString)));
    pNumpad->card_id = "12345";
    pNumpad->open();
}




