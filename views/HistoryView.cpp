#include "HistoryView.h"
#include "PageLayout.h"
#include "models/Stopwatch.h"
#include <QtWidgets>

HistoryView::HistoryView() {
    auto layout = pageLayout(this);
    auto filters = new QHBoxLayout;
    period = new QComboBox;
    period->setObjectName("period");
    period->setAccessibleName("Period");
    period->addItem("Today", "today");
    period->addItem("Yesterday", "yesterday");
    period->addItem("Specific date", "date");
    historyProject = new QComboBox;
    historyProject->setObjectName("historyProject");
    historyProject->setAccessibleName("Project");
    for (auto combo : {period, historyProject}) {
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        combo->setStyleSheet("QComboBox { font-size:13px; padding:8px; }");
        filters->addWidget(combo, 1);
    }
    layout->addLayout(filters);
    singleDate = new QDateEdit(QDate::currentDate());
    singleDate->setAccessibleName("Specific date");
    singleDate->setLocale(QLocale(QLocale::English, QLocale::UnitedKingdom));
    singleDate->setDisplayFormat("dd/MM/yyyy");
    singleDate->setCalendarPopup(true);
    singleDate->setKeyboardTracking(false);
    singleDate->setStyleSheet("QDateEdit { background:#222831; border:1px solid #333C4A;"
                            " border-radius:6px; padding:6px; font-size:13px; }"
                            "QDateEdit:focus { border-color:#3B82F6; }"
                            "QCalendarWidget QToolButton { color:white; background:#304865; padding:4px; }");
    singleDate->calendarWidget()->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    layout->addWidget(singleDate);
    historySummary = new QLabel;
    historySummary->setObjectName("muted");
    historySummary->setStyleSheet("font-size:13px;");
    layout->addWidget(historySummary);
    table = new QTableView;
    table->setObjectName("historyTable");
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setShowGrid(false);
    table->setWordWrap(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    layout->addWidget(table);
    exportButton = new QPushButton("Export CSV");
    totalsButton = new QPushButton("Time by project");
    auto actions = new QHBoxLayout;
    actions->addWidget(totalsButton);
    actions->addWidget(exportButton);
    layout->addLayout(actions);
}

QString HistoryView::chooseCsv() {
    return QFileDialog::getSaveFileName(this, "Export visible sessions", "sessions.csv", "CSV (*.csv)");
}

void HistoryView::showTotals(const ProjectTotals &totals, const std::function<void(const QString &)> &exportFile) {
    QDialog dialog(this);
    dialog.setWindowTitle("Time by project — " + period->currentText());
    dialog.resize(400, 320);
    auto layout = new QVBoxLayout(&dialog);
    auto summary = new QTableWidget(totals.byProject.size() + 1, 2);
    summary->setHorizontalHeaderLabels({"Project", "Total time"});
    summary->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    summary->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    summary->verticalHeader()->hide();
    summary->setEditTriggers(QAbstractItemView::NoEditTriggers);
    summary->setSelectionBehavior(QAbstractItemView::SelectRows);
    int row = 0;
    for (auto it = totals.byProject.cbegin(); it != totals.byProject.cend(); ++it) {
        auto name = new QTableWidgetItem(it.key());
        name->setToolTip(it.key());
        summary->setItem(row, 0, name);
        summary->setItem(row++, 1, new QTableWidgetItem(Stopwatch::format(it.value())));
    }
    summary->setItem(row, 0, new QTableWidgetItem("Grand total"));
    summary->setItem(row, 1, new QTableWidgetItem(Stopwatch::format(totals.total)));
    auto bold = summary->font();
    bold.setBold(true);
    for (int column = 0; column < 2; ++column) {
        auto cell = summary->item(row, column);
        cell->setFont(bold);
        cell->setBackground(QColor("#223246"));
    }
    layout->addWidget(summary);
    auto closeButton = new QPushButton("Close");
    auto exportTotals = new QPushButton("Export CSV");
    auto actions = new QHBoxLayout;
    actions->addWidget(exportTotals);
    actions->addWidget(closeButton);
    layout->addLayout(actions);
    connect(exportTotals, &QPushButton::clicked, &dialog, [&dialog, &exportFile] {
        const auto path = QFileDialog::getSaveFileName(&dialog, "Export project totals",
                                                       "time_by_project.csv", "CSV (*.csv)");
        if (!path.isEmpty()) exportFile(path);
    });
    connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

void HistoryView::setProjects(const QStringList &names) {
    const QSignalBlocker blockProject(historyProject);
    const auto selectedProject = historyProject->currentData();
    historyProject->clear();
    historyProject->addItem("All projects", QString());
    for (const auto &name : names) historyProject->addItem(name, name);
    historyProject->setCurrentIndex(qMax(0, historyProject->findData(selectedProject)));
}

void HistoryView::render(int row, qint64 total) {
    historySummary->setText(row == 0 ? "No sessions match these filters"
        : QString("%1 session%2  •  Total: %3").arg(row).arg(row > 1 ? "s" : "").arg(Stopwatch::format(total)));
    historyProject->setToolTip(historyProject->currentText());
    exportButton->setEnabled(row > 0);
    totalsButton->setEnabled(row > 0);
}

