#pragma once
#include "services/AutoSaveService.h"
#include "models/Stopwatch.h"

class MainWindow;
class ProjectController;
class HistoryController;

class TimerController final : public QObject {
    MainWindow &window;
    StorageManager &store;
    Stopwatch &watch;
    ProjectController &projects;
    HistoryController &history;
    QTimer refresh;
    AutoSaveService autosave;
    Session current;
    void run();
    void saveProgress();
    bool finish();
public:
    TimerController(MainWindow &, StorageManager &, Stopwatch &, ProjectController &, HistoryController &);
    ~TimerController() override;
    bool recoverSession();
};
