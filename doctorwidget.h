#ifndef DOCTORWIDGET_H
#define DOCTORWIDGET_H

#include <QWidget>

class QSqlTableModel;
class QTableView;

// 医生信息管理
class DoctorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DoctorWidget(const QString &userId, QWidget *parent = nullptr);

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

#endif // DOCTORWIDGET_H
