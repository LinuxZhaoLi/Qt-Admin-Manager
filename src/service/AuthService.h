#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include <QString>

class AuthService {
public:
    bool login(const QString &username, const QString &password);
    QString currentUser() const;
    QString currentRole() const;

private:
    QString m_currentUser;
    QString m_currentRole;
};

#endif // AUTHSERVICE_H
