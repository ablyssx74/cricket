/*
 * Cricket IRC Client - Linux port
 * Distributed under the terms of the MIT license.
 */
#include "desktopwall.h"

#include <QColor>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QHash>
#include <QPainter>
#include <QRegularExpression>
#include <QScreen>
#include <QSettings>
#include <QStandardPaths>
#include <QTextStream>
#include <QTimer>
#include <QUrl>
#include <QWidget>

#ifdef CRICKET_HAVE_DBUS
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#endif

#include <cmath>

namespace {

const char* const kObjectPath = "/cricket/geometry";

bool onWayland()
{
    return QGuiApplication::platformName().startsWith("wayland");
}

struct Source {
    QString path;               // empty: a plain colour
    int fill = 2;               // Plasma's FillMode
    QColor ground = Qt::black;
};

// A wallpaper package is a folder: its largest picture
QString packagePicture(const QString& folder)
{
    const QDir images(folder + "/contents/images");
    QString best;
    qint64 most = -1;
    const QRegularExpression size("^(\\d+)x(\\d+)\\.");
    for (const QString& name : images.entryList(QDir::Files)) {
        const auto m = size.match(name);
        const qint64 area = m.hasMatch() ? m.captured(1).toLongLong() * m.captured(2).toLongLong() : 0;
        if (area > most) {
            most = area;
            best = images.filePath(name);
        }
    }
    return best;
}

QString configFile(const QString& name)
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/" + name;
}

// What Plasma's settings say the desktop of this screen shows (in the current activity). The file's group names are nested
// ("[Containments][1][Wallpaper]..."), which QSettings does not read, so it is read line by line.
bool plasmaSource(int screen, Source& found)
{
    QString activity;
    QFile activities(configFile("kactivitymanagerdrc"));
    if (activities.open(QIODevice::ReadOnly)) {
        for (const QByteArray& line : activities.readAll().split('\n'))
            if (line.startsWith("currentActivity="))
                activity = QString::fromUtf8(line.mid(16).trimmed());
    }
    QFile file(configFile("plasma-org.kde.plasma.desktop-appletsrc"));
    if (!file.open(QIODevice::ReadOnly))
        return false;
    QHash<QString, QHash<QString, QString>> groups;
    QString group;
    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine();
        if (line.startsWith('[')) {
            group = line;
            continue;
        }
        const int equals = line.indexOf('=');
        if (equals > 0)
            groups[group].insert(line.left(equals), line.mid(equals + 1));
    }
    int bestRank = -1;
    for (auto it = groups.constBegin(); it != groups.constEnd(); ++it) {
        const auto& containment = it.value();
        const QString plugin = containment.value("wallpaperplugin");
        if (plugin.isEmpty() || !containment.contains("lastScreen"))
            continue;
        // (the screen asked for, else the first one; the current activity over another)
        const int last = containment.value("lastScreen").toInt();
        if (last != screen && last != 0)
            continue;
        const int rank = (last == screen ? 2 : 0) + (containment.value("activityId") == activity ? 1 : 0);
        if (rank <= bestRank)
            continue;
        const auto general = groups.value(it.key() + "[Wallpaper][" + plugin + "][General]");
        Source s;
        s.path = general.value("Image");
        if (s.path.startsWith("file:"))
            s.path = QUrl(s.path).toLocalFile();
        s.fill = general.value("FillMode", "2").toInt();
        const QStringList colour = general.value("Color").split(',');
        if (colour.size() >= 3)
            s.ground = QColor(colour[0].toInt(), colour[1].toInt(), colour[2].toInt());
        if (QFileInfo(s.path).isDir())
            s.path = packagePicture(s.path);
        bestRank = rank;
        found = s;
    }
    return bestRank >= 0;
}

// The picture placed on a screen of `size` pixels as Plasma's FillMode says
QImage render(const Source& source, const QSize& size)
{
    QImage screen(size, QImage::Format_RGB32);
    screen.fill(source.ground);
    const QImage image(source.path);
    if (image.isNull())
        return screen;
    QPainter p(&screen);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    const QRectF all(QPointF(0, 0), QSizeF(size));
    auto centred = [&](const QSizeF& s) { return QRectF(QPointF((size.width() - s.width()) / 2, (size.height() - s.height()) / 2), s); };
    switch (source.fill) {
    case 0:     // stretched
        p.drawImage(all, image);
        break;
    case 1:     // the whole picture shown
        p.drawImage(centred(QSizeF(image.size()).scaled(size, Qt::KeepAspectRatio)), image);
        break;
    case 3: case 4: case 5:     // tiled
        p.fillRect(all, QBrush(image));
        break;
    case 6:     // at its own size, centred
        p.drawImage(centred(image.size()).topLeft(), image);
        break;
    default:    // scaled and cropped
        p.drawImage(centred(QSizeF(image.size()).scaled(size, Qt::KeepAspectRatioByExpanding)), image);
        break;
    }
    return screen;
}

}   // namespace

bool DesktopWallpaper::available()
{
    if (!qEnvironmentVariable("XDG_CURRENT_DESKTOP").split(':').contains("KDE"))
        return false;
    if (QGuiApplication::platformName() == "xcb")
        return true;
#ifdef CRICKET_HAVE_DBUS
    return onWayland() && QDBusConnection::sessionBus().isConnected();
#else
    return false;
#endif
}

DesktopWallpaper::DesktopWallpaper(QWidget* window) : QObject(window), fWindow(window)
{
}

DesktopWallpaper::~DesktopWallpaper()
{
    unloadScript();
}

void DesktopWallpaper::start()
{
    if (fTimer)
        return;
    fTimer = new QTimer(this);
    fTimer->setInterval(1000);
    connect(fTimer, &QTimer::timeout, this, &DesktopWallpaper::refresh);
    fTimer->start();
    fScreen = fWindow->screen();
    if (onWayland())
        loadScript();
    else {
        fWindow->installEventFilter(this);
        followX11();
    }
    refresh();
}

bool DesktopWallpaper::eventFilter(QObject* watched, QEvent* e)
{
    if (watched == fWindow && (e->type() == QEvent::Move || e->type() == QEvent::Resize || e->type() == QEvent::Show))
        followX11();
    return QObject::eventFilter(watched, e);
}

void DesktopWallpaper::followX11()
{
    QScreen* screen = fWindow->screen();
    if (!screen)
        return;
    const QPoint position = fWindow->mapToGlobal(QPoint(0, 0)) - screen->geometry().topLeft();
    const bool another = screen != fScreen;
    fScreen = screen;
    if (!fHasPosition || position != fPosition) {
        fPosition = position;
        fHasPosition = true;
        emit positionChanged();
    }
    if (another)
        refresh();
}

void DesktopWallpaper::Update(const QString& geometry)
{
    const QStringList parts = geometry.split(' ', Qt::SkipEmptyParts);
    if (parts.size() != 8)
        return;
    double v[8];
    for (int i = 0; i < 8; ++i)
        v[i] = parts[i].toDouble();
    const QPoint position(qRound(v[0] - v[4]), qRound(v[1] - v[5]));
    const QRect output(qRound(v[4]), qRound(v[5]), qRound(v[6]), qRound(v[7]));
    QScreen* screen = fWindow->screen();
    for (QScreen* s : QGuiApplication::screens())
        if (s->geometry() == output)
            screen = s;
    const bool another = screen != fScreen;
    fScreen = screen;
    if (!fHasPosition || position != fPosition) {
        fPosition = position;
        fHasPosition = true;
        emit positionChanged();
    }
    if (another)
        refresh();
}

bool DesktopWallpaper::seeThroughWhileDragged()
{
    QSettings kwin(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + "/kwinrc", QSettings::IniFormat);
    if (!kwin.value("Plugins/translucencyEnabled", false).toBool())
        return false;
    return kwin.value("Effect-translucency/MoveResize", 80).toInt() < 100;     // (80 unless it was set otherwise)
}

void DesktopWallpaper::Dragging(const QString& dragging)
{
    if (!fDragEnd) {
        fDragEnd = new QTimer(this);
        fDragEnd->setSingleShot(true);
        fDragEnd->setInterval(250);
        connect(fDragEnd, &QTimer::timeout, this, [this]() { emit dragHidden(false); });
    }
    if (dragging == "1") {
        if (!seeThroughWhileDragged())      // (asked at every drag: the effect can be turned on and off at any time)
            return;
        fDragEnd->stop();
        emit dragHidden(true);
    } else
        fDragEnd->start();
}

// The picture is made again when what the desktop shows has changed (the settings, the picture's file, the screen)
void DesktopWallpaper::refresh()
{
    QScreen* screen = fScreen && QGuiApplication::screens().contains(fScreen) ? fScreen : QGuiApplication::primaryScreen();
    if (!screen)
        return;
    // (Plasma counts the primary screen first)
    QList<QScreen*> screens = QGuiApplication::screens();
    screens.removeOne(QGuiApplication::primaryScreen());
    screens.prepend(QGuiApplication::primaryScreen());
    Source source;
    plasmaSource(qMax(0, int(screens.indexOf(screen))), source);
    const QSize size = (QSizeF(screen->geometry().size()) * screen->devicePixelRatio()).toSize();
    const QString key = QString("%1|%2|%3|%4|%5x%6").arg(source.path)
        .arg(QFileInfo(source.path).lastModified().toMSecsSinceEpoch())
        .arg(source.fill).arg(source.ground.name()).arg(size.width()).arg(size.height());
    if (key == fKey && !fPicture.isNull())
        return;
    fKey = key;
    fPicture = render(source, size);
    emit pictureChanged();
}

void DesktopWallpaper::loadScript()
{
#ifdef CRICKET_HAVE_DBUS
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.registerObject(kObjectPath, this, QDBusConnection::ExportScriptableSlots))
        return;
    const qint64 pid = QCoreApplication::applicationPid();
    fScriptName = QString("cricket-geometry-%1").arg(pid);
    QString folder = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation);
    if (folder.isEmpty())
        folder = QDir::tempPath();
    const QString path = folder + "/" + fScriptName + ".js";
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return;
    file.write(QString(
        "// Tells Cricket where its window is, for \"Capture desktop wallpaper\".\n"
        "function send(w) {\n"
        "    var g = w.clientGeometry, o = w.output.geometry;\n"
        "    callDBus(\"%1\", \"%2\", \"org.cricket.Geometry\", \"Update\",\n"
        "        [g.x, g.y, g.width, g.height, o.x, o.y, o.width, o.height].join(\" \"));\n"
        "}\n"
        "function drag(state) {\n"
        "    callDBus(\"%1\", \"%2\", \"org.cricket.Geometry\", \"Dragging\", state);\n"
        "}\n"
        "function watch(w) {\n"
        "    if (!w || w.pid !== %3 || !w.normalWindow || w.transient) return;\n"
        "    w.clientGeometryChanged.connect(function () { send(w); });\n"
        "    w.outputChanged.connect(function () { send(w); });\n"
        "    w.interactiveMoveResizeStarted.connect(function () { drag(\"1\"); });\n"
        "    w.interactiveMoveResizeFinished.connect(function () { send(w); drag(\"0\"); });\n"
        "    send(w);\n"
        "}\n"
        "workspace.windowList().forEach(watch);\n"
        "workspace.windowAdded.connect(watch);\n").arg(bus.baseService(), kObjectPath).arg(pid).toUtf8());
    file.close();
    QDBusInterface scripting("org.kde.KWin", "/Scripting", "org.kde.kwin.Scripting", bus);
    scripting.call("unloadScript", fScriptName);
    const QDBusReply<int> id = scripting.call("loadScript", path, fScriptName);
    if (!id.isValid() || id.value() < 0) {
        qWarning("Capture desktop wallpaper: KWin did not take the script that reports the window's place");
        return;
    }
    QDBusInterface script("org.kde.KWin", QString("/Scripting/Script%1").arg(id.value()), "org.kde.kwin.Script", bus);
    script.call("run");
#endif
}

void DesktopWallpaper::unloadScript()
{
#ifdef CRICKET_HAVE_DBUS
    if (fScriptName.isEmpty())
        return;
    QDBusConnection bus = QDBusConnection::sessionBus();
    QDBusInterface scripting("org.kde.KWin", "/Scripting", "org.kde.kwin.Scripting", bus);
    scripting.call("unloadScript", fScriptName);
    QString folder = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation);
    if (folder.isEmpty())
        folder = QDir::tempPath();
    QFile::remove(folder + "/" + fScriptName + ".js");
    fScriptName.clear();
#endif
}
