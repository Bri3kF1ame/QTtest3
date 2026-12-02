#include "loginwidget.h"
#include "dbmanager.h"

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QUuid>

LoginWidget::LoginWidget(QWidget *parent) : QWidget(parent)
{
    setWindowTitle(QStringLiteral("登录"));
    setFixedSize(480, 400);

    auto *title = new QLabel(QStringLiteral("欢迎使用诊疗测试系统"), this);
    title->setAlignment(Qt::AlignCenter);
    QFont f = title->font();
    f.setPointSize(18);
    f.setBold(true);
    title->setFont(f);

    m_user = new QLineEdit(this);
    m_user->setPlaceholderText(QStringLiteral("请输入用户名"));
    m_pass = new QLineEdit(this);
    m_pass->setEchoMode(QLineEdit::Password);
    m_pass->setPlaceholderText(QStringLiteral("请输入密码"));
    m_pass->setClearButtonEnabled(true);

    // 默认填入参考图中的测试账号，方便演示
    m_user->setText(QStringLiteral("admin"));
    m_pass->setText(QStringLiteral("123456"));

    m_status = new QLabel(this);
    m_status->setAlignment(Qt::AlignCenter);
    m_status->setStyleSheet(QStringLiteral("color:#c0392b;"));

    auto *loginBtn = new QPushButton(QStringLiteral("登录"), this);
    auto *regBtn   = new QPushButton(QStringLiteral("注册"), this);
    loginBtn->setDefault(true);
    loginBtn->setMinimumHeight(34);
    regBtn->setMinimumHeight(34);

    connect(loginBtn, &QPushButton::clicked, this, &LoginWidget::onLogin);
    connect(regBtn, &QPushButton::clicked, this, &LoginWidget::onRegister);
    connect(m_pass, &QLineEdit::returnPressed, this, &LoginWidget::onLogin);

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->setHorizontalSpacing(16);
    form->setVerticalSpacing(12);
    form->addRow(QStringLiteral("用户名："), m_user);
    form->addRow(QStringLiteral("密码："), m_pass);

    auto *btns = new QHBoxLayout;
    btns->addStretch();
    btns->addWidget(regBtn);
    btns->addWidget(loginBtn);
    btns->addStretch();

    auto *dev = new QLabel(QStringLiteral("开发者：学号 %1  姓名 %2")
                           .arg(QLatin1String(DEV_STUDENT_ID), QLatin1String(DEV_STUDENT_NAME)), this);
    dev->setAlignment(Qt::AlignCenter);
    dev->setStyleSheet(QStringLiteral("color:#666; font-size:10pt;"));

    auto *main = new QVBoxLayout(this);
    main->setContentsMargins(40, 24, 40, 24);
    main->setSpacing(12);
    main->addWidget(title);
    main->addSpacing(28);
    main->addLayout(form);
    main->addWidget(m_status);
    main->addLayout(btns);
    main->addStretch();
    main->addWidget(dev);
}

void LoginWidget::onLogin()
{
    const QString username = m_user->text().trimmed();
    const QString password = m_pass->text();

    if (username.isEmpty() || password.isEmpty()) {
        m_status->setText(QStringLiteral("用户名和密码不能为空"));
        return;
    }

    QSqlQuery q(DbManager::instance().database());
    q.prepare(QStringLiteral("SELECT ID, FULLNAME, PASSWORD FROM User WHERE USERNAME = ?"));
    q.addBindValue(username);
    if (!q.exec()) {
        m_status->setText(QStringLiteral("查询失败：") + q.lastError().text());
        return;
    }
    if (!q.next()) {
        m_status->setText(QStringLiteral("用户不存在，请先注册"));
        return;
    }
    if (q.value(2).toString() != password) {
        m_status->setText(QStringLiteral("密码错误，请重新输入"));
        return;
    }

    const QString userId   = q.value(0).toString();
    const QString fullName = q.value(1).toString();
    m_status->setText(QStringLiteral("登录成功，正在进入..."));
    DbManager::instance().logAction(userId, QStringLiteral("用户登录"));
    emit loginSucceeded(userId, fullName);
}

void LoginWidget::onRegister()
{
    const QString username = m_user->text().trimmed();
    const QString password = m_pass->text();
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("注册失败"),
                             QStringLiteral("请先填写用户名和密码。"));
        return;
    }

    QSqlQuery check(DbManager::instance().database());
    check.prepare(QStringLiteral("SELECT COUNT(*) FROM User WHERE USERNAME = ?"));
    check.addBindValue(username);
    check.exec();
    if (check.next() && check.value(0).toInt() > 0) {
        QMessageBox::warning(this, QStringLiteral("注册失败"), QStringLiteral("用户名已存在。"));
        return;
    }

    const QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    QString err;
    bool ok = DbManager::instance().exec(
        QStringLiteral("INSERT INTO User (ID,FULLNAME,USERNAME,PASSWORD) VALUES (?,?,?,?)"),
        QVariantList() << id << username << username << password, &err);
    if (!ok) {
        QMessageBox::critical(this, QStringLiteral("注册失败"), err);
        return;
    }
    QMessageBox::information(this, QStringLiteral("注册成功"),
                             QStringLiteral("账号 %1 已创建，请点击登录。").arg(username));
    m_status->setText(QStringLiteral("注册成功，请点击登录"));
}
