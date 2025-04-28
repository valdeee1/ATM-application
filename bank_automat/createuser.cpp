#include "createuser.h"
#include "ui_createuser.h"

CreateUser::CreateUser(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CreateUser)
{
    ui->setupUi(this);
    this->setWindowTitle("Käyttäjän luonti");
    qDebug() << "CreateUser luotu";
    pKeyboard = new Keyboard(this);
    connect(ui->etunimiLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->sukunimiLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->osoiteLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->puhLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->pin1Line,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->pin2Line,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->luottorajaLine,&CustomLineEdit::clicked,this,&CreateUser::openKeyboard);
    connect(ui->okButton,&QDialogButtonBox::clicked,this,&CreateUser::okButtonClickHandler);
    ui->pin1Line->setEchoMode(QLineEdit::Password);
    ui->pin2Line->setEchoMode(QLineEdit::Password);
}

CreateUser::~CreateUser()
{
    qDebug() << "CreateUser poistettu";
    delete ui;
}

void CreateUser::setSerialNum(QString n)
{
    serialnum = n;
}

void CreateUser::openKeyboard()
{
    // Kun teksikenttiä painetaan avataan näppäimistö

    if(pKeyboard->isActiveWindow()){
        return;
    }
    pKeyboard->clearClicked();
    CustomLineEdit * lineEdit = qobject_cast<CustomLineEdit *>(sender());
    if(lineEdit->objectName() == "pin1Line" || lineEdit->objectName() == "pin2Line")
    {
        pKeyboard->pinMode(true);
    }
    else
    {
        pKeyboard->pinMode(false);
    }
    connect(pKeyboard,&Keyboard::sendWord,lineEdit,&CustomLineEdit::setText);
    pKeyboard->exec();
    disconnect(pKeyboard,&Keyboard::sendWord,lineEdit,&CustomLineEdit::setText);
}

void CreateUser::okButtonClickHandler()
{
    if(ui->pin1Line->text() == ui->pin2Line->text())
    {
        if(valinta == 0)
        {
            // Jos luodaan pankki -ja luottotili molemmat

            bool filled =
            !ui->etunimiLine->text().isEmpty() &&
            !ui->sukunimiLine->text().isEmpty() &&
            !ui->osoiteLine->text().isEmpty() &&
            !ui->puhLine->text().isEmpty() &&
            !ui->pin1Line->text().isEmpty() &&
            !ui->pin2Line->text().isEmpty() &&
            !ui->luottorajaLine->text().isEmpty();

            if(!filled)
            {
                QMessageBox::information(this,"Tietoa puuttuu!","Täytä kaikki kentät!");
                return;
            }
            else
            {
                networkManager = new QNetworkAccessManager(this);
                QJsonObject obj;
                obj.insert("etunimi",ui->etunimiLine->text());
                obj.insert("sukunimi",ui->sukunimiLine->text());
                obj.insert("puhelinnumero",ui->puhLine->text());
                obj.insert("osoite",ui->osoiteLine->text());
                obj.insert("luottoraja",ui->luottorajaLine->text());
                obj.insert("pinkoodi",ui->pin1Line->text());
                obj.insert("sarjanumero",serialnum);
                obj.insert("ptilisaldo",0);
                obj.insert("ltilisaldo",0);
                QString endpoint = environment::url() + "/addclient/" + "addfullclient";
                QNetworkRequest request((QUrl(endpoint)));
                request.setRawHeader(QByteArray("Authorization"),"Bearer "+environment::admin_token());
                request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
                QNetworkReply *reply = networkManager->post(request,QJsonDocument(obj).toJson());
                connect(reply, &QNetworkReply::finished,this,[this,reply](){handleResponse(reply);});
            }

        }
        else if(valinta == 1)
        {
            // Jos luodaan vain pankkitili
          
            bool filled =
            !ui->etunimiLine->text().isEmpty() &&
            !ui->sukunimiLine->text().isEmpty() &&
            !ui->osoiteLine->text().isEmpty() &&
            !ui->puhLine->text().isEmpty() &&
            !ui->pin1Line->text().isEmpty() &&
            !ui->pin2Line->text().isEmpty();

            if(!filled)
            {
                QMessageBox::information(this,"Tietoa puuttuu!","Täytä kaikki kentät!");
                return;
            }
            else
            {
                networkManager = new QNetworkAccessManager(this);
                QJsonObject obj;
                obj.insert("etunimi",ui->etunimiLine->text());
                obj.insert("sukunimi",ui->sukunimiLine->text());
                obj.insert("puhelinnumero",ui->puhLine->text());
                obj.insert("osoite",ui->osoiteLine->text());
                obj.insert("pinkoodi",ui->pin1Line->text());
                obj.insert("sarjanumero",serialnum);
                obj.insert("ptilisaldo",0);
                QString endpoint = environment::url() + "/addclient/" + "addpankkiclient";
                QNetworkRequest request((QUrl(endpoint)));
                request.setRawHeader(QByteArray("Authorization"),"Bearer "+environment::admin_token());
                request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
                QNetworkReply *reply = networkManager->post(request,QJsonDocument(obj).toJson());
                connect(reply, &QNetworkReply::finished,this,[this,reply](){handleResponse(reply);});
            }
        }
        else
        {
            // Jos luodaan vain luottotili

            bool filled =
            !ui->etunimiLine->text().isEmpty() &&
            !ui->sukunimiLine->text().isEmpty() &&
            !ui->osoiteLine->text().isEmpty() &&
            !ui->puhLine->text().isEmpty() &&
            !ui->pin1Line->text().isEmpty() &&
            !ui->pin2Line->text().isEmpty() &&
            !ui->luottorajaLine->text().isEmpty();

            if(!filled)
            {
                QMessageBox::information(this,"Tietoa puuttuu!","Täytä kaikki kentät!");
                return;
            }
            else
            {
                networkManager = new QNetworkAccessManager(this);
                QJsonObject obj;
                obj.insert("etunimi",ui->etunimiLine->text());
                obj.insert("sukunimi",ui->sukunimiLine->text());
                obj.insert("puhelinnumero",ui->puhLine->text());
                obj.insert("osoite",ui->osoiteLine->text());
                obj.insert("luottoraja",ui->luottorajaLine->text());
                obj.insert("pinkoodi",ui->pin1Line->text());
                obj.insert("sarjanumero",serialnum);
                obj.insert("ltilisaldo",0);
                QString endpoint = environment::url() + "/addclient/addluottoclient";
                QNetworkRequest request((QUrl(endpoint)));
                request.setRawHeader(QByteArray("Authorization"),"Bearer "+environment::admin_token());
                request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
                QNetworkReply *reply = networkManager->post(request,QJsonDocument(obj).toJson());
                connect(reply, &QNetworkReply::finished,this,[this,reply](){handleResponse(reply);});
            }
        }
    }
    else
    {
        QMessageBox::information(this,"Virhe","PIN-koodit eivät täsmää!");
        return;
    }
}

void CreateUser::handleResponse(QNetworkReply *reply)
{
    // Rest api vastausten käsittely

    if(reply->error() != QNetworkReply::NoError)
    {
        QMessageBox::critical(this,"Virhe","Yhteysvirhe!");
    }
    else
    {
        QByteArray responseData = reply->readAll();
        if(responseData != "success")
        {
            QMessageBox::critical(this,"Virhe", "Käyttäjä on jo olemassa!");
        }
        else
        {
            QMessageBox::information(this,"Success","Käyttäjän luonti onnistui!");
        }
    }
    reply->deleteLater();
    networkManager->deleteLater();
    this->deleteLater();
}

void CreateUser::selectBoth()
{
    valinta = 0;
    ui->luottorajaLabel->setVisible(true);
    ui->luottorajaLine->setVisible(true);
}

void CreateUser::selectDebit()
{
    valinta = 1;
    ui->luottorajaLabel->setVisible(false);
    ui->luottorajaLine->setVisible(false);
}

void CreateUser::selectCredit()
{
    valinta = 2;
    ui->luottorajaLabel->setVisible(true);
    ui->luottorajaLine->setVisible(true);
}
