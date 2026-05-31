#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::initialize(const QString &dbPath)
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qCritical() << "数据库打开失败:" << m_db.lastError().text();
        return false;
    }

    QSqlQuery query(m_db);
    query.exec(
        "CREATE TABLE IF NOT EXISTS users ("
        "  id         INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  username   TEXT    NOT NULL UNIQUE,"
        "  password   TEXT    NOT NULL,"
        "  role       TEXT    NOT NULL DEFAULT 'viewer',"
        "  created_at TEXT    NOT NULL DEFAULT (datetime('now','localtime')),"
        "  last_login TEXT"
        ")"
    );
    query.exec(
        "CREATE TABLE IF NOT EXISTS operation_logs ("
        "  id         INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id    INTEGER,"
        "  action     TEXT    NOT NULL,"
        "  detail     TEXT,"
        "  created_at TEXT    NOT NULL DEFAULT (datetime('now','localtime')),"
        "  FOREIGN KEY(user_id) REFERENCES users(id)"
        ")"
    );

    return true;
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}
