#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVector>
#include "models.h"

class DatabaseManager : public QObject {
    Q_OBJECT
public:
    static DatabaseManager& instance();
    bool initialize(const QString &dbPath);

    bool addHost(const HostData &host);
    bool updateHost(const HostData &host);
    bool removeHost(int id);
    QVector<HostData> getAllHosts();

private:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();
    QSqlDatabase m_db;
};

#endif 
