#include "dashboard.h"
#include "ui_dashboard.h"

Dashboard::Dashboard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Dashboard)
{
    ui->setupUi(this);
    //connectit napeille
    connect(ui->balanceButton,&QPushButton::clicked,this, &Dashboard::balanceClickHandler);
    connect(ui->withdrawButton,&QPushButton::clicked,this, &Dashboard::withdrawClickHandler);
    connect(ui->transferButton,&QPushButton::clicked,this, &Dashboard::transferClickHandler);
    connect(ui->transactionsButton,&QPushButton::clicked,this, &Dashboard::transactionsClickHandler);
    connect(ui->logoutButton,&QPushButton::clicked,this, &Dashboard::logoutClickHandler);
}

Dashboard::~Dashboard()
{
    delete ui;
}

//saldo napin handler
void Dashboard::balanceClickHandler()
{
    qDebug() << "Balance button clicked!";
}

//siirto napin handler
void Dashboard::withdrawClickHandler()
{
    qDebug() << "Withdraw button clicked!";
}

//siirto napin handler
void Dashboard::transferClickHandler()
{
    qDebug() << "Transfer button clicked!";
}

//tilitapahtumat napin handler
void Dashboard::transactionsClickHandler()
{
    qDebug() << "Transactions button clicked!";
}

//uloskirjautumis napin handler
void Dashboard::logoutClickHandler()
{
    emit logout();
    this->close();
}
