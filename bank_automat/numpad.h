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

signals:
    void setToken(QString);

private:
    Ui::Numpad *ui;
    QString pin;


private slots:
    void numberClickHandler();
    void clrClickHandler();
    void okClickHandler();
};

#endif // NUMPAD_H
