#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>

class QLineEdit;
class QLabel;

// 登录界面：用户名/密码校验、注册、显示开发者信息
class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);

signals:
    void loginSucceeded(const QString &userId, const QString &fullName);

private slots:
    void onLogin();
    void onRegister();

private:
    QLineEdit *m_user;
    QLineEdit *m_pass;
    QLabel    *m_status;
};

#endif // LOGINWIDGET_H
