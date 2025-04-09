#include "transactions.h"
#include "ui_transactions.h"

transactions::transactions(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::transactions)
{
    ui->setupUi(this);
    networkManager = new QNetworkAccessManager(this);
    table = new QTableWidget(this);
}

transactions::~transactions()
{
    delete ui;
}

void transactions::handleData(QString asiakas, QString token)
{
    asiakasid = asiakas;
    webToken = token.toUtf8();
}

void transactions::getTransactions()
{
    QString endpoint = environment::url() + "/tilitapahtumat/getByAsiakas/"+ asiakasid;
    QNetworkRequest request((QUrl(endpoint)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer"+ webToken);
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}
void transactions::handleResponse(QNetworkReply *reply)
{
    response_data = reply->readAll();
    if(response_data == "ECONNREFUSED"){
        qDebug()<<"Tietokantaan ei saatu yhteyttä";
    }
    else{
        qDebug()<<response_data;
        QJsonDocument jsonData = QJsonDocument::fromJson(response_data);
        QJsonArray jsonArray = jsonData.array();
        QJsonObject obj = jsonArray.at(0).toObject();
        QStringList otsikot = obj.keys();
        table->setColumnCount(otsikot.size());
        table->setHorizontalHeaderLabels(otsikot);
        table->setRowCount(jsonArray.size());

        for (int i = 0; i < jsonArray.size(); ++i) {
            QJsonObject obj = jsonArray.at(i).toObject();
            for (int j = 0; j < otsikot.size(); ++j) {
                QString key = otsikot[j];
                QTableWidgetItem* item = new QTableWidgetItem(obj.value(key).toString());
                table->setItem(i, j, item);
            }
        }
    table->show();
    }
}
