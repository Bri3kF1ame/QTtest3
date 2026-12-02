#include "deptwidget.h"
#include "dbmanager.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QUuid>
#include <QVBoxLayout>

DeptWidget::DeptWidget(const QString &userId, QWidget *parent)
    : QWidget(parent), m_userId(userId)
{
    m_model = new QSqlTableModel(this, DbManager::instance().database());
    m_model->setTable(QStringLiteral("Department"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("科室ID"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("科室名称"));
    m_model->select();

    m_view = new QTableView(this);
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setAlternatingRowColors(true);
    m_view->verticalHeader()->hide();
    m_view->horizontalHeader()->setStretchLastSection(true);

    auto *backBtn = new QPushButton(QStringLiteral("< 返回"), this);
    auto *addBtn  = new QPushButton(QStringLiteral("添加"), this);
    auto *editBtn = new QPushButton(QStringLiteral("修改"), this);
    auto *delBtn  = new QPushButton(QStringLiteral("删除"), this);
    connect(backBtn, &QPushButton::clicked, this, &DeptWidget::backRequested);
    connect(addBtn,  &QPushButton::clicked, this, &DeptWidget::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &DeptWidget::onEdit);
    connect(delBtn,  &QPushButton::clicked, this, &DeptWidget::onRemove);

    auto *top = new QHBoxLayout;
    top->addWidget(backBtn);
    top->addStretch();
    top->addWidget(addBtn);
    top->addWidget(editBtn);
    top->addWidget(delBtn);

    auto *main = new QVBoxLayout(this);
    main->setContentsMargins(10, 8, 10, 8);
    main->addLayout(top);
    main->addWidget(m_view, 1);
}

void DeptWidget::onAdd()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("添加科室"),
                         QStringLiteral("科室名称："), QLineEdit::Normal, QString(), &ok);
    if (!ok) return;
    if (name.trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("输入错误"), QStringLiteral("科室名称不能为空！"));
        return;
    }
    QSqlRecord rec = m_model->record();
    rec.setValue(QStringLiteral("ID"), QUuid::createUuid().toString(QUuid::WithoutBraces));
    rec.setValue(QStringLiteral("NAME"), name.trimmed());
    if (!m_model->insertRecord(-1, rec) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    DbManager::instance().logAction(m_userId, QStringLiteral("新增科室：") + name.trimmed());
}

void DeptWidget::onEdit()
{
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择一行。"));
        return;
    }
    const int row = sel.first().row();
    const QString oldName = m_model->record(row).value(QStringLiteral("NAME")).toString();
    bool ok = false;
    const QString name = QInputDialog::getText(this, QStringLiteral("修改科室"),
                         QStringLiteral("科室名称："), QLineEdit::Normal, oldName, &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    if (!m_model->setData(m_model->index(row, 1), name.trimmed()) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    DbManager::instance().logAction(m_userId, QStringLiteral("修改科室：") + name.trimmed());
}

void DeptWidget::onRemove()
{
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择一行。"));
        return;
    }
    const int row = sel.first().row();
    const QString name = m_model->record(row).value(QStringLiteral("NAME")).toString();
    if (QMessageBox::question(this, QStringLiteral("删除确认"),
          QStringLiteral("确定删除科室“%1”？").arg(name),
          QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    if (!m_model->removeRow(row) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    DbManager::instance().logAction(m_userId, QStringLiteral("删除科室：") + name);
}
