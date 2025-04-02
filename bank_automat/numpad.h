#ifndef NUMPAD_H
#define NUMPAD_H

#include <QDialog>

namespace Ui {
class Numpad;
}

class Numpad : public QDialog
{
    Q_OBJECT

public:
    explicit Numpad(QWidget *parent = nullptr);
    QString card_id;
    ~Numpad();
    void setLabel(QString);

signals:
    void setPIN(QString);

private:
    QString pin;
    Ui::Numpad *ui;



private slots:
    void numberClickHandler();
    void clrClickHandler();
    void okClickHandler();
};

#endif // NUMPAD_H
