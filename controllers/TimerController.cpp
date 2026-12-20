#include "TimerController.h"
#include "HistoryController.h"
#include "ProjectController.h"
#include "views/MainWindow.h"
#include "views/HomeView.h"
#include <QPushButton>

TimerController::TimerController(MainWindow &w, StorageManager &storage, Stopwatch &timer,
                                 ProjectController &selection, HistoryController &reports)
    : window(w), store(storage), watch(timer), projects(selection), history(reports), autosave(storage) {
    refresh.setInterval(50);
    refresh.setTimerType(Qt::PreciseTimer);
    connect(&refresh, &QTimer::timeout, this, [this] { window.home->tick(watch.elapsed()); });
    autosave.onTimeout(this, [this] { saveProgress(); });
    connect(w.home->start, &QPushButton::clicked, this, [this] {
        if (watch.active() || projects.selected().isEmpty()) return;
        current = {QDateTime::currentDateTimeUtc(), projects.selected(), 0};
        watch.start();
        run();
    });
    connect(w.home->pauseButton, &QPushButton::clicked, this, [this] {
        if (watch.paused()) {
            watch.start();
            run();
        } else if (watch.running()) {
            watch.pause();
            refresh.stop();
            projects.render();
            saveProgress();
        }
    });
    connect(w.home->stop, &QPushButton::clicked, this, &TimerController::finish);
    window.beforeClose = [this] { return finish(); };
}

TimerController::~TimerController() {
    window.beforeClose = {};
}

void TimerController::run() {
    refresh.start();
    autosave.start();
    projects.render();
    saveProgress();
}

void TimerController::saveProgress() {
    if (!watch.active()) return;
    current.milliseconds = watch.elapsed();
    const auto error = autosave.save(current, watch.paused());
    if (error.isEmpty()) window.markSaved();
    else window.saveError(error);
}

bool TimerController::finish() {
    if (!watch.active()) return true;
    current.milliseconds = watch.elapsed();
    if (!window.success(store.append(current))) return false;
    refresh.stop();
    autosave.stop();
    watch.reset();
    window.markSaved();
    history.reload();
    projects.render();
    return true;
}

bool TimerController::recoverSession() {
    while (const auto saved = store.interrupted()) {
        switch (window.home->askRecovery(*saved)) {
        case HomeView::Resume:
            projects.select(saved->project);
            current = *saved;
            watch.resumeFrom(current.milliseconds);
            run();
            return true;
        case HomeView::Keep:
            if (!window.success(store.append(*saved))) continue;
            window.markSaved();
            history.reload();
            projects.render();
            return true;
        case HomeView::Discard:
            if (window.success(store.checkpoint(std::nullopt))) return true;
            break;
        default: return false;
        }
    }
    return true;
}
