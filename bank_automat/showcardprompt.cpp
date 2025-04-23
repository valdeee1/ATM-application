#include "showcardprompt.h"
#include "ui_showcardprompt.h"

ShowCardPrompt::ShowCardPrompt(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ShowCardPrompt)
{
    ui->setupUi(this);
}

ShowCardPrompt::~ShowCardPrompt()
{
    qDebug() << "Prompt tuhottu";
    delete ui;
}
