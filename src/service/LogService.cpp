#include "LogService.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QMutex>

static QFile *g_logFile = nullptr;
static QMutex g_logMutex;

void logHandler(QtMsgType type, const QMessageLogContext &ctx, const QString &msg)
{
    QMutexLocker locker(&g_logMutex);
    if (!g_logFile || !g_logFile->isOpen()) return;

    QString level;
    switch (type) {
    case QtDebugMsg:    level = "DEBUG"; break;
    case QtInfoMsg:     level = "INFO";  break;
    case QtWarningMsg:  level = "WARN";  break;
    case QtCriticalMsg: level = "ERROR"; break;
    case QtFatalMsg:    level = "FATAL"; break;
    }

    QTextStream out(g_logFile);
    out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz") << " "
        << level << " " << msg << Qt::endl;
}

void LogService::install()
{
    g_logFile = new QFile("app.log");
    g_logFile->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
    qInstallMessageHandler(logHandler);
    qInfo() << "=== 应用启动 ===";
}
