/*
 * Cricket IRC Client - Linux port
 * Distributed under the terms of the MIT license.
 */
#include "chatview.h"

#include <QContextMenuEvent>
#include <QDesktopServices>
#include <QFileInfo>
#include <QHash>
#include <QImage>
#include <QImageReader>
#include <QtMath>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QPaintEvent>
#include <QPainter>
#include <QScreen>
#include <QScrollBar>

ChatView::ChatView(QWidget* parent) : QTextBrowser(parent)
{
    setOpenLinks(false);
    setOpenExternalLinks(false);
    setUndoRedoEnabled(false);
    setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::LinksAccessibleByMouse | Qt::TextSelectableByKeyboard);
    setFocusPolicy(Qt::ClickFocus);
    document()->setDocumentMargin(6);
    connect(this, &QTextBrowser::anchorClicked, this, [](const QUrl& url) { QDesktopServices::openUrl(url); });
}

bool ChatView::paletteIsDark() const
{
    return palette().color(QPalette::Base).lightness() < 128;
}

bool ChatView::isDark() const
{
    return fBackgroundDark >= 0 ? fBackgroundDark == 1 : paletteIsDark();
}

bool ChatView::atBottom() const
{
    const QScrollBar* bar = verticalScrollBar();
    return bar->value() >= bar->maximum() - 4;
}

void ChatView::scrollToBottom()
{
    verticalScrollBar()->setValue(verticalScrollBar()->maximum());
}

void ChatView::setLines(const QStringList& htmlLines)
{
    setHtml(htmlLines.isEmpty() ? QString() : "<p style=\"margin:0\">" + htmlLines.join("</p><p style=\"margin:0\">") + "</p>");
    scrollToBottom();
}

void ChatView::appendLine(const QString& html)
{
    bool follow = atBottom();
    int keep = verticalScrollBar()->value();
    append(html);
    if (follow)
        scrollToBottom();
    else
        verticalScrollBar()->setValue(keep);
}

void ChatView::resizeEvent(QResizeEvent* e)
{
    bool follow = atBottom();
    QTextBrowser::resizeEvent(e);
    if (follow)
        scrollToBottom();
}

namespace WallpaperContrast {

// sRGB channel (0..255) to linear light
static double linear(double v)
{
    v /= 255.0;
    return v <= 0.04045 ? v / 12.92 : qPow((v + 0.055) / 1.055, 2.4);
}

bool isLight(const QString& path, int opacityPercent, const QColor& base)
{
    if (path.isEmpty())
        return false;
    // The average color of the picture is worked out once (the key has the file's time: a picture that is written over is looked at
    // again); the blend with the base color is cheap, so the opacity slider can ask at every step.
    struct Mean { double r, g, b; bool ok; };
    static QHash<QString, Mean> cache;
    const QFileInfo info(path);
    const QString key = QString("%1|%2").arg(path).arg(info.lastModified().toMSecsSinceEpoch());
    auto found = cache.constFind(key);
    if (found == cache.constEnd()) {
        // A small copy is enough for the average (the decoder scales it down while it reads)
        QImageReader reader(path);
        const QSize full = reader.size();
        if (full.isValid())
            reader.setScaledSize(full.scaled(64, 64, Qt::KeepAspectRatio));
        const QImage image = reader.read().convertToFormat(QImage::Format_RGB32);
        Mean mean = { 0, 0, 0, false };
        if (!image.isNull()) {
            for (int y = 0; y < image.height(); ++y) {
                const QRgb* row = reinterpret_cast<const QRgb*>(image.constScanLine(y));
                for (int x = 0; x < image.width(); ++x) {
                    mean.r += qRed(row[x]);
                    mean.g += qGreen(row[x]);
                    mean.b += qBlue(row[x]);
                }
            }
            const double n = double(image.width()) * image.height();
            mean.r /= n;
            mean.g /= n;
            mean.b /= n;
            mean.ok = true;
        }
        found = cache.insert(key, mean);
    }
    if (!found->ok)
        return false;
    return isLightMean(found->r, found->g, found->b, opacityPercent, base);
}

bool isLightMean(double r, double g, double b, int opacityPercent, const QColor& base)
{
    // the picture over the base color, as the host paints it
    const double a = qBound(0, opacityPercent, 100) / 100.0;
    const double sr = r * a + base.red() * (1 - a);
    const double sg = g * a + base.green() * (1 - a);
    const double sb = b * a + base.blue() * (1 - a);
    // relative luminance: above a quarter, dark text has the better contrast
    return 0.2126 * linear(sr) + 0.7152 * linear(sg) + 0.0722 * linear(sb) > 0.25;
}

}   // namespace WallpaperContrast

bool WallpaperHost::desktopIsLight(int opacityPercent) const
{
    return !fDesktop.isNull() && WallpaperContrast::isLightMean(fDesktopMean[0], fDesktopMean[1], fDesktopMean[2],
        opacityPercent, palette().color(QPalette::Base));
}

void WallpaperHost::setDesktopImage(const QImage& screen)
{
    fDesktop = QPixmap::fromImage(screen);
    // (the average color, from a small copy)
    const QImage small = screen.scaled(32, 32, Qt::IgnoreAspectRatio, Qt::FastTransformation).convertToFormat(QImage::Format_RGB32);
    double sum[3] = {0, 0, 0};
    for (int y = 0; y < small.height(); ++y) {
        const QRgb* row = reinterpret_cast<const QRgb*>(small.constScanLine(y));
        for (int x = 0; x < small.width(); ++x) {
            sum[0] += qRed(row[x]);
            sum[1] += qGreen(row[x]);
            sum[2] += qBlue(row[x]);
        }
    }
    const double n = double(small.width()) * small.height();
    for (int i = 0; i < 3; ++i)
        fDesktopMean[i] = n > 0 ? sum[i] / n : 0;
    update();
}

void WallpaperHost::setDesktopPosition(const QPoint& position)
{
    fDesktopPosition = position;
    fHasDesktopPosition = true;
    if (captures())
        update();
}

void WallpaperHost::setDragHidden(bool hidden)
{
    if (hidden == fDragHidden)
        return;
    fDragHidden = hidden;
    update();
}

bool WallpaperHost::isLight() const
{
    if (captures())
        return desktopIsLight(fOpacity);
    return !fImage.isNull() && WallpaperContrast::isLight(fPath, fOpacity, palette().color(QPalette::Base));
}

WallpaperHost::WallpaperHost(QWidget* parent) : QWidget(parent)
{
}

void WallpaperHost::setCanvas(QWidget* canvas)
{
    fCanvas = canvas;
}

void WallpaperHost::setWallpaper(const QString& path, int opacityPercent)
{
    const int opacity = qBound(0, opacityPercent, 100);
    if (path == fPath && opacity == fOpacity && (fPath.isEmpty() || !fImage.isNull() || captures()))
        return;     // the same picture again (every switch of buffer asks) costs nothing
    fPath = path;
    fOpacity = opacity;
    fImage = path.isEmpty() || path == desktopPath() ? QPixmap() : QPixmap(path);
    fScaled = QPixmap();
    update();
}

void WallpaperHost::paintEvent(QPaintEvent* e)
{
    QPainter p(this);
    p.fillRect(e->rect(), palette().color(QPalette::Window));
    if (!hasWallpaper() || !fCanvas)
        return;
    const QRect canvas = fCanvas->geometry();
    if (canvas.isEmpty())
        return;
    if (captures()) {
        // the desktop's picture, as it is: the part of it that lies under the canvas on the screen
        p.setClipRect(canvas);
        p.fillRect(canvas, palette().color(QPalette::Base));
        if (fDesktop.isNull() || !fHasDesktopPosition)
            return;
        if (fDragHidden) {
            // dragged see-through: the real desktop shows through, and a copy would be a second picture. The picture's average
            // colour takes its place, so that text chosen to be read over the picture stays readable
            p.setOpacity(fOpacity / 100.0);
            p.fillRect(canvas, QColor::fromRgbF(fDesktopMean[0] / 255.0, fDesktopMean[1] / 255.0, fDesktopMean[2] / 255.0));
            return;
        }
        const double scale = fDesktop.width() / double(qMax(1, screen()->geometry().width()));
        const QPoint onScreen = fDesktopPosition + mapTo(window(), canvas.topLeft());
        p.setOpacity(fOpacity / 100.0);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawPixmap(QRectF(canvas), fDesktop, QRectF(QPointF(onScreen) * scale, QSizeF(canvas.size()) * scale));
        return;
    }
    if (fScaled.isNull() || fScaledFor != canvas.size()) {
        fScaled = fImage.scaled(canvas.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        fScaledFor = canvas.size();
    }
    p.setClipRect(canvas);
    p.fillRect(canvas, palette().color(QPalette::Base));
    p.setOpacity(fOpacity / 100.0);
    p.drawPixmap(canvas.left() + (canvas.width() - fScaled.width()) / 2,
                 canvas.top() + (canvas.height() - fScaled.height()) / 2, fScaled);
}

void ChatView::contextMenuEvent(QContextMenuEvent* e)
{
    QMenu* menu = createStandardContextMenu(e->pos());
    QString selected = textCursor().selectedText().trimmed();
    QString link = anchorAt(e->pos());
    if (!link.isEmpty()) {
        menu->insertSeparator(menu->actions().value(0));
        QAction* open = new QAction(tr("Open Link in Browser"), menu);
        connect(open, &QAction::triggered, this, [link]() { QDesktopServices::openUrl(QUrl(link)); });
        menu->insertAction(menu->actions().value(0), open);
    }
    if (!selected.isEmpty()) {
        menu->addSeparator();
        QString shown = selected.length() > 30 ? selected.left(30) + "…" : selected;
        menu->addAction(tr("Search for \"%1\"").arg(shown), this, [this, selected]() { emit searchRequested(selected); });
        menu->addAction(tr("Translate \"%1\"").arg(shown), this, [this, selected]() { emit translateRequested(selected); });
    }
    // Fullscreen: a toggle with a checkmark (the window keeps being maximized, or not, as it was)
    menu->addSeparator();
    QAction* fullScreen = menu->addAction(tr("Fullscreen"));
    fullScreen->setCheckable(true);
    fullScreen->setChecked(window()->isFullScreen());
    connect(fullScreen, &QAction::toggled, this, [this](bool on) {
        QWidget* top = window();
        if (on)
            top->setWindowState(top->windowState() | Qt::WindowFullScreen);
        else
            top->setWindowState(top->windowState() & ~Qt::WindowFullScreen);
        // the menu bar is out of the way while the window fills the screen
        if (QMainWindow* main = qobject_cast<QMainWindow*>(top))
            main->menuBar()->setVisible(!on);
    });
    menu->exec(e->globalPos());
    delete menu;
}
