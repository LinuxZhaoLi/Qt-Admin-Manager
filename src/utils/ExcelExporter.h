#ifndef EXCELEXPORTER_H
#define EXCELEXPORTER_H

#include <QString>
#include <QList>

class ExcelExporter {
public:
    bool exportToFile(const QString &filePath,
                      const QStringList &headers,
                      const QList<QStringList> &rows);
};

#endif // EXCELEXPORTER_H
