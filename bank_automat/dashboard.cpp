#include "dashboard.h"
#include "ui_dashboard.h"

Dashboard::Dashboard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Dashboard)
{
    ui->setupUi(this);
    networkManager = new QNetworkAccessManager(this);
    //connectit napeille
    connect(ui->balanceButton,&QPushButton::clicked,this, &Dashboard::balanceClickHandler);
    connect(ui->withdrawButton,&QPushButton::clicked,this, &Dashboard::withdrawClickHandler);
    connect(ui->transferButton,&QPushButton::clicked,this, &Dashboard::transferClickHandler);
    connect(ui->transactionsButton,&QPushButton::clicked,this, &Dashboard::transactionsClickHandler);
    connect(ui->logoutButton,&QPushButton::clicked,this, &Dashboard::logoutClickHandler);
}

Dashboard::~Dashboard()
{
    delete ui;
    delete networkManager;
}

void Dashboard::handleWebToken(QByteArray w)
{
    webToken = w;
}

//saldo napin handler
void Dashboard::balanceClickHandler()
{
    QString get_endpoint = environment::url() + "/pankkitili" + "/" + asiakasid;
    QNetworkRequest request((QUrl(get_endpoint)));
    qDebug()<<get_endpoint;
    qDebug()<<webToken;
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    reply = networkManager->get(request);
    reply->setProperty("slotName", "balanceClickHandler");
    connect(networkManager,&QNetworkAccessManager::finished,this,&Dashboard::handleResponse);
}

//siirto napin handler
void Dashboard::withdrawClickHandler()
{
    QString getSaldo = environment::url() + "/pankkitili/"+ asiakasid;
    QNetworkRequest request((QUrl(getSaldo)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    reply = networkManager->get(request);
    reply->setProperty("slotName", "withdrawClickHandler");
    connect(networkManager,&QNetworkAccessManager::finished,this,&Dashboard::handleResponse);
}

//siirto napin handler
void Dashboard::transferClickHandler()
{
}

//tilitapahtumat napin handler
void Dashboard::transactionsClickHandler()
{

}

//uloskirjautumis napin handler
void Dashboard::logoutClickHandler()
{
    emit logout();
    this->close();
    this->deleteLater();
}

void Dashboard::handleResponse()
{
    disconnect(networkManager,&QNetworkAccessManager::finished,this,&Dashboard::handleResponse);
    response_data = reply->readAll();
    if(reply->property("slotName").toString() == "balanceClickHandler"){
        if(response_data.length()<2 || response_data=="db_error"){
            qDebug()<<"Virhe tietoliikenteessä";
            qDebug()<<response_data;
        }
        else{
            QJsonDocument data = QJsonDocument::fromJson(response_data);
            QJsonObject responseJson = data.object();
            QString saldo = responseJson["saldo"].toString();
            qDebug()<<saldo;
            Balance *dialog = new Balance(this);
            dialog->showBalance(saldo);
            dialog->exec();

        }
    }
    else if(reply->property("slotName").toString() == "withdrawClickHandler"){
        qDebug()<<"Withdraw toimii";
        QJsonDocument data = QJsonDocument::fromJson(response_data);
        QJsonObject responseJson = data.object();
        saldoChange = responseJson["saldo"].toDouble();
        pankkitiliid = responseJson["idpankkitili"].toInt();
        korttiid = responseJson["idkortti"].toInt();
        pNumpad = new Numpad(this);
        connect(pNumpad,&Numpad::setPIN,this,&Dashboard::withdrawTransfer);
        pNumpad->setLabel("Anna nostettava summa");
        pNumpad->exec();
        pNumpad->deleteLater();

    }
    else if(reply->property("slotName").toString() == "transferClickHandler"){
        qDebug()<<"toimii";

    }
    else if(reply->property("slotName").toString() == "transactionsClickHandler"){
        qDebug()<<"toimii";

    }
    else{
        qDebug()<<"Virhe slottia valitessa";
    }

}

void Dashboard::withdrawTransfer(QString s)
{
    disconnect(pNumpad,&Numpad::setPIN,this,&Dashboard::withdrawTransfer);
    double sum = s.toDouble();
    sum -= saldoChange;
    QJsonObject newData;
    newData.insert("idpankkitili", pankkitiliid);
    newData.insert("saldo", sum);
    newData.insert("idkortti", korttiid);
    newData.insert("idasiakas",asiakasid);
    QString put_endpoint = environment::url() + "/pankkitili/" + asiakasid;
    QNetworkRequest request((QUrl(put_endpoint)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    reply = networkManager->put(request,QJsonDocument(newData).toJson());
    connect(networkManager, &QNetworkAccessManager::finished, this,&Dashboard::showResult);
}

void Dashboard::showResult()
{
    response_data = reply->readAll();
    qDebug()<<response_data;
    if(response_data == "1"){
        qDebug()<<"Nosto onnistui";
    }
    else{
        qDebug()<<"Nosto epäonnistui";
    }
}

void Dashboard::handleData(QString etunimi, QString sukunimi, QString idasiakas){
    asiakasid = idasiakas;
    qDebug()<<"Saatu asiakasid: "<<asiakasid;
    QString teksti = "Tervetuloa "+etunimi + " " + sukunimi;
    ui->tervetuloaLineEdit->setText(teksti);
}
