#ifndef MODELS_H
#define MODELS_H

#include <QString>

struct HostData {
    int id = -1;
    QString hostType;
    QString ipType;
    QString ipv4;
    QString ipv6;
    QString hostname;
};

#endif 
