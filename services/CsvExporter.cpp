#include "CsvExporter.h"
#include "AtomicFile.h"
#include "models/Stopwatch.h"

static QByteArray projectDurationRow(QString name, qint64 milliseconds) {
    if (!name.isEmpty() && QString("=+-@").contains(name.front())) name.prepend(QChar(39));
    name.replace("\"", "\"\"");
    return ("\"" + name + "\";" + Stopwatch::format(milliseconds) + "\r\n").toUtf8();
}

QString CsvExporter::exportCsv(const QString &fileName, const QList<Session> &sessions) {
    QByteArray data = "\xEF\xBB\xBF" "Date/Heure;Projet;Durée\r\n";
    for (const auto &s : sessions) {
        data += s.start.toLocalTime().toString("dd/MM/yyyy HH:mm:ss;").toUtf8();
        data += projectDurationRow(s.project, s.milliseconds);
    }
    return writeFile(fileName, data);
}

QString CsvExporter::exportTotalsCsv(const QString &fileName, const ProjectTotals &totals) {
    QByteArray data = "\xEF\xBB\xBF" "Projet;Durée totale\r\n";
    for (auto it = totals.byProject.cbegin(); it != totals.byProject.cend(); ++it)
        data += projectDurationRow(it.key(), it.value());
    data += projectDurationRow("Total général", totals.total);
    return writeFile(fileName, data);
}
