#ifndef SHOWCARDPROMPT_H
#define SHOWCARDPROMPT_H

#include <QDialog>

namespace Ui {
class ShowCardPrompt;
}

class ShowCardPrompt : public QDialog
{
    Q_OBJECT

public:
    explicit ShowCardPrompt(QWidget *parent = nullptr);
    ~ShowCardPrompt();

private:
    Ui::ShowCardPrompt *ui;
};

#endif // SHOWCARDPROMPT_H
