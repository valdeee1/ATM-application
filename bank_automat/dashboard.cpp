#include "dashboard.h"
#include "ui_dashboard.h"

Dashboard::Dashboard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Dashboard)
{
    qDebug() << "Dashboard luotu";
    ui->setupUi(this);
    networkManager = new QNetworkAccessManager(this);
    pTimer = new QTimer(this);
    siirrot = new transactions(this);
    resetTimer();
    connect(pTimer,&QTimer::timeout,this, &Dashboard::timeOutHandler);
    connect(this,&Dashboard::sendToTransactions, siirrot, &transactions::handleData);
    connect(ui->balanceButton,&QPushButton::clicked,this, &Dashboard::balanceClickHandler);
    connect(ui->withdrawButton,&QPushButton::clicked,this, &Dashboard::withdrawClickHandler);
    connect(ui->transactionsButton,&QPushButton::clicked,this, &Dashboard::transactionsClickHandler);
    connect(ui->logoutButton,&QPushButton::clicked,this, &Dashboard::logoutClickHandler);
    connect(ui->luottoWithdrawButton,&QPushButton::clicked,this,&Dashboard::withdrawClickHandler);
    connect(ui->luottoSaldo,&QPushButton::clicked,this,&Dashboard::balanceClickHandler);
    connect(ui->LuottorajaButton,&QPushButton::clicked,this,&Dashboard::luottorajaClickHandler);
    connect(ui->luottoTransactionsButton,&QPushButton::clicked,this,&Dashboard::transactionsClickHandler);
}

Dashboard::~Dashboard()
{
    delete ui;
    qDebug()<<"Dashboard tuhottu";
}

void Dashboard::handleData(QString etunimi, QString sukunimi, QString idasiakas, QByteArray token){
    webToken = token;
    asiakasid = idasiakas;
    emit sendToTransactions(idasiakas, token);
    qDebug()<<"Saatu asiakasid: "<<asiakasid;
    QString teksti = "Tervetuloa "+etunimi + " " + sukunimi;
    ui->tervetuliaistoivotustekstinpatkalabelillatoteutettu->setText(teksti); // NONIIN
}


//saldo napin handler
void Dashboard::balanceClickHandler()
{
    resetTimer();
    QPushButton * button = qobject_cast<QPushButton *>(sender());
    QString get_endpoint;
    if(button->objectName() == "luottoSaldo"){
        get_endpoint = environment::url() + "/luottotili" + "/" + asiakasid;
    }
        else
        {
            get_endpoint = environment::url() + "/pankkitili" + "/" + asiakasid;
        }
    QNetworkRequest request((QUrl(get_endpoint)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("slotName", "balanceClickHandler");
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}

//siirto napin handler
void Dashboard::withdrawClickHandler()
{
    resetTimer();
    // Haetaan ensimmäiseksi tilillä jo oleva saldo
    QString getSaldo;
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if(button->objectName() == "luottoWithdrawButton"){
        getSaldo = environment::url() + "/luottotili/" + asiakasid;
    }
        else
        {
            getSaldo = environment::url() + "/pankkitili/" + asiakasid;
        }
    QNetworkRequest request((QUrl(getSaldo)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("slotName", "withdrawClickHandler");
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}


//tilitapahtumat napin handler
void Dashboard::transactionsClickHandler()
{
    resetTimer();
    if(luottoMode)
    {
        siirrot->luottoMode = true;
        siirrot->getLuottoTransactions();
    }
        else{
            siirrot->luottoMode = false;
            siirrot->getPankkiTransactions();
        }
    siirrot->show();
}

//uloskirjautumis napin handler
void Dashboard::logoutClickHandler()
{
    emit logout();
}

void Dashboard::luottorajaClickHandler()
{
    resetTimer();
    QString getLuottoraja = environment::url() + "/luottotili/luottoraja/" + asiakasid;
    QNetworkRequest request((QUrl(getLuottoraja)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("slotName", "luottorajaClickHandler");
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}

void Dashboard::handleResponse(QNetworkReply *reply)
{
    if(reply->error() != QNetworkReply::NoError)
    {
        QMessageBox::critical(this,"Yhteysvirhe","Verkko kaatunut!");
    }
        else
        {
            response_data = reply->readAll(); // Luetaan vastaus API:lta
            if(reply->property("slotName").toString() == "balanceClickHandler"){
                QJsonDocument data = QJsonDocument::fromJson(response_data);
                QJsonObject responseJson = data.object();
                QString saldo = responseJson["saldo"].toString();
                qDebug()<<saldo;
                Balance *dialog = new Balance(this);
                dialog->showBalance(saldo);
                dialog->exec();
                dialog->deleteLater();
                pTimer->start(30000);
                }
                else if(reply->property("slotName").toString() == "withdrawClickHandler")
                {
                    // Puretaan data muuttujiin ja avataan dialogi nostamista varten
                        QJsonDocument data = QJsonDocument::fromJson(response_data);
                        QJsonObject responseJson = data.object();
                        qDebug() << responseJson;
                        if(responseJson.keys().contains("idluottotili") == true){ // Jos pyyntö tulee luottotililtä otetaan talteen myös luottoraja
                            QString temp = responseJson["luottoraja"].toString();
                            luottoraja = temp.toDouble();
                            luottotiliid = responseJson["idluottotili"].toInt();
                        }
                            else{
                                pankkitiliid = responseJson["idpankkitili"].toInt();
                            }
                    saldo = responseJson["saldo"].toString();
                    korttiid = responseJson["idkortti"].toInt();
                    withdraw *pWithdraw = new withdraw(this);
                    connect(pWithdraw,&withdraw::setSum,this,&Dashboard::withdrawTransfer); // Dialogista tuleva signaali kytketään
                    pWithdraw->exec();
                    pTimer->start(30000);
                    pWithdraw->deleteLater();
                }
                else if(reply->property("slotName").toString() == "luottorajaClickHandler")
                {

                        QJsonDocument data = QJsonDocument::fromJson(response_data);
                        QJsonObject responseJson = data.object();
                        QString luottoraja = responseJson["luottoraja"].toString();
                        qDebug()<<luottoraja;
                        Balance *dialog = new Balance(this);
                        dialog->showLuottoraja(luottoraja);
                        dialog->exec();
                        dialog->deleteLater();
                        pTimer->start(30000);

                }
                else if(reply->property("slotName").toString() == "updateTilitapahtumat"){
                    qDebug()<<"Tilitapahtumat päivitetty";
                }
                    else
                    {
                        qDebug()<<"Virhe slottia valitessa";
                    }
}

    reply->deleteLater();
}

void Dashboard::withdrawTransfer(QString s)
{
    // Muutetaan saldo ja summanmuutos desimaaleiksi
    sum = s.toDouble();
    double saldoDouble = saldo.toDouble();

    // Tarkastetaan ettei tili mene miinukselle
    if(luottoMode && (saldoDouble + luottoraja) - sum < 0){
            QMessageBox::warning(this,"Varoitus","Luottoraja ei riitä!");
            return;
        }
    if(!luottoMode && saldoDouble - sum < 0){
        qDebug()<<"Ei tarpeeksi rahaa";
        qDebug()<<"Summa: "<<saldo<<"nostettava määrä: "<<sum;
        QMessageBox::warning(this, "Varoitus", "Saldo ei riitä!");
        return;
    }
    // Tehdään saldon vähennys ja pakataan data takaisin JSON-muotoon ja lähetetään
    // http-pyyntö
    saldoDouble -= sum;
    QJsonObject newData;
    QString put_endpoint;
    if(luottoMode){
        newData.insert("idluottotili", luottotiliid);
        newData.insert("luottoraja", luottoraja);
        put_endpoint = environment::url() + "/luottotili/" + asiakasid;
    }
    else{
        newData.insert("idpankkitili", pankkitiliid);
        put_endpoint = environment::url() + "/pankkitili/" + asiakasid;
    }
    newData.insert("saldo", saldoDouble);
    newData.insert("idkortti", korttiid);
    newData.insert("idasiakas",asiakasid);
    QNetworkRequest request((QUrl(put_endpoint)));
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply *reply = networkManager->put(request,QJsonDocument(newData).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { showResult(reply); });
}

void Dashboard::showResult(QNetworkReply *reply)
{
    response_data = reply->readAll(); // Luetaan vastaus
    qDebug()<<response_data;

    // Onnistunut nosto
    if(response_data == "1"){
        qDebug()<<"Nosto onnistui";
        QMessageBox::information(this, "Nosto", "Nosto onnistui!");
        updateTilitapahtuma(sum);
        pTimer->start(30000);
    }
    //Epäonnistunut nosto
    else{
        qDebug()<<"Nosto epäonnistui";
        QMessageBox::warning(this, "Nosto", "Nosto epäonnistui!");
    }
    reply->deleteLater();
}
void Dashboard::updateTilitapahtuma(double amount)
{
    QJsonObject newData;
    if(luottoMode){
        newData.insert("idluottotili",luottotiliid);
    }
    else{
        newData.insert("idpankkitili", pankkitiliid);
    }
    newData.insert("tilitapahtuma", "nosto");
    newData.insert("maara", amount); // Syötetään data Json-objektiin
    QString endpoint = environment::url() + "/tilitapahtumat"; //Määritetään URL
    QNetworkRequest request((QUrl(endpoint))); // Luodaan http-pyyntö
    request.setRawHeader(QByteArray("Authorization"), "Bearer "+ QByteArray(webToken)); //Laitetaan webtoken mukaan
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json"); //Määritetään vietävän tiedon tietotyyppi (Json)
    QNetworkReply *reply = networkManager->post(request, QJsonDocument(newData).toJson()); // Tehdään pyyntö
    reply->setProperty("slotName", "updateTilitapahtumat"); // Asetetaan pyynnön lähettäjäksi tämä metodi
    //Yhdistetään http-pyynnön valmistuminen handleResponse-funktioon lambda-funktiolla
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleResponse(reply); });
}

void Dashboard::resetTimer()
{
    pTimer->setSingleShot(true);
    pTimer->start(30000);
}

void Dashboard::timeOutHandler()
{
    QMessageBox::information(this,"Kirjataan ulos","Olet ollut liian kauan tekemättä mitään!");
    logoutClickHandler();
}

