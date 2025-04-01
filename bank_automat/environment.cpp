#include "environment.h"

environment::environment() {}

QString environment::url()
{
    return "http://localhost:3000";
}

void environment::setWebToken(QString w)
{
    webToken = w;
}

QString environment::getWebToken()
{
    return webToken;
}
