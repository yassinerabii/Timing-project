#include "controllers/Application.h"
#include <QApplication>
#include <QLocale>
#include <QMessageBox>

int main(int argc, char **argv) {
    QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedKingdom));
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc, argv);
    app.setApplicationName("ChronoProjet");
    app.setStyle("Fusion");
    StorageManager storage;
    const auto error = storage.load();
    if (!error.isEmpty()) {
        QMessageBox::critical(nullptr, "ChronoProjet", error);
        return 1;
    }
    Application chrono(storage);
    chrono.window.show();
    if (!chrono.timer.recoverSession()) return 0;
    return app.exec();
}
