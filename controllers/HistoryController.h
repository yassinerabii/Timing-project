#pragma once
#include "models/HistoryModel.h"
#include <QTimer>

class MainWindow;
class HistoryView;
class StorageManager;

class HistoryController final : public QObject {
    MainWindow &window;
    HistoryView &view;
    const StorageManager &store;
    HistoryModel model;
    HistoryFilter filter{model};
    QDate today;
    QTimer dateCheck;
    void applyFilter();
public:
    HistoryController(MainWindow &window, const StorageManager &store);
    void reload();
    void reset();
};
