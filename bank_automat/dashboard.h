#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>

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
private slots:
    void balanceClickHandler();
    void withdrawCLickHandler();
    void transferCLickHandler();
    void transactionsCLickHandler();
    void logoutClickHandler();
signals:
    void logout();
};

#endif // DASHBOARD_H
