#include "UserDao.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

UserDao::UserDao(QSqlDatabase db)
    : m_db(db)
{
}

User UserDao::findByUsername(const QString &username) const
{
    User user;
    QSqlQuery query(m_db);
    query.prepare("SELECT id, username, password, role, created_at, last_login "
                  "FROM users WHERE username = ?");
    query.addBindValue(username);
    if (query.exec() && query.next()) {
        user.id = query.value(0).toInt();
        user.username = query.value(1).toString();
        user.passwordHash = query.value(2).toString();
        user.role = query.value(3).toString();
        user.createdAt = query.value(4).toDateTime();
        user.lastLogin = query.value(5).toDateTime();
    }
    return user;
}

QList<User> UserDao::findAll(int page, int pageSize) const
{
    QList<User> list;
    QSqlQuery query(m_db);
    query.prepare("SELECT id, username, password, role, created_at, last_login "
                  "FROM users ORDER BY id LIMIT ? OFFSET ?");
    query.addBindValue(pageSize);
    query.addBindValue((page - 1) * pageSize);
    if (query.exec()) {
        while (query.next()) {
            User u;
            u.id = query.value(0).toInt();
            u.username = query.value(1).toString();
            u.passwordHash = query.value(2).toString();
            u.role = query.value(3).toString();
            u.createdAt = query.value(4).toDateTime();
            u.lastLogin = query.value(5).toDateTime();
            list.append(u);
        }
    }
    return list;
}

int UserDao::totalCount() const
{
    QSqlQuery query(m_db);
    if (query.exec("SELECT COUNT(*) FROM users") && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

bool UserDao::insert(const User &user)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO users (username, password, role) VALUES (?, ?, ?)");
    query.addBindValue(user.username);
    query.addBindValue(user.passwordHash);
    query.addBindValue(user.role);
    return query.exec();
}

bool UserDao::updateLastLogin(int userId)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE users SET last_login = datetime('now','localtime') WHERE id = ?");
    query.addBindValue(userId);
    return query.exec();
}
