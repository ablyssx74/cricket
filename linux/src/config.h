/*
 * Cricket IRC Client - Linux port
 * Distributed under the terms of the MIT license.
 */
#ifndef CRICKET_CONFIG_H
#define CRICKET_CONFIG_H

#include <QColor>
#include <QString>
#include <QStringList>
#include <QVector>

namespace AppInfo {
extern const char* const VERSION_NUMBER;   // "0.0.67"
extern const char* const VERSION_STRING;   // "Cricket IRC Client v.0.0.67 (Linux)"
}

// Per-server profile. Field names in the JSON file match the Haiku build so a
// cricketConfig.txt copied over from Haiku loads unchanged.
struct ServerConfig {
    QString name;
    QString host;
    quint16 port = 6697;
    bool useTLS = true;
    bool verifyTLS = true;
    QString nick;
    QString altNick;
    QString altNick2;
    QString pass;
    QStringList autojoin;
    QStringList autocmdlist;
    bool autoConnect = false;
    bool autoReconnect = false;
    bool hideStatusMessages = false;       // hide all channel status messages (joins, parts, quits, nicks, kicks, modes, topics)
    QStringList hideStatusChannels;        // channels whose joins, parts and quits are hidden
    bool enableEmoticons = true;
    QString backgroundImagePath;           // the wallpaper picture shown now (put there by the Wallpaper tab)
    int backgroundOpacity = 30;
    bool wallpaperOn = false;              // change the picture now and then
    bool wallpaperShow = true;             // the picture is shown (off: its settings stay, but nothing is drawn and none is fetched)
    bool wallpaperCapture = false;         // show the Desktop's own wallpaper behind the panes (Haiku; saved by every client)
    QStringList wallpaperSources = {"folders"};   // any of: folders, bing, wikimedia, wallhaven, picsum, artic
    QStringList wallpaperFolders;
    int wallpaperInterval = 2;             // index into Wallpaper::intervalMinutes()
    bool wallpaperRandom = true;           // folders: random order (off: in order)
    int wallpaperIndex = 0;                // folders, in order: the next picture
    int serverListFontSize = 12;
    int chatLogFontSize = 12;
    int userListFontSize = 12;
    bool nickAlert = true;
    bool logChatsToFile = false;
    bool enableColorCodes = true;
    QStringList ignoredNicks;
    QStringList nickColors;          // wildcard patterns
    QVector<QColor> nickColorValues; // parallel to nickColors
    int timestampInterval = 30;      // minutes between timestamps
    bool useSASL = false;
    QString saslUser;
    bool useCertFP = false;
    QString certProfileName;
    QString certFileName;
    QString keyFileName;

    bool enableInboundTranslation = false;
    QString geminiApiKey;
    QString geminiModel = "gemini-3.5-flash-lite";
    QString targetLanguage = "French";
    bool enableOutboundTranslation = false;
    QString outboundTargetLanguage = "French";
    bool autoSendTranslatedOutbound = false;
};

struct Config {
    bool enableSpellCheck = true;
    bool debugEnable = false;
    bool roundedEdges = true;       // rounded corners on the server list, chat, user list, topic and input
    QVector<ServerConfig> servers;
    QVector<ServerConfig> customServers;
    int serverListFontSize = 12;
    int chatLogFontSize = 12;
    int userListFontSize = 12;
    QString quitMessage;   // user part only; version suffix appended when sending
    QString awayMessage = "I am away from my computer right now.";
    int timestampInterval = 30;
    QString searchEngine = "https://duckduckgo.com";
    bool showUpdateNotifications = true;
    QString spellLanguage = "en_US";

    // DCC file transfers / chat (same JSON keys as the Haiku build)
    QString dccDownloadDir;          // empty = ~/Downloads
    int dccFirstPort = 59200;        // first of 5 listen ports
    bool dccUsePortMapping = true;   // UPnP / NAT-PMP / PCP router forwarding
    QString dccExternalIP;           // manual advertised address override
    bool dccForcePassive = false;    // always offer with passive DCC

    // Quit reason with the version suffix always appended, e.g.
    // "bye [Cricket IRC Client v.0.0.67 (Linux)]". Uses quitMessage when reason is empty.
    QString fullQuitMessage(const QString& reason = QString()) const;
};

extern Config cfg;

QString configDir();   // ~/.config/cricket
QString certsDir();    // ~/.config/cricket/certs
QString logsDir();     // ~/.local/share/cricket/logs

void loadConfig();
void saveConfig();

// Returns a pointer to the server profile addressed by (custom, index), or nullptr.
ServerConfig* serverProfile(bool custom, int index);

#endif
