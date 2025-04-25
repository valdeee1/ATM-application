#ifndef CREATEUSER_H
#define CREATEUSER_H

#include "keyboard.h"
#include <QDialog>
#include "keyboard.h"
#include "environment.h"
#include <QFocusEvent>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>

namespace Ui {
class CreateUser;
}

class CreateUser : public QDialog
{
    Q_OBJECT

public:
    explicit CreateUser(QWidget *parent = nullptr);
    ~CreateUser();
    void setSerialNum(QString);

public slots:
    void selectBoth();
    void selectDebit();
    void selectCredit();

private slots:
    void openKeyboard();
    void okButtonClickHandler();
    void handleResponse(QNetworkReply*);

private:
    Ui::CreateUser *ui;
    Keyboard *pKeyboard;
    int valinta;
    QNetworkAccessManager * networkManager;
    QString serialnum;

};

#endif // CREATEUSER_H
