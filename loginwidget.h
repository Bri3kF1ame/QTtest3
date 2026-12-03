#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>

class QLineEdit;
class QLabel;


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

#endif
