#ifndef USERDAO_H
#define USERDAO_H

#include <QList>
#include <QSqlDatabase>
#include "../model/User.h"

class UserDao {
public:
    explicit UserDao(QSqlDatabase db);

    User findByUsername(const QString &username) const;
    QList<User> findAll(int page, int pageSize) const;
    int totalCount() const;
    bool insert(const User &user);
    bool updateLastLogin(int userId);

private:
    QSqlDatabase m_db;
};

#endif // USERDAO_H
