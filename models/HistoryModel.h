#pragma once
#include "Session.h"
#include <QAbstractTableModel>
#include <QSortFilterProxyModel>

class HistoryModel final : public QAbstractTableModel {
    QList<Session> records;
public:
    void reload(const QList<Session> &sessions);
    int rowCount(const QModelIndex &parent = {}) const override { return parent.isValid() ? 0 : records.size(); }
    int columnCount(const QModelIndex &parent = {}) const override { return parent.isValid() ? 0 : 3; }
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    // Storage is chronological. The table starts with the latest entry.
    const Session &session(int row) const { return records.at(records.size() - 1 - row); }
    static ProjectTotals totalsFor(const QList<Session> &sessions);
};

class HistoryFilter final : public QSortFilterProxyModel {
    const HistoryModel &history;
    QDate day;
    QString project;
    bool filterAcceptsRow(int row, const QModelIndex &parent) const override;
public:
    explicit HistoryFilter(HistoryModel &model);
    void select(QDate date, const QString &name);
    QList<Session> selection() const;
};
