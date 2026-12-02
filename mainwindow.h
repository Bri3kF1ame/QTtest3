#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QStackedWidget;
class PatientWidget;
class DoctorWidget;
class DeptWidget;
class HistoryWidget;

// 主窗口：QStackedWidget 承载欢迎页与各管理页面
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(const QString &userId, const QString &fullName, QWidget *parent = nullptr);

private slots:
    void showWelcome();
    void showPatient();
    void showDoctor();
    void showDept();
    void showHistory();

private:
    void buildToolBar();

    QStackedWidget *m_stack;
    QWidget        *m_welcome;
    PatientWidget  *m_patient;
    DoctorWidget   *m_doctor;
    DeptWidget     *m_dept;
    HistoryWidget  *m_history;
    QString         m_userId;
    QString         m_fullName;
};

#endif // MAINWINDOW_H
