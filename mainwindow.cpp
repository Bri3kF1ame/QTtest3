#include "mainwindow.h"
#include "deptwidget.h"
#include "doctorwidget.h"
#include "historywidget.h"
#include "patientwidget.h"

#include <QAction>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>

MainWindow::MainWindow(const QString &userId, const QString &fullName, QWidget *parent)
    : QMainWindow(parent), m_userId(userId), m_fullName(fullName)
{
    setWindowTitle(QStringLiteral("医院诊疗系统 - 用户信息管理"));
    resize(1063, 660);

    m_stack = new QStackedWidget(this);

    // ---------- 欢迎页（参考图：科室管理 / 医生管理 / 患者管理） ----------
    m_welcome = new QWidget(this);
    auto *welcomeTitle = new QLabel(QStringLiteral("欢迎，%1").arg(m_fullName), m_welcome);
    welcomeTitle->setAlignment(Qt::AlignCenter);
    QFont tf = welcomeTitle->font();
    tf.setPointSize(20);
    tf.setBold(true);
    welcomeTitle->setFont(tf);

    auto *deptBtn = new QPushButton(QStringLiteral("科室管理"), m_welcome);
    auto *docBtn  = new QPushButton(QStringLiteral("医生管理"), m_welcome);
    auto *patBtn  = new QPushButton(QStringLiteral("患者管理"), m_welcome);
    for (QPushButton *b : {deptBtn, docBtn, patBtn}) {
        b->setFixedSize(150, 90);
        QFont f = b->font();
        f.setPointSize(12);
        b->setFont(f);
    }
    auto *entry = new QHBoxLayout;
    entry->addStretch();
    entry->addWidget(deptBtn);
    entry->addSpacing(24);
    entry->addWidget(docBtn);
    entry->addSpacing(24);
    entry->addWidget(patBtn);
    entry->addStretch();

    auto *devLabel = new QLabel(
        QStringLiteral("开发者信息：学号 %1    姓名 %2")
            .arg(QLatin1String(DEV_STUDENT_ID), QLatin1String(DEV_STUDENT_NAME)), m_welcome);
    devLabel->setAlignment(Qt::AlignCenter);
    devLabel->setStyleSheet(QStringLiteral("color:#888; font-size:10pt;"));

    auto *welcomeLayout = new QVBoxLayout(m_welcome);
    welcomeLayout->addStretch();
    welcomeLayout->addWidget(welcomeTitle);
    welcomeLayout->addStretch();
    welcomeLayout->addLayout(entry);
    welcomeLayout->addStretch();
    welcomeLayout->addWidget(devLabel);
    welcomeLayout->addSpacing(20);

    // ---------- 各功能页 ----------
    m_patient = new PatientWidget(m_userId, this);
    m_doctor  = new DoctorWidget(m_userId, this);
    m_dept    = new DeptWidget(m_userId, this);
    m_history = new HistoryWidget(this);

    m_stack->addWidget(m_welcome);
    m_stack->addWidget(m_patient);
    m_stack->addWidget(m_doctor);
    m_stack->addWidget(m_dept);
    m_stack->addWidget(m_history);
    setCentralWidget(m_stack);

    connect(deptBtn, &QPushButton::clicked, this, &MainWindow::showDept);
    connect(docBtn,  &QPushButton::clicked, this, &MainWindow::showDoctor);
    connect(patBtn,  &QPushButton::clicked, this, &MainWindow::showPatient);

    connect(m_patient, &PatientWidget::backRequested, this, &MainWindow::showWelcome);
    connect(m_doctor,  &DoctorWidget::backRequested,  this, &MainWindow::showWelcome);
    connect(m_dept,    &DeptWidget::backRequested,    this, &MainWindow::showWelcome);
    connect(m_history, &HistoryWidget::backRequested, this, &MainWindow::showWelcome);

    buildToolBar();

    statusBar()->showMessage(QStringLiteral("当前用户：%1    开发者：%2 / %3")
                             .arg(m_fullName, QLatin1String(DEV_STUDENT_ID),
                                  QLatin1String(DEV_STUDENT_NAME)));
    showWelcome();
}

void MainWindow::buildToolBar()
{
    QToolBar *bar = addToolBar(QStringLiteral("工具栏"));
    bar->setObjectName(QStringLiteral("toolBar"));
    bar->setToolButtonStyle(Qt::ToolButtonTextOnly);
    bar->setMovable(false);

    auto *actHome = new QAction(QStringLiteral("首页"), this);
    actHome->setObjectName(QStringLiteral("actHome"));
    auto *actPatient = new QAction(QStringLiteral("患者管理"), this);
    actPatient->setObjectName(QStringLiteral("actSetStudentList"));
    auto *actDoctor = new QAction(QStringLiteral("医生管理"), this);
    actDoctor->setObjectName(QStringLiteral("actDoctor"));
    auto *actDept = new QAction(QStringLiteral("科室管理"), this);
    actDept->setObjectName(QStringLiteral("actDept"));
    auto *actHistory = new QAction(QStringLiteral("操作记录"), this);
    actHistory->setObjectName(QStringLiteral("actHistory"));

    bar->addAction(actHome);
    bar->addAction(actPatient);
    bar->addAction(actDoctor);
    bar->addAction(actDept);
    bar->addSeparator();
    bar->addAction(actHistory);

    connect(actHome,    &QAction::triggered, this, &MainWindow::showWelcome);
    connect(actPatient, &QAction::triggered, this, &MainWindow::showPatient);
    connect(actDoctor,  &QAction::triggered, this, &MainWindow::showDoctor);
    connect(actDept,    &QAction::triggered, this, &MainWindow::showDept);
    connect(actHistory, &QAction::triggered, this, &MainWindow::showHistory);
}

void MainWindow::showWelcome()  { m_stack->setCurrentWidget(m_welcome); }
void MainWindow::showPatient()  { m_stack->setCurrentWidget(m_patient); }
void MainWindow::showDoctor()   { m_stack->setCurrentWidget(m_doctor); }
void MainWindow::showDept()     { m_stack->setCurrentWidget(m_dept); }
void MainWindow::showHistory()  { m_stack->setCurrentWidget(m_history); }
