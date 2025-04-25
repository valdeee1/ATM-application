#ifndef BALANCE_H
#define BALANCE_H

#include <QDialog>

namespace Ui {
class Balance;
}

class Balance : public QDialog
{
    Q_OBJECT

public:
    explicit Balance(QWidget *parent = nullptr);
    ~Balance();
    void showBalance(QString);
    void showLuottoraja(QString);
    void Luottoraja(bool);

private:
    Ui::Balance *ui;

private slots:
    void returnHandler();


};

#endif // BALANCE_H
