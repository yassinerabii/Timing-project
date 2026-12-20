#pragma once
#include <QDateTime>
#include <QStringList>
#include <QLockFile>
#include <memory>
#include <optional>
#include "models/Session.h"

class StorageManager {
    QString path;
    std::unique_ptr<QLockFile> lock;
    QStringList names;
    QList<Session> records;
    std::optional<Session> pending;
    QString save() const;
public:
    QString load();
    QString resetAll();
    const QStringList &projects() const { return names; }
    const QList<Session> &sessions() const { return records; }
    QString addProject(const QString &name);
    QString removeProject(int index);
    std::optional<Session> interrupted() const { return pending; }
    QString checkpoint(std::optional<Session> session);
    QString append(const Session &session);
};
