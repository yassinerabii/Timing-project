#include "ProjectsView.h"
#include "PageLayout.h"
#include "models/Stopwatch.h"
#include <QtWidgets>

ProjectsView::ProjectsView() {
    auto layout = pageLayout(this);
    auto row = new QHBoxLayout;
    input = new QLineEdit;
    input->setObjectName("projectName");
    input->setPlaceholderText("Project name");
    input->setMaxLength(120);
    add = new QPushButton("Add");
    row->addWidget(input);
    row->addWidget(add);
    layout->addLayout(row);
    list = new QListWidget;
    layout->addWidget(list);
    remove = new QPushButton("Delete project");
    layout->addWidget(remove);
    resetButton = new QPushButton("Reset all data…");
    resetButton->setObjectName("resetAll");
    resetButton->setStyleSheet("QPushButton:enabled { background:#812727; }"
                               "QPushButton:hover:enabled { background:#A82828; }");
    layout->addWidget(resetButton);
    connect(input, &QLineEdit::returnPressed, add, &QPushButton::click);
}

void ProjectsView::render(bool active, bool hasData) {
    resetButton->setEnabled(!active && hasData);
    resetButton->setToolTip(active ? "Stop the timer before resetting all data." : "");
    remove->setEnabled(!active && list->currentRow() >= 0);
}

bool ProjectsView::confirmRemoval() {
    return QMessageBox::question(this, "Delete project",
        "Delete the selected project? Its sessions will remain in the history.") == QMessageBox::Yes;
}

bool ProjectsView::confirmReset() {
    QDialog dialog(this);
    dialog.setWindowTitle("Reset all data");
    auto layout = new QVBoxLayout(&dialog);
    layout->setSpacing(12);
    auto warning = new QLabel("Warning: This cannot be undone");
    warning->setStyleSheet("color:#FF8888; font-weight:bold;");
    layout->addWidget(warning);
    auto message = new QLabel("All projects and sessions will be deleted, "
                              "regardless of the current filters. Existing CSV exports will be kept.");
    message->setWordWrap(true);
    layout->addWidget(message);
    const QString phrase = "DELETE ALL DATA";
    layout->addWidget(new QLabel("To continue, type the following phrase exactly:"));
    auto prompt = new QLabel(phrase);
    prompt->setStyleSheet("font-weight:bold;");
    layout->addWidget(prompt);
    auto input = new QLineEdit;
    input->setAccessibleName("Confirmation phrase");
    layout->addWidget(input);
    auto actions = new QHBoxLayout;
    auto cancel = new QPushButton("Cancel");
    auto confirm = new QPushButton("Delete all");
    confirm->setObjectName("confirmReset");
    confirm->setStyleSheet("QPushButton:enabled { background:#A82828; }");
    confirm->setEnabled(false);
    confirm->setAutoDefault(false);
    cancel->setDefault(true);
    actions->addWidget(cancel);
    actions->addWidget(confirm);
    layout->addLayout(actions);
    connect(input, &QLineEdit::textChanged, confirm, [confirm, phrase](const QString &text) {
        confirm->setEnabled(text == phrase);
    });
    connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(confirm, &QPushButton::clicked, &dialog, &QDialog::accept);
    return dialog.exec() == QDialog::Accepted && input->text() == phrase;
}

