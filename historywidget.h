#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include <QWidget>

class QSqlQueryModel;
class QTableView;
class QLineEdit;

// 操作记录查询（选做）：显示用户登录及增删改查的历史
class HistoryWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HistoryWidget(QWidget *parent = nullptr);

signals:
    void backRequested();

private slots:
    void onSearch();
    void onRefresh();

private:
    QSqlQueryModel *m_model;
    QTableView     *m_view;
    QLineEdit      *m_search;
};

#endif // HISTORYWIDGET_H
