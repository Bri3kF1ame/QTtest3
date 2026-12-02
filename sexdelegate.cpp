#include "sexdelegate.h"

#include <QComboBox>

SexDelegate::SexDelegate(QObject *parent) : QStyledItemDelegate(parent) {}

QWidget *SexDelegate::createEditor(QWidget *parent,
                                   const QStyleOptionViewItem &,
                                   const QModelIndex &) const
{
    QComboBox *box = new QComboBox(parent);
    box->addItem(QStringLiteral("男"), 1);
    box->addItem(QStringLiteral("女"), 2);
    // 选中后立即提交，保证 TableView 与数据库同步
    connect(box, QOverload<int>::of(&QComboBox::activated),
            this, &SexDelegate::commitAndClose);
    return box;
}

void SexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QComboBox *box = qobject_cast<QComboBox *>(editor);
    if (!box) return;
    const int v = index.model()->data(index, Qt::EditRole).toInt();
    const int i = box->findData(v);
    box->setCurrentIndex(i >= 0 ? i : 0);
}

void SexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                               const QModelIndex &index) const
{
    QComboBox *box = qobject_cast<QComboBox *>(editor);
    if (!box) return;
    model->setData(index, box->currentData().toInt(), Qt::EditRole);
}

void SexDelegate::updateEditorGeometry(QWidget *editor,
                                       const QStyleOptionViewItem &option,
                                       const QModelIndex &) const
{
    editor->setGeometry(option.rect);
}

QString SexDelegate::displayText(const QVariant &value, const QLocale &locale) const
{
    if (value.isValid() && !value.isNull()) {
        const int v = value.toInt();
        if (v == 1) return QStringLiteral("男");
        if (v == 2) return QStringLiteral("女");
    }
    return QStyledItemDelegate::displayText(value, locale);
}

void SexDelegate::commitAndClose()
{
    QComboBox *box = qobject_cast<QComboBox *>(sender());
    if (!box) return;
    emit commitData(box);
    emit closeEditor(box);
}
