#pragma once
#include <functional>
#include <QWidget>
#include "models/Session.h"
class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QTableView;

class HistoryView final : public QWidget {
public:
    HistoryView();
    QComboBox *period, *historyProject;
    QDateEdit *singleDate;
    QTableView *table;
    QLabel *historySummary;
    QPushButton *totalsButton, *exportButton;
    void setProjects(const QStringList &names);
    void render(int row, qint64 total);
    void showTotals(const ProjectTotals &totals, const std::function<void(const QString &)> &exportFile);
    QString chooseCsv();
};
