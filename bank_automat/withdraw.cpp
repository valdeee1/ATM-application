#include "withdraw.h"
#include "ui_withdraw.h"

withdraw::withdraw(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::withdraw)
{
    ui->setupUi(this);
    this->setWindowTitle("Nosta rahaa");
    pNumpad = new Numpad(this);
    pNumpad->disableTimer();
    connect(pNumpad, &Numpad::setPIN, this,&withdraw::otherSumHandler);
    connect(ui->tenButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->twentyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->fiftyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->sixtyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->eightyButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->hundredButton, &QPushButton::clicked,this,&withdraw::sumHandler);
    connect(ui->otherButton, &QPushButton::clicked, this, &withdraw::otherHandler);
    connect(ui->takaisinButton, &QPushButton::clicked, this, [this] () {this->reject();});
}

withdraw::~withdraw()
{
    delete ui;
}

void withdraw::sumHandler()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button) return;

    QString value = button->text();
  
    auto confirmation = QMessageBox::question(this,"Rahan nosto","Haluatko varmasti nostaa " + value + " euroa rahaa?",
                QMessageBox::Yes | QMessageBox::No);
    if(confirmation == QMessageBox::Yes){
        emit setSum(value);
    }
    else {
        return;
    }
    this->reject();
}



void withdraw::otherHandler()
{
    pNumpad->exec();
}

void withdraw::otherSumHandler(QString sum)
{

    if(sum.toInt() % 10 == 0 && sum.toInt() != 0){ // Tarkistetaan voiko summan nostaa
        auto confirmation = QMessageBox::question(this,"Rahan nosto","Haluatko varmasti nostaa " + sum + " euroa rahaa?",
                                                  QMessageBox::Yes | QMessageBox::No);
        if(confirmation == QMessageBox::Yes){
            emit setSum(sum);
        }
        else {
            return;
        }
        pNumpad->close();
        pNumpad->deleteLater();
        this->reject();
    }
    else{
        QMessageBox::warning(this, "Varoitus", "Summaa ei voida nostaa!");
    }
}

void withdraw::withdrawValue(QString s)
{
    emit setSum(s);
}


