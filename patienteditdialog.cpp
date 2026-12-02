#include "patienteditdialog.h"

#include <QDate>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QComboBox>
#include <QDateEdit>
#include <QUuid>

PatientEditDialog::PatientEditDialog(const QSqlRecord &record, bool editing,
                                     QWidget *parent)
    : QDialog(parent), m_rec(record), m_editing(editing)
{
    setWindowTitle(editing ? QStringLiteral("编辑患者信息")
                           : QStringLiteral("添加患者信息"));
    setMinimumWidth(380);

    m_id     = new QLineEdit(this);
    m_name   = new QLineEdit(this);
    m_idCard = new QLineEdit(this);
    m_sex    = new QComboBox(this);
    m_dob    = new QDateEdit(this);
    m_height = new QDoubleSpinBox(this);
    m_weight = new QDoubleSpinBox(this);
    m_phone  = new QLineEdit(this);
    m_age    = new QSpinBox(this);

    m_id->setReadOnly(true);
    m_idCard->setMaxLength(20);
    m_phone->setMaxLength(20);

    m_sex->addItem(QStringLiteral("男"), 1);
    m_sex->addItem(QStringLiteral("女"), 2);

    m_dob->setCalendarPopup(true);
    m_dob->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_dob->setDateRange(QDate(1900, 1, 1), QDate::currentDate());

    m_height->setRange(0, 300);
    m_height->setDecimals(1);
    m_height->setSuffix(QStringLiteral(" cm"));
    m_weight->setRange(0, 500);
    m_weight->setDecimals(1);
    m_weight->setSuffix(QStringLiteral(" kg"));

    m_age->setRange(0, 150);
    m_age->setReadOnly(true);

    // 从记录填充（新增时 record 仅有字段名，值为空）
    m_id->setText(m_rec.value(QStringLiteral("ID")).toString().isEmpty()
                      ? QUuid::createUuid().toString(QUuid::WithoutBraces)
                      : m_rec.value(QStringLiteral("ID")).toString());
    m_name->setText(m_rec.value(QStringLiteral("NAME")).toString());
    m_idCard->setText(m_rec.value(QStringLiteral("ID_CARD")).toString());
    const int sex = m_rec.value(QStringLiteral("SEX")).isNull()
                        ? 1 : m_rec.value(QStringLiteral("SEX")).toInt();
    const int sexIdx = m_sex->findData(sex);
    m_sex->setCurrentIndex(sexIdx >= 0 ? sexIdx : 0);

    const QString dobStr = m_rec.value(QStringLiteral("DOB")).toString();
    m_dob->setDate(QDate::fromString(dobStr, QStringLiteral("yyyy-MM-dd")).isValid()
                       ? QDate::fromString(dobStr, QStringLiteral("yyyy-MM-dd"))
                       : QDate(2000, 1, 1));

    m_height->setValue(m_rec.value(QStringLiteral("HEIGHT")).isNull()
                           ? 0 : m_rec.value(QStringLiteral("HEIGHT")).toDouble());
    m_weight->setValue(m_rec.value(QStringLiteral("WEIGHT")).isNull()
                           ? 0 : m_rec.value(QStringLiteral("WEIGHT")).toDouble());
    m_phone->setText(m_rec.value(QStringLiteral("MOBILEPHONE")).toString());

    const QVariant ageVar = m_rec.value(QStringLiteral("AGE"));
    m_age->setValue(ageVar.isNull() ? 0 : ageVar.toInt());

    connect(m_dob, &QDateEdit::dateChanged, this, &PatientEditDialog::onDobChanged);
    if (!ageVar.isNull() && ageVar.toInt() == 0)
        onDobChanged();

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("ID："), m_id);
    form->addRow(QStringLiteral("姓名："), m_name);
    form->addRow(QStringLiteral("身份证："), m_idCard);
    form->addRow(QStringLiteral("性别："), m_sex);
    form->addRow(QStringLiteral("出生日期："), m_dob);
    form->addRow(QStringLiteral("身高："), m_height);
    form->addRow(QStringLiteral("体重："), m_weight);
    form->addRow(QStringLiteral("手机号："), m_phone);
    form->addRow(QStringLiteral("年龄："), m_age);

    auto *saveBtn   = new QPushButton(QStringLiteral("保存"), this);
    auto *cancelBtn = new QPushButton(QStringLiteral("取消"), this);
    saveBtn->setDefault(true);
    connect(saveBtn, &QPushButton::clicked, this, &PatientEditDialog::onSave);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    auto *btns = new QHBoxLayout;
    btns->addStretch();
    btns->addWidget(saveBtn);
    btns->addWidget(cancelBtn);

    auto *main = new QVBoxLayout(this);
    main->addLayout(form);
    main->addLayout(btns);
}

void PatientEditDialog::onDobChanged()
{
    const QDate birth = m_dob->date();
    const QDate today = QDate::currentDate();
    int age = today.year() - birth.year();
    if (today < QDate(birth.year() + age, birth.month(), birth.day()))
        --age;
    m_age->setValue(qMax(0, age));
}

void PatientEditDialog::onSave()
{
    if (m_name->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("输入错误"), QStringLiteral("姓名不能为空！"));
        m_name->setFocus();
        return;
    }
    const QString card = m_idCard->text().trimmed();
    if (card.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("输入错误"), QStringLiteral("身份证号不能为空！"));
        m_idCard->setFocus();
        return;
    }
    if (card.length() < 15) {
        QMessageBox::warning(this, QStringLiteral("输入错误"), QStringLiteral("身份证号长度不合法！"));
        m_idCard->setFocus();
        return;
    }
    const QString phone = m_phone->text().trimmed();
    if (!phone.isEmpty() && (phone.length() != 11 ||
                             !phone.contains(QRegularExpression(QStringLiteral("^\\d+$"))))) {
        QMessageBox::warning(this, QStringLiteral("输入错误"), QStringLiteral("手机号应为 11 位数字！"));
        m_phone->setFocus();
        return;
    }
    accept();
}

QSqlRecord PatientEditDialog::record() const
{
    QSqlRecord r = m_rec;
    r.setValue(QStringLiteral("ID"), m_id->text().trimmed());
    r.setValue(QStringLiteral("NAME"), m_name->text().trimmed());
    r.setValue(QStringLiteral("ID_CARD"), m_idCard->text().trimmed());
    r.setValue(QStringLiteral("SEX"), m_sex->currentData().toInt());
    r.setValue(QStringLiteral("DOB"), m_dob->date().toString(QStringLiteral("yyyy-MM-dd")));
    r.setValue(QStringLiteral("HEIGHT"), m_height->value());
    r.setValue(QStringLiteral("WEIGHT"), m_weight->value());
    r.setValue(QStringLiteral("MOBILEPHONE"), m_phone->text().trimmed());
    r.setValue(QStringLiteral("AGE"), m_age->value());

    QString ts = r.value(QStringLiteral("CREATEDTIMESTAMP")).toString();
    if (ts.isEmpty())
        ts = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd hh:mm:ss"));
    r.setValue(QStringLiteral("CREATEDTIMESTAMP"), ts);
    return r;
}
