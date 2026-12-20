#include "models/HistoryModel.h"
#include "models/Stopwatch.h"
#include "services/CsvExporter.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QFile>
#include <QDebug>

#define CHECK(condition) do { if (!(condition)) { qCritical() << #condition; return 1; } } while (false)

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    HistoryModel model;
    HistoryFilter filter(model);
    const QDateTime noon(QDate(2026, 12, 20), QTime(12, 0));
    model.reload({{noon.addDays(-1), "A", 5000}, {noon, "A", 86400500},
                  {noon.addSecs(1), "A", 65500}, {noon.addSecs(2), "B", 3000}});
    filter.select(noon.date(), {});
    CHECK(filter.rowCount() == 3);
    CHECK(filter.index(0, 1).data().toString() == "B");
    filter.select(noon.date(), "A");
    CHECK(filter.rowCount() == 2);
    CHECK(filter.index(0, 2).data().toString() == "00:01:05");
    const auto totals = HistoryModel::totalsFor(filter.selection());
    CHECK(totals.total == totals.byProject.value("A"));
    CHECK(Stopwatch::format(totals.total) == "24:01:06");
    QTemporaryDir dir;
    CHECK(dir.isValid());
    QFile file(dir.filePath("totals.csv"));
    CHECK(CsvExporter::exportTotalsCsv(file.fileName(), totals).isEmpty());
    CHECK(file.open(QIODevice::ReadOnly));
    CHECK(file.readAll().endsWith("\"A\";24:01:06\r\n\"Total général\";24:01:06\r\n"));
    filter.select(noon.date().addDays(-1), "A");
    CHECK(filter.rowCount() == 1);
    model.reload({});
    CHECK(filter.rowCount() == 0);
    return 0;
}
