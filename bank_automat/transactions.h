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
class transactions;
}

class transactions : public QDialog
{
    Q_OBJECT

public:
    explicit transactions(QWidget *parent = nullptr);
    ~transactions();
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
    Ui::transactions *ui;
    QString asiakasid;
    QByteArray webToken;
    QNetworkAccessManager *networkManager;
    QByteArray response_data;
    QJsonObject data;
    QString offset = "0";
    void okClickHandler();
};

#endif // TRANSACTIONS_H
