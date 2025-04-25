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
#include <QMessageBox>
#include <QTimer>
#include "environment.h"
#include <QDateTime>

namespace Ui {
class Transactions;
}

class Transactions : public QDialog
{
    Q_OBJECT

public:
    explicit Transactions(QWidget *parent = nullptr);
    ~Transactions();
    void getPankkiTransactions();
    void getLuottoTransactions();
    bool luottoMode;

public slots:
    void handleData(QString, QString);

private slots:
    void handleResponse(QNetworkReply *);
    void seuraavaClickHandler();
    void previousClickHandler();

private:
    Ui::Transactions *ui;
    QString asiakasid;
    QByteArray webToken;
    QNetworkAccessManager *networkManager;
    QByteArray response_data;
    QJsonObject data;
    QString offset = "0";
    void okClickHandler();
};

#endif // transactions_H
