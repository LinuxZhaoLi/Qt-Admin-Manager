#include "LoginDialog.h"
#include "../service/AuthService.h"
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("用户登录");
    setFixedSize(360, 220);

    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);

    auto *btnLogin = new QPushButton("登录", this);
    connect(btnLogin, &QPushButton::clicked, this, &LoginDialog::onLogin);

    auto *formLayout = new QFormLayout;
    formLayout->addRow("用户名:", m_usernameEdit);
    formLayout->addRow("密  码:", m_passwordEdit);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(btnLogin);
}

void LoginDialog::onLogin()
{
    const QString username = m_usernameEdit->text().trimmed();
    const QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名和密码不能为空");
        return;
    }

    AuthService auth;
    if (auth.login(username, password)) {
        accept();
    } else {
        QMessageBox::critical(this, "登录失败", "用户名或密码错误");
    }
}
