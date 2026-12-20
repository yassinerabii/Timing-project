#include "ProjectController.h"
#include "HistoryController.h"
#include "models/Stopwatch.h"
#include "services/StorageManager.h"
#include "views/MainWindow.h"
#include "views/HomeView.h"
#include "views/ProjectsView.h"
#include <QComboBox>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>

ProjectController::ProjectController(MainWindow &w, StorageManager &storage,
                                     const Stopwatch &timer, HistoryController &reports)
    : window(w), store(storage), watch(timer), history(reports) {
    auto view = window.projects;
    connect(window.home->projects, &QComboBox::currentIndexChanged, this, &ProjectController::render);
    connect(view->list, &QListWidget::currentRowChanged, this, &ProjectController::render);
    connect(view->add, &QPushButton::clicked, this, [this, view] {
        if (!window.success(store.addProject(view->input->text()))) return;
        view->input->clear();
        sync(watch.active() ? window.home->projects->currentIndex() : int(store.projects().size()-1));
    });
    connect(view->remove, &QPushButton::clicked, this, [this, view] {
        if (watch.active() || !view->confirmRemoval()) return;
        const int index = view->list->currentRow();
        const int current = window.home->projects->currentIndex();
        if (window.success(store.removeProject(index))) sync(current - (index < current ? 1 : 0));
    });
    connect(view->resetButton, &QPushButton::clicked, this, [this, view] {
        if (watch.active() || !view->confirmReset() || !window.success(store.resetAll())) return;
        view->input->clear();
        history.reset();
        sync(-1);
        window.resetStatus();
    });
    sync(0);
}

QString ProjectController::selected() const {
    return window.home->projects->currentText();
}

void ProjectController::select(const QString &name) {
    sync(store.projects().indexOf(name));
}

void ProjectController::sync(int index) {
    auto combo = window.home->projects;
    auto list = window.projects->list;
    const QSignalBlocker blockCombo(combo), blockList(list);
    combo->clear();
    combo->addItems(store.projects());
    combo->setCurrentIndex(qMin(index, combo->count()-1));
    list->clear();
    list->addItems(store.projects());
    list->setCurrentRow(combo->currentIndex());
    render();
}

void ProjectController::render() {
    window.projects->render(watch.active(), !store.projects().isEmpty() || !store.sessions().isEmpty());
    window.home->render(watch.active(), watch.paused());
    window.home->tick(watch.elapsed());
    window.renderStatus(watch.active(), watch.paused(), selected().isEmpty() ? "No project" : selected());
}
