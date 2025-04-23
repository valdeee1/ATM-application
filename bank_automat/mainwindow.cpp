#include "mainwindow.h"
#include "typechoose.h"
#include "ui_dashboard.h"
#include "ui_mainwindow.h"
#include "environment.h"
#include "createuser.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ptrRfid = new Rfid(this);
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    connect(this,&MainWindow::rfidHandleLogout,ptrRfid,&Rfid::handleLogout);
    connect(ptrRfid,&Rfid::deviceConnected,this,&MainWindow::readerConnectHandler);
    connect(ui->createUserButton,&QPushButton::clicked,this,&MainWindow::openCreateUser);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::spawnWindow(QString sarjanumero)
{
    serialnum = sarjanumero;
    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    pNumpad = new Numpad(this);
        connect(pNumpad,&Numpad::setPIN,this,&MainWindow::handlePIN);
        connect(pNumpad,&Numpad::accepted,this,&MainWindow::onCloseNumpad);
        qDebug()<<"Sarjanumero: "<<serialnum;
        pNumpad->exec();
        pNumpad->deleteLater();
}


void MainWindow::readerConnectHandler()
{
    ui->rfidStatus->setText("Lukija yhdistetty");
}

void MainWindow::openCreateUser()
{
    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    pCreateUser = new CreateUser(this);
    TypeChoose *typeChoose = new TypeChoose(this);
    Prompt = new ShowCardPrompt(this);
    typeChoose->creatingUser(true);
    connect(ptrRfid,&Rfid::tagFound, this,[this](QString n){
        pCreateUser->setSerialNum(n);
        Prompt->accept();
    });
    Prompt->exec();
    if(Prompt->result() == QDialog::Rejected){
        return;
    }
    connect(typeChoose,&TypeChoose::debitSignal,pCreateUser,&CreateUser::selectDebit);
    connect(typeChoose,&TypeChoose::creditSignal,pCreateUser,&CreateUser::selectCredit);
    connect(typeChoose,&TypeChoose::bothSignal,pCreateUser,&CreateUser::selectBoth);
    typeChoose->exec();
    if(typeChoose->result() == QDialog::Rejected){
        return;
    }
    pCreateUser->show();
    disconnect(typeChoose,&TypeChoose::debitSignal,pCreateUser,&CreateUser::selectDebit);
    disconnect(typeChoose,&TypeChoose::creditSignal,pCreateUser,&CreateUser::selectCredit);
    disconnect(typeChoose,&TypeChoose::bothSignal,pCreateUser,&CreateUser::selectBoth);
    disconnect(ptrRfid,&Rfid::tagFound, this, nullptr);
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    Prompt->deleteLater();
    typeChoose->deleteLater();
}

void MainWindow::handlePIN(QString passedPIN)
{
    pin = passedPIN;
}

void MainWindow::onCloseNumpad()
{
    QJsonObject login;
    login.insert("sarjanumero", serialnum);
    login.insert("pinkoodi", pin);
    QString login_endpoint = environment::url() + "/login";
    QNetworkRequest request(login_endpoint);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &MainWindow::loginSlot);
    reply = networkManager->post(request, QJsonDocument(login).toJson());
}

void MainWindow::loginSlot(QNetworkReply *reply)
{
        if (reply->error() != QNetworkReply::NoError) {
            qDebug() << "Virhe verkkoyhteydessä";
            QMessageBox::critical(this,"Yhteysvirhe","Verkko kaatunut!");
            connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
            return;
        } else {
            response_data = reply->readAll();
            if (response_data == "false") {
                qDebug() << "Salasana ja sarjanumero eivät täsmää";
                ui->status->setText("Väärä pin");
                connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
                return;
            } else {

                // Jos ei virheitä puretaan data muuttujiin

                QJsonDocument data = QJsonDocument::fromJson(response_data);
                QJsonObject responseJson = data.object();
                QString token = responseJson["token"].toString();
                QString etunimi = responseJson["etunimi"].toString();
                QString sukunimi = responseJson["sukunimi"].toString();
                QString idasiakas = QString::number(responseJson["idasiakas"].toInt());
                qDebug()<<etunimi<<sukunimi<<idasiakas;

                if (token.isEmpty() || etunimi.isEmpty() || sukunimi.isEmpty() || idasiakas.isEmpty()) {
                    qDebug() << "Tietoa puuttuu";
                    QMessageBox::critical(this,"Yhteysvirhe","Verkko kaatunut!");

                }
                else {
                    // Jos kaikki on niinkuin pitää
                    QJsonObject tilitiedot = responseJson["tilitiedot"].toObject();
                    bool pankkitiliExist = tilitiedot["pankkitili_olemassa"].toInt() == 1;
                    bool luottotiliExist = tilitiedot["luottotili_olemassa"].toInt() == 1;
                    qDebug()<<luottotiliExist;
                    qDebug()<<pankkitiliExist;
                    // lähetetään tiedot dashboardiin
                    dashboard = new Dashboard(this);
                    connect(dashboard, &Dashboard::logout, this, &MainWindow::logoutHandler);
                    connect(this,&MainWindow::sendData,dashboard,&Dashboard::handleData);
                    webToken = token.toUtf8();
                    emit sendData(etunimi, sukunimi, idasiakas, webToken);

                    if(luottotiliExist && pankkitiliExist)
                        {
                            qDebug()<<"Molemmat";
                            TypeChoose *typeChoose = new TypeChoose(this);
                            connect(typeChoose, &TypeChoose::debitSignal,this, &MainWindow::openDashboard);
                            connect(typeChoose, &TypeChoose::creditSignal,this, &MainWindow::openLuottoDashboard);
                            typeChoose->exec();
                            typeChoose->deleteLater();
                        }
                        else if(pankkitiliExist)
                            {
                            qDebug()<<"Pankkitili";
                            openDashboard();
                            }
                            else if(luottotiliExist)
                            {
                            qDebug()<<"Luottotili";
                            openLuottoDashboard();
                            }
                            else
                            {
                                qDebug()<<"tilejä ei löytynyt";
                            }

                }
            }
        }

        reply->deleteLater();
        networkManager->deleteLater();
        connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
}


void MainWindow::logoutHandler()
{
    qDebug()<<"Kirjaudutaan ulos";
    dashboard->close();
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    emit rfidHandleLogout();
    ui->status->setText("Lue kortti");
    ui->rfidStatus->setText("Lukija ei yhdistetty");
    dashboard->deleteLater();
    this->show();
}

void MainWindow::openDashboard()
{
    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    //napit näkyviin:
    dashboard->ui->withdrawButton->setVisible(true);
    dashboard->ui->transactionsButton->setVisible(true);
    dashboard->ui->balanceButton->setVisible(true);
    //napit piiloon:
    dashboard->ui->luottoWithdrawButton->setVisible(false);
    dashboard->ui->luottoTransactionsButton->setVisible(false);
    dashboard->ui->LuottorajaButton->setVisible(false);
    dashboard->ui->luottoSaldo->setVisible(false);
    dashboard ->luottoMode = false;
    this->hide();
    dashboard->show();
}

void MainWindow::openLuottoDashboard()
{
    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    //napit näkyviin
    dashboard->ui->luottoWithdrawButton->setVisible(true);
    dashboard->ui->luottoTransactionsButton->setVisible(true);
    dashboard->ui->LuottorajaButton->setVisible(true);
    dashboard->ui->luottoSaldo->setVisible(true);
    //napit piiloon:
    dashboard->ui->withdrawButton->setVisible(false);
    dashboard->ui->transactionsButton->setVisible(false);
    dashboard->ui->balanceButton->setVisible(false);
    dashboard->luottoMode = true;
    this->hide();
    dashboard->show();
}







