#include "HistoryModel.h"
#include "Stopwatch.h"

void HistoryModel::reload(const QList<Session> &sessions) {
    beginResetModel();
    records = sessions;
    endResetModel();
}

QVariant HistoryModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) return {};
    static const QStringList labels{"Date/Time", "Project", "Duration"};
    return labels.value(section);
}

QVariant HistoryModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= rowCount()) return {};
    const Session &s = session(index.row());
    if (role == Qt::ToolTipRole && index.column() == 1) return s.project;
    if (role != Qt::DisplayRole) return {};
    switch (index.column()) {
    case 0: return s.start.toLocalTime().toString("dd/MM/yyyy HH:mm");
    case 1: return s.project;
    case 2: return Stopwatch::format(s.milliseconds);
    default: return {};
    }
}

HistoryFilter::HistoryFilter(HistoryModel &model) : history(model) {
    setSourceModel(&model);
}

void HistoryFilter::select(QDate date, const QString &name) {
    day = date;
    project = name;
    invalidate();
}

bool HistoryFilter::filterAcceptsRow(int row, const QModelIndex &) const {
    const auto &s = history.session(row);
    return (project.isEmpty() || s.project == project) && s.start.toLocalTime().date() == day;
}

QList<Session> HistoryFilter::selection() const {
    QList<Session> result;
    result.reserve(rowCount());
    for (int row = 0; row < rowCount(); ++row)
        result.append(history.session(mapToSource(index(row, 0)).row()));
    return result;
}

ProjectTotals HistoryModel::totalsFor(const QList<Session> &sessions) {
    ProjectTotals totals;
    for (const auto &session : sessions) {
        totals.byProject[session.project] += session.milliseconds;
        totals.total += session.milliseconds;
    }
    return totals;
}

