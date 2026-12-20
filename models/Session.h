#pragma once
#include <QDateTime>
#include <QMap>

struct Session {
    QDateTime start;
    QString project;
    qint64 milliseconds;
};

struct ProjectTotals {
    QMap<QString, qint64> byProject;
    qint64 total = 0;
};

