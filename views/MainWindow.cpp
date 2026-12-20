#include "MainWindow.h"
#include "HomeView.h"
#include "ProjectsView.h"
#include "HistoryView.h"
#include <QtWidgets>

namespace {
QIcon symbol(int id) {
    QIcon icon;
    for (auto mode : {QIcon::Normal, QIcon::Selected}) {
        QPixmap image(44, 44);
        image.fill(Qt::transparent);
        QPainter p(&image);
        p.scale(2, 2);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor(mode == QIcon::Selected ? "#60A5FA" : "#AAB7C6"),
                      1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        if (id == 0)
            p.drawPolygon(QPolygon{{2,10},{11,2},{20,10},{20,20},{14,20},{14,13},{8,13},{8,20},{2,20}});
        else if (id == 1) {
            p.drawPolygon(QPolygon{{2,4},{8,4},{11,7},{20,7},{20,18},{2,18}});
            p.drawLine(2,9,20,9);
        } else {
            p.drawEllipse(QPoint(11,12),8,8);
            p.drawLine(11,12,11,7);
            p.drawLine(11,12,15,14);
            p.drawLine(8,1,14,1);
        }
        p.end();
        icon.addPixmap(image, mode);
    }
    return icon;
}

}

MainWindow::MainWindow() {
    setWindowTitle("ChronoProjet — Time Tracker");
    setWindowIcon(QIcon(":/image/Letter-T-icon_34797.ico"));
    resize(420,450);
    QFile style(":/resources/styles.qss");
    if (style.open(QIODevice::ReadOnly)) setStyleSheet(QString::fromUtf8(style.readAll()));
    auto root = new QWidget;
    setCentralWidget(root);
    auto layout = new QVBoxLayout(root);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    auto tabs = new QTabBar;
    tabs->setDrawBase(false);
    tabs->setExpanding(true);
    tabs->setIconSize({18,18});
    tabs->addTab(symbol(0), "Home");
    tabs->addTab(symbol(1), "Projects");
    tabs->addTab(symbol(2), "History");
    auto pages = new QStackedWidget;
    home = new HomeView;
    projects = new ProjectsView;
    history = new HistoryView;
    pages->addWidget(home);
    pages->addWidget(projects);
    pages->addWidget(history);
    layout->addWidget(tabs);
    layout->addWidget(pages,1);
    connect(tabs, &QTabBar::currentChanged, pages, &QStackedWidget::setCurrentIndex);

    status = new QLabel;
    status->setTextFormat(Qt::PlainText);
    status->setAlignment(Qt::AlignCenter);
    status->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    statusBar()->setSizeGripEnabled(false);
    statusBar()->addWidget(status,1);
    lastSave = new QLabel("Last saved: —");
    lastSave->setObjectName("lastSave");
    lastSave->setToolTip("No session saved since launch");
    statusBar()->addPermanentWidget(lastSave);
}

void MainWindow::renderStatus(bool active, bool paused, const QString &name) {
    QString pattern = paused ? "Status: Paused • %1"
                             : active ? "Status: Running • %1"
                             : "Status: Ready • %1";
    status->setToolTip(pattern.arg(name));
    status->setText(pattern.arg(status->fontMetrics().elidedText(name, Qt::ElideRight, 115)));
}

void MainWindow::resetStatus() {
    lastSave->setText("Last saved: —");
    lastSave->setToolTip("No session saved since reset");
    statusBar()->showMessage("All data reset", 3000);
}

void MainWindow::saveError(const QString &error) {
    statusBar()->showMessage("Save failed • " + error);
}

void MainWindow::markSaved() {
    const auto now = QDateTime::currentDateTime();
    lastSave->setText("Last saved: " + now.toString("HH:mm:ss"));
    lastSave->setToolTip("Last successful session save: " +
                         now.toString("dd/MM/yyyy HH:mm:ss"));
    statusBar()->clearMessage();
}

bool MainWindow::success(const QString &error) {
    if (error.isEmpty()) return true;
    QMessageBox::warning(this, "ChronoProjet", error);
    return false;
}

void MainWindow::closeEvent(QCloseEvent *event) {
    if (!beforeClose || beforeClose()) event->accept();
    else event->ignore();
}
