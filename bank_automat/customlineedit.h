// CustomLineEdit.h
#ifndef CUSTOMLINEEDIT_H
#define CUSTOMLINEEDIT_H

#include <QLineEdit>

class CustomLineEdit : public QLineEdit {
    Q_OBJECT
public:
    explicit CustomLineEdit(QWidget *parent = nullptr) : QLineEdit(parent) {}

protected:
    void mousePressEvent(QMouseEvent *event) override {
        QLineEdit::mousePressEvent(event);
        emit clicked();
    }

signals:
    void clicked();
};

#endif // CUSTOMLINEEDIT_H
