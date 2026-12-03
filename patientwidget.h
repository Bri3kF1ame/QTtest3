#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>

class QSqlTableModel;
class QTableView;
class QLineEdit;
class QLabel;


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

    bool idCardExists(const QString &card, const QString &excludeId);

    QSqlTableModel *m_model;
    QTableView     *m_view;
    QLineEdit      *m_search;
    QLabel         *m_status;
    QString         m_userId;
};

#endif
