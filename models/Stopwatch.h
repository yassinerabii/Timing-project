#pragma once
#include <QElapsedTimer>
#include <QString>

class Stopwatch {
    QElapsedTimer clock;
    qint64 accumulated = 0;
    bool suspended = false;
public:
    bool paused() const { return suspended; }
    bool active() const { return running() || paused(); }
    void pause() {
        if (!running()) return;
        accumulated += clock.elapsed();
        clock.invalidate();
        suspended = true;
    }
    bool running() const { return clock.isValid(); }
    void start() { if (!running()) clock.start(); suspended = false; }
    void resumeFrom(qint64 milliseconds) {
        accumulated = milliseconds;
        start();
    }
    void reset() { clock.invalidate(); accumulated = 0; suspended = false; }
    qint64 elapsed() const { return accumulated + (running() ? clock.elapsed() : 0); }

    static QString format(qint64 ms) {
        return QStringLiteral("%1:%2:%3")
            .arg(ms / 3600000, 2, 10, QChar('0'))
            .arg(ms / 60000 % 60, 2, 10, QChar('0'))
            .arg(ms / 1000 % 60, 2, 10, QChar('0'));
    }
};
