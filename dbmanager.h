#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>
#include <QVariantList>


class DbManager : public QObject
{
public:
    static DbManager &instance();


    bool open(QString *error = nullptr);

    QSqlDatabase database() const;

    bool exec(const QString &sql, const QVariantList &params = QVariantList(),
              QString *error = nullptr);

    bool logAction(const QString &userId, const QString &event);
    QString lastError() const;

    DbManager(const DbManager &) = delete;
    DbManager &operator=(const DbManager &) = delete;

private:
    DbManager();
    void seed(const QSqlDatabase &db);
    int  rowCount(const QSqlDatabase &db, const QString &table);

    QString m_connName;
    QString m_lastError;
};

#endif
