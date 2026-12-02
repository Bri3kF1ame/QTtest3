#include "doctorwidget.h"
#include "dbmanager.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QDialog>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QObject>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QUuid>
#include <QVBoxLayout>

namespace {

// 医生编辑对话框（工号、姓名、所属科室）
struct DoctorFields {
    QString no;
    QString name;
    QString deptId;
};

bool editDoctor(QWidget *parent, const QString &title,
                const QString &no, const QString &name, const QString &deptId,
                DoctorFields &out)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(title);
    auto *noEdit   = new QLineEdit(&dlg);
    auto *nameEdit = new QLineEdit(&dlg);
    auto *deptBox  = new QComboBox(&dlg);
    noEdit->setText(no);
    nameEdit->setText(name);

    QSqlQuery q(DbManager::instance().database());
    if (q.exec(QStringLiteral("SELECT ID, NAME FROM Department ORDER BY NAME"))) {
        while (q.next())
            deptBox->addItem(q.value(1).toString(), q.value(0).toString());
    }
    const int idx = deptBox->findData(deptId);
    if (idx >= 0) deptBox->setCurrentIndex(idx);

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("工号："), noEdit);
    form->addRow(QStringLiteral("姓名："), nameEdit);
    form->addRow(QStringLiteral("科室："), deptBox);

    auto *ok = new QPushButton(QStringLiteral("保存"), &dlg);
    auto *cancel = new QPushButton(QStringLiteral("取消"), &dlg);
    QObject::connect(ok, &QPushButton::clicked, &dlg, &QDialog::accept);
    QObject::connect(cancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    auto *btns = new QHBoxLayout;
    btns->addStretch();
    btns->addWidget(ok);
    btns->addWidget(cancel);
    auto *main = new QVBoxLayout(&dlg);
    main->addLayout(form);
    main->addLayout(btns);

    if (dlg.exec() != QDialog::Accepted) return false;
    if (noEdit->text().trimmed().isEmpty() || nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(parent, QStringLiteral("输入错误"), QStringLiteral("工号和姓名不能为空！"));
        return false;
    }
    out.no     = noEdit->text().trimmed();
    out.name   = nameEdit->text().trimmed();
    out.deptId = deptBox->currentData().toString();
    return true;
}

} // namespace

DoctorWidget::DoctorWidget(const QString &userId, QWidget *parent)
    : QWidget(parent), m_userId(userId)
{
    m_model = new QSqlTableModel(this, DbManager::instance().database());
    m_model->setTable(QStringLiteral("Doctor"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("ID"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("工号"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("科室ID"));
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
    connect(backBtn, &QPushButton::clicked, this, &DoctorWidget::backRequested);
    connect(addBtn,  &QPushButton::clicked, this, &DoctorWidget::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &DoctorWidget::onEdit);
    connect(delBtn,  &QPushButton::clicked, this, &DoctorWidget::onRemove);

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

void DoctorWidget::onAdd()
{
    DoctorFields f;
    if (!editDoctor(this, QStringLiteral("添加医生"), QString(), QString(), QString(), f))
        return;
    QSqlRecord rec = m_model->record();
    rec.setValue(QStringLiteral("ID"), QUuid::createUuid().toString(QUuid::WithoutBraces));
    rec.setValue(QStringLiteral("EMPLOYEENO"), f.no);
    rec.setValue(QStringLiteral("NAME"), f.name);
    rec.setValue(QStringLiteral("DEPARTMENT_ID"), f.deptId);
    if (!m_model->insertRecord(-1, rec) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    DbManager::instance().logAction(m_userId, QStringLiteral("新增医生：") + f.name);
}

void DoctorWidget::onEdit()
{
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择一行。"));
        return;
    }
    const int row = sel.first().row();
    const QSqlRecord r = m_model->record(row);
    DoctorFields f;
    if (!editDoctor(this, QStringLiteral("修改医生"),
                    r.value(QStringLiteral("EMPLOYEENO")).toString(),
                    r.value(QStringLiteral("NAME")).toString(),
                    r.value(QStringLiteral("DEPARTMENT_ID")).toString(), f))
        return;
    QSqlRecord nr = r;
    nr.setValue(QStringLiteral("EMPLOYEENO"), f.no);
    nr.setValue(QStringLiteral("NAME"), f.name);
    nr.setValue(QStringLiteral("DEPARTMENT_ID"), f.deptId);
    if (!m_model->setRecord(row, nr) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    DbManager::instance().logAction(m_userId, QStringLiteral("修改医生：") + f.name);
}

void DoctorWidget::onRemove()
{
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择一行。"));
        return;
    }
    const int row = sel.first().row();
    const QString name = m_model->record(row).value(QStringLiteral("NAME")).toString();
    if (QMessageBox::question(this, QStringLiteral("删除确认"),
          QStringLiteral("确定删除医生“%1”？").arg(name),
          QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    if (!m_model->removeRow(row) || !m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    DbManager::instance().logAction(m_userId, QStringLiteral("删除医生：") + name);
}
