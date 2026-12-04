/*
 * Cricket IRC Client - Linux port
 * Distributed under the terms of the MIT license.
 *
 * "Capture desktop wallpaper": the picture the desktop shows, and where the window is on the screen, so that the panes can
 * show the part of it that lies under them and the window looks see-through. KDE Plasma only: the picture is read from
 * Plasma's settings; the place of the window comes from X11, or on Wayland (which does not tell a program where its window
 * is) from a small script run in KWin that reports it over D-Bus.
 */
#ifndef CRICKET_DESKTOPWALL_H
#define CRICKET_DESKTOPWALL_H

#include <QImage>
#include <QObject>
#include <QPoint>
#include <QString>

class QScreen;
class QTimer;
class QWidget;

class DesktopWallpaper : public QObject {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.cricket.Geometry")
public:
    static bool available();

    explicit DesktopWallpaper(QWidget* window);
    ~DesktopWallpaper() override;

    // Begins to follow the desktop's picture and the window's place (does nothing the second time)
    void start();
    // The picture of the screen the window is on, as big as that screen in its pixels (null: not made yet)
    QImage picture() const { return fPicture; }
    // Where the window's contents begin on that screen; valid once hasPosition()
    QPoint position() const { return fPosition; }
    bool hasPosition() const { return fHasPosition; }
    // KWin can show a window see-through while it is moved or resized (its "Translucency" effect). The window then shows what
    // is really behind it, and a copy of the desktop in it would be a second picture.
    static bool seeThroughWhileDragged();

public slots:
    // From the script in KWin: "x y width height  screenX screenY screenWidth screenHeight"
    Q_SCRIPTABLE void Update(const QString& geometry);
    // From the script too: "1" when a move or resize of the window begins, "0" when it ends
    Q_SCRIPTABLE void Dragging(const QString& dragging);

signals:
    void pictureChanged();
    void positionChanged();
    // true while the window is dragged and shown see-through: the picture is to be left out
    void dragHidden(bool hidden);

protected:
    bool eventFilter(QObject* watched, QEvent* e) override;

private:
    void refresh();
    void followX11();
    void loadScript();
    void unloadScript();

    QWidget* fWindow;
    QTimer* fTimer = nullptr;
    QTimer* fDragEnd = nullptr;     // a moment after a drag: KWin fades the window back in meanwhile
    QScreen* fScreen = nullptr;
    QImage fPicture;
    QString fKey;
    QString fScriptName;
    QPoint fPosition;
    bool fHasPosition = false;
};

#endif
