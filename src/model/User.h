#ifndef USER_H
#define USER_H

#include <QString>
#include <QDateTime>

struct User {
    int id = 0;
    QString username;
    QString passwordHash;
    QString role;       // "admin" | "operator" | "viewer"
    QDateTime createdAt;
    QDateTime lastLogin;
};

#endif // USER_H
