#include "daemoncontroller.h"

#include <QCoreApplication>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    app.setApplicationName("plasmafirewalld");

    DaemonController daemon;
    if (!daemon.start()) {
        return 1;
    }

    return app.exec();
}
