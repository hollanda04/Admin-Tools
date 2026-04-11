#include "database.h"
#include <QDebug>
#include <QDir>
#include <QFileInfo>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent) {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

DatabaseManager::~DatabaseManager() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::initialize(const QString &dbPath) {
    m_db.setDatabaseName(dbPath);
    if (!m_db.open()) {
        qCritical() << "Failed to open database" << m_db.lastError().text();
        return false;
    }

    QSqlQuery q;
    bool success = q.exec(
        "CREATE TABLE IF NOT EXISTS hosts ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "host_type TEXT NOT NULL, "
        "ip_type TEXT NOT NULL, "
        "ipv4 TEXT, "
        "ipv6 TEXT, "
        "hostname TEXT NOT NULL)"
    );

    if (!success) {
        qCritical() << "Failed to create table" << q.lastError().text();
        return false;
    }

    return true;
}

bool DatabaseManager::addHost(const HostData &host) {
    QSqlQuery q;
    q.prepare("INSERT INTO hosts (host_type, ip_type, ipv4, ipv6, hostname) VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(host.hostType);
    q.addBindValue(host.ipType);
    q.addBindValue(host.ipv4);
    q.addBindValue(host.ipv6);
    q.addBindValue(host.hostname);
    return q.exec();
}

bool DatabaseManager::updateHost(const HostData &host) {
    QSqlQuery q;
    q.prepare("UPDATE hosts SET host_type=?, ip_type=?, ipv4=?, ipv6=?, hostname=? WHERE id=?");
    q.addBindValue(host.hostType);
    q.addBindValue(host.ipType);
    q.addBindValue(host.ipv4);
    q.addBindValue(host.ipv6);
    q.addBindValue(host.hostname);
    q.addBindValue(host.id);
    return q.exec();
}

bool DatabaseManager::removeHost(int id) {
    QSqlQuery q;
    q.prepare("DELETE FROM hosts WHERE id=?");
    q.addBindValue(id);
    return q.exec();
}

QVector<HostData> DatabaseManager::getAllHosts() {
    QVector<HostData> list;
    QSqlQuery q("SELECT id, host_type, ip_type, ipv4, ipv6, hostname FROM hosts");
    while (q.next()) {
        HostData h;
        h.id = q.value(0).toInt();
        h.hostType = q.value(1).toString();
        h.ipType = q.value(2).toString();
        h.ipv4 = q.value(3).toString();
        h.ipv6 = q.value(4).toString();
        h.hostname = q.value(5).toString();
        list.append(h);
    }
    return list;
}
