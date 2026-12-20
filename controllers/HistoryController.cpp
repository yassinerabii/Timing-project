#include "HistoryController.h"
#include "views/MainWindow.h"
#include "views/HistoryView.h"
#include "services/CsvExporter.h"
#include "services/StorageManager.h"
#include <QComboBox>
#include <QDateEdit>
#include <QHeaderView>
#include <QPushButton>
#include <QTableView>

HistoryController::HistoryController(MainWindow &w, const StorageManager &storage)
    : window(w), view(*w.history), store(storage) {
    view.table->setModel(&filter);
    view.table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    for (auto combo : {view.period, view.historyProject})
        connect(combo, &QComboBox::currentIndexChanged, this, &HistoryController::applyFilter);
    connect(view.singleDate, &QDateEdit::dateChanged, this, &HistoryController::applyFilter);
    connect(view.exportButton, &QPushButton::clicked, this, [this] {
        const auto sessions = filter.selection();
        const auto path = view.chooseCsv();
        if (!path.isEmpty()) window.success(CsvExporter::exportCsv(path, sessions));
    });
    connect(view.totalsButton, &QPushButton::clicked, this, [this] {
        const auto totals = HistoryModel::totalsFor(filter.selection());
        view.showTotals(totals, [this, totals](const QString &path) {
            window.success(CsvExporter::exportTotalsCsv(path, totals));
        });
    });
    connect(&dateCheck, &QTimer::timeout, this, [this] {
        if (today != QDate::currentDate()) applyFilter();
    });
    dateCheck.start(10000);
    reload();
}

void HistoryController::reload() {
    model.reload(store.sessions());
    QSet<QString> names;
    for (const auto &session : store.sessions()) names.insert(session.project);
    auto sorted = names.values();
    sorted.sort(Qt::CaseInsensitive);
    view.setProjects(sorted);
    applyFilter();
}

void HistoryController::applyFilter() {
    today = QDate::currentDate();
    const auto choice = view.period->currentData().toString();
    view.singleDate->setVisible(choice == "date");
    const auto date = choice == "date" ? view.singleDate->date()
                    : choice == "yesterday" ? today.addDays(-1) : today;
    filter.select(date, view.historyProject->currentData().toString());
    view.render(filter.rowCount(), HistoryModel::totalsFor(filter.selection()).total);
}

void HistoryController::reset() {
    view.period->setCurrentIndex(0);
    view.singleDate->setDate(QDate::currentDate());
    reload();
}
