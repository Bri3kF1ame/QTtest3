#ifndef HISTORYWIDGET_H
#define HISTORYWIDGET_H

#include <QWidget>

class QSqlQueryModel;
class QTableView;
class QLineEdit;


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

#endif
