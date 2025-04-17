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

private:
    Ui::Keyboard *ui;
    bool capsLock;
private slots:
    void letterClicked();
    void enterClicked();
    void clearClicked();
    void capsClicked();
signals:
    void sendWord(QString);
};

#endif // KEYBOARD_H
