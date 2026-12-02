#ifndef DEPTWIDGET_H
#define DEPTWIDGET_H

#include <QWidget>

class QSqlTableModel;
class QTableView;

// 科室信息管理
class DeptWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DeptWidget(const QString &userId, QWidget *parent = nullptr);

signals:
    void backRequested();

private slots:
    void onAdd();
    void onEdit();
    void onRemove();

private:
    QSqlTableModel *m_model;
    QTableView     *m_view;
    QString         m_userId;
};

#endif // DEPTWIDGET_H
