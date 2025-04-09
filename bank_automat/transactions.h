#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include <QDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QtNetwork>
#include "environment.h"

namespace Ui {
class transactions;
}

class transactions : public QDialog
{
    Q_OBJECT

public:
    explicit transactions(QWidget *parent = nullptr);
    ~transactions();

public slots:
    void handleData(QString, QString);

private slots:
    void handleResponse(QNetworkReply *);

private:
    Ui::transactions *ui;
    void getTransactions();
    QString asiakasid;
    QByteArray webToken;
    QNetworkAccessManager *networkManager;
    QByteArray response_data;
    QJsonObject data;
    QTableWidget *table;
};

#endif // TRANSACTIONS_H
