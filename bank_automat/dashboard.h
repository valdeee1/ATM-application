#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QtNetwork>
#include <QTimer>
#include "environment.h"
#include "balance.h"
#include <QMessageBox>
#include "numpad.h"
#include "withdraw.h"
#include "transactions.h"

namespace Ui {
class Dashboard;
}

class Dashboard : public QMainWindow
{
    Q_OBJECT

public:
    Ui::Dashboard *ui;
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard();
    bool luottoMode;

private:
    Numpad *pNumpad;
    QNetworkAccessManager *networkManager;
    transactions *siirrot;
    QTimer *pTimer;
    QByteArray response_data;
    QByteArray webToken;
    QString asiakasid;
    QString saldo;
    double sum;
    double luottoraja;
    int pankkitiliid, korttiid, luottotiliid;
    void updateTilitapahtuma(QString, double);
    void resetTimer();

public slots:
    void handleData(QString, QString, QString, QByteArray);

private slots:
    void balanceClickHandler();
    void withdrawClickHandler();
    void transactionsClickHandler();
    void logoutClickHandler();
    void luottorajaClickHandler();
    void handleResponse(QNetworkReply *reply);
    void withdrawTransfer(QString);
    void showResult(QNetworkReply *reply);
    void timeOutHandler();
signals:
    void logout();
    void sendToTransactions(QString, QString);
};

#endif // DASHBOARD_H
