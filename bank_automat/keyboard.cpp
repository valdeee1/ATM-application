#include "keyboard.h"
#include "ui_keyboard.h"

Keyboard::Keyboard(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Keyboard)
{
    ui->setupUi(this);
    connect(ui->aButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->bButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->cButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->dButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->eButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->fButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->gButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->hButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->iButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->jButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->kButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->lButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->mButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->nButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->oButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->pButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->qButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->rButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->sButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->tButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->uButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->vButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->wButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->xButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->yButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->zButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->ruoButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->eaButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->eoButton, &QPushButton::clicked, this, &Keyboard::letterClicked);
    connect(ui->clearButton, &QPushButton::clicked, this, &Keyboard::clearClicked);
    connect(ui->capsButton, &QPushButton::clicked, this, &Keyboard::capsClicked);
    connect(ui->enterButton, &QPushButton::clicked, this, &Keyboard::enterClicked);
    capsLock = false;
    this->resize(950, 200);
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
    this->deleteLater(); //Debugaamisen ajaksi tässä delete, ettei aina tarvi erikseen sammuttaa
}

void Keyboard::clearClicked()
{
    ui->lineEdit->clear();
}

void Keyboard::capsClicked()
{
    capsLock = !capsLock;
}


