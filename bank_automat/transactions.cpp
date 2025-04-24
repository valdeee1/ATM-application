#include "transactions.h"
#include "ui_transactions.h"

transactions::transactions(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::transactions)
{
    ui->setupUi(this);
    this->setWindowTitle("Tilitapahtumat");
    connect(ui->seuraavaButton,&QPushButton::clicked,this,&transactions::seuraavaClickHandler);
    connect(ui->edellinenButton,&QPushButton::clicked,this,&transactions::previousClickHandler);
    connect(ui->okButton,&QPushButton::clicked, this,&transactions::okClickHandler);
    networkManager = new QNetworkAccessManager(this);
}

transactions::~transactions()
{
    delete ui;
    qDebug()<<"Tilitapahtumat tuhottu";
}

void transactions::getLuottoTransactions()
{
    ui->tableWidget->raise(); //Siirretään taulukko dialogin päällimmäiseksi
    QString endpoint = environment::url() + "/tilitapahtumat/getByAsiakasLuotto/"+ asiakasid + "/" + offset;
    QNetworkRequest request((QUrl(endpoint)));
    qDebug() << endpoint;
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ webToken);
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}

void transactions::handleData(QString asiakas, QString token)
{
    asiakasid = asiakas;
    webToken = token.toUtf8();
}

void transactions::getPankkiTransactions()
{
    ui->tableWidget->raise(); //Siirretään taulukko dialogin päällimmäiseksi
    QString endpoint = environment::url() + "/tilitapahtumat/getByAsiakasPankki/"+ asiakasid + "/" + offset;
    QNetworkRequest request((QUrl(endpoint)));
    qDebug() << endpoint;
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ webToken);
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}

void transactions::handleResponse(QNetworkReply *reply)
{
    if(reply->error() != QNetworkReply::NoError){
        QMessageBox::critical(this,"Yhteysvirhe","Verkko kaatunut!");
        qDebug()<<reply->readAll();
    }
    else{
        response_data = reply->readAll();
        QJsonDocument jsonData = QJsonDocument::fromJson(response_data);
        QJsonArray jsonArray = jsonData.array();

        // Edellinen-nappi
        if(offset.toInt() < 10){
            ui->edellinenButton->setDisabled(true); // Ekalla sivulla disabloi
        }
        else{
            ui->edellinenButton->setDisabled(false);
        }

        // Seuraava-nappi
        if(jsonArray.size() < 10){
            ui->seuraavaButton->setDisabled(true); // Jos tuloksia vähemmän kuin 10, ei enää seuraavaa sivua
        }
        else{
            ui->seuraavaButton->setDisabled(false);
        }


        QJsonObject obj = jsonArray.at(0).toObject();
        QStringList otsikot = obj.keys(); // Otsikoiden nimet json objektin key-arvosta
        ui->tableWidget->setColumnCount(otsikot.size()); // Sarakkeiden määrä otsikoiden määrän mukaan
        ui->tableWidget->setHorizontalHeaderLabels(otsikot); // Asetetaan otsikot
        ui->tableWidget->setRowCount(jsonArray.size()); // Rivien määrä arrayn pituuden mukaan

        for (int i = 0; i < jsonArray.size(); ++i) { // Loop taulukoiden täyttöön
            QJsonObject obj = jsonArray.at(i).toObject(); // Json arvo takaisin objektiksi
            for (int j = 0; j < otsikot.size(); ++j) {
                QString key = otsikot[j]; // Otsikko
                if(key == "aika"){ // Jos avaimen arvo on aikaleima
                    QString dateString = obj.value(key).toString();
                    QDateTime date = QDateTime::fromString(dateString, Qt::ISODate);
                    QString formattedDate = date.toString("dd.MM.yyyy hh:mm");
                    QTableWidgetItem* item = new QTableWidgetItem(formattedDate);
                    ui->tableWidget->setItem(i, j, item);
                    //Muutetaan aikaleima järkevämpään muotoon ja asetetaan taulukkoon
                }
                else{ //Jos avaimen arvo on jokin muu kuin aikaleima, asetetaan se vain tavallisesti taulukkoon
                    QTableWidgetItem* item = new QTableWidgetItem(obj.value(key).toString());
                    ui->tableWidget->setItem(i, j, item);
                }
            }
        }
    }
    reply->deleteLater();
}

void transactions::seuraavaClickHandler()
{
    ui->tableWidget->clearContents();
    qint16 offsetInt = offset.toInt();
    offsetInt += 10;
    offset = QString::number(offsetInt);
    if(luottoMode){
        getLuottoTransactions();
    }
    else{
        getPankkiTransactions();
    }
}

void transactions::previousClickHandler()
{
    ui->tableWidget->clearContents();
    qint16 offsetInt = offset.toInt();
    offsetInt -= 10;
    offset = QString::number(offsetInt);
    if(luottoMode){
        getLuottoTransactions();
    }
    else{
        getPankkiTransactions();
    }
}

void transactions::okClickHandler()
{
    offset = "0";
    this->close();
}
