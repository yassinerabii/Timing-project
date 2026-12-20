#include "StorageManager.h"
#include "models/Project.h"
#include "AtomicFile.h"
#include <QDir>
#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

QString StorageManager::load() {
    const QDir appDir(QCoreApplication::applicationDirPath());
    const QString dir = appDir.exists("portable.flag")
        ? appDir.filePath("data")
        : QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    if (dir.isEmpty() || !QDir().mkpath(dir))
        return "Cannot access the data folder.";
    path = dir + "/data.json";
    lock = std::make_unique<QLockFile>(path + ".lock");
    lock->setStaleLockTime(0);
    if (!lock->tryLock())
        return "Data is locked or inaccessible. Check whether ChronoProjet is already running.";
    QFile file(path);
    if (!file.exists())
        return addProject("Project 1: C++ Development");
    if (!file.open(QIODevice::ReadOnly))
        return file.errorString();
    const auto root = QJsonDocument::fromJson(file.readAll()).object();
    const QString invalid = "Invalid data in " + path;
    if (!root["projects"].isArray() || !root["sessions"].isArray())
        return invalid;
    for (const auto value : root["projects"].toArray()) {
        const auto name = value.toString();
        if (!Project::validName(name, names))
            return invalid;
        names.append(name);
    }
    auto readSession = [](const QJsonValue &value) -> std::optional<Session> {
        const auto row = value.toObject();
        Session s{QDateTime::fromString(row["start"].toString(), Qt::ISODateWithMs),
                  row["project"].toString(), row["ms"].toInteger(-1)};
        if (!s.start.isValid() || s.project.isEmpty() || s.milliseconds < 0)
            return std::nullopt;
        return s;
    };
    for (const auto value : root["sessions"].toArray()) {
        const auto session = readSession(value);
        if (!session) return invalid;
        records.append(*session);
    }
    if (root.contains("pending")) {
        pending = readSession(root["pending"]);
        if (!pending || !names.contains(pending->project)) return invalid;
    }
    return {};
}

QString StorageManager::save() const {
    auto encode = [](const Session &s) {
        return QJsonObject{{"start", s.start.toUTC().toString(Qt::ISODateWithMs)},
                           {"project", s.project}, {"ms", s.milliseconds}};
    };
    QJsonArray rows;
    for (const auto &s : records) rows.append(encode(s));
    QJsonObject root{{"projects", QJsonArray::fromStringList(names)}, {"sessions", rows}};
    if (pending) root.insert("pending", encode(*pending));
    return writeFile(path, QJsonDocument(root).toJson(QJsonDocument::Compact));
}

QString StorageManager::resetAll() {
    const auto previousNames = names;
    const auto previousRecords = records;
    names.clear();
    records.clear();
    const auto error = checkpoint(std::nullopt);
    if (!error.isEmpty()) {
        names = previousNames;
        records = previousRecords;
    }
    return error;
}

QString StorageManager::addProject(const QString &name) {
    const QString clean = name.trimmed();
    if (!Project::validName(clean, names))
        return "Enter a unique, non-empty project name.";
    names.append(clean);
    auto error = save();
    if (!error.isEmpty()) names.removeLast();
    return error;
}

QString StorageManager::removeProject(int index) {
    if (index < 0 || index >= names.size()) return "Project not found.";
    auto name = names.takeAt(index);
    auto error = save();
    if (!error.isEmpty()) names.insert(index, name);
    return error;
}

QString StorageManager::checkpoint(std::optional<Session> session) {
    pending.swap(session);
    const auto error = save();
    if (!error.isEmpty()) pending.swap(session);
    return error;
}

QString StorageManager::append(const Session &session) {
    // Commit the history entry and clear the checkpoint in one atomic write.
    records.append(session);
    auto error = checkpoint(std::nullopt);
    if (!error.isEmpty()) records.removeLast();
    return error;
}

