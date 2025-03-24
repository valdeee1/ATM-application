#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->PIN,&QLineEdit::returnPressed,this,&MainWindow::spawnWindow);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handlePIN(QString passedPIN)
{
    pin = passedPIN;
    qDebug() << "Passed PIN is: " + pin;
}

void MainWindow::onCloseNumpad()
{
    ui->PIN->setText(pin);
    QJsonObject login;
    login.insert("sarjanumero", 3333);
    login.insert("pinkoodi", pin);
}

void MainWindow::spawnWindow()
{
    qDebug() << "Numpad avattu";
    pNumpad = new Numpad(this);
    connect(pNumpad,SIGNAL(setPIN(QString)),this,SLOT(handlePIN(QString)));
    connect(pNumpad,&Numpad::rejected,this,&MainWindow::onCloseNumpad);
    pNumpad->card_id = "12345"; // poista saadessasi korttikirjaston toimimaan
    ui->status->setText("Anna PIN");
    pNumpad->exec();
}




