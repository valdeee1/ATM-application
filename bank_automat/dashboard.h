#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QtNetwork>
#include "environment.h"
#include "balance.h"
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
    QNetworkAccessManager *networkManager;
    QNetworkReply *reply;
    QByteArray response_data;
    QByteArray webToken;
    QString asiakasid;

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
signals:
    void logout();
};

#endif // DASHBOARD_H
