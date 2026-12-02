#include "dbmanager.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>

DbManager::DbManager() : m_connName(QStringLiteral("hospital_conn")) {}

DbManager &DbManager::instance()
{
    static DbManager inst;
    return inst;
}

QString DbManager::lastError() const
{
    return m_lastError;
}

int DbManager::rowCount(const QSqlDatabase &db, const QString &table)
{
    QSqlQuery q(db);
    if (q.exec(QStringLiteral("SELECT COUNT(*) FROM ") + table) && q.next())
        return q.value(0).toInt();
    return 0;
}

bool DbManager::open(QString *error)
{
    if (QSqlDatabase::contains(m_connName)) {
        QSqlDatabase db = QSqlDatabase::database(m_connName);
        if (db.isOpen())
            return true;
    }

    const QString dir  = QCoreApplication::applicationDirPath();
    const QString path = dir + QStringLiteral("/hospital.db");

    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connName);
    db.setDatabaseName(path);

    if (!db.open()) {
        m_lastError = db.lastError().text();
        if (error) *error = m_lastError;
        return false;
    }

    // 建表（IF NOT EXISTS：不破坏已有数据）
    const QStringList ddl = {
        QStringLiteral("CREATE TABLE IF NOT EXISTS Department ("
                       "ID VARCHAR(32) PRIMARY KEY, "
                       "NAME VARCHAR(50) NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Doctor ("
                       "ID VARCHAR(32) PRIMARY KEY, "
                       "EMPLOYEENO VARCHAR(32) NOT NULL, "
                       "NAME VARCHAR(50) NOT NULL, "
                       "DEPARTMENT_ID VARCHAR(32) REFERENCES Department(ID))"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Patient ("
                       "ID VARCHAR(32) PRIMARY KEY, "
                       "ID_CARD VARCHAR(20) NOT NULL, "
                       "NAME VARCHAR(50) NOT NULL, "
                       "SEX INTEGER, "
                       "DOB VARCHAR(20), "
                       "HEIGHT REAL, "
                       "WEIGHT REAL, "
                       "MOBILEPHONE VARCHAR(20), "
                       "AGE INTEGER, "
                       "CREATEDTIMESTAMP VARCHAR(32))"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS User ("
                       "ID VARCHAR(32) PRIMARY KEY, "
                       "FULLNAME VARCHAR(50), "
                       "USERNAME VARCHAR(50) NOT NULL UNIQUE, "
                       "PASSWORD VARCHAR(50) NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS History ("
                       "ID VARCHAR(32) PRIMARY KEY, "
                       "USER_ID VARCHAR(32), "
                       "EVENT VARCHAR(200), "
                       "TIMESTAMP VARCHAR(32))")
    };

    for (const QString &sql : ddl) {
        QSqlQuery q(db);
        if (!q.exec(sql)) {
            m_lastError = q.lastError().text();
            if (error) *error = m_lastError;
            return false;
        }
    }

    seed(db);
    return true;
}

void DbManager::seed(const QSqlDatabase &db)
{
    // 仅在表为空时写入初始数据，避免覆盖用户修改
    if (rowCount(db, QStringLiteral("User")) == 0) {
        exec(QStringLiteral("INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD) "
                            "VALUES ('u-admin','系统管理员','admin','123456')"));
    }
    if (rowCount(db, QStringLiteral("Department")) == 0) {
        exec(QStringLiteral("INSERT INTO Department (ID, NAME) VALUES ('d-01','心血管内科')"));
        exec(QStringLiteral("INSERT INTO Department (ID, NAME) VALUES ('d-02','骨科')"));
        exec(QStringLiteral("INSERT INTO Department (ID, NAME) VALUES ('d-03','儿科')"));
    }
    if (rowCount(db, QStringLiteral("Doctor")) == 0) {
        exec(QStringLiteral("INSERT INTO Doctor (ID, EMPLOYEENO, NAME, DEPARTMENT_ID) VALUES ('doc-01','E1001','张明','d-01')"));
        exec(QStringLiteral("INSERT INTO Doctor (ID, EMPLOYEENO, NAME, DEPARTMENT_ID) VALUES ('doc-02','E1002','李红','d-02')"));
        exec(QStringLiteral("INSERT INTO Doctor (ID, EMPLOYEENO, NAME, DEPARTMENT_ID) VALUES ('doc-03','E1003','王芳','d-03')"));
    }
    if (rowCount(db, QStringLiteral("Patient")) == 0) {
        exec(QStringLiteral("INSERT INTO Patient (ID,ID_CARD,NAME,SEX,DOB,HEIGHT,WEIGHT,MOBILEPHONE,AGE,CREATEDTIMESTAMP) VALUES "
                            "('p-0001','441900199001010011','陈建国',1,'1990-01-01',175.0,70.5,'13800138001',35,'2026-01-01 09:00:00')"));
        exec(QStringLiteral("INSERT INTO Patient (ID,ID_CARD,NAME,SEX,DOB,HEIGHT,WEIGHT,MOBILEPHONE,AGE,CREATEDTIMESTAMP) VALUES "
                            "('p-0002','441900199203050022','刘晓梅',2,'1992-03-05',162.0,52.0,'13800138002',33,'2026-01-02 10:30:00')"));
        exec(QStringLiteral("INSERT INTO Patient (ID,ID_CARD,NAME,SEX,DOB,HEIGHT,WEIGHT,MOBILEPHONE,AGE,CREATEDTIMESTAMP) VALUES "
                            "('p-0003','441900198511120033','赵国强',1,'1985-11-12',178.5,82.0,'13800138003',40,'2026-01-03 14:15:00')"));
    }
}

bool DbManager::exec(const QString &sql, const QVariantList &params, QString *error)
{
    QSqlQuery q(QSqlDatabase::database(m_connName));
    if (!q.prepare(sql)) {
        m_lastError = q.lastError().text();
        if (error) *error = m_lastError;
        return false;
    }
    for (const QVariant &v : params)
        q.addBindValue(v);
    if (!q.exec()) {
        m_lastError = q.lastError().text();
        if (error) *error = m_lastError;
        return false;
    }
    return true;
}

bool DbManager::logAction(const QString &userId, const QString &event)
{
    const QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    const QString ts = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd hh:mm:ss"));
    return exec(QStringLiteral("INSERT INTO History (ID,USER_ID,EVENT,TIMESTAMP) VALUES (?,?,?,?)"),
                QVariantList() << id << userId << event << ts);
}

QSqlDatabase DbManager::database() const
{
    return QSqlDatabase::database(m_connName);
}
