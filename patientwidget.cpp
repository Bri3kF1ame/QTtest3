#include "patientwidget.h"
#include "dbmanager.h"
#include "patienteditdialog.h"
#include "sexdelegate.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QVBoxLayout>

PatientWidget::PatientWidget(const QString &userId, QWidget *parent)
    : QWidget(parent), m_userId(userId)
{
    // ---------- Model ----------
    m_model = new QSqlTableModel(this, DbManager::instance().database());
    m_model->setTable(QStringLiteral("Patient"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("ID"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("身份证"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("性别"));
    m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("出生日期"));
    m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("身高(cm)"));
    m_model->setHeaderData(6, Qt::Horizontal, QStringLiteral("体重(kg)"));
    m_model->setHeaderData(7, Qt::Horizontal, QStringLiteral("手机号"));
    m_model->setHeaderData(8, Qt::Horizontal, QStringLiteral("年龄"));
    m_model->setHeaderData(9, Qt::Horizontal, QStringLiteral("创建时间"));
    m_model->select();

    // ---------- View ----------
    m_view = new QTableView(this);
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    m_view->setAlternatingRowColors(true);
    m_view->verticalHeader()->hide();
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->setColumnWidth(0, 150);
    m_view->setColumnWidth(1, 150);
    m_view->setColumnWidth(2, 90);
    m_view->setColumnWidth(3, 60);
    m_view->setColumnWidth(4, 100);
    m_view->setColumnWidth(5, 90);
    m_view->setColumnWidth(6, 90);
    m_view->setColumnWidth(7, 120);
    m_view->setColumnWidth(8, 60);

    // 性别列使用自定义代理
    m_view->setItemDelegateForColumn(3, new SexDelegate(this));

    // ---------- 工具栏 ----------
    auto *backBtn    = new QPushButton(QStringLiteral("< 返回"), this);
    m_search         = new QLineEdit(this);
    m_search->setPlaceholderText(QStringLiteral("输入姓名 / 身份证 / 手机号查找"));
    m_search->setClearButtonEnabled(true);
    auto *findBtn    = new QPushButton(QStringLiteral("查找"), this);
    auto *clearBtn   = new QPushButton(QStringLiteral("全部"), this);
    auto *addBtn     = new QPushButton(QStringLiteral("添加"), this);
    auto *editBtn    = new QPushButton(QStringLiteral("修改"), this);
    auto *deleteBtn  = new QPushButton(QStringLiteral("删除"), this);
    auto *refreshBtn = new QPushButton(QStringLiteral("刷新"), this);

    connect(backBtn,    &QPushButton::clicked, this, &PatientWidget::backRequested);
    connect(findBtn,    &QPushButton::clicked, this, &PatientWidget::onSearch);
    connect(clearBtn,   &QPushButton::clicked, this, &PatientWidget::onClearSearch);
    connect(addBtn,     &QPushButton::clicked, this, &PatientWidget::onAdd);
    connect(editBtn,    &QPushButton::clicked, this, &PatientWidget::onEdit);
    connect(deleteBtn,  &QPushButton::clicked, this, &PatientWidget::onRemove);
    connect(refreshBtn, &QPushButton::clicked, this, &PatientWidget::onRefresh);
    connect(m_search,   &QLineEdit::returnPressed, this, &PatientWidget::onSearch);

    auto *top = new QHBoxLayout;
    top->addWidget(backBtn);
    top->addSpacing(12);
    top->addWidget(m_search, 1);
    top->addWidget(findBtn);
    top->addWidget(clearBtn);
    top->addWidget(addBtn);
    top->addWidget(editBtn);
    top->addWidget(deleteBtn);
    top->addWidget(refreshBtn);

    m_status = new QLabel(this);
    m_status->setStyleSheet(QStringLiteral("color:#666;"));

    auto *main = new QVBoxLayout(this);
    main->setContentsMargins(10, 8, 10, 8);
    main->setSpacing(8);
    main->addLayout(top);
    main->addWidget(m_view, 1);
    main->addWidget(m_status);
    showStatus(QStringLiteral("共 %1 条记录").arg(m_model->rowCount()));
}

int PatientWidget::selectedRow() const
{
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    return sel.isEmpty() ? -1 : sel.first().row();
}

void PatientWidget::showStatus(const QString &text)
{
    m_status->setText(text);
}

void PatientWidget::log(const QString &event)
{
    DbManager::instance().logAction(m_userId, event);
}

void PatientWidget::onSearch()
{
    const QString kw = m_search->text().trimmed();
    if (kw.isEmpty()) {
        onClearSearch();
        return;
    }
    // 转义单引号，防止 SQL 注入 / 语法错误
    const QString safe = QString(kw).replace(QLatin1Char('\''), QLatin1String("''"));
    const QString filter = QStringLiteral("NAME LIKE '%%1%' OR ID_CARD LIKE '%%1%' OR MOBILEPHONE LIKE '%%1%'")
                               .arg(safe);
    m_model->setFilter(filter);
    m_model->select();
    log(QStringLiteral("查询患者：") + kw);
    if (m_model->rowCount() == 0) {
        showStatus(QStringLiteral("未找到匹配“%1”的记录").arg(kw));
        QMessageBox::information(this, QStringLiteral("查询结果"),
                                 QStringLiteral("没有找到匹配的患者记录。"));
    } else {
        showStatus(QStringLiteral("找到 %1 条匹配记录").arg(m_model->rowCount()));
    }
}

void PatientWidget::onClearSearch()
{
    m_search->clear();
    m_model->setFilter(QString());
    m_model->select();
    showStatus(QStringLiteral("共 %1 条记录").arg(m_model->rowCount()));
}

bool PatientWidget::idCardExists(const QString &card, const QString &excludeId)
{
    QSqlQuery q(DbManager::instance().database());
    q.prepare(QStringLiteral("SELECT COUNT(*) FROM Patient WHERE ID_CARD = ? AND ID <> ?"));
    q.addBindValue(card);
    q.addBindValue(excludeId);
    if (!q.exec())
        return false;
    return q.next() && q.value(0).toInt() > 0;
}

void PatientWidget::onAdd()
{
    PatientEditDialog dlg(m_model->record(), false, this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    QString err;
    const QSqlRecord rec = dlg.record();
    // 新增时检查身份证重复，避免产生重复数据
    if (idCardExists(rec.value(QStringLiteral("ID_CARD")).toString(), QString())) {
        QMessageBox::warning(this, QStringLiteral("重复数据"),
            QStringLiteral("该身份证号已存在，不能重复添加！"));
        showStatus(QStringLiteral("添加失败：身份证号重复"));
        return;
    }
    if (!m_model->insertRecord(-1, rec)) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        return;
    }
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    log(QStringLiteral("新增患者：") + rec.value(QStringLiteral("NAME")).toString());
    showStatus(QStringLiteral("添加成功，共 %1 条记录").arg(m_model->rowCount()));
    QMessageBox::information(this, QStringLiteral("成功"), QStringLiteral("患者记录已添加。"));
}

void PatientWidget::onEdit()
{
    const int row = selectedRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择要修改的记录。"));
        return;
    }
    const QSqlRecord oldRec = m_model->record(row);
    PatientEditDialog dlg(oldRec, true, this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    const QSqlRecord newRec = dlg.record();
    // 修改时检查身份证是否被其它记录占用（排除自身 ID）
    if (idCardExists(newRec.value(QStringLiteral("ID_CARD")).toString(),
                     oldRec.value(QStringLiteral("ID")).toString())) {
        QMessageBox::warning(this, QStringLiteral("重复数据"),
            QStringLiteral("该身份证号已被其它患者使用，不能保存！"));
        showStatus(QStringLiteral("修改失败：身份证号重复"));
        return;
    }
    if (!m_model->setRecord(row, newRec)) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), m_model->lastError().text());
        return;
    }
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();                       // 修改后重新查询，确保 TableView 正确刷新
    log(QStringLiteral("修改患者：") + newRec.value(QStringLiteral("NAME")).toString());
    showStatus(QStringLiteral("修改成功，共 %1 条记录").arg(m_model->rowCount()));
    QMessageBox::information(this, QStringLiteral("成功"), QStringLiteral("患者信息已更新。"));
}

void PatientWidget::onRemove()
{
    const int row = selectedRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择要删除的记录。"));
        return;
    }
    const QString name = m_model->record(row).value(QStringLiteral("NAME")).toString();
    const auto ans = QMessageBox::question(
        this, QStringLiteral("删除确认"),
        QStringLiteral("确定要删除患者“%1”的记录吗？此操作不可撤销。").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ans != QMessageBox::Yes)
        return;

    if (!m_model->removeRow(row) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    log(QStringLiteral("删除患者：") + name);
    showStatus(QStringLiteral("已删除，共 %1 条记录").arg(m_model->rowCount()));
}

void PatientWidget::onRefresh()
{
    m_model->select();
    showStatus(QStringLiteral("已刷新，共 %1 条记录").arg(m_model->rowCount()));
}
