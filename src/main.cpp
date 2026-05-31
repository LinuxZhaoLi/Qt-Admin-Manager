#include <QApplication>
#include "ui/MainWindow.h"
#include "dao/DatabaseManager.h"
#include "service/LogService.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("QtAdminManager");

    LogService::install();

    if (!DatabaseManager::instance().initialize()) {
        return -1;
    }

    MainWindow w;
    w.show();

    return app.exec();
}
