#pragma once
#include <QObject>

class MainWindow;
class StorageManager;
class Stopwatch;
class HistoryController;

class ProjectController final : public QObject {
    MainWindow &window;
    StorageManager &store;
    const Stopwatch &watch;
    HistoryController &history;
    void sync(int index);
public:
    ProjectController(MainWindow &, StorageManager &, const Stopwatch &, HistoryController &);
    QString selected() const;
    void select(const QString &name);
    void render();
};
