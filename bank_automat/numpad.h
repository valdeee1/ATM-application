#ifndef NUMPAD_H
#define NUMPAD_H

#include <QDialog>
#include <QTimer>
#include <QMessageBox>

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
    void disableTimer();
    void closeEvent(QCloseEvent *event) override;

signals:
    void setPIN(QString);

private:
    QString pin;
    Ui::Numpad *ui;
    QTimer *timer;


private slots:
    void numberClickHandler();
    void clrClickHandler();
    void okClickHandler();
    void handleTimeout();
};

#endif // NUMPAD_H
