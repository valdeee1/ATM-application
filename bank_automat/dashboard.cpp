#include "dashboard.h"
#include "ui_dashboard.h"

Dashboard::Dashboard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Dashboard)
{
    ui->setupUi(this);
    //connectit napeille
    networkManager = new QNetworkAccessManager(this);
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
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("slotName", "balanceClickHandler");
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}

//siirto napin handler
void Dashboard::withdrawClickHandler()
{
    QString getSaldo = environment::url() + "/pankkitili/"+ asiakasid;
    QNetworkRequest request((QUrl(getSaldo)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("slotName", "withdrawClickHandler");
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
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
}

void Dashboard::handleResponse(QNetworkReply *reply)
{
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
        if(response_data.length()<2 ||response_data=="db_error"){
            qDebug()<<"Virhe tietoliikenteessä";
            qDebug()<<response_data;
        }
        else{
            qDebug()<<"Withdraw toimii";
            QJsonDocument data = QJsonDocument::fromJson(response_data);
            QJsonObject responseJson = data.object();
            saldo = responseJson["saldo"].toString();
            pankkitiliid = responseJson["idpankkitili"].toInt();
            korttiid = responseJson["idkortti"].toInt();
            pNumpad = new Numpad(this);
            connect(pNumpad,&Numpad::setPIN,this,&Dashboard::withdrawTransfer);
            pNumpad->setLabel("Anna nostettava summa");
            pNumpad->exec();
            pNumpad->deleteLater();
        }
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
    reply->deleteLater();
}

void Dashboard::withdrawTransfer(QString s)
{
    disconnect(pNumpad,&Numpad::setPIN,this,&Dashboard::withdrawTransfer);
    double sum = s.toDouble();
    double saldoo = saldo.toDouble();
    if(saldoo - sum < 0){
        qDebug()<<"Ei tarpeeksi rahaa";
        qDebug()<<"Summa: "<<saldo<<"nostettava määrä: "<<sum;
    }
    else{
        saldoo -= sum;
        QJsonObject newData;
        newData.insert("idpankkitili", pankkitiliid);
        newData.insert("saldo", saldoo);
        newData.insert("idkortti", korttiid);
        newData.insert("idasiakas",asiakasid);
        QString put_endpoint = environment::url() + "/pankkitili/" + asiakasid;
        QNetworkRequest request((QUrl(put_endpoint)));
        request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        QNetworkReply *reply = networkManager->put(request,QJsonDocument(newData).toJson());
        connect(reply, &QNetworkReply::finished, this, [this, reply]() { showResult(reply); });
    }
}

void Dashboard::showResult(QNetworkReply *reply)
{
    response_data = reply->readAll();
    qDebug()<<response_data;
    if(response_data == "1"){
        qDebug()<<"Nosto onnistui";
        QMessageBox::information(this, "Nosto", "Nosto onnistui!");
    }
    else{
        qDebug()<<"Nosto epäonnistui";
    }
    reply->deleteLater();
}

void Dashboard::handleData(QString etunimi, QString sukunimi, QString idasiakas){
    asiakasid = idasiakas;
    qDebug()<<"Saatu asiakasid: "<<asiakasid;
    QString teksti = "Tervetuloa "+etunimi + " " + sukunimi;
    ui->tervetuloaLineEdit->setText(teksti);
}
