/*
 * Cricket IRC Client - Linux port
 * Distributed under the terms of the MIT license.
 */
#include "config.h"
#include "mainwindow.h"
#include "services.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QIcon>
#include <QSocketNotifier>

#include <csignal>
#include <fcntl.h>
#include <unistd.h>

namespace {
int gTermPipe[2] = {-1, -1};
void onTerm(int)
{
    const char byte = 1;
    if (write(gTermPipe[1], &byte, 1) != 1) {
    }
}
} // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("cricket");
    QApplication::setOrganizationName("cricket");
    QApplication::setApplicationDisplayName("Cricket");
    QApplication::setApplicationVersion(AppInfo::VERSION_NUMBER);
    // Lets KDE Plasma / Wayland match the window to cricket.desktop (icon, taskbar grouping).
    QGuiApplication::setDesktopFileName("cricket");
    QApplication::setWindowIcon(QIcon::fromTheme("cricket", QIcon(":/cricket.svg")));

    QCommandLineParser parser;
    parser.setApplicationDescription("Cricket - a lightweight multi-server IRC client");
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption noConnect("no-autoconnect", "Do not connect to networks marked 'connect on startup'.");
    QCommandLineOption debug("debug", "Print raw IRC traffic to the terminal.");
    parser.addOption(noConnect);
    parser.addOption(debug);
    parser.process(app);

    loadConfig();
    if (parser.isSet(debug))
        cfg.debugEnable = true;

    MainWindow window;
    window.show();
    if (!parser.isSet(noConnect))
        window.autoConnect();

    // SIGTERM (the update window's "Restart", or the session ending) leaves the way "Quit" does
    if (pipe2(gTermPipe, O_CLOEXEC | O_NONBLOCK) == 0) {
        auto* asked = new QSocketNotifier(gTermPipe[0], QSocketNotifier::Read, &app);
        QObject::connect(asked, &QSocketNotifier::activated, &app, [&window, asked]() {
            asked->setEnabled(false);
            window.close();
            QApplication::quit();
        });
        std::signal(SIGTERM, onTerm);
    }

    return app.exec();
}
