#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>

class QSqlTableModel;
class QTableView;
class QLineEdit;
class QLabel;

// 患者管理：QSqlTableModel + QTableView，查找/添加/删除/修改
class PatientWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PatientWidget(const QString &userId, QWidget *parent = nullptr);

signals:
    void backRequested();

private slots:
    void onSearch();
    void onClearSearch();
    void onAdd();
    void onEdit();
    void onRemove();
    void onRefresh();

private:
    int  selectedRow() const;
    void log(const QString &event);
    void showStatus(const QString &text);
    // 检查身份证是否已存在（excludeId 为空表示新增，否则为修改时排除自身）
    bool idCardExists(const QString &card, const QString &excludeId);

    QSqlTableModel *m_model;
    QTableView     *m_view;
    QLineEdit      *m_search;
    QLabel         *m_status;
    QString         m_userId;
};

#endif // PATIENTWIDGET_H
