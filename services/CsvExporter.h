#pragma once
#include "models/Session.h"

namespace CsvExporter {
QString exportCsv(const QString &fileName, const QList<Session> &sessions);
QString exportTotalsCsv(const QString &fileName, const ProjectTotals &totals);
}
