#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "environment.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ptrRfid = new Rfid(this);
    dashboard = new Dashboard(this);
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    connect(this,&MainWindow::sendWebToken,dashboard,&Dashboard::handleWebToken);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete ptrRfid;
    delete pNumpad;
}
g
void MainWindow::handlePIN(QString passedPIN)
{
    pin = passedPIN;
    qDebug() << "Passed PIN is: " + pin;
}

void MainWindow::onCloseNumpad()
{
    ui->PIN->setText(pin);
    QJsonObject login;
    login.insert("sarjanumero", serialnum);
    login.insert("pinkoodi", pin);
    QString login_endpoint = environment::url() + "/login";
    QNetworkRequest request(login_endpoint);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &MainWindow::loginSlot);
    reply = networkManager->post(request, QJsonDocument(login).toJson());
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
}

void MainWindow::loginSlot(QNetworkReply *reply)
{
    response_data=reply->readAll();
    qDebug()<<response_data;
      if(response_data.length()<2 || response_data=="db_error"){
          qDebug()<<"Virhe verkkoyhteydessä";

          ui->status->setText("Verkko rikki");
      } else {
          if (response_data == "false") {
              qDebug() << "Salasana ja sarjanumero eivät täsmää";
              ui->status->setText("Seis");
          } else {
              QJsonDocument data = QJsonDocument::fromJson(response_data);
              QJsonObject responseJson = data.object();
              QString token = responseJson["token"].toString();
              webToken = token.toUtf8();
              emit sendWebToken(webToken);
              ui->status->setText("Tervetulloo :3");
              openDashboard();
          }
      }

      reply->deleteLater();
      networkManager->deleteLater();
}

void MainWindow::logoutHandler()
{
    qDebug()<<"Kirjaudutaan ulos";
    dashboard->close();
}

void MainWindow::openDashboard()
{
    connect(dashboard, &Dashboard::logout, this, &MainWindow::logoutHandler);
    dashboard->show();
}

void MainWindow::spawnWindow(QString sarjanumero)
{
    serialnum = sarjanumero;
    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    qDebug()<<"Sarjanumero: "<<serialnum;
    qDebug() << "Numpad avattu";
    pNumpad = new Numpad(this);
    connect(pNumpad,SIGNAL(setPIN(QString)),this,SLOT(handlePIN(QString)));
    connect(pNumpad,&Numpad::rejected,this,&MainWindow::onCloseNumpad);
    ui->status->setText("Anna PIN");
    pNumpad->exec();
}




