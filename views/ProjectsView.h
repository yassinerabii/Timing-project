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

class ProjectsView final : public QWidget {
public:
    ProjectsView();
    QLineEdit *input;
    QListWidget *list;
    QPushButton *add, *remove, *resetButton;
    bool confirmReset();
    bool confirmRemoval();
    void render(bool active, bool hasData);
};
