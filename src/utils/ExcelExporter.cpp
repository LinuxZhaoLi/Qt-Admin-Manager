#include "ExcelExporter.h"
#include <QAxObject>
#include <QFile>

bool ExcelExporter::exportToFile(const QString &filePath,
                                 const QStringList &headers,
                                 const QList<QStringList> &rows)
{
    QAxObject excel("Excel.Application");
    if (excel.isNull()) return false;

    excel.setProperty("Visible", false);
    QAxObject *workbooks = excel.querySubObject("Workbooks");
    QAxObject *workbook = workbooks->querySubObject("Add");
    QAxObject *sheet = workbook->querySubObject("ActiveSheet");

    for (int col = 0; col < headers.size(); ++col) {
        QAxObject *cell = sheet->querySubObject("Cells(int,int)", 1, col + 1);
        cell->setProperty("Value", headers.at(col));
    }

    for (int row = 0; row < rows.size(); ++row) {
        for (int col = 0; col < rows.at(row).size(); ++col) {
            QAxObject *cell = sheet->querySubObject("Cells(int,int)", row + 2, col + 1);
            cell->setProperty("Value", rows.at(row).at(col));
        }
    }

    workbook->dynamicCall("SaveAs(const QString&)", filePath);
    workbook->dynamicCall("Close()");
    excel.dynamicCall("Quit()");
    return QFile::exists(filePath);
}
