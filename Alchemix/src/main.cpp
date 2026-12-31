#include <QApplication>
#include <QTimer>
#include <QtGlobal>
#include <QByteArray>
#include "gui/MainWindow.h"

int main(int argc, char *argv[])
{
    if (qEnvironmentVariableIsSet("WSL_DISTRO_NAME")) {
        qputenv("QT_SCALE_FACTOR", QByteArray("1"));
    }

    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QApplication app(argc, argv);
    app.setApplicationName("Alchemix");

    MainWindow window;
    window.showMaximized();

    QTimer::singleShot(300, &window, [&window]() {
        window.showGameScreen();
    });

    return app.exec();
}
