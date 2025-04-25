#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDebug>
#include <QMainWindow>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QtNetwork>
#include "createuser.h"
#include "dashboard.h"
#include "numpad.h"
#include "rfid.h"
#include "typechoose.h"
#include "environment.h"
#include "showcardprompt.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QNetworkAccessManager *networkManager;
    Numpad * pNumpad;
    Rfid * ptrRfid;
    CreateUser * pCreateUser;
    ShowCardPrompt* Prompt;
    QString pin;
    QNetworkReply *reply;
    QByteArray response_data;
    Dashboard * dashboard;
    QString serialnum;
    QByteArray webToken;

signals:
    void sendData(QString, QString, QString, QByteArray);
    void rfidHandleLogout();

public slots:
    void handlePIN(QString);
    void onCloseNumpad();
    void loginSlot(QNetworkReply *reply);
    void logoutHandler();
    void openDashboard();
    void openLuottoDashboard();
    void spawnWindow(QString);
    void readerConnectHandler();
    void openCreateUser();


private slots:


};
#endif // MAINWINDOW_H
