#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>
#include <QVariantList>

// 数据库管理单例：负责连接、建表、初始化数据、执行 SQL、记录操作日志
class DbManager : public QObject
{
public:
    static DbManager &instance();

    // 打开 SQLite 数据库（首次运行自动建表并写入初始数据）
    bool open(QString *error = nullptr);
    // 返回当前连接
    QSqlDatabase database() const;
    // 执行带占位符的 SQL，params 按顺序绑定
    bool exec(const QString &sql, const QVariantList &params = QVariantList(),
              QString *error = nullptr);
    // 写入操作记录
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

#endif // DBMANAGER_H
