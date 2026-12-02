#include "dbmanager.h"
#include "loginwidget.h"
#include "mainwindow.h"

#include <QApplication>
#include <QFont>
#include <QFontDatabase>
#include <QLibraryInfo>
#include <QMessageBox>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName(QStringLiteral("医院诊疗系统"));

    // 加载 Qt 自带中文翻译，使 QMessageBox 的 确定/是/否/取消 等按钮显示中文
    QTranslator *qtTr = new QTranslator(&a);
    if (qtTr->load(QLibraryInfo::path(QLibraryInfo::TranslationsPath)
                   + QStringLiteral("/qtbase_zh_CN.qm")))
        a.installTranslator(qtTr);

    // 显式加载中文字体，避免部分环境下中文显示为方块
    int id = QFontDatabase::addApplicationFont(QStringLiteral("C:/Windows/Fonts/msyh.ttc"));
    if (id >= 0) {
        const QStringList fams = QFontDatabase::applicationFontFamilies(id);
        if (!fams.isEmpty())
            a.setFont(QFont(fams.first(), 10));
    }

    // 打开数据库，失败则明确提示
    QString error;
    if (!DbManager::instance().open(&error)) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库错误"),
                              QStringLiteral("数据库连接失败：\n%1\n\n程序即将退出。").arg(error));
        return 1;
    }

    LoginWidget login;
    MainWindow  *mainWindow = nullptr;

    QObject::connect(&login, &LoginWidget::loginSucceeded,
                     [&](const QString &userId, const QString &fullName) {
                         login.hide();
                         if (!mainWindow) {
                             mainWindow = new MainWindow(userId, fullName);
                         }
                         mainWindow->show();
                     });

    login.show();
    int ret = a.exec();
    if (mainWindow)
        delete mainWindow;
    return ret;
}
