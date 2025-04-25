#ifndef TYPECHOOSE_H
#define TYPECHOOSE_H

#include <QDialog>

namespace Ui {
class TypeChoose;
}

class TypeChoose : public QDialog
{
    Q_OBJECT

public:
    explicit TypeChoose(QWidget *parent = nullptr);
    ~TypeChoose();
    void creatingUser(bool);

private:
    Ui::TypeChoose *ui;
    void closeEvent(QCloseEvent* event) override;

private slots:
   void SelectionHandler();

signals:
    void debitSignal();
    void creditSignal();
    void bothSignal();
};

#endif // TYPECHOOSE_H
