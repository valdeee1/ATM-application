#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QtNetwork>
#include "environment.h"
#include "balance.h"
#include "numpad.h"
namespace Ui {
class Dashboard;
}

class Dashboard : public QMainWindow
{
    Q_OBJECT

public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard();

private:
    Ui::Dashboard *ui;
    Numpad *pNumpad;
    QNetworkAccessManager *networkManager;
    QNetworkReply *reply;
    QByteArray response_data;
    QByteArray webToken;
    QString asiakasid;
    double saldoChange;
    QString pankkitiliid, korttiid;

public slots:
    void handleWebToken(QByteArray);
    void handleData(QString, QString, QString);

private slots:
    void balanceClickHandler();
    void withdrawClickHandler();
    void transferClickHandler();
    void transactionsClickHandler();
    void logoutClickHandler();
    void handleResponse();
    void withdrawTransfer(QString);
    void showResult();
signals:
    void logout();
};

#endif // DASHBOARD_H
