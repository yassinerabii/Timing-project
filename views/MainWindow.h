#pragma once
#include <QMainWindow>
#include <functional>

class QLabel;
class HomeView;
class ProjectsView;
class HistoryView;

class MainWindow final : public QMainWindow {
    QLabel *status, *lastSave;
    void closeEvent(QCloseEvent *event) override;
public:
    MainWindow();
    HomeView *home;
    ProjectsView *projects;
    HistoryView *history;
    std::function<bool()> beforeClose;
    void renderStatus(bool active, bool paused, const QString &name);
    void resetStatus();
    void markSaved();
    void saveError(const QString &error);
    bool success(const QString &error);
};
