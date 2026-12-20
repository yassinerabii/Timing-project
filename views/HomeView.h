#pragma once
#include <QWidget>
#include "models/Session.h"
class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QTableView;

class HomeView final : public QWidget {
public:
    HomeView();
    QComboBox *projects;
    QLabel *digits, *state, *caption;
    QPushButton *start, *pauseButton, *stop;
    void render(bool active, bool paused);
    void tick(qint64 ms);
    enum Recovery { Cancel, Resume, Keep, Discard };
    Recovery askRecovery(const Session &saved);
};
