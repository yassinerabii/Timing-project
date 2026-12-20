#pragma once
#include "HistoryController.h"
#include "ProjectController.h"
#include "TimerController.h"
#include "views/MainWindow.h"

struct Application {
    MainWindow window;
    Stopwatch watch;
    HistoryController history;
    ProjectController projects;
    TimerController timer;

    explicit Application(StorageManager &storage)
        : history(window, storage), projects(window, storage, watch, history),
          timer(window, storage, watch, projects, history) {}
};
