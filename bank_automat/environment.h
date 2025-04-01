#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H
#include <QString>

class environment
{
public:
    environment();
    QString static url();
    void setWebToken(QString);
    QString getWebToken();

private:
    QString webToken;
};

#endif // ENVIRONMENT_H
