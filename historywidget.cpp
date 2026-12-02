#include "historywidget.h"
#include "dbmanager.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVBoxLayout>

HistoryWidget::HistoryWidget(QWidget *parent) : QWidget(parent)
{
    m_model = new QSqlQueryModel(this);
    m_view = new QTableView(this);
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setAlternatingRowColors(true);
    m_view->verticalHeader()->hide();
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->setColumnWidth(1, 120);
    m_view->setColumnWidth(2, 320);

    auto *backBtn = new QPushButton(QStringLiteral("< 返回"), this);
    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(QStringLiteral("按事件内容筛选"));
    m_search->setClearButtonEnabled(true);
    auto *findBtn = new QPushButton(QStringLiteral("查找"), this);
    auto *refreshBtn = new QPushButton(QStringLiteral("刷新"), this);
    connect(backBtn, &QPushButton::clicked, this, &HistoryWidget::backRequested);
    connect(findBtn, &QPushButton::clicked, this, &HistoryWidget::onSearch);
    connect(refreshBtn, &QPushButton::clicked, this, &HistoryWidget::onRefresh);
    connect(m_search, &QLineEdit::returnPressed, this, &HistoryWidget::onSearch);

    auto *top = new QHBoxLayout;
    top->addWidget(backBtn);
    top->addSpacing(12);
    top->addWidget(m_search, 1);
    top->addWidget(findBtn);
    top->addWidget(refreshBtn);

    auto *main = new QVBoxLayout(this);
    main->setContentsMargins(10, 8, 10, 8);
    main->addLayout(top);
    main->addWidget(m_view, 1);

    onRefresh();
}

void HistoryWidget::onRefresh()
{
    m_model->setQuery(QStringLiteral("SELECT ID, USER_ID, EVENT, TIMESTAMP FROM History ORDER BY TIMESTAMP DESC"),
                      DbManager::instance().database());
    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("记录ID"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("用户ID"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("操作事件"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("时间"));
}

void HistoryWidget::onSearch()
{
    const QString kw = m_search->text().trimmed();
    if (kw.isEmpty()) {
        onRefresh();
        return;
    }
    const QString safe = QString(kw).replace(QLatin1Char('\''), QLatin1String("''"));
    m_model->setQuery(QStringLiteral("SELECT ID, USER_ID, EVENT, TIMESTAMP FROM History "
                                     "WHERE EVENT LIKE '%%1%' ORDER BY TIMESTAMP DESC").arg(safe),
                      DbManager::instance().database());
}
