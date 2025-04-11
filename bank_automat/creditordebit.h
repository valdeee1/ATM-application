#ifndef CREDITORDEBIT_H
#define CREDITORDEBIT_H

#include <QDialog>

namespace Ui {
class CreditOrDebit;
}

class CredirOrDebit : public QDialog
{
    Q_OBJECT

public:
    explicit CredirOrDebit(QWidget *parent = nullptr);
    ~CredirOrDebit();

private:
    Ui::CredirOrDebit *ui;
};

#endif // CREDITORDEBIT_H
