#include "mainwindow.h"
#include "ui_dashboard.h"
#include "ui_mainwindow.h"
#include "createuser.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Syötä kortti");
    ptrRfid = new Rfid(this);
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    connect(this,&MainWindow::rfidHandleLogout,ptrRfid,&Rfid::handleLogout);
    connect(ptrRfid,&Rfid::deviceConnected,this,&MainWindow::readerConnectHandler);
    connect(ui->createUserButton,&QPushButton::clicked,this,&MainWindow::openCreateUser);
    ui->handLabel->setAttribute(Qt::WA_TranslucentBackground);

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
    pNumpad->setEcho(true);
    connect(pNumpad,&Numpad::setPIN,this,&MainWindow::handlePIN);
    connect(pNumpad,&Numpad::accepted,this,&MainWindow::onCloseNumpad);
    connect(pNumpad,&Numpad::rejected,this,[this](){
            connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    });
    pNumpad->exec();
    pNumpad->deleteLater();
}


void MainWindow::readerConnectHandler()
{
    ui->rfidStatus->setText("Lukija yhdistetty");
}

void MainWindow::openCreateUser()
{
    // Käyttäjän luonti

    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);

    pCreateUser = new CreateUser(this);

    TypeChoose *typeChoose = new TypeChoose(this);

    Prompt = new ShowCardPrompt(this);

    typeChoose->creatingUser(true);

    connect(ptrRfid,&Rfid::tagFound, this,[this](QString n)
            {
                pCreateUser->setSerialNum(n);
                Prompt->accept();
            });

    Prompt->exec();
    disconnect(ptrRfid,&Rfid::tagFound, this, nullptr);
    if(Prompt->result() == QDialog::Rejected)
    {
        disconnect(ptrRfid,&Rfid::tagFound, this, nullptr);
        connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
        typeChoose->deleteLater();
        Prompt->deleteLater();
        pCreateUser->deleteLater();
        return;
    }

    connect(typeChoose,&TypeChoose::debitSignal,pCreateUser,&CreateUser::selectDebit);
    connect(typeChoose,&TypeChoose::creditSignal,pCreateUser,&CreateUser::selectCredit);
    connect(typeChoose,&TypeChoose::bothSignal,pCreateUser,&CreateUser::selectBoth);

    typeChoose->exec();

    disconnect(typeChoose,&TypeChoose::debitSignal,pCreateUser,&CreateUser::selectDebit);
    disconnect(typeChoose,&TypeChoose::creditSignal,pCreateUser,&CreateUser::selectCredit);
    disconnect(typeChoose,&TypeChoose::bothSignal,pCreateUser,&CreateUser::selectBoth);

    pCreateUser->exec();

    if(pCreateUser->result() == QDialog::Rejected)
    {
        connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
        Prompt->deleteLater();
        pCreateUser->deleteLater();
        return;
    }
    disconnect(ptrRfid,&Rfid::tagFound, this, nullptr);
    connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    Prompt->deleteLater();
}


void MainWindow::handlePIN(QString passedPIN)
{
    pin = passedPIN;
}

void MainWindow::onCloseNumpad()
{
    // Lähetetään kirjautumistiedot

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
    // Tarkistetaan kirjautumisen vastaus ja otetaan tiedot talteen

    if (reply->error() != QNetworkReply::NoError)
    {
        QMessageBox::critical(this,"Yhteysvirhe","Verkko kaatunut!");
        connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
        return;
    }
        else
        {
        QByteArray response_data = reply->readAll();
            if (response_data == "false")
            {
                QMessageBox::information(this,"Väärä PIN","Väärä PIN-koodi yritä uudelleen.");
                connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
                return;
            }
            else
            {
                // Jos ei virheitä puretaan data muuttujiin

                QJsonDocument data = QJsonDocument::fromJson(response_data);
                QJsonObject responseJson = data.object();
                QString token = responseJson["token"].toString();
                QString etunimi = responseJson["etunimi"].toString();
                QString sukunimi = responseJson["sukunimi"].toString();
                QString idasiakas = QString::number(responseJson["idasiakas"].toInt());

                if (token.isEmpty() || etunimi.isEmpty() || sukunimi.isEmpty() || idasiakas.isEmpty())
                {
                QMessageBox::critical(this,"Yhteysvirhe","Verkko kaatunut!");
                }
                else
                {
                    // Tiedot korttiin kytketyistä tileistä

                    QJsonObject tilitiedot = responseJson["tilitiedot"].toObject();
                    bool pankkitiliExist = tilitiedot["pankkitili_olemassa"].toInt() == 1;
                    bool luottotiliExist = tilitiedot["luottotili_olemassa"].toInt() == 1;

                    // Lähetetään tiedot dashboardiin

                    dashboard = new Dashboard(this);
                    connect(this,&MainWindow::sendData,dashboard,&Dashboard::handleData);
                    connect(dashboard, &Dashboard::logout, this, &MainWindow::logoutHandler);
                    webToken = token.toUtf8();
                    emit sendData(etunimi, sukunimi, idasiakas, webToken);

                    //Tarkistetaan mitä pankkitilejä on olemassa

                    if(luottotiliExist && pankkitiliExist)
                    {
                        TypeChoose *typeChoose = new TypeChoose(this);
                        connect(typeChoose, &TypeChoose::debitSignal,this, &MainWindow::openDashboard);
                        connect(typeChoose, &TypeChoose::creditSignal,this, &MainWindow::openLuottoDashboard);
                        typeChoose->exec();
                        typeChoose->deleteLater();
                    }
                    else if(pankkitiliExist)
                    {
                        openDashboard();
                    }
                    else if(luottotiliExist)
                    {
                        openLuottoDashboard();
                    }
                    else
                    {
                        QMessageBox::information(this, "Virhe", "Tilejä ei löytynyt");
                    }
                }
            }
        }
    reply->deleteLater();
    networkManager->deleteLater();
}


void MainWindow::logoutHandler()
{
    // Suljetaan dashboard ja palataan aloitusnäyttöön

    auto confirmation = QMessageBox::question(this,"Kirjaudu ulos","Haluatko varmasti kirjautua ulos?",
                          QMessageBox::Yes | QMessageBox::No);

    if(confirmation == QMessageBox::No){
        return;
    }
    else
    {
        disconnect(dashboard,nullptr,this,nullptr);
        dashboard->close();
        connect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
        emit rfidHandleLogout();
        ui->rfidStatus->setText("Lukija ei yhdistetty");
        this->show();
        dashboard->deleteLater();
    }
}

void MainWindow::openDashboard()
{
    // Dashboard debit ominaisuuksille

    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    //napit näkyviin:
    dashboard->ui->withdrawButton->setVisible(true);
    dashboard->ui->transactionsButton->setVisible(true);
    dashboard->ui->balanceButton->setVisible(true);
    //napit piiloon:
    dashboard->ui->luottoWithdrawButton->setVisible(false);
    dashboard->ui->luottoTransactionsButton->setVisible(false);
    dashboard->ui->luottoSaldo->setVisible(false);
    dashboard ->luottoMode = false;
    this->hide();
    dashboard->resetTimer();
    dashboard->show();
}

void MainWindow::openLuottoDashboard()
{
    // Dashboard credit ominaisuuksille

    disconnect(ptrRfid,&Rfid::tagFound,this,&MainWindow::spawnWindow);
    //napit näkyviin
    dashboard->ui->luottoWithdrawButton->setVisible(true);
    dashboard->ui->luottoTransactionsButton->setVisible(true);
    dashboard->ui->luottoSaldo->setVisible(true);
    //napit piiloon:
    dashboard->ui->withdrawButton->setVisible(false);
    dashboard->ui->transactionsButton->setVisible(false);
    dashboard->ui->balanceButton->setVisible(false);
    dashboard->luottoMode = true;
    this->hide();
    dashboard->resetTimer();
    dashboard->show();
}







