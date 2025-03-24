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

void MainWindow::acceptNumpad()
{
    ui->PIN->setText(pin);
}

void MainWindow::spawnWindow()
{
    qDebug() << "Numpad avattu";
    pNumpad = new Numpad(this);
    connect(pNumpad,SIGNAL(setPIN(QString)),this,SLOT(handlePIN(QString)));
    connect(pNumpad,&Numpad::accepted,this,&MainWindow::acceptNumpad);
    pNumpad->card_id = "12345";
    ui->status->setText("Anna PIN");
    pNumpad->open();
}




