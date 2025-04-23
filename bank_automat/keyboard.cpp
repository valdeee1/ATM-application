#include "keyboard.h"
#include "ui_keyboard.h"

Keyboard::Keyboard(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Keyboard)
{
    ui->setupUi(this);
    letterButtons = {
        ui->aButton, ui->bButton, ui->cButton, ui->dButton, ui->eButton, ui->fButton,
        ui->gButton, ui->hButton, ui->iButton, ui->jButton, ui->kButton, ui->lButton,
        ui->mButton, ui->nButton, ui->oButton, ui->pButton, ui->qButton, ui->rButton,
        ui->sButton, ui->tButton, ui->uButton, ui->vButton, ui->wButton, ui->xButton,
        ui->yButton, ui->zButton, ui->ruoButton, ui->eaButton, ui->eoButton, ui->space,
        ui->oneButton, ui->twoButton, ui->threeButton, ui->fourButton, ui->fiveButton,
        ui->sixButton, ui->sevenButton, ui->eightButton, ui->nineButton, ui->zeroButton
    };

    for(QPushButton* btn : letterButtons){
        connect(btn,&QPushButton::clicked,this,&Keyboard::letterClicked);
    }
    connect(ui->clearButton, &QPushButton::clicked, this, &Keyboard::clearClicked);
    connect(ui->capsButton, &QPushButton::clicked, this, &Keyboard::capsClicked);
    connect(ui->enterButton, &QPushButton::clicked, this, &Keyboard::enterClicked);
    capsLock = true;
    this->resize(950,200);
}

Keyboard::~Keyboard()
{
    delete ui;
}

void Keyboard::letterClicked()
{
    QPushButton * button = qobject_cast<QPushButton *>(sender());
    QString letterName = button->text();
    qDebug()<<letterName;
    if(capsLock){
        letterName = letterName.toUpper();
    }
    QString showLetter = ui->lineEdit->text();
        if(letterName == "ä")
        {
        showLetter = showLetter + "ä";
        }
        else if(letterName == "ö")
        {
        showLetter = showLetter + "ö";
        }
        else if(letterName == "å")
        {
        showLetter = showLetter + "å";
        }
        else if(letterName == "_"){
        showLetter = showLetter + " ";
        }
        else{
        showLetter = showLetter + letterName;
        }
        ui->lineEdit->setText(showLetter);

}

void Keyboard::enterClicked()
{
    emit sendWord(ui->lineEdit->text());
    qDebug()<<"lähetetty:"<<ui->lineEdit->text();

    this->accept();
}

void Keyboard::clearClicked()
{
    ui->lineEdit->clear();
}

void Keyboard::capsClicked()
{
    capsLock = !capsLock;
    for (QPushButton* btn : letterButtons) {
        QString currentText = btn->text();
        btn->setText(capsLock ? currentText.toUpper() : currentText.toLower());
    }
}


