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
    response_data = reply->readAll();
    if(reply->property("slotName").toString() == "balanceClickHandler"){
        if(response_data.length()<2 || response_data=="db_error"){
            qDebug()<<"Virhe tietoliikenteessä";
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
    else if(reply->property("slotName").toString() == "withDrawClickHandler"){
        qDebug()<<"Withdraw toimii";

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

void Dashboard::handleData(QString etunimi, QString sukunimi, QString idasiakas){
    asiakasid = idasiakas;
    qDebug()<<"Saatu asiakasid: "<<asiakasid;
    QString teksti = "Tervetuloa "+etunimi + " " + sukunimi;
    ui->tervetuloaLineEdit->setText(teksti);
}
