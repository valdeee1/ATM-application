#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <QDialog>

namespace Ui {
class Keyboard;
}

class Keyboard : public QDialog
{
    Q_OBJECT

public:
    explicit Keyboard(QWidget *parent = nullptr);
    ~Keyboard();
    void pinMode(bool);

public slots:
    void clearClicked();

private:
    Ui::Keyboard *ui;
    bool capsLock;
    QList<QPushButton*> letterButtons;

private slots:
    void letterClicked();
    void enterClicked();
    void capsClicked();
signals:
    void sendWord(QString);
};

#endif // KEYBOARD_H
