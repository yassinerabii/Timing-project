#pragma once
#include "StorageManager.h"
#include <QTimer>
#include <functional>

class AutoSaveService {
    StorageManager &store;
    QTimer interval;
public:
    explicit AutoSaveService(StorageManager &storage) : store(storage) {
        interval.setInterval(5000);
        interval.setTimerType(Qt::PreciseTimer);
    }
    void onTimeout(QObject *context, std::function<void()> save) {
        QObject::connect(&interval, &QTimer::timeout, context, std::move(save));
    }
    void start() { interval.start(); }
    void stop() { interval.stop(); }
    QString save(const Session &session, bool paused) {
        const auto error = store.checkpoint(session);
        if (paused && error.isEmpty()) stop();
        return error;
    }
};
