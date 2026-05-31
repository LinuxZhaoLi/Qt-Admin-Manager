QT       += core gui widgets sql charts axcontainer
CONFIG   += c++17
TEMPLATE  = app
TARGET    = QtAdminManager

SOURCES += \
    src/main.cpp \
    src/model/User.cpp \
    src/ui/MainWindow.cpp \
    src/ui/LoginDialog.cpp \
    src/dao/DatabaseManager.cpp \
    src/dao/UserDao.cpp \
    src/service/AuthService.cpp \
    src/service/LogService.cpp \
    src/utils/ExcelExporter.cpp

HEADERS += \
    src/model/User.h \
    src/ui/MainWindow.h \
    src/ui/LoginDialog.h \
    src/dao/DatabaseManager.h \
    src/dao/UserDao.h \
    src/service/AuthService.h \
    src/service/LogService.h \
    src/utils/ExcelExporter.h

RESOURCES += resources/resources.qrc

# Windows 应用图标（可选）
# RC_ICONS = resources/app.ico
