#include "AuthService.h"
#include "../dao/UserDao.h"
#include "../dao/DatabaseManager.h"
#include <QCryptographicHash>

bool AuthService::login(const QString &username, const QString &password)
{
    UserDao dao(DatabaseManager::instance().database());
    User user = dao.findByUsername(username);

    if (user.id == 0) {
        return false;
    }

    const QByteArray hash = QCryptographicHash::hash(
        password.toUtf8(), QCryptographicHash::Sha256);
    if (user.passwordHash != hash.toHex()) {
        return false;
    }

    dao.updateLastLogin(user.id);
    m_currentUser = user.username;
    m_currentRole = user.role;
    return true;
}

QString AuthService::currentUser() const
{
    return m_currentUser;
}

QString AuthService::currentRole() const
{
    return m_currentRole;
}
