/*
 * Cricket IRC Client - Linux port
 * Distributed under the terms of the MIT license.
 */
#ifndef CRICKET_MAINWINDOW_H
#define CRICKET_MAINWINDOW_H

#include "config.h"
#include "ircmessage.h"

#include <QHash>
#include <QMainWindow>
#include <QMap>
#include <QPointer>

class ChatView;
class WallpaperHost;
class DccManager;
class ChannelListDialog;
class ChannelModesDialog;
class InputEdit;
class IrcConnection;
class QLabel;
class QLineEdit;
class QListWidget;
class QSplitter;
class QTimer;
class QTreeWidget;
class QTreeWidgetItem;
class QToolButton;
class Translator;
class UpdateChecker;
struct Session;

struct ChannelUser {
    QString nick;
    QString prefixes; // status symbols held, highest first (e.g. "@+")
    bool away = false;
};

struct Buffer {
    enum Type { Server, Channel, Query, DccChat };  // DccChat: "=nick" direct chat
    Type type = Server;
    QString name;
    Session* session = nullptr;
    QTreeWidgetItem* item = nullptr;
    QStringList lines;             // rendered HTML
    int bakedDark = -1;            // the colors in the lines are for a dark (1) or a light (0) background; -1: no line yet
    QMap<QString, ChannelUser> users; // keyed by lower-case nick
    QMap<QString, ChannelUser> pendingNames; // collecting 353 replies
    bool namesInProgress = false;
    bool whoPending = false;       // send WHO once NAMES finishes (away status)
    QString topic;
    QString modes, key, limit;
    bool joined = false;
    bool unread = false;
    bool highlighted = false;
    qint64 lastTimestamp = 0;      // msecs since epoch of last printed stamp
};

struct Session {
    IrcConnection* conn = nullptr;
    bool custom = false;
    int index = 0;
    Buffer* server = nullptr;
    QList<Buffer*> buffers;        // channels and queries
    QPointer<ChannelListDialog> listDialog;
    bool away = false;
    bool identifiedWithServices = false;
    QString pendingFocus;          // channel to focus when its JOIN arrives
    QStringList rejoinChannels;    // channels to rejoin after a reconnect

    ServerConfig& profile() const;
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    void autoConnect();

protected:
    void closeEvent(QCloseEvent* e) override;
    void changeEvent(QEvent* e) override;
    void moveEvent(QMoveEvent* e) override;
    bool eventFilter(QObject* obj, QEvent* e) override;

private:
    // Construction
    void buildUi();
    void buildMenus();
    void previewWallpaper(Session* s, const QString& path, int opacityPercent);
    void endWallpaperPreview(Session* s);
    void applyTextContrast();
    QColor textOverride() const;
    bool darkBackgroundFor(Session* s) const;
    void syncBufferColors(Buffer* b);
    Session* createSession(bool custom, int index);
    void wireConnection(Session* s);

    // Buffers
    Buffer* findBuffer(Session* s, const QString& name) const;
    Buffer* ensureBuffer(Session* s, const QString& name, Buffer::Type type, bool focus = false);
    void removeBuffer(Buffer* b);
    void setActiveBuffer(Buffer* b);
    Buffer* bufferForItem(QTreeWidgetItem* item) const;
    Session* currentSession() const;
    void updateTreeItem(Buffer* b);
    void refreshUserList();
    void refreshTopic();
    void refreshStatus();
    void applyAppearance();
    void applyRoundedEdges();
    void applyWallpaper();
    void logToFile(Buffer* b, const QString& plainLine);

    // Output
    void restartWallpaperTimer(Session* s);
    void advanceWallpaper(Session* s);
    enum class LineKind { Normal, Action, Notice, Status, Join, Part, Error, Own, Highlight };
    void print(Buffer* b, const QString& html, LineKind kind = LineKind::Status, const QString& plain = QString());
    void printStatus(Session* s, const QString& text, LineKind kind = LineKind::Status);
    void printActiveOrServer(Session* s, const QString& text, LineKind kind = LineKind::Status);
    void printMessage(Buffer* b, const QString& nick, const QString& body, LineKind kind, bool own);
    QString timestampFor(Buffer* b, bool force = false);
    QString nickHtml(Session* s, const QString& nick) const;
    QString formatBody(Session* s, const QString& body) const;
    bool mentionsNick(const QString& text, const QString& nick) const;

    // Input
    void onSubmit(const QString& text);
    void sendLine(Buffer* b, const QString& line);
    void processCommand(Session* s, Buffer* b, const QString& line);
    void sendPrivmsg(Session* s, Buffer* b, const QString& target, const QString& text, bool echo = true);
    void sendAction(Session* s, Buffer* b, const QString& target, const QString& text);

    // IRC events
    void onMessage(Session* s, const IrcMessage& m);
    void onRegistered(Session* s);
    void onDisconnected(Session* s);
    void handlePrivmsg(Session* s, const IrcMessage& m, const QString& body);
    void handleNames(Session* s, const IrcMessage& m);
    void handleMode(Session* s, const IrcMessage& m);
    void handleWhois(Session* s, const IrcMessage& m);
    bool isIgnored(Session* s, const QString& nick) const;
    int rankOf(Session* s, const ChannelUser& u) const;

    // Actions
    void connectSession(Session* s);
    void disconnectSession(Session* s);
    void configureSession(Session* s);
    void addServer();
    void removeSession(Session* s);
    void openChannelList(Session* s);
    void joinChannelPrompt(Session* s);
    void showTreeMenu(const QPoint& pos);
    void showUserMenu(const QPoint& pos);
    void openModesDialog(Buffer* b);
    void toggleAway(Session* s);
    void openSearch(const QString& text, bool translate);
    void showAbout();
    void registerFingerprint(Session* s, const QString& sha1, const QString& sha512);
    void setupDcc();
    void pickFileForDcc(Session* s, const QString& nick);
    Buffer* dccChatBuffer(Session* s, const QString& nick, bool create);
    void pollAwayStatus();

    QList<Session*> fSessions;
    QHash<Session*, QTimer*> fWallpaperTimers;   // one per server profile that changes its wallpaper now and then
    QSet<Session*> fWallpaperBusy;               // sessions a picture is being fetched for
    Buffer* fActive = nullptr;

    QSplitter* fSplitter = nullptr;
    WallpaperHost* fWallpaper = nullptr;
    QTreeWidget* fTree = nullptr;
    QLineEdit* fTopic = nullptr;
    ChatView* fChat = nullptr;
    InputEdit* fInput = nullptr;
    QToolButton* fEmoteButton = nullptr;
    QListWidget* fUsers = nullptr;
    QLabel* fUserCount = nullptr;
    QWidget* fUserPanel = nullptr;
    QAction* fAwayAction = nullptr;
    QPointer<ChannelModesDialog> fModesDialog;
    QTimer* fAwayPollTimer = nullptr;
    QTimer* fDragTimer = nullptr;         // a moment after the window stopped moving: the Desktop's picture comes back
    QTimer* fDesktopTimer = nullptr;      // every second: has the Desktop's wallpaper changed? ("Capture desktop wallpaper")
    QString fDesktopKey;
    void refreshDesktopWallpaper(bool force);
    Session* fPreviewSession = nullptr;          // the server whose settings window is open: its picture and opacity are shown as they are there
    QString fPreviewPath;
    int fPreviewOpacity = 30;
    QColor fTextOverride;                        // the text color the wallpaper asks for (invalid: the palette's own)
    qint64 fContrastState = -1;                     // what the text was last made for, to draw the lists and the chat again only when it changes

    Translator* fTranslator = nullptr;
    DccManager* fDcc = nullptr;
    UpdateChecker* fUpdates = nullptr;
    QString fPendingReviewedTranslation;
};

#endif
