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

private:
    Ui::TypeChoose *ui;
private slots:
   void SelectionHandler();
};

#endif // TYPECHOOSE_H
