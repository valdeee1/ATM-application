#include "mainwindow.h"
#include "ui_mainwindow.h"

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

void MainWindow::spawnWindow()
{
    Numpad *objNumpad = new Numpad(this);

    objNumpad->show();
}


