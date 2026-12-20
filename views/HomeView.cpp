#include "HomeView.h"
#include "PageLayout.h"
#include "models/Stopwatch.h"
#include <QtWidgets>

HomeView::HomeView() {
    auto layout = pageLayout(this);
    layout->addWidget(new QLabel("Select a project:"));
    projects = new QComboBox;
    projects->setObjectName("projects");
    projects->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    projects->setPlaceholderText("Add a project in the Projects tab");
    layout->addWidget(projects);
    layout->addSpacing(1);
    auto card = new QFrame;
    card->setObjectName("card");
    auto box = new QVBoxLayout(card);
    box->setContentsMargins(16,15,16,15);
    auto heading = new QHBoxLayout;
    auto title = new QLabel("ELAPSED TIME");
    title->setStyleSheet("color:#9AA5B1; font-weight:bold; font-size:14px");
    state = new QLabel;
    heading->addWidget(title);
    heading->addStretch();
    heading->addWidget(state);
    box->addLayout(heading);
    digits = new QLabel;
    digits->setAlignment(Qt::AlignCenter);
    digits->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    digits->setStyleSheet("font:bold 50px;");
    box->addWidget(digits,1);
    caption = new QLabel;
    caption->setObjectName("muted");
    caption->setAlignment(Qt::AlignCenter);
    box->addWidget(caption);
    layout->addWidget(card,1);
    layout->addSpacing(1);
    auto buttons = new QHBoxLayout;
    start = new QPushButton("▶  START");
    stop = new QPushButton("■  STOP");
    start->setObjectName("start");
    stop->setObjectName("stop");
    buttons->addWidget(start,1);
    pauseButton = new QPushButton("Ⅱ  PAUSE");
    pauseButton->setObjectName("pause");
    buttons->addWidget(pauseButton,1);
    buttons->addWidget(stop,1);
    layout->addLayout(buttons);
}

void HomeView::render(bool active, bool paused) {
    bool selected = projects->currentIndex() >= 0;
    projects->setEnabled(!active && selected);
    start->setEnabled(!active && selected);
    pauseButton->setText(paused ? "▶ RESUME" : "Ⅱ  PAUSE");
    state->setText(paused ? "●  Paused" : active ? "●  Running" : "●  Stopped");
    state->setStyleSheet(paused ? "color:#F9B754" : active ? "color:#56D987" : "color:#9AA5B1");
    caption->setText(paused ? "Timer paused" : active ? "Timer running" : "Ready");
}

void HomeView::tick(qint64 ms) {
    const auto value = Stopwatch::format(ms);
    digits->setText(value);
    pauseButton->setEnabled(ms > 0);
    stop->setEnabled(ms > 0);
}

HomeView::Recovery HomeView::askRecovery(const Session &saved) {
    QDialog dialog(this);
    dialog.setWindowTitle("Interrupted session");
    auto layout = new QVBoxLayout(&dialog);
    auto details = new QLabel;
    details->setTextFormat(Qt::PlainText);
    details->setWordWrap(true);
    details->setText(QString("An interrupted session was found.\n\nProject: %1\nRecovered time: %2")
                     .arg(saved.project, Stopwatch::format(saved.milliseconds)));
    layout->addWidget(details);
    auto actions = new QHBoxLayout;
    layout->addLayout(actions);
    auto resume = new QPushButton("Resume");
    auto keep = new QPushButton("Save");
    auto discard = new QPushButton("Discard");
    actions->addWidget(resume);
    actions->addWidget(keep);
    actions->addWidget(discard);
    connect(resume, &QPushButton::clicked, &dialog, [&] { dialog.done(Resume); });
    connect(keep, &QPushButton::clicked, &dialog, [&] { dialog.done(Keep); });
    connect(discard, &QPushButton::clicked, &dialog, [&] { dialog.done(Discard); });
    return static_cast<Recovery>(dialog.exec());
}
