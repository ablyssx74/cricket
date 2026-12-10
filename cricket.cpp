/*
 * Copyright 2026, Kris Beazley Cricket@epluribusunix.net
 * All rights reserved. Distributed under the terms of the MIT license.
 */

#include <aspell.h>
#include "icons.h"
#include "wallpaper.h"
#include "desktopwall.h"
#include "dcc.h"
#include "nlohmann/json.hpp"
#include <Alert.h>
#include <Application.h>
#include <Bitmap.h>
#include <Box.h>
#include <Button.h>
#include <CheckBox.h>
#include <Clipboard.h>
#include <ColorControl.h>
#include <Cursor.h>  
#include <DataIO.h>
#include <Directory.h>
#include <Entry.h>
#include <ExclusiveBorrow.h>
#include <FilePanel.h>
#include <FindDirectory.h>
#include <Font.h>
#include <HttpFields.h>
#include <HttpResult.h>
#include <HttpRequest.h>
#include <HttpSession.h>
#include <IconUtils.h>
#include <InterfaceKit.h>
#include <LayoutBuilder.h>
#include <ListItem.h>
#include <ListView.h>
#include <MenuField.h>
#include <MenuItem.h>
#include <MessageFilter.h>
#include <MessageRunner.h>  
#include <NetEndpoint.h>
#include <NetworkAddress.h>
#include <NodeInfo.h>
#include <Notification.h>
#include <OS.h>
#include <ObjectList.h>
#include <OutlineListView.h>
#include <Path.h>
#include <PopUpMenu.h>
#include <Roster.h>
#include <ScrollView.h>
#include <SeparatorView.h>
#include <Slider.h> 
#include <Socket.h>
#include <SplitView.h>
#include <String.h>
#include <StringView.h>
#include <SupportKit.h>
#include <TabView.h>
#include <TextControl.h>
#include <TextView.h>
#include <TranslationUtils.h> 
#include <Url.h>
#include <View.h>
#include <Window.h>
#include <algorithm>
#include <curl/curl.h> 
#include <fstream>
#include <map>
#include <set>
#include <thread>
#include <Screen.h>
#include <ScrollBar.h>
#include <GroupLayout.h>
#include <memory>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <image.h>
#include <vector>







// Define application messages
enum {
	MSG_CONTEXT_ADD_COLOR = 'cccl',
	MSG_TRIGGER_REPLIES_SEARCH = 'trrs',
	MSG_CONTEXT_TIMED_UNBAN_TRIGGER = 'ctut',
    MSG_START_SIRC       = 'strt',
    MSG_SEND_MESSAGE     = 'send',
    MSG_IRC_RECEIVED     = 'recv',
    MSG_CONNECT_LIBERA   = 'cnlb',
    MSG_TOGGLE_AUTOJOIN  = 'tgaj',
    MSG_TOGGLE_AUTOCONNECT = 'tgac',
    MSG_CONNECT_OFTC     = 'cnof',
    MSG_OPEN_CHAN_LIST   = 'opcl',
    MSG_ADD_LIST_ROW     = 'adlr',
    MSG_CONTEXT_CHAN_LIST = 'cxcl',
    MSG_CLEAR_LIST_ROW   = 'cllr',
    MSG_TOGGLE_HIDE_STATUS = 'tghs',
    MSG_TOGGLE_HIDE_JOINPART = 'tghj',
    MSG_CONTEXT_ABOUT      = 'cxab',
    MSG_TOGGLE_AUTORECONNECT = 'tgar',
    MSG_RECONNECT_SERVER = 'rcsv',
    MSG_CONFIG_SAVE = 'cfsv',
    MSG_CONFIG_CANCEL = 'cfcn',
	MSG_CONTEXT_CONFIGURE_SERVER = 'mccs',
	MSG_SAVE_CONFIG_FILE = 'mscf',
	MSG_CONNECT_CUSTOM_SERVER = 'cncs', 
	MSG_ADD_CUSTOM_SERVER_SUBMIT = 'acss',
	MSG_DISCONNECT_SERVER = 'dscr',
	MSG_TOGGLE_CUSTOM_DRAW = 'tgcd',
	MSG_CLEAR_CUSTOM_BUFFER = 'clcb',
	MSG_TOGGLE_FULLSCREEN = 'fscr',
	MSG_TOPIC_CHANGED = 'tpch',
	MSG_CONTEXT_SET_AWAY = 'cxaw', 
	MSG_USER_LIST_CONTEXT_CLICK = 'ulcx',
	MSG_CONTEXT_PRIVMSG = 'cxpm',
	MSG_EMOTE_CLICKED = 'emcl',
	MSG_CONTEXT_OP = 'mCOP',
	MSG_CONTEXT_OP_SUBMIT = 'mOPS',  
    MSG_CONTEXT_TIMED_DEOP_TRIGGER = 'mTDO',
    MSG_CONTEXT_DEOP = 'mCDO',
    MSG_CONTEXT_VOICE = 'mCVO',
    MSG_CONTEXT_DEVOICE = 'mCDV',
    MSG_CONTEXT_KICK = 'mCKC',
    MSG_CONTEXT_KICK_SUBMIT = 'mKCS',
    MSG_CONTEXT_SHOW_BANS   = 'mSBN',
    MSG_CONTEXT_UNBAN_SUBMIT = 'mUBS', 
    MSG_TOGGLE_ICON_POPUP = 'tICP',
    MSG_POPUP_WAS_DESTROYED = 'mPWD',
    MSG_POPUP_CLOSED_BY_BUTTON = 'mPCB',
    MSG_CONTEXT_SHOW_MODES = 'mCSM',
    MSG_GENERATE_CERTFP_KEYPAIR = 'gcfp',
    MSG_AUTO_REGISTER_FINGERPRINT = 'argf',
    MSG_CONTEXT_IGNORE_FROM_TEXT = 'igft',
    MSG_TOGGLE_NICK_ALERT = 'tgna',
    MSG_TOGGLE_SHOW_UPDATES = 'thuc',
    MSG_DCC_SHOW_TRANSFERS = 'dcST',
    MSG_DCC_PICK_FILE = 'dcPF',      // "target_nick", "context_server": choose a file to send
    MSG_DCC_FILE_CHOSEN = 'dcFC',    // file panel result for MSG_DCC_PICK_FILE
    MSG_DCC_BROWSE_DIR = 'dcBD',     // settings: choose the DCC download folder
    MSG_DCC_DIR_CHOSEN = 'dcDC',
    MSG_DCC_OFFER_CHAT = 'dcOC',     // "target_nick", "context_server": start a DCC CHAT

};



// --- Rounded popup menus ---
// With the SnakeTracker look in all programs (and its rounded corners) on, a popup menu is drawn as a pill with rounded corners, which
// needs the part of the screen behind it, taken just before it opens (the window system's own border is square and is covered with
// that picture). SnakeTracker's control look keeps the pictures; it is found by name in the images of this program, and when it
// is not there (or the look is off) nothing here does anything and the menus are Haiku's.
namespace RoundMenus {

static bool sLooked = false;
static void (*sBeginChain)(bool (*)(BMenu*)) = nullptr;
static void (*sAddTile)(BBitmap*, BRect) = nullptr;
static bool (*sWantsTile)(BMenu*) = nullptr;
static bool (*sGoesLeft)(BMenu*) = nullptr;

static bool AnyMenu(BMenu*) { return true; }

static void FindSymbols()
{
    if (sLooked)
        return;
    sLooked = true;
    image_info info;
    int32 cookie = 0;
    while (get_next_image_info(B_CURRENT_TEAM, &cookie, &info) == B_OK) {
        if (strstr(info.name, "SnakeControlLook") == nullptr)
            continue;
        get_image_symbol(info.id, "snake_begin_menu_chain", B_SYMBOL_TYPE_TEXT, (void**)&sBeginChain);
        get_image_symbol(info.id, "snake_add_menu_tile", B_SYMBOL_TYPE_TEXT, (void**)&sAddTile);
        get_image_symbol(info.id, "snake_wants_tile", B_SYMBOL_TYPE_TEXT, (void**)&sWantsTile);
        get_image_symbol(info.id, "snake_menu_goes_left", B_SYMBOL_TYPE_TEXT, (void**)&sGoesLeft);
    }
}

// Some drivers draw the pointer into the screen itself: it is mended in a picture, line by line, from the pixels either side of it.
static void EraseCursor(BBitmap* bitmap, const BRect& rect)
{
    if (bitmap->ColorSpace() != B_RGB32 && bitmap->ColorSpace() != B_RGBA32)
        return;
    BPoint where;
    uint32 buttons;
    if (get_mouse(&where, &buttons) != B_OK)
        return;
    int32 cursorWidth = 32, cursorHeight = 32;
    BPoint hotSpot(0, 0);
    BBitmap* cursor = nullptr;
    if (get_mouse_bitmap(&cursor, &hotSpot) == B_OK && cursor != nullptr) {
        cursorWidth = (int32)cursor->Bounds().Width() + 1;
        cursorHeight = (int32)cursor->Bounds().Height() + 1;
    }
    delete cursor;

    const int32 width = (int32)bitmap->Bounds().Width() + 1, height = (int32)bitmap->Bounds().Height() + 1;
    const int32 left = (int32)floorf(where.x - hotSpot.x - rect.left) - 1;
    const int32 top = (int32)floorf(where.y - hotSpot.y - rect.top) - 1;
    const int32 right = left + cursorWidth + 1, bottom = top + cursorHeight + 1;
    const int32 y0 = std::max(top, (int32)0), y1 = std::min(bottom, height - 1);
    if (left > width - 1 || right < 0 || y0 > y1)
        return;

    uint8* bits = (uint8*)bitmap->Bits();
    const int32 stride = bitmap->BytesPerRow();
    const int32 x0 = std::max(left, (int32)0), x1 = std::min(right, width - 1);
    for (int32 y = y0; y <= y1; y++) {
        uint8* row = bits + y * stride;
        const bool haveLeft = left - 1 >= 0, haveRight = right + 1 <= width - 1;
        if (!haveLeft && !haveRight)
            continue;
        const uint8* from = row + (haveLeft ? left - 1 : right + 1) * 4;
        const uint8* to = row + (haveRight ? right + 1 : left - 1) * 4;
        uint8 a[4], b[4];
        memcpy(a, from, 4);
        memcpy(b, to, 4);
        for (int32 x = x0; x <= x1; x++) {
            const float t = right > left ? (float)(x - left) / (float)(right - left) : 0.0f;
            for (int k = 0; k < 4; k++)
                row[x * 4 + k] = (uint8)(a[k] + (b[k] - a[k]) * t + 0.5f);
        }
    }
}

static void CaptureTile(BRect region)
{
    if (sAddTile == nullptr)
        return;
    BScreen screen(B_MAIN_SCREEN_ID);
    if (!screen.IsValid())
        return;
    BRect rect(floorf(region.left), floorf(region.top), ceilf(region.right), ceilf(region.bottom));
    rect = rect & screen.Frame();
    if (!rect.IsValid())
        return;
    BBitmap* bitmap = nullptr;
    if (screen.GetBitmap(&bitmap, false, &rect) != B_OK || bitmap == nullptr)
        return;
    EraseCursor(bitmap, rect);
    sAddTile(bitmap, rect);     // (it takes the picture)
}

// The part of the screen that a popup menu covers when it opens with its top left at where (the screen pushes it back in).
static BRect PredictRoot(BMenu* menu, BPoint where)
{
    float width = 250, height = 300;
    menu->GetPreferredSize(&width, &height);
    BScreen screen(B_MAIN_SCREEN_ID);
    const BRect frame = screen.Frame();
    float left = std::min(where.x, frame.right + 1 - width);
    float top = std::min(where.y, frame.bottom + 1 - height);
    left = std::max(left, frame.left);
    top = std::max(top, frame.top);
    return BRect(left - 8, top - 8, left + width + 48, top + height + 48) & frame;
}

// A popup menu is about to open at where (screen coordinates): a new chain of menus begins and the screen behind it is taken.
static void BeginPopup(BMenu* menu, BPoint where)
{
    FindSymbols();
    if (sBeginChain == nullptr || sAddTile == nullptr || sWantsTile == nullptr)
        return;
    sBeginChain(AnyMenu);
    if (sWantsTile(menu))
        CaptureTile(PredictRoot(menu, where));
}

// A submenu is about to open beside its parent's row: the screen behind it, to the right of the parent or to the left when there is
// no room, the way a BMenu places it.
static void CaptureSubmenu(BMenu* submenu)
{
    FindSymbols();
    BMenu* parent = submenu->Supermenu();
    BMenuItem* item = submenu->Superitem();
    if (sWantsTile == nullptr || parent == nullptr || item == nullptr || parent->Window() == nullptr
            || dynamic_cast<BMenuBar*>(parent) != nullptr || !sWantsTile(submenu))
        return;
    float width = 200, height = 300;
    submenu->GetPreferredSize(&width, &height);
    const BRect parentFrame = parent->Window()->Frame();
    const BRect row = parent->ConvertToScreen(item->Frame());
    BScreen screen(B_MAIN_SCREEN_ID);
    const BRect frame = screen.Frame();
    bool shiftedLeft = false;
    BMenu* grandparent = parent->Supermenu();
    if (grandparent != nullptr && dynamic_cast<BMenuBar*>(grandparent) == nullptr && grandparent->Window() != nullptr)
        shiftedLeft = parentFrame.left < grandparent->Window()->Frame().left;
    else if (grandparent == nullptr)
        shiftedLeft = parentFrame.right >= frame.right - 1;
    if (sGoesLeft != nullptr && sGoesLeft(submenu))
        shiftedLeft = true;
    float left, right;
    if (!shiftedLeft && parentFrame.right + 1 + width <= frame.right + 1) {
        left = parentFrame.right - 40;
        right = parentFrame.right + 1 + width + 8;
    } else {
        float menuLeft = parentFrame.left - width - 1;
        if (menuLeft < 0)
            menuLeft = 6;
        left = menuLeft - 8;
        right = std::max(parentFrame.left + 40, menuLeft + width + 8);
    }
    float top = row.top - 8;
    if (row.top + height > frame.bottom + 1)
        top = frame.bottom + 1 - height - 8;
    CaptureTile(BRect(left, std::max(top, frame.top), right, std::min(top + height + 16, frame.bottom)));
}

}   // namespace RoundMenus

// A submenu of a popup menu: the screen behind it is taken as it is attached, just before it is shown.
class RoundSubMenu : public BMenu {
public:
    RoundSubMenu(const char* name) : BMenu(name) {}
    // A newer libbe's BMenu has its own SetFont(), so this class's vtable asks for BMenu::SetFont, which an older libbe (RenkuOS)
    // does not have ("Could not resolve symbol BMenu::SetFont"). BView::SetFont is the one both have.
    void SetFont(const BFont* font, uint32 mask = B_FONT_ALL) override { BView::SetFont(font, mask); }
    virtual void AttachedToWindow() override {
        BMenu::AttachedToWindow();
        BMenu* root = this;
        while (root->Supermenu() != nullptr && dynamic_cast<BMenuBar*>(root->Supermenu()) == nullptr)
            root = root->Supermenu();
        if (dynamic_cast<BPopUpMenu*>(root) != nullptr)
            RoundMenus::CaptureSubmenu(this);
    }
};


// Forward Declarations 
class CricketWindow; 
class ServerTreeItem; 

// true while the main window fills the screen (the chat area's menu marks its Fullscreen item from it)
static bool gMainWindowFullScreen = false;

static std::map<void*, SSL*> gServerSslHandles;
static std::map<void*, int>  gServerRawSockets;

// The version comes from the VERSION file through the Makefile (-DCRICKET_VERSION="0.0.68")
#ifndef CRICKET_VERSION
#error "CRICKET_VERSION is not defined: build with make, which reads it from the VERSION file"
#endif

namespace AppInfo {
    static const char* const VERSION_NUMBER = CRICKET_VERSION;

    // "Cricket IRC Client v.X.Y.Z (Haiku 64-bit)": the system it runs on, which only RenkuOS's own data folder tells apart
    // (its uname says Haiku too), and whether this is the 64-bit or the 32-bit program.
    static const char* BuildVersionString() {
        static char text[96];
        snprintf(text, sizeof(text), "Cricket IRC Client v." CRICKET_VERSION " (%s %s)",
            access("/boot/system/data/renkuos", F_OK) == 0 ? "RenkuOS" : "Haiku", sizeof(void*) == 8 ? "64-bit" : "32-bit");
        return text;
    }
    static const char* const VERSION_STRING = BuildVersionString();
}


using json = nlohmann::json;

const std::string DEFAULT_BG_PATH = "";

struct ServerConfig {
    bool enableInboundTranslation = false;
    std::string geminiApiKey = "";
    std::string geminiModel = "gemini-3.5-flash-lite";
    std::string sourceLanguage = "Auto-Detect";
    std::string targetLanguage = "French";    //
    bool enableOutboundTranslation = false;
    std::string outboundTargetLanguage = "French";
    bool autoSendTranslatedOutbound = false;
    std::string name;
    std::string host;
    uint16 port;
    std::string nick;
    std::string altNick; 
    std::string altNick2; 
    std::string pass;
    std::vector<std::string> autojoin; 
    std::vector<std::string> autocmdlist; 
    bool autoConnect; 
    bool autoReconnect;
    bool hideStatusMessages = false;     // hide all channel status messages (joins, parts, quits, nick changes, kicks, topic changes)
    std::vector<std::string> hideStatusChannels; // channels whose joins, parts and quits are hidden
    bool enableEmoticons;    
    std::string backgroundImagePath; 
    int32 backgroundOpacity;     
    bool wallpaperShow = true;                                  // off: the picture is kept but not shown
    bool wallpaperCapture = false;                              // show the Desktop's own wallpaper, in its place on the screen
    bool wallpaperOn = false;                                   // change the picture now and then
    std::vector<std::string> wallpaperSources = {"folders"};    // any of: folders, bing, wikimedia, wallhaven, picsum, artic
    std::vector<std::string> wallpaperFolders;
    int32 wallpaperInterval = 2;                                // index into CricketWallpaper::IntervalMinutes()
    bool wallpaperRandom = true;                                // folders: random order (off: in order)
    int32 wallpaperIndex = 0;                                   // folders, in order: the next picture
    int32 serverListFontSize = 12;
    int32 chatLogFontSize = 12;
    int32 userListFontSize = 12;
    bool useCustomDrawFunction = true; 
    bool nickAlert = true; 
    bool logChatsToFile = false; 
    bool enableColorCodes = true;
    std::vector<std::string> ignoredNicks; 
    std::vector<std::string> nickColors;
    std::vector<rgb_color>   nickColorValues;
    int32 timestampInterval = 30;
    bool useSASL = false;
    std::string saslUser;
    bool useCertFP = false;      
    std::string certProfileName; 
    std::string certFileName;   
    std::string keyFileName;    
};


struct Config {
	bool enableSpellCheck = false;	
    bool debugEnable = false;
    bool roundedEdges = true;      // rounded corners on the server list, chat, user list and input boxes
    std::vector<ServerConfig> servers;
    std::vector<ServerConfig> customServers; 
    int32 serverListFontSize = 12;
    int32 chatLogFontSize = 12;
    int32 userListFontSize = 12;
    std::string quitMessage = "App Quit";    // the reason only; the version is added when it is sent
    std::string awayMessage = "I am away from my computer right now."; 
    bool useCustomDrawFunction = true;
    int32 timestampInterval = 30;
    std::string searchEngine = "https://duckduckgo.com"; 
    bool showUpdateNotifications = true; 

    // --- DCC file transfers (see dcc.h) ---
    std::string dccDownloadDir = "";     // "" = ~/Downloads
    int32 dccFirstPort = 59200;          // first of 5 listen ports
    bool dccUsePortMapping = true;       // UPnP / NAT-PMP / PCP router forwarding
    std::string dccExternalIP = "";      // manual advertised address override
    bool dccForcePassive = false;        // always offer files with passive DCC
} cfg;

// Whether the status lines of a server are hidden: with 'all' the server's option for everything (joins, parts, quits,
// nick changes, kicks, topic changes); with a channel also that channel's own option for joins, parts and quits
static bool ServerHidesStatus(const char* serverName, bool all, const char* channel = nullptr) {
    const std::string name(serverName != nullptr ? serverName : "");
    for (int custom = 0; custom < 2; custom++) {
        const std::vector<ServerConfig>& list = custom ? cfg.customServers : cfg.servers;
        for (size_t i = 0; i < list.size(); i++) {
            if (list[i].name != name) continue;
            if (list[i].hideStatusMessages) return true;
            if (all || channel == nullptr) return false;
            for (size_t c = 0; c < list[i].hideStatusChannels.size(); c++) {
                if (strcasecmp(list[i].hideStatusChannels[c].c_str(), channel) == 0) return true;
            }
            return false;
        }
    }
    return false;
}

// A list item that is as wide as it can be, so that the list redraws the whole row when the
// item changes (selected, deselected, new text). An item as wide as its text leaves the rest of
// the row alone, and the pill of a selection that moved on is left behind there.
class WideRowItem : public BStringItem {
public:
    WideRowItem(const char* text, uint32 level = 0, bool expanded = true)
        : BStringItem(text, level, expanded) {}

    virtual void Update(BView* owner, const BFont* font) override {
        BStringItem::Update(owner, font);
        SetWidth(4000.0f);
    }
};

// One wallpaper across the server list, the chat and the user list: the picture is scaled to the box
// the three lie in (the splitter), dimmed, and each of them shows the part of it that lies under it,
// so it is one piece and not three.
struct SharedWallpaper {
    BBitmap* source = nullptr;          // the picture (owned by the chat view's picture cache); nullptr = none
    int32    dim = 30;
    BView*   canvas = nullptr;          // the view the three lie in
    BView*   below = nullptr;           // the input row under it: the picture reaches down to its bottom
    BView*   panes[2] = { nullptr, nullptr };   // the server list and the user list (the chat view is the third)
    struct Bar {                        // the topic bar over the chat and the input box under it: they show the wallpaper too
        BTextControl* control = nullptr;
        uint32   serial = 0;            // which picture, and where, the control's text view has its background from
        BPoint   pos;
        BSize    size;
        int32    dim = -1;
        BPoint   frameAt;               // where the window was on the screen when the text view's background was made
        bool     hasFrame = false;
    };
    Bar      bars[2];
    BBitmap* cache = nullptr;           // the picture scaled to the canvas and dimmed, ready to copy
    BBitmap* cacheSource = nullptr;
    int32    cacheW = 0, cacheH = 0, cacheDim = -1;
    bool     cacheLight = false;
    bool     resizing = false;          // the window is being resized: the picture of the old size is stretched
    bool     capture = false;           // the picture is the Desktop's, as big as the screen: each part is cut from where it is on the screen
    bool     dragHide = false;          // (capture) the window is being dragged on a composited desktop that makes it see-through then: the picture is not drawn
    uint32   serial = 0;                // changes with every new cache
    int      textMode = 0;              // 0: the text has the theme's colors; 1: the picture is light but the theme's text is
                                        // light: the text is dark; -1: the picture is dark but the theme's text is dark: light
};
static SharedWallpaper gWall;

// ---- the text over a picture ----
// The theme's text colors are made for the theme's own background. Over a picture that is of the other kind (a dark
// theme with a light picture) the text cannot be read, so while the picture is showing its colors are changed to the
// other kind: a light color to a dark one of the same hue (white to a near black), or the other way round.
static float InkLuma(rgb_color c) { return 0.2126f * c.red + 0.7152f * c.green + 0.0722f * c.blue; }

static rgb_color WallInk(rgb_color c) {
    if (gWall.textMode == 0) return c;
    const float y = InkLuma(c);
    const int hi = std::max(c.red, std::max(c.green, c.blue)), lo = std::min(c.red, std::min(c.green, c.blue));
    const bool gray = (hi - lo) < 30;          // (plain text, no hue to keep)
    rgb_color out = c;
    if (gWall.textMode > 0) {
        if (y < 110.0f) return c;
        if (gray && y > 200.0f) { out.red = out.green = out.blue = 26; return out; }
        out.red = (uint8)(c.red * 0.42f); out.green = (uint8)(c.green * 0.42f); out.blue = (uint8)(c.blue * 0.42f);
    } else {
        if (y > 150.0f) return c;
        if (gray && y < 55.0f) { out.red = out.green = out.blue = 232; return out; }
        out.red = (uint8)(c.red + (255 - c.red) * 0.55f); out.green = (uint8)(c.green + (255 - c.green) * 0.55f);
        out.blue = (uint8)(c.blue + (255 - c.blue) * 0.55f);
    }
    return out;
}

static rgb_color UiInk(color_which which) { return WallInk(ui_color(which)); }

static bool IsWallpaperPane(const BView* view) {
    return view != nullptr && (view == gWall.panes[0] || view == gWall.panes[1]);
}

// A scroll bar beside a list that shows the wallpaper shows it under its thumb too
static bool IsWallpaperBar(const BScrollBar* bar) {
    return bar != nullptr && IsWallpaperPane(bar->Target());
}

// The text color of a view that shows the picture behind its text (a list, the topic bar, the input box); another view
// (a settings window's list) keeps the theme's color.
static rgb_color PaneInk(const BView* view, rgb_color c) {
    if (gWall.textMode == 0 || view == nullptr) return c;
    if (IsWallpaperPane(view) || view == gWall.bars[0].control || view == gWall.bars[1].control)
        return WallInk(c);
    return c;
}

static bool WallpaperActive() {
    return gWall.source != nullptr && gWall.canvas != nullptr && gWall.canvas->Window() != nullptr;
}

// Where a point of a view lies in the window
static BPoint ViewWindowPos(BView* view, BPoint point) {
    return view->ConvertToScreen(point) - view->Window()->Frame().LeftTop();
}

// The picture or its dimming changed: the lists show it (they draw their own background then) or not
static void WallpaperChanged() {
    const bool on = gWall.source != nullptr;
    if (!on) {
        gWall.textMode = 0;             // (no picture: the theme's own text colors; a new picture is looked at again)
        gWall.cacheSource = nullptr;
    }
    for (int i = 0; i < 2; i++) {
        BView* pane = gWall.panes[i];
        if (pane == nullptr || pane->Window() == nullptr) continue;
        // (the picture is also set from Show(), which does not run in the window's thread)
        if (!pane->LockLooper()) continue;
        if (on) pane->SetViewColor(B_TRANSPARENT_COLOR);
        else pane->SetViewUIColor(B_LIST_BACKGROUND_COLOR);
        pane->Invalidate();
        // the bar beside it
        BView* box = pane->Parent();
        for (int32 c = 0; box != nullptr && c < box->CountChildren(); c++)
            box->ChildAt(c)->Invalidate();
        pane->UnlockLooper();
    }

    // The topic bar and the input box: their text views draw no background of their own (what lies under them is
    // the picture, drawn by the control), and the text is laid over that
    for (int i = 0; i < 2; i++) {
    BTextControl* topic = gWall.bars[i].control;
    if (topic != nullptr && topic->Window() != nullptr && topic->LockLooper()) {
        BTextView* text = topic->TextView();
        if (text != nullptr) {
            // the text of the bar is dark over a light picture and light over a dark one (the text there already, and what is typed)
            const rgb_color ink = (on && cfg.roundedEdges) ? WallInk(ui_color(B_DOCUMENT_TEXT_COLOR)) : ui_color(B_DOCUMENT_TEXT_COLOR);
            text->SetFontAndColor(0, text->TextLength(), nullptr, 0, &ink);
            text->SetFontAndColor(nullptr, 0, &ink);
            if (on && cfg.roundedEdges) {
                text->SetViewColor(B_TRANSPARENT_COLOR);
                text->SetDrawingMode(B_OP_ALPHA);
                text->SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
            } else {
                text->ClearViewBitmap();
                text->SetViewUIColor(B_DOCUMENT_BACKGROUND_COLOR);
                text->SetLowColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
                text->SetDrawingMode(B_OP_COPY);
                gWall.bars[i].serial = 0;
            }
            text->Invalidate();
        }
        topic->Invalidate();
        topic->UnlockLooper();
    }
    }
}

static BBitmap* WallpaperPicture(int32 w, int32 h, bool light) {
    if (gWall.capture && gWall.source != nullptr) {
        w = (int32)gWall.source->Bounds().Width() + 1;
        h = (int32)gWall.source->Bounds().Height() + 1;
    }
    if (gWall.cache != nullptr && gWall.cacheSource == gWall.source && gWall.cacheDim == gWall.dim
            && gWall.cacheLight == light && ((gWall.cacheW == w && gWall.cacheH == h) || gWall.resizing))
        return gWall.cache;

    delete gWall.cache;
    gWall.cache = nullptr;
    gWall.cacheSource = gWall.source;
    gWall.cacheW = w; gWall.cacheH = h; gWall.cacheDim = gWall.dim; gWall.cacheLight = light;
    gWall.serial++;

    BRect r(0, 0, w - 1, h - 1);
    BBitmap* off = new BBitmap(r, B_RGB32, true);
    if (off->InitCheck() != B_OK || !off->Lock()) {
        delete off;
        return nullptr;
    }
    BView* v = new BView(r, "wallpaper", B_FOLLOW_NONE, 0);
    off->AddChild(v);
    v->SetDrawingMode(B_OP_COPY);
    v->DrawBitmap(gWall.source, r);
    if (gWall.dim > 0) {
        // over light themes wash with white, over dark themes dim with black
        uint8 alpha = (uint8)((gWall.dim / 100.0f) * 255.0f);
        v->SetHighColor(light ? rgb_color{ 255, 255, 255, alpha } : rgb_color{ 0, 0, 0, alpha });
        v->SetDrawingMode(B_OP_ALPHA);
        v->FillRect(r);
        v->SetDrawingMode(B_OP_COPY);
    }
    v->Sync();
    off->Unlock();
    gWall.cache = off;

    // How light the picture is as it is seen: the mean color of the picture drawn small, with the dimming over it, as a
    // relative luminance. A light picture gets dark text and a dark one light text, whichever the theme is.
    {
        BBitmap* small = new BBitmap(BRect(0, 0, 31, 31), B_RGB32, true);
        if (small->InitCheck() == B_OK && small->Lock()) {
            BView* sv = new BView(BRect(0, 0, 31, 31), "wallpaper_sample", B_FOLLOW_NONE, 0);
            small->AddChild(sv);
            sv->SetDrawingMode(B_OP_COPY);
            sv->DrawBitmap(gWall.source, BRect(0, 0, 31, 31));
            sv->Sync();
            small->Unlock();
            const uint8* bits = (const uint8*)small->Bits();
            const int32 stride = small->BytesPerRow();
            double sum[3] = { 0, 0, 0 };
            for (int32 y = 0; y < 32; y++) {
                for (int32 x = 0; x < 32; x++) {
                    const uint8* p = bits + y * stride + x * 4;      // (blue, green, red, alpha)
                    sum[0] += p[2]; sum[1] += p[1]; sum[2] += p[0];
                }
            }
            // (as it is seen: the dimming laid over the picture, black over a dark theme and white over a light one; this is
            // done again with every change of the dimming, so the slider moves the text from dark to light and back)
            const double veil = gWall.dim > 0 ? gWall.dim / 100.0 : 0.0;
            const double veilColor = light ? 255.0 : 0.0;
            double lin[3];
            for (int i = 0; i < 3; i++) {
                const double seen = (sum[i] / (32 * 32)) * (1.0 - veil) + veilColor * veil;
                const double c = seen / 255.0;
                lin[i] = c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4);
            }
            const double relative = 0.2126 * lin[0] + 0.7152 * lin[1] + 0.0722 * lin[2];
            const bool pictureLight = relative > 0.25;
            const int mode = (pictureLight == light) ? 0 : (pictureLight ? 1 : -1);
            if (mode != gWall.textMode) {
                gWall.textMode = mode;
                // (this runs while a view is drawn: the window is told, and draws everything again with the new colors)
                if (gWall.canvas != nullptr && gWall.canvas->Window() != nullptr)
                    gWall.canvas->Window()->PostMessage('wtmc');
            }
        }
        delete small;
    }
    return off;
}

// Draws into dest of target the part of the picture that lies at windowPos, the window coordinates of
// dest's corner. False if there is no picture (the caller paints its own background then).
// The size of the area the picture covers
static void WallpaperCanvasSize(int32& w, int32& h) {
    if (gWall.capture && gWall.source != nullptr) {
        // (the Desktop's picture is the size of the screen, shown as it is)
        w = (int32)gWall.source->Bounds().Width() + 1;
        h = (int32)gWall.source->Bounds().Height() + 1;
        return;
    }
    BRect canvasBounds = gWall.canvas->Bounds();
    if (gWall.below != nullptr && gWall.below->Window() != nullptr)
        canvasBounds.bottom = gWall.below->ConvertToScreen(BPoint(0, gWall.below->Bounds().bottom)).y
            - gWall.canvas->ConvertToScreen(BPoint(0, 0)).y;
    w = (int32)ceilf(canvasBounds.Width() + 1.0f);
    h = (int32)ceilf(canvasBounds.Height() + 1.0f);
}

// The picture of the shared cache is for the size the area has now (a pane or a list is moved: only what is cut out of
// the picture changes, which costs next to nothing; the window is resized: the picture itself has to be scaled again)
static bool WallpaperCacheCurrent() {
    if (!WallpaperActive() || gWall.cache == nullptr) return false;
    int32 w, h;
    WallpaperCanvasSize(w, h);
    return gWall.cacheSource == gWall.source && gWall.cacheW == w && gWall.cacheH == h;
}

// A composited desktop (Appearance: composited desktop) can make a window see-through while it is dragged (composited drag
// transparency). The window then shows the real desktop through itself, so a copy of the desktop drawn in it, a step behind
// the window, would show as a second picture over it: the copy is left out while the window is dragged.
static bool CompositedDragTransparent() {
    static bigtime_t checked = 0;
    static bool value = false;
    if (checked != 0 && system_time() - checked < 2000000) return value;
    checked = system_time();
    value = false;
    BPath path;
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK || path.Append("system/app_server/appearance") != B_OK) return false;
    BFile file(path.Path(), B_READ_ONLY);
    BMessage settings;
    if (file.InitCheck() != B_OK || settings.Unflatten(&file) != B_OK) return false;
    auto on = [&](const char* name) {
        bool flag = false;
        int32 number = 0;
        float real = 0.0f;
        if (settings.FindBool(name, &flag) == B_OK) return flag;
        if (settings.FindInt32(name, &number) == B_OK) return number != 0;
        if (settings.FindFloat(name, &real) == B_OK) return real > 0.0f;
        return false;
    };
    value = on("composited desktop") && on("composited drag transparency");
    return value;
}

static bool DrawWallpaperPart(BView* target, BRect dest, BPoint windowPos, const BPoint* frameAt = nullptr) {
    if (!WallpaperActive()) return false;
    if (gWall.capture && gWall.dragHide) return false;
    int32 w, h;
    WallpaperCanvasSize(w, h);
    if (w < 2 || h < 2) return false;
    const rgb_color doc = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
    const bool light = (0.2126f * doc.red + 0.7152f * doc.green + 0.0722f * doc.blue) > 128.0f;
    BBitmap* picture = WallpaperPicture(w, h, light);
    if (picture == nullptr) return false;

    // (the picture of the old size is stretched while the window is resized)
    const float sx = (float)gWall.cacheW / w;
    const float sy = (float)gWall.cacheH / h;
    // (the Desktop's picture: a place of the window is the place on the screen it lies at, window corner and all)
    // (frameAt: the window's place a text view's background was made for, so that what is drawn round it fits it)
    const BPoint origin = gWall.capture ? (frameAt != nullptr ? BPoint(-frameAt->x, -frameAt->y)
            : BPoint(-gWall.canvas->Window()->Frame().left, -gWall.canvas->Window()->Frame().top))
        : ViewWindowPos(gWall.canvas, BPoint(0, 0));
    BRect source((windowPos.x - origin.x) * sx, (windowPos.y - origin.y) * sy, 0, 0);
    source.right = source.left + dest.Width() * sx;
    source.bottom = source.top + dest.Height() * sy;

    // what lies outside the picture (a pixel of rounding) is left out
    BRect inside = source & picture->Bounds();
    if (!inside.IsValid()) return false;
    dest.left += (inside.left - source.left) / sx;
    dest.top += (inside.top - source.top) / sy;
    dest.right -= (source.right - inside.right) / sx;
    dest.bottom -= (source.bottom - inside.bottom) / sy;

    target->SetDrawingMode(B_OP_COPY);
    target->DrawBitmap(picture, inside, dest);
    return true;
}

static void SyncBarBackdrop(BTextControl* control);

static void InvalidateTree(BView* view) {
    view->Invalidate();
    for (int32 i = 0; i < view->CountChildren(); i++)
        InvalidateTree(view->ChildAt(i));
}

// The window was moved: the Desktop's picture behind it is another part of the screen's, so everything that shows it is drawn
// again, with the bars' backgrounds made anew
static void WallpaperMoved() {
    if (!gWall.capture || gWall.canvas == nullptr || gWall.canvas->Window() == nullptr) return;
    gWall.serial++;
    for (int i = 0; i < 2; i++) gWall.bars[i].serial = 0;
    // The topic bar and the input box keep the picture as a background of their text views, made when the control is drawn:
    // that would show the place the window was at before, one step behind. It is made now, so that they are drawn right.
    if (cfg.roundedEdges) {
        for (int i = 0; i < 2; i++)
            if (gWall.bars[i].control != nullptr) SyncBarBackdrop(gWall.bars[i].control);
    }
    // (a view that has children is not drawn again for the part they cover: every view in the window is told)
    BView* top = gWall.canvas;
    while (top->Parent() != nullptr) top = top->Parent();
    InvalidateTree(top);
}

// The picture behind what a list draws (the part that is to be drawn over)
static void PaintWallpaperBehind(BView* list, BRect updateRect) {
    if (!IsWallpaperPane(list)) return;
    if (!DrawWallpaperPart(list, updateRect, ViewWindowPos(list, updateRect.LeftTop())) && gWall.capture && gWall.dragHide) {
        // (dragged on a composited desktop that shows the window see-through: the list's own colour, no picture; its view is
        // see-through for the picture, so nothing else would paint over what was there)
        list->SetHighColor(ui_color(B_LIST_BACKGROUND_COLOR));
        list->FillRect(updateRect);
    }
}

// The background of a list row. A selected row is a rounded pill when Rounded Edges is on.
// textRight: where the row's text ends (-1: not known). The rounded highlight of a selected row then ends a little after the
// text and does not run on across the whole list; without it, and in the flat style, the row is highlighted over its whole width.
static void FillListRowBackground(BView* owner, BRect rect, bool selected, float textRight = -1.0f) {
    // The row is the whole width of the list: the items are made that wide (see
    // WideRowItem below), but a row is drawn over the visible width in any case
    rect.left = owner->Bounds().left;
    rect.right = owner->Bounds().right;
    if (!IsWallpaperPane(owner) || !DrawWallpaperPart(owner, rect, ViewWindowPos(owner, rect.LeftTop()))) {
        owner->SetHighColor(ui_color(B_LIST_BACKGROUND_COLOR));
        owner->FillRect(rect);
    }
    if (!selected) return;
    if (cfg.roundedEdges) {
        BRect pill = rect;
        pill.InsetBy(2.0f, 1.0f);
        if (textRight > 0.0f && textRight + 22.0f < pill.right)
            pill.right = textRight + 22.0f;
        owner->PushState();
        owner->SetDrawingMode(B_OP_ALPHA);
        owner->SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        owner->SetHighColor(ui_color(B_LIST_SELECTED_BACKGROUND_COLOR));
        owner->FillRoundRect(pill, 6.0f, 6.0f);
        owner->PopState();
    } else {
        owner->SetHighColor(ui_color(B_LIST_SELECTED_BACKGROUND_COLOR));
        owner->FillRect(rect);
    }
}




// A row under a server is indented by the list, and by the program's own offset for such rows
// (20 and 24 against the 4 of a server): this takes about half of it off for each level
static float LevelIndentTrim(const BListItem* item) {
    return item->OutlineLevel() * floorf((be_control_look->DefaultItemSpacing() + 16.0f) / 2.0f);
}

int selectedConfig = 0;

void ensure_config_dir() {
    BPath path;
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) == B_OK) {
        path.Append("cricket");
        create_directory(path.Path(), 0755);
    }
}

// The picture a profile shows: none when the profile has none, or when it is set not to show it
// (capturing the Desktop's wallpaper is asked for with this in place of a file: the picture is the Desktop's, not a file of Cricket's)
static const char* const kDesktopPicture = "desktop:";

static const char* PictureToShow(const ServerConfig& srv) {
    if (srv.wallpaperCapture) return kDesktopPicture;
    return (srv.wallpaperShow && !srv.backgroundImagePath.empty()) ? srv.backgroundImagePath.c_str() : nullptr;
}

// The wallpaper settings of a server profile from its JSON object (names as in the Linux and Qt versions)
static void LoadWallpaperSettings(const json& s, ServerConfig& srv) {
    srv.wallpaperShow = s.value("wallpaper_show", true);
    srv.wallpaperCapture = s.value("wallpaper_capture", false);
    srv.wallpaperOn = s.value("wallpaper_on", false);
    srv.wallpaperSources.clear();
    srv.wallpaperFolders.clear();
    if (s.contains("wallpaper_sources") && s["wallpaper_sources"].is_array()) {
        for (const auto& item : s["wallpaper_sources"])
            if (item.is_string()) srv.wallpaperSources.push_back(item.get<std::string>());
    }
    if (srv.wallpaperSources.empty()) srv.wallpaperSources.push_back("folders");
    if (s.contains("wallpaper_folders") && s["wallpaper_folders"].is_array()) {
        for (const auto& item : s["wallpaper_folders"])
            if (item.is_string()) srv.wallpaperFolders.push_back(item.get<std::string>());
    }
    srv.wallpaperInterval = s.value("wallpaper_interval", 2);
    if (srv.wallpaperInterval < 0) srv.wallpaperInterval = 0;
    if (srv.wallpaperInterval > 6) srv.wallpaperInterval = 6;
    srv.wallpaperRandom = s.value("wallpaper_random", true);
    srv.wallpaperIndex = s.value("wallpaper_index", 0);
    if (srv.wallpaperIndex < 0) srv.wallpaperIndex = 0;
}

void save_config() {
    ensure_config_dir();
    json j;
    j["enableSpellCheck"] = cfg.enableSpellCheck;
    j["debugEnable"] = cfg.debugEnable;
    j["roundedEdges"] = cfg.roundedEdges;
    j["search_engine"] = cfg.searchEngine;
    j["serverListFontSize"] = cfg.serverListFontSize;
    j["chatLogFontSize"] = cfg.chatLogFontSize;
    j["userListFontSize"] = cfg.userListFontSize;
    j["show_update_notifications"] = cfg.showUpdateNotifications;
    j["dcc_download_dir"] = cfg.dccDownloadDir;
    j["dcc_first_port"] = cfg.dccFirstPort;
    j["dcc_use_port_mapping"] = cfg.dccUsePortMapping;
    j["dcc_external_ip"] = cfg.dccExternalIP;
    j["dcc_force_passive"] = cfg.dccForcePassive;

    // --- STRIP THE VERSION SUFFIX BEFORE SAVING ---
    std::string cleanQuitMsg = cfg.quitMessage;
    size_t suffixPos = cleanQuitMsg.find(" [Cricket IRC Client");
    if (suffixPos != std::string::npos) {
        cleanQuitMsg = cleanQuitMsg.substr(0, suffixPos); 
    }
    j["quitMessage"] = cleanQuitMsg; 
    j["awayMessage"] = cfg.awayMessage;
    j["useCustomDrawFunction"] = cfg.useCustomDrawFunction;
    
    // 1. Save standard/default servers
    json serverArray = json::array();
    for (auto& srv : cfg.servers) {
        json s;        
        s["name"] = srv.name;
        s["host"] = srv.host;
        s["port"] = srv.port;
        s["nick"] = srv.nick;
        s["altNick"] = srv.altNick;
        s["altNick2"] = srv.altNick2; 
        s["pass"] = srv.pass;
        s["autoConnect"] = srv.autoConnect; 
        s["autoReconnect"] = srv.autoReconnect;
        s["hideStatusMessages"] = srv.hideStatusMessages; 
        s["hideStatusChannels"] = srv.hideStatusChannels;
        s["timestampInterval"] = srv.timestampInterval;
        s["nick_alert"] = srv.nickAlert;

        s["use_sasl"] = srv.useSASL;
        s["sasl_user"] = srv.saslUser;
        s["use_certfp"] = srv.useCertFP;
        s["cert_profile_name"] = srv.certProfileName;
        s["cert_file_name"] = srv.certFileName;
        s["key_file_name"]  = srv.keyFileName;
      
        s["background_image"] = srv.backgroundImagePath;         
        s["bg_opacity"] = srv.backgroundOpacity; 
        s["wallpaper_show"] = srv.wallpaperShow;
        s["wallpaper_capture"] = srv.wallpaperCapture;
        s["wallpaper_on"] = srv.wallpaperOn;
        s["wallpaper_sources"] = srv.wallpaperSources;
        s["wallpaper_folders"] = srv.wallpaperFolders;
        s["wallpaper_interval"] = srv.wallpaperInterval;
        s["wallpaper_random"] = srv.wallpaperRandom;
        s["wallpaper_index"] = srv.wallpaperIndex;
        s["enable_emoticons"] = srv.enableEmoticons; 
        s["useCustomDrawFunction"] = srv.useCustomDrawFunction;
        s["logChatsToFile"] = srv.logChatsToFile;
        s["enableColorCodes"] = srv.enableColorCodes; 
		
        s["serverListFontSize"] = srv.serverListFontSize;
        s["chatLogFontSize"] = srv.chatLogFontSize;
        s["userListFontSize"] = srv.userListFontSize;        
	 
        s["enableLiveTranslation"] = srv.enableInboundTranslation;
        s["gemini_api_key"]        = srv.geminiApiKey;
        s["target_language"]       = srv.targetLanguage;
        s["gemini_model"]          = srv.geminiModel;
        s["enableOutboundTranslation"]     = srv.enableOutboundTranslation;
        s["outbound_target_language"]      = srv.outboundTargetLanguage;
        s["auto_send_translated_outbound"] = srv.autoSendTranslatedOutbound;

        json ajArray = json::array();
        for (const auto& chan : srv.autojoin) {
            ajArray.push_back(chan);
        }
        s["autojoin"] = ajArray;

        json acArray = json::array();
        for (const auto& cmd : srv.autocmdlist) {
            acArray.push_back(cmd);
        }
        s["autocmdlist"] = acArray;

        json ignoreArray = json::array();
        for (const auto& nick : srv.ignoredNicks) {
            ignoreArray.push_back(nick);
        }
        s["ignored_nicks"] = ignoreArray; 

        json colorNickArray = json::array();
        for (const auto& name : srv.nickColors) {
            colorNickArray.push_back(name);
        }
        s["nick_color_names"] = colorNickArray;

        json colorValueArray = json::array();
        for (const auto& color : srv.nickColorValues) {
            json rgbObj;
            rgbObj["r"] = color.red;
            rgbObj["g"] = color.green;
            rgbObj["b"] = color.blue;
            colorValueArray.push_back(rgbObj);
        }
        s["nick_color_values"] = colorValueArray;

        serverArray.push_back(s);
    }
    j["servers"] = serverArray;

    // 2. Save custom servers into their own isolated JSON array
    json customServerArray = json::array();
    for (auto& srv : cfg.customServers) {
        json s;        
        s["name"] = srv.name;
        s["host"] = srv.host;
        s["port"] = srv.port;
        s["nick"] = srv.nick;        
        s["altNick"] = srv.altNick;
        s["altNick2"] = srv.altNick2; 
        s["pass"] = srv.pass;
        s["autoConnect"] = srv.autoConnect; 
        s["autoReconnect"] = srv.autoReconnect;
        s["hideStatusMessages"] = srv.hideStatusMessages; 
        s["hideStatusChannels"] = srv.hideStatusChannels;
        s["timestampInterval"] = srv.timestampInterval;
        s["nick_alert"] = srv.nickAlert;

        s["use_sasl"] = srv.useSASL;
        s["sasl_user"] = srv.saslUser;
        s["use_certfp"] = srv.useCertFP;
        s["cert_profile_name"] = srv.certProfileName;
        s["cert_file_name"] = srv.certFileName;
        s["key_file_name"]  = srv.keyFileName;
        
        if (srv.backgroundImagePath.empty()) {
            srv.backgroundImagePath = DEFAULT_BG_PATH;
        }
        
        s["background_image"] = srv.backgroundImagePath;
        
        s["bg_opacity"] = srv.backgroundOpacity; 
        s["wallpaper_show"] = srv.wallpaperShow;
        s["wallpaper_capture"] = srv.wallpaperCapture;
        s["wallpaper_on"] = srv.wallpaperOn;
        s["wallpaper_sources"] = srv.wallpaperSources;
        s["wallpaper_folders"] = srv.wallpaperFolders;
        s["wallpaper_interval"] = srv.wallpaperInterval;
        s["wallpaper_random"] = srv.wallpaperRandom;
        s["wallpaper_index"] = srv.wallpaperIndex;
        s["enable_emoticons"] = srv.enableEmoticons;  
        s["useCustomDrawFunction"] = srv.useCustomDrawFunction;
        s["logChatsToFile"] = srv.logChatsToFile;
        s["enableColorCodes"] = srv.enableColorCodes;   
 	    
        s["serverListFontSize"] = srv.serverListFontSize;
        s["chatLogFontSize"] = srv.chatLogFontSize;
        s["userListFontSize"] = srv.userListFontSize;

        s["enableLiveTranslation"] = srv.enableInboundTranslation;
        s["gemini_api_key"]        = srv.geminiApiKey;
        s["target_language"]       = srv.targetLanguage;
        s["gemini_model"]          = srv.geminiModel;
        s["enableOutboundTranslation"]     = srv.enableOutboundTranslation;
        s["outbound_target_language"]      = srv.outboundTargetLanguage;
        s["auto_send_translated_outbound"] = srv.autoSendTranslatedOutbound;

        json ajArray = json::array();
        for (const auto& chan : srv.autojoin) {
            ajArray.push_back(chan);
        }
        s["autojoin"] = ajArray;

        json acArray = json::array();
        for (const auto& cmd : srv.autocmdlist) {
            acArray.push_back(cmd);
        }
        s["autocmdlist"] = acArray;

        json ignoreArray = json::array();
        for (const auto& nick : srv.ignoredNicks) {
            ignoreArray.push_back(nick);
        }
        s["ignored_nicks"] = ignoreArray; 

        json colorNickArray = json::array();
        for (const auto& name : srv.nickColors) {
            colorNickArray.push_back(name);
        }
        s["nick_color_names"] = colorNickArray;

        json colorValueArray = json::array();
        for (const auto& color : srv.nickColorValues) {
            json rgbObj;
            rgbObj["r"] = color.red;
            rgbObj["g"] = color.green;
            rgbObj["b"] = color.blue;
            colorValueArray.push_back(rgbObj);
        }
        s["nick_color_values"] = colorValueArray;

        customServerArray.push_back(s);
    }
    j["custom_servers"] = customServerArray;

    BPath path;
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) == B_OK) {
        path.Append("cricket/cricketConfig.txt");
        std::ofstream outfile(path.Path());
        if (outfile.is_open()) {
            outfile << j.dump(4);
            outfile.close();
        }
    }
}


void load_config() {
    ensure_config_dir();
    cfg.enableSpellCheck = true;
    cfg.debugEnable = false;
    cfg.roundedEdges = true;
    cfg.useCustomDrawFunction = true;

    cfg.servers.clear(); 
    cfg.customServers.clear();
	
    BPath path;
    bool mustSaveDefaults = false;

    // Ensure the fallback path constant is accessible
    const std::string DEFAULT_BG_PATH = "";
	
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) == B_OK) {
        path.Append("cricket/cricketConfig.txt");
        std::ifstream infile(path.Path());        
        if (infile.is_open()) {
            try {
                json j = json::parse(infile);
                

                BString savedQuit = j.value("quitMessage", "").c_str();

                int32 legacyColonIdx = savedQuit.FindFirst(": Cricket IRC Client");
                if (legacyColonIdx != B_ERROR) {
                    savedQuit.Truncate(legacyColonIdx);
                }

                int32 legacyBracketIdx = savedQuit.FindFirst(" [Cricket IRC Client");
                if (legacyBracketIdx != B_ERROR) {
                    savedQuit.Truncate(legacyBracketIdx);
                }
                savedQuit.Trim();

                // Migrate old installs whose saved reason is just the leftover word
                // "Quit"/"Quit:" (a prior default) -- otherwise it reads "Quit [version]",
                // redundantly restating that this is a quit message.
                if (savedQuit.ICompare("Quit") == 0 || savedQuit.ICompare("Quit:") == 0) {
                    savedQuit = "";
                }

                // Only the reason is kept (shown in Settings, saved); the version is added when sent
                cfg.quitMessage = savedQuit.String();

                cfg.awayMessage = j.value("awayMessage", "I am away from my computer right now.");
                cfg.enableSpellCheck = j.value("enableSpellCheck", true); 
                cfg.debugEnable = j.value("debugEnable", false);             
                cfg.roundedEdges = j.value("roundedEdges", true);
                cfg.serverListFontSize = j.value("serverListFontSize", (int32)12);
                cfg.chatLogFontSize    = j.value("chatLogFontSize", (int32)12);
                cfg.userListFontSize   = j.value("userListFontSize", (int32)12);  
                cfg.useCustomDrawFunction = j.value("useCustomDrawFunction", true);
                cfg.searchEngine = j.value("search_engine", "https://duckduckgo.com");
                cfg.showUpdateNotifications = j.value("show_update_notifications", true);
                cfg.dccDownloadDir = j.value("dcc_download_dir", "");
                cfg.dccFirstPort = j.value("dcc_first_port", (int32)59200);
                cfg.dccUsePortMapping = j.value("dcc_use_port_mapping", true);
                cfg.dccExternalIP = j.value("dcc_external_ip", "");
                cfg.dccForcePassive = j.value("dcc_force_passive", false);
               
                if (j.contains("servers") && j["servers"].is_array()) {
                    for (const auto& s : j["servers"]) {
                        ServerConfig srv;
                        srv.name = s.value("name", "Unknown Server");
                        srv.host = s.value("host", "127.0.0.1");
                        srv.port = s.value("port", (uint16)6697);
                        srv.nick = s.value("nick", "HaikuUser");
                        srv.altNick = s.value("altNick", srv.nick + "+");  
                        srv.altNick2 = s.value("altNick2", srv.nick + "__"); 
                        srv.pass = s.value("pass", "");
                        srv.autoReconnect = s.value("autoReconnect", false); 
                        srv.autoConnect = s.value("autoConnect", false); 
                        srv.hideStatusMessages = s.value("hideStatusMessages", false);
                        srv.hideStatusChannels = s.value("hideStatusChannels", std::vector<std::string>());
                        srv.timestampInterval = s.value("timestampInterval", cfg.timestampInterval);
                        srv.nickAlert = s.value("nick_alert", true);

						srv.backgroundImagePath = s.value("background_image", ""); 
                        srv.backgroundOpacity = s.value("bg_opacity", 30); 
                        LoadWallpaperSettings(s, srv);
                        srv.enableEmoticons = s.value("enable_emoticons", true); 
                        srv.useCustomDrawFunction = s.value("useCustomDrawFunction", cfg.useCustomDrawFunction);
                        srv.logChatsToFile = s.value("logChatsToFile", false);
                        srv.enableColorCodes = s.value("enableColorCodes", true);
                        srv.useSASL = s.value("use_sasl", false);
                        srv.saslUser = s.value("sasl_user", "");
                        srv.useCertFP = s.value("use_certfp", false);
                        srv.certProfileName = s.value("cert_profile_name", "");                        
                        srv.certFileName = s.value("cert_file_name", "");                    
                        srv.keyFileName = s.value("key_file_name", "");                           
						
				        srv.enableInboundTranslation = s.value("enableLiveTranslation", false);
				        srv.geminiApiKey           = s.value("gemini_api_key", "");
				        srv.targetLanguage         = s.value("target_language", "French");
				        srv.geminiModel            = s.value("gemini_model", "gemini-3.5-flash-lite");
				        srv.enableOutboundTranslation  = s.value("enableOutboundTranslation", false);
				        srv.outboundTargetLanguage     = s.value("outbound_target_language", "French");
				        srv.autoSendTranslatedOutbound = s.value("auto_send_translated_outbound", false);
                        srv.serverListFontSize = s.value("serverListFontSize", cfg.serverListFontSize);
                        srv.chatLogFontSize    = s.value("chatLogFontSize", cfg.chatLogFontSize);
                        srv.userListFontSize   = s.value("userListFontSize", cfg.userListFontSize);

                        if (s.contains("autojoin") && s["autojoin"].is_array()) {
                            for (const auto& chan : s["autojoin"]) {
                                srv.autojoin.push_back(chan.get<std::string>());
                            }
                        }
                        
                        if (s.contains("autocmdlist") && s["autocmdlist"].is_array()) {
                            for (const auto& cmd : s["autocmdlist"]) {
                                srv.autocmdlist.push_back(cmd.get<std::string>());
                            }
                        }

                        if (s.contains("ignored_nicks") && s["ignored_nicks"].is_array()) {
                            for (const auto& nick : s["ignored_nicks"]) {
                                srv.ignoredNicks.push_back(nick.get<std::string>());
                            }
                        }
                        
                         // --- DESERIALIZE NICKNAME COLORS ---
                        srv.nickColors.clear();
                        if (s.contains("nick_color_names") && s["nick_color_names"].is_array()) {
                            for (const auto& name : s["nick_color_names"]) {
                                srv.nickColors.push_back(name.get<std::string>());
                            }
                        }

                        srv.nickColorValues.clear();
                        if (s.contains("nick_color_values") && s["nick_color_values"].is_array()) {
                            for (const auto& colorVal : s["nick_color_values"]) {
                                rgb_color c;
                                c.red   = colorVal.value("r", 255);
                                c.green = colorVal.value("g", 255);
                                c.blue  = colorVal.value("b", 255);
                                c.alpha = 255;
                                srv.nickColorValues.push_back(c);
                            }
                        }


                        cfg.servers.push_back(srv);
                    }
                }

                // Parse the custom servers array safely
                if (j.contains("custom_servers") && j["custom_servers"].is_array()) {
                    for (const auto& s : j["custom_servers"]) {
                        ServerConfig srv;
                        srv.name = s.value("name", "Custom Server");
                        srv.host = s.value("host", "127.0.0.1");
                        srv.port = s.value("port", (uint16)6697);
                        srv.nick = s.value("nick", "HaikuUser");                        
                        srv.altNick = s.value("altNick", srv.nick + "+");  
                        srv.altNick2 = s.value("altNick2", srv.nick + "__"); 
                        srv.pass = s.value("pass", "");
                        srv.autoReconnect = s.value("autoReconnect", false); 
                        srv.autoConnect = s.value("autoConnect", false); 
                        srv.hideStatusMessages = s.value("hideStatusMessages", false);
                        srv.hideStatusChannels = s.value("hideStatusChannels", std::vector<std::string>());
                        srv.timestampInterval = s.value("timestampInterval", cfg.timestampInterval);
                        srv.nickAlert = s.value("nick_alert", true);
						srv.backgroundImagePath = s.value("background_image", ""); 
                        srv.backgroundOpacity = s.value("bg_opacity", 30); 
                        LoadWallpaperSettings(s, srv);
                        srv.enableEmoticons = s.value("enable_emoticons", true); 
                        srv.useCustomDrawFunction = s.value("useCustomDrawFunction", cfg.useCustomDrawFunction);
                        srv.logChatsToFile = s.value("logChatsToFile", false);
                        srv.enableColorCodes = s.value("enableColorCodes", true);
                        srv.useSASL = s.value("use_sasl", false);
                        srv.saslUser = s.value("sasl_user", "");
                        srv.useCertFP = s.value("use_certfp", false);
                        srv.certProfileName = s.value("cert_profile_name", "");
                        srv.certFileName = s.value("cert_file_name", "");                    
                        srv.keyFileName = s.value("key_file_name", "");                          
                        
                        srv.enableInboundTranslation = s.value("enableLiveTranslation", false);
				        srv.geminiApiKey           = s.value("gemini_api_key", "");
				        srv.targetLanguage         = s.value("target_language", "French");
				        srv.geminiModel            = s.value("gemini_model", "gemini-3.5-flash-lite");
				        srv.enableOutboundTranslation  = s.value("enableOutboundTranslation", false);
				        srv.outboundTargetLanguage     = s.value("outbound_target_language", "French");
				        srv.autoSendTranslatedOutbound = s.value("auto_send_translated_outbound", false);
				        
                        srv.serverListFontSize = s.value("serverListFontSize", cfg.serverListFontSize);
                        srv.chatLogFontSize    = s.value("chatLogFontSize", cfg.chatLogFontSize);
                        srv.userListFontSize   = s.value("userListFontSize", cfg.userListFontSize);

                        if (s.contains("autojoin") && s["autojoin"].is_array()) {
                            for (const auto& chan : s["autojoin"]) {
                                srv.autojoin.push_back(chan.get<std::string>());
                            }
                        }
                        
                        if (s.contains("autocmdlist") && s["autocmdlist"].is_array()) {
                            for (const auto& cmd : s["autocmdlist"]) {
                                srv.autocmdlist.push_back(cmd.get<std::string>());
                            }
                        }

                        if (s.contains("ignored_nicks") && s["ignored_nicks"].is_array()) {
                            for (const auto& nick : s["ignored_nicks"]) {
                                srv.ignoredNicks.push_back(nick.get<std::string>());
                            }
                        }
                        
                        // --- DESERIALIZE NICKNAME COLORS ---
                        srv.nickColors.clear();
                        if (s.contains("nick_color_names") && s["nick_color_names"].is_array()) {
                            for (const auto& name : s["nick_color_names"]) {
                                srv.nickColors.push_back(name.get<std::string>());
                            }
                        }

                        srv.nickColorValues.clear();
                        if (s.contains("nick_color_values") && s["nick_color_values"].is_array()) {
                            for (const auto& colorVal : s["nick_color_values"]) {
                                rgb_color c;
                                c.red   = colorVal.value("r", 255);
                                c.green = colorVal.value("g", 255);
                                c.blue  = colorVal.value("b", 255);
                                c.alpha = 255;
                                srv.nickColorValues.push_back(c);
                            }
                        }


                        cfg.customServers.push_back(srv);
                    }
                }
            } catch(...) {
                mustSaveDefaults = true;
            }
            infile.close();
        } else {
            mustSaveDefaults = true;
        }
    }

    if (mustSaveDefaults || cfg.servers.empty()) {
        cfg.servers.clear();        
        cfg.customServers.clear(); 
        cfg.useCustomDrawFunction = true; 
        
        // --- FALLBACK FORMAT MATCH ---
        cfg.quitMessage = "App Quit";
        cfg.awayMessage = "I am away from my computer right now.";        
       
        srand(static_cast<unsigned int>(real_time_clock_usecs()));
        int randomSuffix = 1000 + (rand() % 9000);
        BString dynamicNick;
        dynamicNick << "HaikuIRCUser" << randomSuffix;

        // 1. LIBERA CHAT DEFAULT PROFILE
        ServerConfig libera;
        libera.name = "Libera Chat";
        libera.host = "irc.libera.chat";
        libera.port = 6697;
        libera.nick = dynamicNick.String();
        libera.altNick = BString(dynamicNick).Append("+").String(); 
        libera.altNick2 = BString(dynamicNick).Append("__").String();
        libera.pass = "";  
        libera.autoConnect = false;    
        libera.autoReconnect = false;  
       
        libera.useSASL = false;
        libera.saslUser = "";
        libera.useCertFP = false;
        libera.certProfileName = "";
        libera.certFileName = "";                    
        libera.keyFileName = "";   
        
        libera.autojoin = {""};
        libera.autocmdlist = {""};
        libera.ignoredNicks = {}; 
        libera.nickColors = {};       
        libera.nickColorValues = {};  
        libera.timestampInterval = 30;
        
        libera.backgroundImagePath = "";
        libera.backgroundOpacity = 30; 
        libera.enableEmoticons = true; 
        libera.useCustomDrawFunction = cfg.useCustomDrawFunction;
        libera.logChatsToFile = false;
        libera.enableColorCodes = true;
    
        libera.serverListFontSize = cfg.serverListFontSize;
        libera.chatLogFontSize    = cfg.chatLogFontSize;
        libera.userListFontSize   = cfg.userListFontSize;           
         
        libera.enableInboundTranslation = false;
        libera.geminiApiKey = "";
        libera.targetLanguage = "French";
        libera.geminiModel = "gemini-3.5-flash-lite";
        libera.enableOutboundTranslation = false;
        libera.outboundTargetLanguage = "French";
        libera.autoSendTranslatedOutbound = false;
        
        cfg.servers.push_back(libera);

        // 2. OFTC NETWORK DEFAULT PROFILE
        ServerConfig oftc;
        oftc.name = "OFTC";
        oftc.host = "irc.oftc.net";
        oftc.port = 6697;
        oftc.nick = dynamicNick.String();
        oftc.altNick = BString(dynamicNick).Append("+").String();
        oftc.altNick2 = BString(dynamicNick).Append("__").String();
        oftc.pass = ""; 
        oftc.autoConnect = false;
        oftc.autoReconnect = false;         
        oftc.useSASL = false;
        oftc.saslUser = "";
        oftc.useCertFP = false;
        oftc.certProfileName = "";
        oftc.certFileName = "";                    
        oftc.keyFileName = "";          
        
        oftc.autojoin = {"#haiku"};
        oftc.autocmdlist = {""};
        oftc.ignoredNicks = {};
        oftc.nickColors = {};       
        oftc.nickColorValues = {};  
        oftc.timestampInterval = 30;
        
        oftc.backgroundImagePath = "";
        oftc.backgroundOpacity = 30;
        oftc.enableEmoticons = true;
        oftc.useCustomDrawFunction = cfg.useCustomDrawFunction;
        oftc.logChatsToFile = false;
        oftc.enableColorCodes = true;

        oftc.serverListFontSize = cfg.serverListFontSize;
        oftc.chatLogFontSize    = cfg.chatLogFontSize;
        oftc.userListFontSize   = cfg.userListFontSize;
        
        oftc.enableInboundTranslation = false;
        oftc.geminiApiKey = "";
        oftc.targetLanguage = "French";
        oftc.geminiModel = "gemini-3.5-flash-lite";
        oftc.enableOutboundTranslation = false;
        oftc.outboundTargetLanguage = "French";
        oftc.autoSendTranslatedOutbound = false;
               
        cfg.servers.push_back(oftc);        
        

        save_config();
    }
}





// DCC settings from the global config; an empty download folder means ~/Downloads.
static DccSettings CurrentDccSettings()
{
    DccSettings s;
    s.downloadDir = cfg.dccDownloadDir.c_str();
    if (s.downloadDir.Length() == 0) {
        BPath home;
        if (find_directory(B_USER_DIRECTORY, &home) == B_OK) {
            home.Append("Downloads");
            s.downloadDir = home.Path();
        } else {
            s.downloadDir = "/boot/home/Downloads";
        }
    }
    int32 port = cfg.dccFirstPort;
    if (port < 1024 || port > 65530)
        port = 59200;
    s.firstPort = (uint16)port;
    s.portCount = 5;
    s.usePortMapping = cfg.dccUsePortMapping;
    s.externalIP = cfg.dccExternalIP.c_str();
    s.forcePassive = cfg.dccForcePassive;
    return s;
}


static size_t CurlWriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t totalSize = size * nmemb;
    BString* responseString = static_cast<BString*>(userp);
    responseString->Append(static_cast<const char*>(contents), totalSize);
    return totalSize;
}

using namespace BPrivate::Network;

enum {
    MSG_TRANSLATE_LINE_QUEUE = 'TLQU',
    MSG_TRANSLATION_COMPLETE = 'TRCO',
    MSG_TRANSLATE_OUTBOUND_QUEUE = 'TLOQ',
    MSG_OUTBOUND_TRANSLATION_COMPLETE = 'TROC'
};

class GeminiTranslationService : public BLooper {
public:
    GeminiTranslationService() : BLooper("GeminiTranslatorEngine") 
    {
        fSession = new BHttpSession();
        Run(); 
        if (cfg.debugEnable) printf("[GeminiDebug] Asynchronous Service successfully spawned and idling.\n");
    }

    virtual ~GeminiTranslationService() 
    {
        Lock();
        delete fSession;
        Quit();
    }

    virtual void MessageReceived(BMessage* message) override 
    {
        switch (message->what) {
            // =========================================================================
            // --- TRANSLATOR RUNTIME ASYNCHRONOUS NETWORK ENGINE LOOP ---
            // =========================================================================
          case MSG_TRANSLATE_LINE_QUEUE: {
                if (cfg.debugEnable) {
                    printf("\n[GeminiDebug] ==================================================\n");
                    printf("[GeminiDebug] Pipeline Triggered: Processing incoming background message task.\n");
                }

                BString rawLine;
                void* nodePtr = nullptr;
                void* configPtr = nullptr;   
                void* looperPtr = nullptr;

                if (message->FindString("raw_line", &rawLine) != B_OK ||
                    message->FindPointer("server_node", &nodePtr) != B_OK ||
                    message->FindPointer("server_config", &configPtr) != B_OK ||
                    message->FindPointer("window_looper", &looperPtr) != B_OK) {
                    if (cfg.debugEnable) printf("[GeminiDebug] CRITICAL ERROR: Failed to unpack baseline tracking parameters from BMessage container!\n");
                    break;
                }

                rawLine.ReplaceAll("\r", "");
                rawLine.ReplaceAll("\n", "");
                rawLine.Trim();

                if (cfg.debugEnable) printf("[GeminiDebug] Intercepted Network Data: \"%s\"\n", rawLine.String());

                BLooper* targetLooper = static_cast<BLooper*>(looperPtr);

                // Isolate ONLY the spoken text payload block
                BString msgPayload = "";
                int32 msgStart = rawLine.FindFirst(" :");
                if (msgStart != B_ERROR) {
                    rawLine.CopyInto(msgPayload, msgStart + 2, rawLine.Length() - (msgStart + 2));
                    if (cfg.debugEnable) printf("[GeminiDebug] Isolated Content Text To Translate: \"%s\"\n", msgPayload.String());
                } else {
                    msgPayload = rawLine;
                    if (cfg.debugEnable) printf("[GeminiDebug] WARNING: Could not find standard ' :' token. Parsing full layout line boundary.\n");
                }

                msgPayload.ReplaceAll("\r", " ");
                msgPayload.ReplaceAll("\n", " ");
                msgPayload.ReplaceAll("\"", "\\\"");


                ServerConfig* srv = static_cast<ServerConfig*>(configPtr);

                std::string srvModel    = srv->geminiModel;
                std::string srvLanguage = srv->targetLanguage;
                std::string srvApiKey   = srv->geminiApiKey;

                BString jsonPayload;
                jsonPayload << "{\n"
                            << "  \"contents\": [{\n"
                            << "    \"parts\": [{\n"
                            << "      \"text\": \"" << msgPayload << "\"\n"
                            << "    }]\n"
                            << "  }],\n"
                            << "  \"systemInstruction\": {\n"
                            << "    \"parts\": [{\n"
                            << "      \"text\": \"Translate the input chat message to " << srvLanguage.c_str() << ". Keep the tone identical. Respond ONLY with the translation.\"\n"
                            << "    }]\n"
                            << "  }\n"
                            << "}";

                if (cfg.debugEnable) {
                    printf("[GeminiDebug] Server Translation Engine Context Profile: %s\n", srvModel.c_str());
                    printf("[GeminiDebug] Outbound Target Translation Language: %s\n", srvLanguage.c_str());
                    printf("[GeminiDebug] Active Token Key Character Length: %d bytes\n", (int)srvApiKey.length());
                    printf("[GeminiDebug] Assembled JSON Body Payload Data Block:\n%s\n", jsonPayload.String());
                }

                BString jsonResponse = "";
                
                CURL* curl = curl_easy_init();
                if (curl != nullptr) {
                    struct curl_slist* headers = nullptr;
                    
                    headers = curl_slist_append(headers, "Content-Type: application/json");
                    
                    BString authHeader = "x-goog-api-key: ";
                    authHeader << srvApiKey.c_str();
                    headers = curl_slist_append(headers, authHeader.String());

                    // =========================================================================
                    // --- STEP 3: CONSTRUCT THE DYNAMIC MODEL URL ---
                    // =========================================================================
                    // Google places the target model directly within the query path string
                    BString targetUrl = "https://generativelanguage.googleapis.com/v1beta/models/";
                    targetUrl << srvModel.c_str() << ":generateContent";

                    curl_easy_setopt(curl, CURLOPT_URL, targetUrl.String());
                    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
                    curl_easy_setopt(curl, CURLOPT_POST, 1L);
                    
                    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonPayload.String());
                    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, jsonPayload.Length());

                    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlWriteCallback);
                    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &jsonResponse);

                    CURLcode res = curl_easy_perform(curl);
                    if (res != CURLE_OK) {
                        if (cfg.debugEnable) printf("[GeminiDebug] Native libcurl Socket Connection Error: %s\n", curl_easy_strerror(res));
                    } else {
                        if (cfg.debugEnable) printf("[GeminiDebug] Network request dispatched successfully.\n");
                    }

                    curl_slist_free_all(headers);
                    curl_easy_cleanup(curl);
                } else {
                    if (cfg.debugEnable) printf("[GeminiDebug] CRITICAL ERROR: libcurl subsystem failed to initialize library handles!\n");
                }

                if (cfg.debugEnable) printf("[GeminiDebug] Raw Network JSON Response block received from Google:\n%s\n", jsonResponse.String());

                if (jsonResponse.Length() == 0) {
                    if (cfg.debugEnable) {
                        printf("[GeminiDebug] ERROR: Response buffer length evaluates to 0. Pipeline aborted.\n");
                        printf("[GeminiDebug] ==================================================\n");
                    }
                    break;
                }

                // =========================================================================
                // VERIFY GOOGLE RETURNED A VALID TRANSLATION
                // =========================================================================
                BString searchToken = "\"text\":\"";
                int32 startPos = jsonResponse.FindFirst(searchToken);
                
                if (startPos == B_ERROR) {
                    searchToken = "\"text\": \"";
                    startPos = jsonResponse.FindFirst(searchToken);
                }

                if (startPos != B_ERROR) {
                    startPos += searchToken.Length();
                    int32 endPos = jsonResponse.FindFirst('"', startPos);
                    if (endPos != B_ERROR) {
                        BString translatedText;
                        jsonResponse.CopyInto(translatedText, startPos, endPos - startPos);
                        translatedText.ReplaceAll("\\\"", "\"");

                        if (cfg.debugEnable) printf("[GeminiDebug] Parsing SUCCESS! Extracted text: \"%s\"\n", translatedText.String());

                        BString translatedLine = rawLine;
                        if (msgStart != B_ERROR) {
                            translatedLine.Truncate(msgStart + 2);
                            translatedLine.Append(translatedText);
                        } else {
                            translatedLine = translatedText;
                        }

                        BMessage reply(MSG_TRANSLATION_COMPLETE);
                        reply.AddString("translated_line", translatedLine);
                        reply.AddPointer("server_node", nodePtr);
                        targetLooper->PostMessage(&reply);
                    }
                } else {
                    // =====================================================================
                    // --- FAIL-SAFE FALLBACK MODE ---
                    // =====================================================================
                    if (cfg.debugEnable) {
                        printf("[GeminiDebug] PARSING FAILURE: Missing text tokens. (Likely a Quota Limit Error)\n");
                        printf("[GeminiDebug] Deploying Fail-Safe: Routing original raw line to screen.\n");
                    }

                    BMessage reply(MSG_TRANSLATION_COMPLETE);
                    reply.AddString("translated_line", rawLine); 
                    reply.AddPointer("server_node", nodePtr);

                    targetLooper->PostMessage(&reply);
                }
                
                if (cfg.debugEnable) printf("[GeminiDebug] ==================================================\n");
                break;

            }

            // =========================================================================
            // --- TRANSLATOR RUNTIME: OUTBOUND (WHAT-YOU-TYPE) TRANSLATION ---
            // =========================================================================
            case MSG_TRANSLATE_OUTBOUND_QUEUE: {
                if (cfg.debugEnable) {
                    printf("\n[GeminiDebug] ==================================================\n");
                    printf("[GeminiDebug] Outbound Pipeline Triggered: Processing typed message for translation.\n");
                }

                BString originalText;
                BString targetName;
                void* nodePtr = nullptr;
                void* configPtr = nullptr;
                void* looperPtr = nullptr;
                bool autoSend = false;

                if (message->FindString("original_text", &originalText) != B_OK ||
                    message->FindString("target_name", &targetName) != B_OK ||
                    message->FindPointer("server_node", &nodePtr) != B_OK ||
                    message->FindPointer("server_config", &configPtr) != B_OK ||
                    message->FindPointer("window_looper", &looperPtr) != B_OK) {
                    if (cfg.debugEnable) printf("[GeminiDebug] CRITICAL ERROR: Failed to unpack outbound tracking parameters from BMessage container!\n");
                    break;
                }
                message->FindBool("auto_send", &autoSend);

                BLooper* targetLooper = static_cast<BLooper*>(looperPtr);
                ServerConfig* srv = static_cast<ServerConfig*>(configPtr);

                std::string srvModel  = srv->geminiModel;
                std::string outLang   = srv->outboundTargetLanguage;
                std::string srvApiKey = srv->geminiApiKey;

                BString msgPayload = originalText;
                msgPayload.ReplaceAll("\r", " ");
                msgPayload.ReplaceAll("\n", " ");
                msgPayload.ReplaceAll("\"", "\\\"");

                BString jsonPayload;
                jsonPayload << "{\n"
                            << "  \"contents\": [{\n"
                            << "    \"parts\": [{\n"
                            << "      \"text\": \"" << msgPayload << "\"\n"
                            << "    }]\n"
                            << "  }],\n"
                            << "  \"systemInstruction\": {\n"
                            << "    \"parts\": [{\n"
                            << "      \"text\": \"Translate the input chat message to " << outLang.c_str() << ". Keep the tone identical. Respond ONLY with the translation.\"\n"
                            << "    }]\n"
                            << "  }\n"
                            << "}";

                if (cfg.debugEnable) {
                    printf("[GeminiDebug] Outbound Target Translation Language: %s\n", outLang.c_str());
                    printf("[GeminiDebug] Assembled Outbound JSON Body Payload Data Block:\n%s\n", jsonPayload.String());
                }

                BString jsonResponse = "";

                CURL* curl = curl_easy_init();
                if (curl != nullptr) {
                    struct curl_slist* headers = nullptr;

                    headers = curl_slist_append(headers, "Content-Type: application/json");

                    BString authHeader = "x-goog-api-key: ";
                    authHeader << srvApiKey.c_str();
                    headers = curl_slist_append(headers, authHeader.String());

                    BString targetUrl = "https://generativelanguage.googleapis.com/v1beta/models/";
                    targetUrl << srvModel.c_str() << ":generateContent";

                    curl_easy_setopt(curl, CURLOPT_URL, targetUrl.String());
                    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
                    curl_easy_setopt(curl, CURLOPT_POST, 1L);

                    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonPayload.String());
                    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, jsonPayload.Length());

                    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlWriteCallback);
                    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &jsonResponse);

                    CURLcode res = curl_easy_perform(curl);
                    if (res != CURLE_OK) {
                        if (cfg.debugEnable) printf("[GeminiDebug] Native libcurl Socket Connection Error: %s\n", curl_easy_strerror(res));
                    }

                    curl_slist_free_all(headers);
                    curl_easy_cleanup(curl);
                } else {
                    if (cfg.debugEnable) printf("[GeminiDebug] CRITICAL ERROR: libcurl subsystem failed to initialize library handles!\n");
                }

                if (cfg.debugEnable) printf("[GeminiDebug] Raw Outbound Network JSON Response block received from Google:\n%s\n", jsonResponse.String());

                BString translatedText;
                bool success = false;

                if (jsonResponse.Length() > 0) {
                    BString searchToken = "\"text\":\"";
                    int32 startPos = jsonResponse.FindFirst(searchToken);

                    if (startPos == B_ERROR) {
                        searchToken = "\"text\": \"";
                        startPos = jsonResponse.FindFirst(searchToken);
                    }

                    if (startPos != B_ERROR) {
                        startPos += searchToken.Length();
                        int32 endPos = jsonResponse.FindFirst('"', startPos);
                        if (endPos != B_ERROR) {
                            jsonResponse.CopyInto(translatedText, startPos, endPos - startPos);
                            translatedText.ReplaceAll("\\\"", "\"");
                            success = true;
                        }
                    }
                }

                if (cfg.debugEnable) {
                    printf("[GeminiDebug] Outbound translation %s.\n", success ? "SUCCEEDED" : "FAILED (likely a quota limit or parsing error)");
                    printf("[GeminiDebug] ==================================================\n");
                }

                BMessage reply(MSG_OUTBOUND_TRANSLATION_COMPLETE);
                reply.AddBool("success", success);
                reply.AddString("original_text", originalText);
                reply.AddString("target_name", targetName);
                reply.AddBool("auto_send", autoSend);
                reply.AddPointer("server_node", nodePtr);
                if (success) reply.AddString("translated_text", translatedText);

                targetLooper->PostMessage(&reply);
                break;
            }

            default:
                BLooper::MessageReceived(message);
        }
    }

private:
    BHttpSession* fSession;
};

// Declare a single global instance pointer to track our background thread service loop
GeminiTranslationService* gTranslatorService = nullptr;



// =============================================================================
// NATIVE ASYNCHRONOUS UPDATE ENGINE IMPLEMENTATION (CURL ENGINE PASS)
// =============================================================================
// The download window for a newer version: cricketUpdateHelper, next to this program (a build that is not installed) or among
// the installed data; run as a copy from the cache folder, as the installed one is replaced along with the rest of the package.
// false: it could not be started.
static bool StartUpdateHelper(const char* newVersion, const char* package) {
    BString helper;
    const directory_which places[] = { B_USER_DATA_DIRECTORY, B_SYSTEM_DATA_DIRECTORY };
    image_info image;
    int32 cookie = 0;
    while (get_next_image_info(B_CURRENT_TEAM, &cookie, &image) == B_OK) {
        if (image.type != B_APP_IMAGE)
            continue;
        BPath own(image.name), folder;
        if (own.GetParent(&folder) == B_OK && folder.Append("cricketUpdateHelper") == B_OK && BEntry(folder.Path()).Exists())
            helper = folder.Path();
        break;
    }
    for (directory_which which : places) {
        BPath path;
        if (helper.Length() == 0 && find_directory(which, &path) == B_OK && path.Append("cricket/cricketUpdateHelper") == B_OK
            && BEntry(path.Path()).Exists())
            helper = path.Path();
    }
    BPath cache;
    if (helper.Length() == 0 || find_directory(B_USER_CACHE_DIRECTORY, &cache) != B_OK || cache.Append("cricket") != B_OK
        || create_directory(cache.Path(), 0755) != B_OK || cache.Append("cricketUpdateHelper") != B_OK
        || helper.FindFirst('\'') >= 0 || strchr(cache.Path(), '\'') != nullptr)
        return false;
    // (an earlier one may still be open: then the copy fails, and that one is the window the user sees)
    BString copy("cp -a '");
    copy << helper << "' '" << cache.Path() << "' 2>/dev/null";
    system(copy.String());
    if (!BEntry(cache.Path()).Exists())
        return false;
    const pid_t child = fork();
    if (child < 0)
        return false;
    if (child == 0) {
        // on its own: it outlives Cricket, and holds none of its sockets
        setsid();
        const int nothing = open("/dev/null", O_RDWR);
        for (int fd = 0; fd < 3; fd++)
            dup2(nothing, fd);
        for (int fd = 3; fd < 1024; fd++)
            close(fd);
        execl(cache.Path(), cache.Path(), newVersion, CRICKET_VERSION, package, (char*)NULL);
        _exit(127);
    }
    return true;
}

static int32 BackgroundUpdateChecker(void* data) {
    // Wait a brief 5 seconds after application boot to allow UI rendering to finalize completely
    snooze(5000000); 

    if (cfg.debugEnable) printf("[DEBUG_UPDATE] Asynchronous curl update checker running...\n");

    const char* targetUrl = "https://raw.githubusercontent.com/ablyssx74/cricket/refs/heads/main/VERSION";

    BString remoteVersionStr = "";

    CURL* curl = curl_easy_init();
    if (curl != nullptr) {
        curl_easy_setopt(curl, CURLOPT_URL, targetUrl);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlWriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &remoteVersionStr);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "Cricket-Update-Checker/1.0");
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }

    remoteVersionStr.Trim();
    if (cfg.debugEnable) printf("[DEBUG_UPDATE] Raw text received from GitHub: '%s'\n", remoteVersionStr.String());

    if (remoteVersionStr.Length() > 0) {
        BString currentVersionStr = AppInfo::VERSION_STRING;
        if (cfg.debugEnable) printf("[DEBUG_UPDATE] Local AppInfo text before cleaning: '%s'\n", currentVersionStr.String());

        int32 curMajor = 0, curMinor = 0, curRevision = 0;
        int32 remMajor = 0, remMinor = 0, remRevision = 0;

        // The first number of the form X.Y.Z in each text: "Cricket IRC Client v.0.0.82 (Haiku OS)", and the VERSION file of
        // GitHub ("0.0.83", with or without a "v" in front). (A text that starts with the number must work too: the old
        // pattern needed a letter before it, so "0.0.83" was read as 0.0.0 and no update was ever announced.)
        auto parseVersion = [](const char* text, int32& major, int32& minor, int32& revision) {
            for (const char* p = text; *p != '\0'; p++) {
                if (*p < '0' || *p > '9') continue;
                int a = 0, b = 0, c = 0;
                if (sscanf(p, "%d.%d.%d", &a, &b, &c) == 3) {
                    major = a; minor = b; revision = c;
                    return;
                }
                while (p[1] >= '0' && p[1] <= '9') p++;      // (this number is not the start of X.Y.Z: go on after it)
            }
        };
        parseVersion(currentVersionStr.String(), curMajor, curMinor, curRevision);
        parseVersion(remoteVersionStr.String(), remMajor, remMinor, remRevision);

        // Log the cleaned string results visually just for your debug logs
        if (cfg.debugEnable) {
            printf("[DEBUG_UPDATE] Cleaned local target string: '%d.%d.%d'\n", curMajor, curMinor, curRevision);
        }

        // Flatten values down into integers for math checks
        int32 currentFlattened = (curMajor * 1000000) + (curMinor * 1000) + curRevision;
        int32 remoteFlattened  = (remMajor * 1000000) + (remMinor * 1000) + remRevision;

        if (cfg.debugEnable) {
            printf("[DEBUG_UPDATE] Calculated values for math match -> Local: %d | Remote: %d\n", 
                   (int)currentFlattened, (int)remoteFlattened);
        }


        if (remoteFlattened > currentFlattened) {
            if (cfg.debugEnable) printf("[DEBUG_UPDATE] Update matched! Checking alert preference flags...\n");
            
            // =========================================================================
            // CHANNELS AUTO-HIDE PREFERENCE INTERCEPT
            // =========================================================================
            if (!cfg.showUpdateNotifications) {
                if (cfg.debugEnable) printf("[DEBUG_UPDATE] Suppressing desktop alert toast\n");
                return B_OK; // Break out cleanly and silently without throwing the alert box!
            }
            // =========================================================================

            // The window that downloads it, checks the checksum and installs it; where that cannot be started, the banner
            if (StartUpdateHelper(remoteVersionStr.String(), "cricket"))
                return B_OK;

            // Native Haiku desktop notification banner toast window dispatch engine
            BNotification updateAlert(B_INFORMATION_NOTIFICATION);
            updateAlert.SetGroup("Cricket IRC");
            updateAlert.SetTitle("Update Available");
            
            BString alertContent;
            alertContent << "A newer version of Cricket is available! (" << remoteVersionStr 
                         << ")";
            updateAlert.SetContent(alertContent.String());
            
            updateAlert.Send();
            if (cfg.debugEnable) printf("[DEBUG_UPDATE] Toast notification sent successfully.\n");
        } else {
            if (cfg.debugEnable) printf("[DEBUG_UPDATE] Math complete: Client binary is already completely up to date.\n");
        }
    } else {
        if (cfg.debugEnable) printf("[DEBUG_UPDATE] CRITICAL ERR: Raw text data read from pipe buffer was empty!\n");
    }
    
    return B_OK;
}



class PermanentOpRule {
public:
    PermanentOpRule(const char* channel, const char* nick, void* server)
        : fChannel(channel), fNick(nick), fServer(server) {}

    BString fChannel;
    BString fNick;
    void*   fServer;
};





// Hardened, non-recursive, case-insensitive shell-style wildcard matcher (* and ?)
// The color a nickname gets when none of the user's nick patterns matches it: the same one every time (a hash of the
// lowercased nick picks one of ten colors of the mIRC palette, those that read well on the chat's background), the way
// Cricket QT does it. On a dark background the darker ones are lightened.
static rgb_color AutoNickColor(const BString& nick, bool darkBackground) {
	static const uint32 kPalette[16] = {
		0xFFFFFF, 0x000000, 0x00007F, 0x009300, 0xFF0000, 0x7F0000, 0x9C009C, 0xFC7F00,
		0xFFFF00, 0x00FC00, 0x009393, 0x00FFFF, 0x0000FC, 0xFF00FF, 0x7F7F7F, 0xD2D2D2
	};
	static const int kLightBg[10] = { 2, 3, 4, 5, 6, 7, 10, 12, 13, 14 };
	static const int kDarkBg[10] = { 3, 4, 7, 8, 9, 10, 11, 12, 13, 15 };
	uint32 h = 0;
	for (int32 i = 0; i < nick.Length(); i++) {
		uint8 ch = (uint8)nick.ByteAt(i);
		if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
		h = h * 31 + ch;
	}
	const uint32 rgb = kPalette[(darkBackground ? kDarkBg : kLightBg)[h % 10]];
	int r = (rgb >> 16) & 0xFF, g = (rgb >> 8) & 0xFF, b = rgb & 0xFF;
	const int lightness = (std::max(r, std::max(g, b)) + std::min(r, std::min(g, b))) / 2;
	if (darkBackground && lightness < 110) {
		// (a lighter shade: the brightness raised by half)
		r = std::min(255, r * 3 / 2);
		g = std::min(255, g * 3 / 2);
		b = std::min(255, b * 3 / 2);
	}
	rgb_color color = { (uint8)r, (uint8)g, (uint8)b, 255 };
	return color;
}

static bool MatchWildcard(const char* stringToTest, const char* wildcardPattern) {
    if (stringToTest == nullptr || wildcardPattern == nullptr) return false;

    const char* strPtr = stringToTest;
    const char* patPtr = wildcardPattern;
    
    // Save points to backtrack to when a '*' match fails further down the line
    const char* strFallback = nullptr;
    const char* patFallback = nullptr;

    while (*strPtr) {
        if (*patPtr == '*') {
            // Compress consecutive asterisks into a single pass
            while (*patPtr == '*') {
                patPtr++;
            }
            
            // If the pattern ends in a trailing '*', it's an instant success
            if (!*patPtr) return true;

            // Set fallback points to try matching the rest of the pattern 
            // further along the string if this current spot fails.
            patFallback = patPtr;
            strFallback = strPtr; 
            continue;
        }

        // Check for a single character match (? or case-insensitive literal match)
        if (*patPtr == '?' || 
            tolower(static_cast<unsigned char>(*strPtr)) == tolower(static_cast<unsigned char>(*patPtr))) {
            strPtr++;
            patPtr++;
        } 
        else if (patFallback != nullptr) {
            // Mismatch! If we encountered a '*' earlier, rewind the pattern 
            // and advance the string by one character to try again.
            patPtr = patFallback;
            strPtr = ++strFallback;
        } 
        else {
            // Mismatch and no '*' fallback available = instant failure
            return false;
        }
    }

    // String is fully consumed. Skip any remaining trailing asterisks in the pattern.
    while (*patPtr == '*') {
        patPtr++;
    }

    // The match succeeds only if the entire pattern was successfully consumed
    return !*patPtr;
}


class UserListItem : public WideRowItem {
public:
    UserListItem(const char* nickname, bool isAway = false)
        : WideRowItem(""), fIsAway(isAway), fIsOwner(false), fIsAdmin(false), fIsOp(false), fIsHalfOp(false), fIsVoiced(false) {
        
        // Extract any leading prefix from the initial nickname string if passed directly
        BString rawNick = nickname;
        rawNick.Trim();
        
        while (rawNick.Length() > 0) {
            char c = rawNick.ByteAt(0);
            if (c == '~') { fIsOwner = true;  rawNick.Remove(0, 1); }
            else if (c == '&') { fIsAdmin = true;  rawNick.Remove(0, 1); }
            else if (c == '@') { fIsOp = true;     rawNick.Remove(0, 1); }
            else if (c == '%') { fIsHalfOp = true; rawNick.Remove(0, 1); }
            else if (c == '+') { fIsVoiced = true; rawNick.Remove(0, 1); }
            else { break; }
        }
        fCleanNick = rawNick;
        UpdateDisplay();
    }

    void SetAway(bool isAway) { fIsAway = isAway; }
    bool IsAway() const { return fIsAway; }

    const char* GetCleanNick() const { return fCleanNick.String(); }

    void SetMode(char modeChar, bool active) {
        if (modeChar == 'q') fIsOwner = active;
        else if (modeChar == 'a') fIsAdmin = active;
        else if (modeChar == 'o') fIsOp = active;
        else if (modeChar == 'h') fIsHalfOp = active;
        else if (modeChar == 'v') fIsVoiced = active;
        UpdateDisplay();
    }

    // Reconstruct the display string dynamically based on active modes hierarchy
    void UpdateDisplay() {
        BString displayString = "";
        if (fIsOwner) displayString << "~";
        else if (fIsAdmin) displayString << "&";
        else if (fIsOp) displayString << "@";
        else if (fIsHalfOp) displayString << "%";
        else if (fIsVoiced) displayString << "+";
        
        displayString << fCleanNick;
        SetText(displayString.String());
    }

    virtual void DrawItem(BView* owner, BRect frame, bool complete = false) override {
        FillListRowBackground(owner, frame, IsSelected(), frame.left + 4 + owner->StringWidth(Text()));

        if (IsSelected()) {
            owner->SetHighColor(ui_color(B_LIST_SELECTED_ITEM_TEXT_COLOR));
        } else if (fIsAway) {
            rgb_color awayColor = { 140, 140, 140, 255 }; 
            owner->SetHighColor(PaneInk(owner, awayColor));
        } else {
            owner->SetHighColor(PaneInk(owner, ui_color(B_LIST_ITEM_TEXT_COLOR)));
        }

        font_height fh;
        owner->GetFontHeight(&fh);
        float textHeight = fh.ascent + fh.descent;
        
        owner->MovePenTo(frame.left + 4, frame.top + fh.ascent + (frame.Height() - textHeight) / 2);
        owner->DrawString(Text());
    }

private:
    BString fCleanNick;
    bool    fIsAway;
    
    // Explicit mode tracking flags
    bool    fIsOwner;  // ~
    bool    fIsAdmin;  // &
    bool    fIsOp;     // @
    bool    fIsHalfOp; // %
    bool    fIsVoiced; // +
};


enum FragmentType {
    FRAG_TEXT,
    FRAG_ICON
};

// 1. Holds individual text slices after word-wrapping processingZ
struct StyledRunFragment {
    FragmentType type;
    BString      subText;   
    const uint8* iconData;  
    BBitmap*     cachedBitmap; // <-- ADDED: Holds the pre-rendered bitmap asset
    float        width;     
    BFont        font;
    rgb_color    color;

    StyledRunFragment() : type(FRAG_TEXT), iconData(nullptr), cachedBitmap(nullptr), width(0.0f) {}
    
    // <-- ADDED: Guarantees leak-free automatic memory cleanup
    ~StyledRunFragment() {
        delete cachedBitmap; 
    }
};



// A box with rounded corners round a control. The corners lie on the window's flat panel
// color, so they are simply painted: the control sits inside a little padding that keeps its
// square corners within the curve. With Rounded Edges off the padding is 0 and nothing is drawn.
class RoundedFrame : public BView {
public:
    static const float kRadius;
    static const float kPad;

    RoundedFrame(BView* child, float pad = kPad)
        // (B_FULL_UPDATE_ON_RESIZE: the whole outline is drawn again when the window is resized; otherwise only the strip that the
        // resize uncovers is, and the corner that was at the old edge stays behind as speckles along the side)
        : BView("rounded_frame", B_WILL_DRAW | B_FRAME_EVENTS | B_FULL_UPDATE_ON_RESIZE), fPad(pad)
    {
        SetViewUIColor(B_PANEL_BACKGROUND_COLOR);
        fLayout = new BGroupLayout(B_VERTICAL, 0);
        SetLayout(fLayout);
        fLayout->AddView(child);
        fChild = child;
        Apply();
    }

    BView* Child() const { return fChild; }

    // Takes the Rounded Edges setting (live)
    void Apply() {
        float pad = cfg.roundedEdges ? fPad : 0.0f;
        fLayout->SetInsets(pad, pad, pad, pad);
        InvalidateLayout();
        Invalidate();
    }

    virtual void Draw(BRect) override {
        if (!cfg.roundedEdges) return;
        BRect r = Bounds();
        SetDrawingMode(B_OP_ALPHA);
        SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        // the outline is drawn first, the fill inside it, so the curve is smoothed once
        SetHighColor(tint_color(ui_color(B_PANEL_BACKGROUND_COLOR), B_DARKEN_2_TINT));
        FillRoundRect(r, kRadius, kRadius);
        r.InsetBy(1.0f, 1.0f);
        SetHighColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
        FillRoundRect(r, kRadius - 1.0f, kRadius - 1.0f);
        SetDrawingMode(B_OP_COPY);
    }

private:
    BGroupLayout* fLayout;
    BView*        fChild;
    float         fPad;
};
const float RoundedFrame::kRadius = 7.0f;
const float RoundedFrame::kPad = 3.0f;

// A vertical scroll bar for the boxes: with Rounded Edges on, the track is the color of the box
// and only the thumb is drawn, as a pill. The thumb sits where BScrollBar keeps it (its frame is
// worked out the same way as in ScrollBar.cpp), so dragging and clicking behave as usual.
// With Rounded Edges off it is the ordinary scroll bar.
// What a box that shows a picture behind its text gives the scroll bar laid over it: the picture
// of the whole box (the box's outline and rounded corners included), so the bar can show the
// part under it and draw only the thumb on top.
class BackdropProvider {
public:
    virtual ~BackdropProvider() {}
    virtual BBitmap* BoxBackdrop(int32 width, int32 height) = 0;
    virtual void SetBoxMode(bool on) = 0;
};

class FlatScrollBar : public BScrollBar {
public:
    FlatScrollBar(BView* target, color_which background)
        : BScrollBar("flat_scroll", target, 0, 0, B_VERTICAL), fBackground(background),
          fProvider(nullptr), fOverlay(false) {}

    void SetBackdrop(BackdropProvider* provider) { fProvider = provider; }
    void SetOverlay(bool on) { fOverlay = on; Invalidate(); }

    virtual void Draw(BRect updateRect) override {
        if (!cfg.roundedEdges) {
            BScrollBar::Draw(updateRect);
            return;
        }
        SetDrawingMode(B_OP_COPY);
        BBitmap* backdrop = nullptr;
        if (fOverlay && fProvider != nullptr && Parent() != nullptr) {
            BRect box = Parent()->Bounds();
            backdrop = fProvider->BoxBackdrop((int32)ceilf(box.Width() + 1.0f), (int32)ceilf(box.Height() + 1.0f));
        }
        if (backdrop != nullptr) {
            DrawBitmap(backdrop, Frame(), Bounds());     // the part of the box's picture under the bar
        } else if (!IsWallpaperBar(this) || !DrawWallpaperPart(this, updateRect, ViewWindowPos(this, updateRect.LeftTop()))) {
            SetHighColor(ui_color(fBackground));
            FillRect(updateRect);
        }

        float minV, maxV;
        GetRange(&minV, &maxV);
        float proportion = Proportion();
        if (!(minV < maxV && proportion >= 0.0f && proportion < 1.0f))
            return;                      // nothing to scroll: no thumb

        BRect thumb = ThumbFrame();
        thumb.InsetBy(2.0f, 0.0f);
        thumb.right += 1.0f;
        thumb.bottom += 1.0f;
        SetDrawingMode(B_OP_ALPHA);
        SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        SetHighColor(tint_color(ui_color(B_SCROLL_BAR_THUMB_COLOR), B_DARKEN_1_TINT));
        float radius = thumb.Width() / 2.0f;
        FillRoundRect(thumb, radius, radius);
        SetDrawingMode(B_OP_COPY);
    }

    // The pill is grabbed and dragged here, in the one place that knows where it is drawn: the
    // thumb is a thumb for the mouse as well as for the eye. Clicking above or below it scrolls a
    // page. With Rounded Edges off the usual scroll bar does all of it. The bar lies over the
    // chat, and the window gives the clicks on it to the chat, which hands them over with
    // BeginGrab(), GrabMoved() and EndGrab().
    bool IsOverlay() const { return fOverlay && cfg.roundedEdges; }
    bool IsGrabbing() const { return fDragging; }

    // A press at 'where' (in this bar). Returns whether the bar took it.
    bool BeginGrab(BPoint where) {
        float minV, maxV;
        GetRange(&minV, &maxV);
        float proportion = Proportion();
        if (!(minV < maxV && proportion >= 0.0f && proportion < 1.0f))
            return false;                // nothing to scroll
        Geometry g = ThumbGeometry();
        if (where.y >= g.top && where.y <= g.top + g.size) {
            fDragging = true;
            fGrabOffset = where.y - g.top;
        } else {
            float smallStep, largeStep;
            GetSteps(&smallStep, &largeStep);
            SetValue(Value() + (where.y < g.top ? -largeStep : largeStep));
        }
        return true;
    }

    // The pointer is at 'where' (in this bar) while the thumb is held
    void GrabMoved(BPoint where) {
        if (!fDragging) return;
        float minV, maxV;
        GetRange(&minV, &maxV);
        Geometry g = ThumbGeometry();
        if (g.span <= 0.0f || !(minV < maxV)) return;
        float t = (where.y - fGrabOffset - g.base) / g.span;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        SetValue(minV + t * (maxV - minV));
    }

    void EndGrab() { fDragging = false; }

    virtual void MouseDown(BPoint where) override {
        if (!cfg.roundedEdges) {
            BScrollBar::MouseDown(where);
            return;
        }
        int32 buttons = 0;
        BMessage* message = Window() != nullptr ? Window()->CurrentMessage() : nullptr;
        if (message != nullptr) message->FindInt32("buttons", &buttons);
        if ((buttons & B_PRIMARY_MOUSE_BUTTON) == 0)
            return;
        SetMouseEventMask(B_POINTER_EVENTS, B_NO_POINTER_HISTORY);
        BeginGrab(where);
    }

    virtual void MouseMoved(BPoint where, uint32 transit, const BMessage* dragMessage) override {
        if (!fDragging) {
            BScrollBar::MouseMoved(where, transit, dragMessage);
            return;
        }
        GrabMoved(where);
    }

    virtual void MouseUp(BPoint where) override {
        if (fDragging) {
            EndGrab();
            return;
        }
        BScrollBar::MouseUp(where);
    }

private:
    // Where the thumb is and how far it can go, as BScrollBar::_UpdateThumbFrame() works it out
    // (vertical bar): the thumb's top is base + floor(t * span) for a scroll position of t (0..1).
    struct Geometry {
        float top;      // the thumb's top now
        float size;     // its height
        float base;     // its top at the top of the range
        float span;     // how far its top moves over the range
    };

    Geometry ThumbGeometry() {
        scroll_bar_info info;
        get_scroll_bar_info(&info);

        BRect bounds = Bounds();
        bounds.InsetBy(1.0f, 1.0f);
        float minSize = info.min_knob_size;
        float maxSize = bounds.Height();
        float buttonSize = bounds.Width() + 1.0f;

        bool doubleArrows = info.double_arrows
            && Bounds().Height() > (Bounds().Width() + 1.0f) * 4.0f + minSize * 2.0f;
        maxSize -= buttonSize * (doubleArrows ? 4.0f : 2.0f);
        maxSize--;

        float minV, maxV;
        GetRange(&minV, &maxV);
        float thumbSize;
        if (info.proportional) {
            float proportion = Proportion();
            if (minV >= maxV || proportion > 1.0f || proportion < 0.0f)
                proportion = 1.0f;
            if (proportion == 0.0f) {
                float smallStep, largeStep;
                GetSteps(&smallStep, &largeStep);
                proportion = largeStep / (2.0f * (maxV - minV));
                if (proportion > 1.0f) proportion = 1.0f;
            }
            thumbSize = maxSize * proportion;
            if (thumbSize < minSize) thumbSize = minSize;
        } else {
            thumbSize = minSize;
        }
        thumbSize = floorf(thumbSize + 0.5f);
        thumbSize--;

        Geometry g;
        g.size = thumbSize;
        g.span = maxSize - thumbSize - 1.0f;
        g.base = bounds.top + buttonSize * (doubleArrows ? 2.0f : 1.0f) + 1.0f;
        float offset = 0.0f;
        if (maxV > minV)
            offset = floorf(((Value() - minV) / (maxV - minV)) * g.span);
        g.top = g.base + offset;
        return g;
    }

    // The thumb's frame (vertical bar)
    BRect ThumbFrame() {
        Geometry g = ThumbGeometry();
        BRect frame = Bounds();
        frame.InsetBy(1.0f, 1.0f);
        frame.top = g.top;
        frame.bottom = g.top + g.size;
        return frame;
    }

    color_which fBackground;
    BackdropProvider* fProvider;
    bool fOverlay;
    bool fDragging = false;
    float fGrabOffset = 0.0f;   // where the thumb was taken, from its top
};

class FlatScrollView;
static std::vector<FlatScrollView*>& FlatScrollViews() {
    static std::vector<FlatScrollView*> views;
    return views;
}

// A box with a vertical scroll bar (the part of BScrollView the program used). The target and a
// FlatScrollBar sit side by side; with Rounded Edges off it draws the usual scroll view frame.
class FlatScrollView : public BView {
public:
    // overlay: with Rounded Edges on the bar lies over the right edge of the target (which then
    // fills the whole box and shows its picture under the bar); inset: the margin round the target
    // in a rounded box that has no RoundedFrame padding of its own. The two children are placed
    // by hand (a layout would make room for the bar beside the target).
    // autoHide: the bar is only there while the target has more than fits (the target then has the
    // whole width otherwise); the target's changes are looked at by UpdateBar(), which the target
    // calls when its items change, and a pulse covers the rest.
    FlatScrollView(const char* name, BView* target, color_which background = B_DOCUMENT_BACKGROUND_COLOR,
                   bool overlay = false, float inset = 0.0f, bool autoHide = false)
        : BView(name, B_WILL_DRAW | B_FRAME_EVENTS | B_FULL_UPDATE_ON_RESIZE | (autoHide ? B_PULSE_NEEDED : 0)),
          fTarget(target), fOverlayCapable(overlay), fInset(inset), fBarOverlay(false),
          fProvider(nullptr), fAutoHide(autoHide), fBarShown(true)
    {
        SetViewUIColor(B_PANEL_BACKGROUND_COLOR);
        fBar = new FlatScrollBar(target, background);
        fTarget->SetResizingMode(B_FOLLOW_NONE);
        fBar->SetResizingMode(B_FOLLOW_NONE);
        AddChild(fTarget);
        AddChild(fBar);
        if (overlay) {
            fProvider = dynamic_cast<BackdropProvider*>(target);
            fBar->SetBackdrop(fProvider);
        }
        FlatScrollViews().push_back(this);
        Apply();
    }

    virtual ~FlatScrollView() {
        std::vector<FlatScrollView*>& v = FlatScrollViews();
        for (size_t i = 0; i < v.size(); i++) {
            if (v[i] == this) { v.erase(v.begin() + i); break; }
        }
    }

    void Apply() {
        fBarOverlay = cfg.roundedEdges && fOverlayCapable;
        fBar->SetOverlay(fBarOverlay);
        if (fProvider != nullptr) fProvider->SetBoxMode(fBarOverlay);
        InvalidateLayout();
        LayoutChildren();
        Invalidate();
        fBar->Invalidate();
    }

    virtual BSize MinSize() override {
        BSize t = fTarget->MinSize();
        float inset = ContentInset();
        return BSize(t.width + (fBarOverlay ? 0.0f : kBarWidth) + 2 * inset, 40.0f + 2 * inset);
    }
    virtual BSize PreferredSize() override {
        BSize t = fTarget->PreferredSize();
        float inset = ContentInset();
        return BSize(t.width + (fBarOverlay ? 0.0f : kBarWidth) + 2 * inset, t.height + 2 * inset);
    }
    virtual BSize MaxSize() override { return BSize(B_SIZE_UNLIMITED, B_SIZE_UNLIMITED); }

    virtual void FrameResized(float width, float height) override {
        BView::FrameResized(width, height);
        LayoutChildren();
    }
    virtual void AttachedToWindow() override {
        BView::AttachedToWindow();
        LayoutChildren();
    }
    virtual void Pulse() override {
        UpdateBar();
    }

    // Shows the bar if the target has more than fits, and hides it if not (autoHide only)
    void UpdateBar() {
        if (!fAutoHide || fBarOverlay || Window() == nullptr)
            return;
        float minV, maxV;
        fBar->GetRange(&minV, &maxV);
        bool needed = minV < maxV;
        if (needed == fBarShown)
            return;
        fBarShown = needed;
        if (needed) {
            if (fBar->IsHidden()) fBar->Show();
        } else {
            if (!fBar->IsHidden()) fBar->Hide();
        }
        LayoutChildren();
        Invalidate();
        fTarget->Invalidate();
    }

    virtual void Draw(BRect updateRect) override {
        if (cfg.roundedEdges) return;
        BRect rect = Bounds();
        be_control_look->DrawScrollViewFrame(this, rect, updateRect, fBarShown ? fBar->Frame() : BRect(), BRect(),
            ui_color(B_PANEL_BACKGROUND_COLOR), B_FANCY_BORDER, 0, BControlLook::B_ALL_BORDERS);
    }

private:
    static const float kBarWidth;

    float ContentInset() const {
        if (fBarOverlay) return 0.0f;
        return cfg.roundedEdges ? fInset : 2.0f;
    }

    void LayoutChildren() {
        BRect box = Bounds();
        float inset = ContentInset();
        if (fBarOverlay) {
            // the target fills the box; the bar lies over its right edge, inside the box's outline
            MoveAndResize(fTarget, box.left, box.top, box.Width(), box.Height());
            MoveAndResize(fBar, box.right - kBarWidth, box.top + 1.0f, kBarWidth - 1.0f, box.Height() - 2.0f);
        } else {
            BRect inner = box;
            inner.InsetBy(inset, inset);
            MoveAndResize(fBar, inner.right - kBarWidth + 1.0f, inner.top, kBarWidth, inner.Height());
            MoveAndResize(fTarget, inner.left, inner.top, inner.Width() - (fBarShown ? kBarWidth : 0.0f), inner.Height());
        }
    }

    static void MoveAndResize(BView* view, float left, float top, float width, float height) {
        if (width < 1.0f) width = 1.0f;
        if (height < 1.0f) height = 1.0f;
        if (view->Frame().LeftTop() != BPoint(left, top)) view->MoveTo(left, top);
        if (view->Bounds().Width() != width || view->Bounds().Height() != height)
            view->ResizeTo(width, height);
    }

    BView*            fTarget;
    FlatScrollBar*    fBar;
    bool              fOverlayCapable;
    float             fInset;
    bool              fBarOverlay;
    BackdropProvider* fProvider;
    bool              fAutoHide;
    bool              fBarShown;
};
const float FlatScrollView::kBarWidth = 14.0f;

// The server tree: tells the scroll view round it when its items change, so the scroll bar comes
// and goes with the need for it
class ChannelTreeView : public BOutlineListView {
public:
    ChannelTreeView(const char* name) : BOutlineListView(name) {}

    virtual bool AddItem(BListItem* item) override { bool r = BOutlineListView::AddItem(item); ScrollNeedChanged(); return r; }
    virtual bool AddItem(BListItem* item, int32 fullListIndex) override { bool r = BOutlineListView::AddItem(item, fullListIndex); ScrollNeedChanged(); return r; }
    virtual bool AddUnder(BListItem* item, BListItem* superitem) override { bool r = BOutlineListView::AddUnder(item, superitem); ScrollNeedChanged(); return r; }
    virtual bool RemoveItem(BListItem* item) override { bool r = BOutlineListView::RemoveItem(item); ScrollNeedChanged(); return r; }
    virtual BListItem* RemoveItem(int32 fullListIndex) override { BListItem* r = BOutlineListView::RemoveItem(fullListIndex); ScrollNeedChanged(); return r; }
    virtual void MakeEmpty() override { BOutlineListView::MakeEmpty(); ScrollNeedChanged(); }
    virtual void FrameResized(float width, float height) override { BOutlineListView::FrameResized(width, height); ScrollNeedChanged(); }
    // the wallpaper lies still under the rows that scroll
    virtual void Draw(BRect updateRect) override { PaintWallpaperBehind(this, updateRect); BOutlineListView::Draw(updateRect); }
    virtual void ScrollTo(BPoint where) override { BOutlineListView::ScrollTo(where); if (IsWallpaperPane(this)) Invalidate(); }

private:
    void ScrollNeedChanged() {
        FlatScrollView* view = dynamic_cast<FlatScrollView*>(Parent());
        if (view != nullptr) view->UpdateBar();
    }
};

// The user list: shows the wallpaper behind its rows
class UserListView : public BListView {
public:
    UserListView(const char* name) : BListView(name) {}

    virtual void Draw(BRect updateRect) override { PaintWallpaperBehind(this, updateRect); BListView::Draw(updateRect); }
    virtual void ScrollTo(BPoint where) override { BListView::ScrollTo(where); if (IsWallpaperPane(this)) Invalidate(); }
};

// The picture under a bar's text view, as the view's own background bitmap (a child is drawn over its parent's
// background, so the text view has to bring the picture itself; it draws its text over it without a background)
static void SyncBarBackdrop(BTextControl* control) {
    SharedWallpaper::Bar* bar = nullptr;
    for (int i = 0; i < 2; i++)
        if (gWall.bars[i].control == control) bar = &gWall.bars[i];
    BTextView* text = bar != nullptr ? control->TextView() : nullptr;
    if (text == nullptr || control->Window() == nullptr) return;
    if (gWall.capture && gWall.dragHide) {
        // (dragged on a composited desktop that shows the window see-through: no picture behind the text, as without the capture)
        text->ClearViewBitmap();
        text->SetViewColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
        text->Invalidate();
        bar->serial = 0;
        return;
    }
    BRect bounds = text->Bounds();
    const BPoint pos = ViewWindowPos(text, bounds.LeftTop());
    const BSize size(bounds.Width(), bounds.Height());
    if (bar->serial == gWall.serial && bar->dim == gWall.dim && bar->pos == pos && bar->size == size)
        return;

    // The Desktop's picture is the size of the screen and is shown as it is: the picture itself is the view's background, only
    // where it lies changes when the window is moved (nothing is made anew, so a drag stays smooth)
    if (gWall.capture && WallpaperActive()) {
        int32 pw, ph;
        WallpaperCanvasSize(pw, ph);
        const rgb_color doc = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
        const bool light = (0.2126f * doc.red + 0.7152f * doc.green + 0.0722f * doc.blue) > 128.0f;
        BBitmap* picture = pw >= 2 && ph >= 2 ? WallpaperPicture(pw, ph, light) : nullptr;
        BWindow* window = control->Window();
        if (picture != nullptr && window != nullptr) {
            const BPoint at(pos.x + window->Frame().left, pos.y + window->Frame().top);   // the view's corner, on the screen
            const BRect where(bounds.left - at.x, bounds.top - at.y, bounds.left - at.x + picture->Bounds().Width(),
                bounds.top - at.y + picture->Bounds().Height());
            // (a text view paints its own background in its view colour: the picture is the background, so it has none; it
            // had one while the window was dragged, see above)
            text->SetViewColor(B_TRANSPARENT_COLOR);
            text->SetViewBitmap(picture, picture->Bounds(), where, B_FOLLOW_LEFT | B_FOLLOW_TOP, 0);
            bar->serial = gWall.serial; bar->dim = gWall.dim;
            bar->pos = pos; bar->size = size;
            bar->frameAt = window->Frame().LeftTop(); bar->hasFrame = true;
            text->Invalidate();
            control->Invalidate();   // (the margin round the text view is drawn again to fit it)
            return;
        }
    }

    BRect r(0, 0, ceilf(bounds.Width()), ceilf(bounds.Height()));
    BBitmap* part = new BBitmap(r, B_RGB32, true);
    if (part->InitCheck() == B_OK && part->Lock()) {
        BView* v = new BView(r, "bar_backdrop", B_FOLLOW_NONE, 0);
        part->AddChild(v);
        bool done = DrawWallpaperPart(v, r, pos);
        v->Sync();
        part->Unlock();
        if (done) {
            text->SetViewColor(B_TRANSPARENT_COLOR);
            text->SetViewBitmap(part, part->Bounds(), BRect(bounds.left, bounds.top, bounds.left + r.right, bounds.top + r.bottom),
                B_FOLLOW_LEFT | B_FOLLOW_TOP, 0);
            bar->serial = gWall.serial; bar->dim = gWall.dim;
            bar->pos = pos; bar->size = size;
            text->Invalidate();
        }
    }
    delete part;
}

// A BTextControl without its square frame while Rounded Edges is on (the RoundedFrame round it
// is its frame then). The label is still drawn.
class FlatTextControl : public BTextControl {
public:
    FlatTextControl(const char* name, const char* label, const char* text, BMessage* message)
        : BTextControl(name, label, text, message) {}

    virtual void Draw(BRect updateRect) override {
        if (!cfg.roundedEdges) {
            BTextControl::Draw(updateRect);
            return;
        }
        const SharedWallpaper::Bar* bar = this == gWall.bars[0].control ? &gWall.bars[0]
            : (this == gWall.bars[1].control ? &gWall.bars[1] : nullptr);
        if (bar == nullptr
                || !DrawWallpaperPart(this, updateRect, ViewWindowPos(this, updateRect.LeftTop()),
                    gWall.capture && bar->hasFrame ? &bar->frameAt : nullptr)) {
            SetHighColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
            FillRect(updateRect);
        } else {
            SyncBarBackdrop(this);
        }
        const char* text = Label();
        if (text != nullptr && text[0] != '\0') {
            font_height fh;
            GetFontHeight(&fh);
            float y = (Bounds().Height() - (fh.ascent + fh.descent)) / 2.0f + fh.ascent;
            SetHighColor(PaneInk(this, ui_color(B_DOCUMENT_TEXT_COLOR)));
            DrawString(text, BPoint(4.0f, y));
        }
    }
};

// 2. Holds the raw message, its raw style runs, and its calculated display rows
struct StyledLine {
    BStringItem* itemNode; // <-- ADDED: Binds this specific text entry to its channel context node
    BString text;
    text_run_array* runs;
    int32 wrapSig;         // what the rows were wrapped for (width and options); -1 = not wrapped yet
    
    // Explicit template parameters handle nested pointer cleanup automatically
    BObjectList<BObjectList<StyledRunFragment, true>, true> wrappedRows;

    // <-- Constructor now maps the item node tracking layout context
    StyledLine(BStringItem* node, BString t, const text_run_array* r) : wrappedRows(2) {
        itemNode = node;
        text = t;
        wrapSig = -1;
        if (r != nullptr) {
            size_t size = sizeof(text_run_array) + (sizeof(text_run) * (r->count - 1));
            runs = (text_run_array*)malloc(size);
            if (runs != nullptr) {
                runs->count = r->count;
                for (int32 k = 0; k < r->count; k++) {
                    runs->runs[k] = r->runs[k];
                }
            }
        } else {
            runs = nullptr;
        }
    }
    
    ~StyledLine() {
        free(runs);
        wrappedRows.MakeEmpty();
    }
};

// 3. Clean Interface Declaration Block (Contains NO method bodies)
class CustomChatView : public BView, public BackdropProvider {
public:
    CustomChatView(BRect frame, const char* name, uint32 resizingMode, uint32 flags);
    virtual ~CustomChatView(); 

    void AddStyledLine(BStringItem* itemNode, const BString& text, const text_run_array* runs);
    void ClearAllLines();    
    // The lines of every channel stay here while another channel is shown; only the shown
    // channel's lines are wrapped, and only when their wrap is out of date.
    void RemoveLinesFor(BStringItem* itemNode);
    void BeginBulk();                // adding many lines: no wrapping or redraw until EndBulk()
    void EndBulk();
    void InvalidateWrapCache();      // wrap again on next show (emoticon/colour options changed)
    int32 RenderedBytes(BStringItem* itemNode) const;   // how much of the channel's text is in fLines
    int32 RenderedFontSize(BStringItem* itemNode) const;
    void SetRendered(BStringItem* itemNode, int32 bytes, int32 fontSize);
    void SetLineHeight(float height);
    void RecalculateAllLineWraps();
    void RewrapNewestLines(bigtime_t budget);   // while the window is resized: the lines in view first, as many as fit the time
    void SetActiveChannel(BStringItem* activeNode);
    void SetBackgroundImage(const char* filePath);
    void RefreshDesktopWallpaper();
    virtual BBitmap* BoxBackdrop(int32 width, int32 height) override;
    virtual void SetBoxMode(bool on) override;
    void SetBackgroundDimming(int32 level); 

	virtual void KeyDown(const char* bytes, int32 numBytes) override;
	BString GetSelectedText(); 
    virtual void MessageReceived(BMessage* message) override; 
    virtual void MouseMoved(BPoint point, uint32 transit, const BMessage* dragMessage) override;
	virtual void MouseUp(BPoint point) override;
	virtual void MouseDown(BPoint point) override;
	virtual void Draw(BRect updateRect) override;
    virtual void FrameResized(float newWidth, float newHeight) override;
    int32 CountTotalLines() const;
    BString GetLineTextAt(int32 index) const;

private:
    void ParseTextAndIcons(const BString& text, const text_run_array* runs, BObjectList<StyledRunFragment, true>* rawFragments);
    void ComputeWrapForLine(StyledLine* line, float maxWidth, BObjectList<StyledRunFragment, true>* rawFragments);
    virtual void ScrollTo(BPoint point) override;
	void UpdateScrollRange(bool scrollToBottom = false);
    int32 WrapSignature(float maxWidth) const;
    BObjectList<StyledLine, true> fLines; 
    std::map<BStringItem*, std::pair<int32, int32> > fRendered;   // node -> (bytes of text, font size)
    bool                          fBulk;
    BStringItem*                  fActiveChannelNode;
    float                         fLineHeight;
    BBitmap* fBackgroundBitmap;      // the picture (owned by fPictureCache)
    BString  fBackgroundPath;        // the file fBackgroundBitmap was read from
    std::map<std::string, BBitmap*> fPictureCache;   // pictures already read, by file
    std::string fDesktopKey;                         // what the Desktop showed when its picture was made
    BBitmap* fBoxCache;              // the whole box (picture, outline, rounded corners), ready to copy
    BBitmap* fFrameOverlay = nullptr;   // only the outline and the corners, with alpha, to lay over the picture (it does not depend on where the box lies)
    int32    fFrameW = 0, fFrameH = 0;
    uint32   fFrameColors = 0;
    BBitmap* FrameOverlay(int32 w, int32 h);
    int32    fBoxW, fBoxH, fBoxDim;
    bool     fBoxLight;
    uint32   fBoxColors;
    BPoint   fBoxPos;                // where the box lay in the window, and which shared picture, when it was made
    uint32   fBoxSerial;
    BBitmap* fBoxSource;
    bool     fBoxMode;               // Rounded Edges: this view fills the whole box and draws it
    int32    fBackgroundDimmingLevel; 
    bool     fIsSelecting;       // Is the user actively dragging the mouse?
    bool     fBarGrab = false;   // is the scroll bar's thumb held? (the bar lies over this view)
    bool     fResizing = false;  // the window is being resized: the wraps and the pictures catch up when it stops
    BMessageRunner* fResizeRunner = nullptr;
    BPoint   fSelectionStart;    // Mouse down starting point
    BPoint   fSelectionEnd;      // Current mouse dragging point
    
    size_t   fServerIdx;
    bool     fIsCustom;
};



// Constructor
// Update Constructor to handle initial default allocation state 
CustomChatView::CustomChatView(BRect frame, const char* name, uint32 resizingMode, uint32 flags)
    : BView(frame, name, resizingMode, flags | B_WILL_DRAW | B_FRAME_EVENTS | B_NAVIGABLE | B_FULL_UPDATE_ON_RESIZE),
      fIsSelecting(false),      
      fSelectionStart(0, 0),
      fSelectionEnd(0, 0),
      fLines(20),
      fBulk(false),
      fBackgroundBitmap(nullptr),
      fBoxCache(nullptr), fBoxW(0), fBoxH(0), fBoxDim(-1), fBoxLight(false), fBoxColors(0), fBoxPos(-1, -1), fBoxSerial(0),
      fBoxSource(nullptr), fBoxMode(false),
      fBackgroundDimmingLevel(30), 
      fServerIdx(0),
      fIsCustom(false)
{
    fLineHeight = 16.0; 
    fActiveChannelNode = nullptr;
    
    // SetViewColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
    SetViewColor(B_TRANSPARENT_COLOR);
    SetLowColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
}


int32 CustomChatView::CountTotalLines() const {
    return fLines.CountItems();
}

BString CustomChatView::GetLineTextAt(int32 index) const {
    StyledLine* line = fLines.ItemAt(index);
    if (line != nullptr) {
        // Returns the clean unformatted text representation stored in struct
        return line->text; 
    }
    return BString("");
}



void CustomChatView::KeyDown(const char* bytes, int32 numBytes)
{
    if (Window() == nullptr) return;

    // Check if exactly one byte was captured (a standard alphanumeric keystroke)
    if (numBytes == 1) {
        char key = bytes[0];

        // Read the currently active system modifier keys (Shift, Alt, Ctrl, etc.)
        int32 modifiers = 0;
        Window()->CurrentMessage()->FindInt32("modifiers", &modifiers);

        // --- INTERCEPT CTRL+C OR COMMAND+C ---
        // Haiku maps its application shortcuts primarily via the B_COMMAND_KEY modifier flag
        if ((key == 'c' || key == 'C') && (modifiers & B_COMMAND_KEY) != 0) {
            
            BString selectedText = GetSelectedText();
            if (selectedText.Length() > 0) {
                
                // Native Haiku System Clipboard Transaction
                if (be_clipboard->Lock()) {
                    be_clipboard->Clear();
                    
                    BMessage* clipData = be_clipboard->Data();
                    if (clipData != nullptr) {
                        // Pack text selection as raw system character data bytes
                        clipData->AddData("text/plain", B_MIME_TYPE, selectedText.String(), selectedText.Length());
                        be_clipboard->Commit();
                    }
                    be_clipboard->Unlock();
                }
            }
            return; // Swallows the keystroke event so it doesn't leak into underlying views
        }
    }

    // Always pass unhandled keystrokes up to the base class to maintain scrollability
    BView::KeyDown(bytes, numBytes);
}


void CustomChatView::ParseTextAndIcons(const BString& text, const text_run_array* runs, BObjectList<StyledRunFragment, true>* rawFragments)
{
    if (rawFragments == nullptr) return;

    // Standard mIRC 16-color palette
    rgb_color ircPalette[] = {
        { 255, 255, 255, 255 }, { 0,   0,   0,   255 }, { 0,   0,   127, 255 }, { 0,   127, 0,   255 },
        { 255, 0,   0,   255 }, { 127, 0,   0,   255 }, { 127, 0,   127, 255 }, { 255, 127, 0,   255 },
        { 255, 255, 0,   255 }, { 0,   255, 0,   255 }, { 0,   127, 127, 255 }, { 0,   255, 255, 255 },
        { 0,   0,   255, 255 }, { 255, 0,   255, 255 }, { 127, 127, 127, 255 }, { 192, 192, 192, 255 }
    };

    // --- EXTRACT LIVE SERVER OPTION SETTINGS ---
    bool emoticonsEnabled = true;
    bool colorCodesEnabled = false; // Safe default baseline

    if (selectedConfig < (int)cfg.servers.size()) {
        emoticonsEnabled = cfg.servers[selectedConfig].enableEmoticons;
        colorCodesEnabled = cfg.servers[selectedConfig].enableColorCodes;
    } else {
        int customIdx = selectedConfig - cfg.servers.size();
        if (customIdx >= 0 && customIdx < (int)cfg.customServers.size()) {
            emoticonsEnabled = cfg.customServers[customIdx].enableEmoticons;
            colorCodesEnabled = cfg.customServers[customIdx].enableColorCodes;
        }
    }

    struct EmoteMap { const char* trigger; const uint8* data; };
    EmoteMap emotes[] = {
        {":)", (const uint8*)kIconSmile},      {":-)", (const uint8*)kIconSmile},
        {"^^", (const uint8*)kIconCheerful},   {"^_^", (const uint8*)kIconCheerful},
        {":D", (const uint8*)kIconLaughing},   {":-D", (const uint8*)kIconLaughing},
        {":d", (const uint8*)kIconLaughing},   {"lol", (const uint8*)kIconLaughing},  
        {"LOL", (const uint8*)kIconLaughing},  {":|", (const uint8*)kIconConfused},   
        {":-|", (const uint8*)kIconConfused},  {":/", (const uint8*)kIconConfused},   
        {":-\\", (const uint8*)kIconConfused}, {"o_O", (const uint8*)kIconConfused},  
        {"O_o", (const uint8*)kIconConfused},  {":(", (const uint8*)kIconFrown},      
        {":-(", (const uint8*)kIconFrown},     {">_ <", (const uint8*)kIconAnnoyed},  
        {">_(", (const uint8*)kIconAnnoyed},   {">_<", (const uint8*)kIconAnnoyed},
        {";'(", (const uint8*)kIconCrying},    {";-'(", (const uint8*)kIconCrying},
        {"T_T", (const uint8*)kIconCrying},    {";_;", (const uint8*)kIconCrying},
        {";)", (const uint8*)kIconWink},       {";-)", (const uint8*)kIconWink},
        {":P", (const uint8*)kIconTongue},     {":p", (const uint8*)kIconTongue},
        {":-P", (const uint8*)kIconTongue},    {":-p", (const uint8*)kIconTongue},
        {":o", (const uint8*)kIconAstonished}, {":O", (const uint8*)kIconAstonished},
        {":-o", (const uint8*)kIconAstonished},{":-O", (const uint8*)kIconAstonished},
        {":0", (const uint8*)kIconAstonished}, {":-0", (const uint8*)kIconAstonished},
        {"O_O", (const uint8*)kIconWideeyed},  {"o_o", (const uint8*)kIconWideeyed},
        {"8-)", (const uint8*)kIconSunglasses}, {"B)", (const uint8*)kIconSunglasses},
        {"8)", (const uint8*)kIconSunglasses},  {"b)", (const uint8*)kIconSunglasses},
        {"<3", (const uint8*)kIconHeart},       {":*", (const uint8*)kIconKiss},       
        {":-*", (const uint8*)kIconKiss},       {":X", (const uint8*)kIconFrown},      
        {":x", (const uint8*)kIconFrown}
    };
    int32 emoteCount = sizeof(emotes) / sizeof(emotes[0]);

    BFont baseFont;
    GetFont(&baseFont);

    rgb_color activeColor = ui_color(B_DOCUMENT_TEXT_COLOR);
    BFont activeFont = baseFont;
    activeFont.SetFace(B_REGULAR_FACE);

    int32 runCount = (runs != nullptr && runs->count > 0) ? runs->count : 1;
    
    for (int32 i = 0; i < runCount; i++) {
        int32 startPos = 0;
        int32 endPos = text.Length();
        
        if (runs != nullptr && runs->count > 0) {
            startPos = runs->runs[i].offset;
            activeFont = runs->runs[i].font;
            activeColor = runs->runs[i].color;
            if (i + 1 < runs->count) endPos = runs->runs[i+1].offset;
        }
        
        if (startPos >= text.Length() || endPos <= startPos) continue;

        BString runText;
        text.CopyInto(runText, startPos, endPos - startPos);
        int32 currentPos = 0;
        
        while (currentPos < runText.Length()) {
            int32 tagOpen = runText.FindFirst("[", currentPos);
            int32 nextTrigger = runText.Length();
            int32 triggerLength = 0;
            const uint8* foundIcon = nullptr;
            
            if (emoticonsEnabled) {
                for (int32 e = 0; e < emoteCount; e++) {
                    int32 pos = runText.FindFirst(emotes[e].trigger, currentPos);
                    if (pos != B_ERROR && pos < nextTrigger) {
                        bool isValidMatch = true;
                        int32 trigLen = strlen(emotes[e].trigger);
                        
                        if (emotes[e].trigger[0] == ':' && pos + 1 < runText.Length()) {
                            char nextChar = runText.ByteAt(pos + 1);
                            if (isdigit(nextChar)) isValidMatch = false;
                        }
                        if (isValidMatch && pos > 0) {
                            char prevChar = runText.ByteAt(pos - 1);
                            if (isalnum(prevChar) || prevChar == '/') isValidMatch = false;
                        }
                        if (isValidMatch && (pos + trigLen < runText.Length())) {
                            char nextChar = runText.ByteAt(pos + trigLen);
                            if (isalnum(nextChar) || nextChar == '/') isValidMatch = false;
                        }
                        if (isValidMatch) {
                            nextTrigger = pos;
                            triggerLength = trigLen;
                            foundIcon = emotes[e].data;
                        }
                    }
                }
            }

            bool processStyleTagFirst = (tagOpen != B_ERROR && tagOpen < nextTrigger);

            // 1. Process Style Tag Bracket Envelope Block
            if (processStyleTagFirst) {
                if (tagOpen > currentPos) {
                    StyledRunFragment* frag = new StyledRunFragment();
                    frag->type = FRAG_TEXT;
                    runText.CopyInto(frag->subText, currentPos, tagOpen - currentPos);
                    frag->font = activeFont;
                    frag->color = activeColor;
                    frag->width = activeFont.StringWidth(frag->subText.String());
                    rawFragments->AddItem(frag);
                }

                int32 tagClose = runText.FindFirst("]", tagOpen);
                if (tagClose == B_ERROR) {
                    currentPos = tagOpen + 1;
                    continue;
                }

                BString tagContent;
                runText.CopyInto(tagContent, tagOpen + 1, tagClose - tagOpen - 1);

                // --- FOOLPROOF VALIDATION CHECK ---
                bool isValidTag = false;
                if (colorCodesEnabled) {
                    if (tagContent == "B" || tagContent == "R" || tagContent == "C:Reset" || tagContent.StartsWith("C:")) {
                        isValidTag = true;
                    }
                }

                // Check for timestamp fallback rules
                bool looksLikeTimestamp = false;
                if (!isValidTag && tagContent.Length() > 0) {
                    int32 digitCount = 0;
                    int32 localColonCount = 0;
                    for (int32 cIdx = 0; cIdx < tagContent.Length(); cIdx++) {
                        char c = tagContent.ByteAt(cIdx);
                        if (isdigit(c)) digitCount++;
                        else if (c == ':') localColonCount++;
                    }
                    if (digitCount >= 2 && localColonCount >= 1) {
                        isValidTag = true; 
                        looksLikeTimestamp = true;
                    }
                }

 				// If it's a valid formatting tag OR a recognized timestamp, process it
                if (isValidTag) {
                    if (colorCodesEnabled) {
                        if (tagContent.StartsWith("C:") && tagContent != "C:Reset") {
                            BString tempContent = tagContent;
                            tempContent.Remove(0, 2);
                            int32 commaIdx = tempContent.FindFirst(",");
                            BString fgToken = (commaIdx != B_ERROR) ? tempContent.Truncate(commaIdx) : tempContent;
                            fgToken.Trim();

                            if (fgToken.Length() == 7 && fgToken.ByteAt(0) == '#') {
                                // (a color given whole, #RRGGBB: a nickname's own color)
                                unsigned int rgb = 0;
                                if (sscanf(fgToken.String() + 1, "%6x", &rgb) == 1) {
                                    activeColor.red = (rgb >> 16) & 0xFF;
                                    activeColor.green = (rgb >> 8) & 0xFF;
                                    activeColor.blue = rgb & 0xFF;
                                    activeColor.alpha = 255;
                                }
                            } else {
                                int32 pIdx = atoi(fgToken.String());
                                if (pIdx >= 0 && pIdx < 16) activeColor = ircPalette[pIdx];
                            }
                        } 
                        else if (tagContent == "B") {
                            activeFont.SetFace(B_BOLD_FACE);
                        } 
                        else if (tagContent == "R" || tagContent == "C:Reset") {
                            activeColor = (runs != nullptr) ? runs->runs[i].color : ui_color(B_DOCUMENT_TEXT_COLOR);
                            activeFont.SetFace(B_REGULAR_FACE);
                        }
                    }
                    
                    //  Replaced the broken check with explicit flag mapping
                    if (looksLikeTimestamp) { 
                        StyledRunFragment* frag = new StyledRunFragment();
                        frag->type = FRAG_TEXT;
                        runText.CopyInto(frag->subText, tagOpen, (tagClose - tagOpen) + 1);
                        frag->font = activeFont;
                        frag->color = activeColor;
                        frag->width = activeFont.StringWidth(frag->subText.String());
                        rawFragments->AddItem(frag);
                    }

                    currentPos = tagClose + 1;
                }
                // --- FALLBACK: It's regular text like [mycode], don't strip it! ---
                else {
                    StyledRunFragment* frag = new StyledRunFragment();
                    frag->type = FRAG_TEXT;
                    runText.CopyInto(frag->subText, tagOpen, (tagClose - tagOpen) + 1);
                    frag->font = activeFont;
                    frag->color = activeColor;
                    frag->width = activeFont.StringWidth(frag->subText.String());
                    rawFragments->AddItem(frag);

                    currentPos = tagClose + 1;
                }
            }


               // 2. Process Emoticon Token Fragment Block
            else {
                if (nextTrigger > currentPos) {
                    StyledRunFragment* frag = new StyledRunFragment();
                    frag->type = FRAG_TEXT;
                    runText.CopyInto(frag->subText, currentPos, nextTrigger - currentPos);
                    frag->font = activeFont;
                    
                    BString cleanCandidate = frag->subText;
                    cleanCandidate.Trim();
                    
                    // --- REVERTED & CLEANED STRING STRIPPER ---
                    if (cleanCandidate.Length() > 0) {
                        // 1. Strip common channel ranking prefixes (@, +, %)
                        if (cleanCandidate.ByteAt(0) == '@' || cleanCandidate.ByteAt(0) == '+' || cleanCandidate.ByteAt(0) == '%') {
                            cleanCandidate.Remove(0, 1);
                        }
                        
                        // 2. Strip surrounding message angle brackets (<ablyss> -> ablyss)
                        if (cleanCandidate.StartsWith("<") && cleanCandidate.EndsWith(">")) {
                            cleanCandidate.Remove(0, 1);
                            cleanCandidate.Truncate(cleanCandidate.Length() - 1);
                        }
                        
                        // 3. Strip surrounding alternative message parenthesis
                        if (cleanCandidate.StartsWith("(") && cleanCandidate.EndsWith(")")) {
                            cleanCandidate.Remove(0, 1);
                            cleanCandidate.Truncate(cleanCandidate.Length() - 1);
                        }
                        
                        // 4. Strip typical trailing message delimiters
                        if (cleanCandidate.EndsWith(":")) {
                            cleanCandidate.Truncate(cleanCandidate.Length() - 1);
                        }
                        cleanCandidate.Trim();
                    }
                    
                    rgb_color textFragmentColor = activeColor;
                    
					// --- CLEAN REVERTED INDEX LOOKUP LOOP ---
					// --- Main Nick Colorizer ---
					if (cleanCandidate.Length() > 0) {
					    // Dynamically determine the correct config vectors
					    const std::vector<std::string>* colorNicks = nullptr;
					    const std::vector<rgb_color>* colorVals = nullptr;
					
					    if (selectedConfig >= 0 && selectedConfig < (int)cfg.servers.size()) {
					        // Standard server context
					        colorNicks = &cfg.servers[selectedConfig].nickColors;
					        colorVals  = &cfg.servers[selectedConfig].nickColorValues;
					    } else {
					        // Custom server context
					        int customIdx = selectedConfig - (int)cfg.servers.size();
					        if (customIdx >= 0 && customIdx < (int)cfg.customServers.size()) {
					            colorNicks = &cfg.customServers[customIdx].nickColors;
					            colorVals  = &cfg.customServers[customIdx].nickColorValues;
					        }
					    }
					
					    // Execute matching using your wildcard engine
					    if (colorNicks != nullptr && colorVals != nullptr) {
					        for (size_t k = 0; k < colorNicks->size(); k++) {
					            // Using MatchWildcard instead of ICompare allows brackets and patterns to match
					            if (MatchWildcard(cleanCandidate.String(), (*colorNicks)[k].c_str())) {
					                textFragmentColor = (*colorVals)[k];
					                break;
					            }
					        }
					    }
					}
					// --- End Main Nick Colorizer ---
                    frag->color = textFragmentColor; 
                    frag->width = activeFont.StringWidth(frag->subText.String());
                    rawFragments->AddItem(frag);
                }

                if (foundIcon != nullptr) {
                    float iconDimension = fLineHeight;
                    BBitmap* cachedIcon = new BBitmap(BRect(0, 0, iconDimension - 1.0f, iconDimension - 1.0f), B_RGBA32);
                    
                    if (cachedIcon->InitCheck() == B_OK && BIconUtils::GetVectorIcon(foundIcon, 1024, cachedIcon) == B_OK) {
                        StyledRunFragment* frag = new StyledRunFragment();
                        frag->type = FRAG_ICON;
                        frag->cachedBitmap = cachedIcon;
                        frag->width = iconDimension;
                        rawFragments->AddItem(frag);
                    } else {
                        delete cachedIcon;
                    }
                    currentPos = nextTrigger + triggerLength;
                } else {
                    currentPos = nextTrigger;
                }
            }
        }
    }
}



void CustomChatView::SetBackgroundDimming(int32 level)
{
    fBackgroundDimmingLevel = level;
    if (fBackgroundDimmingLevel < 0) fBackgroundDimmingLevel = 0;
    if (fBackgroundDimmingLevel > 100) fBackgroundDimmingLevel = 100;
    gWall.dim = fBackgroundDimmingLevel;
    WallpaperChanged();
    Invalidate(); // Refresh canvas
    if (fBoxMode && Parent() != nullptr) Parent()->Invalidate();    // the bar shows part of it
}

void CustomChatView::ClearAllLines() {
    fLines.MakeEmpty();
    fRendered.clear();
    Invalidate();
}

void CustomChatView::RemoveLinesFor(BStringItem* itemNode) {
    for (int32 i = fLines.CountItems() - 1; i >= 0; i--) {
        StyledLine* line = fLines.ItemAt(i);
        if (line != nullptr && line->itemNode == itemNode)
            delete fLines.RemoveItemAt(i);
    }
    fRendered.erase(itemNode);
}

void CustomChatView::BeginBulk() { fBulk = true; }

void CustomChatView::EndBulk() {
    fBulk = false;
    RecalculateAllLineWraps();
    UpdateScrollRange(true);
    Invalidate();
}

void CustomChatView::InvalidateWrapCache() {
    for (int32 i = 0; i < fLines.CountItems(); i++)
        fLines.ItemAt(i)->wrapSig = -1;
}

int32 CustomChatView::RenderedBytes(BStringItem* itemNode) const {
    auto it = fRendered.find(itemNode);
    return it == fRendered.end() ? -1 : it->second.first;
}

int32 CustomChatView::RenderedFontSize(BStringItem* itemNode) const {
    auto it = fRendered.find(itemNode);
    return it == fRendered.end() ? -1 : it->second.second;
}

void CustomChatView::SetRendered(BStringItem* itemNode, int32 bytes, int32 fontSize) {
    fRendered[itemNode] = std::make_pair(bytes, fontSize);
}

// The width the rows are wrapped to, with the options the wrapping reads.
int32 CustomChatView::WrapSignature(float maxWidth) const {
    int32 sig = ((int32)maxWidth) * 4;
    if (selectedConfig < (int)cfg.servers.size()) {
        if (cfg.servers[selectedConfig].enableEmoticons) sig |= 1;
        if (cfg.servers[selectedConfig].enableColorCodes) sig |= 2;
    } else {
        int customIdx = selectedConfig - cfg.servers.size();
        if (customIdx >= 0 && customIdx < (int)cfg.customServers.size()) {
            if (cfg.customServers[customIdx].enableEmoticons) sig |= 1;
            if (cfg.customServers[customIdx].enableColorCodes) sig |= 2;
        }
    }
    return sig;
}

void CustomChatView::SetLineHeight(float height) {
    fLineHeight = height;
    Invalidate();
}

void CustomChatView::FrameResized(float newWidth, float newHeight) {
    BView::FrameResized(newWidth, newHeight);

    // While the edge is dragged, the wrapping of a long scrollback and the scaling of the pictures are not done at every step
    // (each step would wait for them): the old wraps and the stretched pictures stand in, and one timer that is started again
    // by every step does the work once the dragging pauses. A short channel is wrapped at every step, that is cheap.
    fResizing = true;
    gWall.resizing = true;
    delete fResizeRunner;
    BMessage done('rszD');
    fResizeRunner = new BMessageRunner(BMessenger(this), &done, 80000, 1);

    int32 active = 0;
    for (int32 i = 0; i < fLines.CountItems() && active <= 150; i++) {
        StyledLine* line = fLines.ItemAt(i);
        if (line != nullptr && line->itemNode == fActiveChannelNode)
            active++;
    }
    if (active <= 150) {
        RecalculateAllLineWraps();      // (draws again)
    } else {
        // a long channel: the newest lines, which are the ones in view when the log is at the bottom, are wrapped for the new
        // width within a few milliseconds; the older ones (out of view) keep their wrap until the dragging pauses
        BScrollBar* bar = ScrollBar(B_VERTICAL);
        float lo, hi;
        if (bar != nullptr) {
            bar->GetRange(&lo, &hi);
            if (bar->Value() >= hi - 2.0f)
                RewrapNewestLines(6000);
        }
        Invalidate();
    }
}

void CustomChatView::RewrapNewestLines(bigtime_t budget)
{
    float maxWidth = Bounds().Width() - 36.0f;
    if (maxWidth <= 50.0f) maxWidth = 50.0f;
    const int32 sig = WrapSignature(maxWidth);
    const bigtime_t start = system_time();

    for (int32 i = fLines.CountItems() - 1; i >= 0; i--) {
        StyledLine* line = fLines.ItemAt(i);
        if (line == nullptr || line->itemNode != fActiveChannelNode || line->wrapSig == sig)
            continue;
        BObjectList<StyledRunFragment, true> rawFragments(10);
        ParseTextAndIcons(line->text, line->runs, &rawFragments);
        ComputeWrapForLine(line, maxWidth, &rawFragments);
        line->wrapSig = sig;
        if (system_time() - start > budget)
            break;
    }
    UpdateScrollRange(true);        // the log was at the bottom and stays there
}

CustomChatView::~CustomChatView() {
	delete fResizeRunner;
	delete fBoxCache;
	delete fFrameOverlay;
	for (auto it = fPictureCache.begin(); it != fPictureCache.end(); ++it)
		delete it->second;
    fLines.MakeEmpty();
}


BString CustomChatView::GetSelectedText() {
    if (fSelectionStart == fSelectionEnd) return BString("");

    BString result = "";
    float currentY = 10.0f;

    BRect selRect;
    selRect.left = min_c(fSelectionStart.x, fSelectionEnd.x);
    selRect.right = max_c(fSelectionStart.x, fSelectionEnd.x);
    selRect.top = min_c(fSelectionStart.y, fSelectionEnd.y);
    selRect.bottom = max_c(fSelectionStart.y, fSelectionEnd.y);

    for (int32 i = 0; i < fLines.CountItems(); i++) {
        StyledLine* line = fLines.ItemAt(i);
        if (!line || line->itemNode != fActiveChannelNode) continue;

        for (int32 rowIdx = 0; rowIdx < line->wrappedRows.CountItems(); rowIdx++) {
            BObjectList<StyledRunFragment, true>* row = line->wrappedRows.ItemAt(rowIdx);
            if (!row) continue;

            float rowTop = currentY;
            float rowBottom = currentY + fLineHeight;

            if (rowBottom >= selRect.top && rowTop <= selRect.bottom) {
                float currentX = 10.0f;

                for (int32 fragIdx = 0; fragIdx < row->CountItems(); fragIdx++) {
                    StyledRunFragment* frag = row->ItemAt(fragIdx);
                    if (!frag) continue;

                    if (frag->type != FRAG_TEXT) {
                        currentX += frag->width;
                        continue;
                    }

                    BFont font = frag->font;
                    const char* rawStr = frag->subText.String();
                    int32 textLen = frag->subText.Length();
                    float charLeft = currentX;

                    // Step through the text byte-by-byte to find character layout boundaries
                    for (int32 c = 1; c <= textLen; c++) {
                        // Skip multi-byte UTF-8 continuation bytes so we only measure whole characters
                        if (c < textLen && ((rawStr[c] & 0xC0) == 0x80)) {
                            continue;
                        }

                        float charRight = currentX + font.StringWidth(rawStr, c);

                        // CHARACTER-PRECISION CHECK: 
                        // Does this individual character intersect the selection box?
                        if (charRight >= selRect.left && charLeft <= selRect.right) {
                            // Extract just this specific character sequence into our selection pool
                            int32 startByte = c - 1;
                            while (startByte > 0 && ((rawStr[startByte] & 0xC0) == 0x80)) {
                                startByte--; // Back up to the start of the UTF-8 sequence
                            }
                            
                            BString singleChar;
                            frag->subText.CopyInto(singleChar, startByte, c - startByte);
                            result << singleChar;
                        }
                        charLeft = charRight;
                    }
                    currentX += frag->width;
                }
                
                // Add an explicit newline space if the selection box spans across multiple line rows
                if (rowTop > selRect.top && rowBottom < selRect.bottom) {
                    result << "\n";
                }
            }
            currentY += fLineHeight;
        }
    }
    return result;
}



void CustomChatView::AddStyledLine(BStringItem* itemNode, const BString& text, const text_run_array* runs) {
    if (itemNode == nullptr) return;
    
    BString cleanText = text;
    cleanText.ReplaceAll("\r", " ");
    cleanText.ReplaceAll("\n", " ");

    StyledLine* newLine = new StyledLine(itemNode, cleanText, runs);
    fLines.AddItem(newLine);
    if (fBulk) return;      // EndBulk() wraps what was added

    if (itemNode == fActiveChannelNode) {
        // Enforce the standard 36px buffer so text wrapping matches recalculation loop
        float maxWidth = Bounds().Width() - 36.0f;
        if (maxWidth <= 50.0f) maxWidth = 50.0f;

        BObjectList<StyledRunFragment, true> rawFragments(10);
        ParseTextAndIcons(cleanText, runs, &rawFragments);

        ComputeWrapForLine(newLine, maxWidth, &rawFragments);
        newLine->wrapSig = WrapSignature(maxWidth);
        
        // Pass 'true' so the view snaps down to show newly processed line immediately
        UpdateScrollRange(true); 
        Invalidate();
    }
}






// Update Loop Filter Pass
void CustomChatView::RecalculateAllLineWraps()
{
    // Match the exact 36.0f padding used in AddStyledLine to stop the clipping
    float maxWidth = Bounds().Width() - 36.0f;
    if (maxWidth <= 50.0f) maxWidth = 50.0f;
    const int32 sig = WrapSignature(maxWidth);

    for (int32 i = 0; i < fLines.CountItems(); i++) {
        StyledLine* line = fLines.ItemAt(i);
        
        if (line->itemNode == fActiveChannelNode && line->wrapSig != sig) {
            // Only a line that was not wrapped for this width (and options) is wrapped again
            BObjectList<StyledRunFragment, true> rawFragments(10);
            ParseTextAndIcons(line->text, line->runs, &rawFragments);

            ComputeWrapForLine(line, maxWidth, &rawFragments);
            line->wrapSig = sig;
        }
    }
    UpdateScrollRange(false);
    Invalidate();
}


void CustomChatView::UpdateScrollRange(bool scrollToBottom) {
    // 1. Locate the vertical scrollbar attached to our view parent frame container
    BScrollBar* vScroll = ScrollBar(B_VERTICAL);
    if (vScroll == nullptr) return;

    // 2. Count the total row count for the currently active visible room
    int32 totalActiveRows = 0;
    for (int32 i = 0; i < fLines.CountItems(); i++) {
        StyledLine* line = fLines.ItemAt(i);
        if (line != nullptr && line->itemNode == fActiveChannelNode) {
            totalActiveRows += line->wrappedRows.CountItems();
        }
    }

    // 3. Compute structural height limits
    float totalDocumentHeight = (totalActiveRows * fLineHeight) + 20.0f; // includes visual gutters
    float viewHeight = Bounds().Height();

    // 4. Update the scrollbar range bounds properties
    if (totalDocumentHeight <= viewHeight) {
        // Everything fits on one screen; disable the scrollbar
        vScroll->SetRange(0.0f, 0.0f);
        vScroll->SetProportion(1.0f);
    } else {
        // Document overflows viewport; set maximum scroll bound target
        float maxScrollValue = totalDocumentHeight - viewHeight;
        vScroll->SetRange(0.0f, maxScrollValue);
        
        // Set the size ratio of the scrollbar thumb relative to full canvas height
        vScroll->SetProportion(viewHeight / totalDocumentHeight);
        // A click above or below the thumb scrolls a page; the arrows' step is a line
        vScroll->SetSteps(fLineHeight, viewHeight - fLineHeight);

        // 5. Fire auto-scroll step if flagged or if the user is trailing closely at the bottom
        if (scrollToBottom) {
            vScroll->SetValue(maxScrollValue);
        }
    }
}


void CustomChatView::ComputeWrapForLine(StyledLine* line, float maxWidth, BObjectList<StyledRunFragment, true>* rawFragments)
{
    if (line == nullptr) 
        return;
        
    line->wrappedRows.MakeEmpty();

    if (maxWidth <= 0 || rawFragments == nullptr || rawFragments->IsEmpty()) 
        return;

    BObjectList<StyledRunFragment, true>* currentRow = new BObjectList<StyledRunFragment, true>(5);
    float currentX = 0.0f;

    while (!rawFragments->IsEmpty()) {
        StyledRunFragment* frag = rawFragments->RemoveItemAt(0);
        
        if (frag->type == FRAG_ICON || currentX + frag->width <= maxWidth) {
            currentRow->AddItem(frag);
            currentX += frag->width;
        } else {
            BFont font = frag->font;
            float availableWidth = maxWidth - currentX;
            int32 charCount = 0;
            int32 lastSpaceIdx = -1;
            int32 textLen = frag->subText.Length();
            const char* rawStr = frag->subText.String();
            
            // Step safely through characters to find the smart layout break point
            for (int32 c = 1; c <= textLen; c++) {
                // Keep track of the last space character boundary seen on this line
                if (rawStr[c - 1] == ' ' || rawStr[c - 1] == '\t' || rawStr[c - 1] == '-') {
                    lastSpaceIdx = c;
                }

                float measuredWidth = font.StringWidth(rawStr, c);
                if ((measuredWidth + 1.0f) <= availableWidth) {
                    charCount = c;
                } else {
                    break;
                }
            }
            
            // INTELLIGENT WRAP CORRECTION: 
            // If we found a space character inside the text block that fits, slice 
            // at the word boundary instead of slicing midway through a word!
            if (lastSpaceIdx > 0 && charCount < textLen && lastSpaceIdx <= charCount) {
                charCount = lastSpaceIdx;
            }
            
            // Infinite Loop Protection: If a single word or a long URL is simply too wide 
            // to fit on an empty line row, force character-by-character slicing.
            if (charCount == 0 && currentX == 0.0f && textLen > 0) {
                charCount = 1;
                while (charCount < textLen && ((rawStr[charCount] & 0xC0) == 0x80)) {
                    charCount++;
                }
            }
            
            if (charCount > 0) {
                StyledRunFragment* leftPart = new StyledRunFragment();
                leftPart->type = FRAG_TEXT;
                leftPart->font = frag->font;
                leftPart->color = frag->color;
                frag->subText.CopyInto(leftPart->subText, 0, charCount);
                leftPart->width = font.StringWidth(leftPart->subText.String());
                currentRow->AddItem(leftPart);
                
                frag->subText.Remove(0, charCount);
                frag->width = font.StringWidth(frag->subText.String());
            }
            
            line->wrappedRows.AddItem(currentRow);
            
            // Allocate a clean row container for the next line block row
            currentRow = new BObjectList<StyledRunFragment, true>(5);
            currentX = 0.0f;

            if (frag->subText.Length() > 0 || frag->type == FRAG_ICON) {
                rawFragments->AddItem(frag, 0);
            } else {
                delete frag; 
            }
        }
    }
    
    if (!currentRow->IsEmpty()) {
        line->wrappedRows.AddItem(currentRow);
    } else {
        delete currentRow;
    }
}




void CustomChatView::ScrollTo(BPoint point) {
    BView::ScrollTo(point);
    Invalidate(); 
}





// Channel Room Switcher Method
void CustomChatView::SetActiveChannel(BStringItem* activeNode) {
    if (fActiveChannelNode != activeNode) {
        fActiveChannelNode = activeNode;

        // =========================================================================
        // DYNAMIC MULTI-SERVER CONFIGURATION SYNC ENGINE
        // =========================================================================
        // Traverse the view hierarchy on the fly to find the parent server node
        if (fActiveChannelNode != nullptr && Window() != nullptr) {
            // Locate your sidebar tree control dynamically from the parent window context
            BOutlineListView* channelTree = dynamic_cast<BOutlineListView*>(Window()->FindView("ChannelTree"));
            
            if (channelTree != nullptr) {
                // Use Superitem instead of Parent to trace the tree node hierarchy upward
                BStringItem* parentServer = static_cast<BStringItem*>(channelTree->Superitem(fActiveChannelNode));
                
                if (parentServer != nullptr && parentServer->Text() != nullptr) {
                    std::string targetServerName = parentServer->Text();
                    bool foundProfile = false;

                    // Match the parent node's text against your global profile vectors
                    for (size_t i = 0; i < cfg.servers.size(); i++) {
                        if (cfg.servers[i].name == targetServerName) {
                            fServerIdx = i;
                            fIsCustom = false;
                            foundProfile = true;
                            break;
                        }
                    }
                    if (!foundProfile) {
                        for (size_t i = 0; i < cfg.customServers.size(); i++) {
                            if (cfg.customServers[i].name == targetServerName) {
                                fServerIdx = i;
                                fIsCustom = true;
                                foundProfile = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
        // =========================================================================

        // Re-wrap rows because a different chat window layout might require different view space setups
        RecalculateAllLineWraps(); 
        UpdateScrollRange(true); 
        Invalidate();
    }
}



// Intercept System-wide Color/Theme Changes Live
void CustomChatView::MessageReceived(BMessage* message) {
    switch (message->what) {
        case 'rszD': {
            // the dragging paused: the wraps and the pictures for the size the window has now
            delete fResizeRunner;
            fResizeRunner = nullptr;
            fResizing = false;
            gWall.resizing = false;
            WallpaperChanged();             // the lists take the picture of the size the window has now
            RecalculateAllLineWraps();      // (draws again)
            break;
        }
        case B_MOUSE_WHEEL_CHANGED: {
            float deltaY = 0.0f;
            if (message->FindFloat("be:wheel_delta_y", &deltaY) == B_OK && deltaY != 0.0f) {
                
                BScrollBar* vScrollBar = ScrollBar(B_VERTICAL);
                if (vScrollBar != nullptr) {
                    float currentVal = vScrollBar->Value();
                    
                    // Proportional rapid-scrolling multiplier calculation
                    float acceleratedScrollAmount = deltaY * (fLineHeight * 1.5f);
                    
                    vScrollBar->SetValue(currentVal + acceleratedScrollAmount);

                    // Force a global redraw of the view layout hierarchy.
                    // This tells the App Server to refresh the background image canvas,
                    // completely eliminating text smearing and tearing when scrolling.
                    Invalidate();
                    return; 
                }
            }
            break;
        }
        
        
        // =========================================================================
        // SYSTEM CLIPBOARD COPY ACTION CASE EXTENSION
        // =========================================================================
        case B_COPY: {
            BString selectedText = GetSelectedText();
            
            // Clean up raw text string format boundaries before clipboard transaction commit
            selectedText.Trim();
            selectedText.ReplaceAll("\r", "");
            selectedText.ReplaceAll("\n", " ");
            selectedText.Trim();

            if (selectedText.Length() > 0) {
                // 1. Gain an exclusive operational access lock over the Haiku App Server clipboard matrix
                if (be_clipboard->Lock()) {
                    // 2. Clear out legacy string payloads sitting inside the clipboard storage registers
                    be_clipboard->Clear();
                    
                    // 3. Fetch the storage message data parcel object container
                    BMessage* clipboardData = be_clipboard->Data();
                    if (clipboardData != nullptr) {
                        // Pack text content matching the standard canonical raw data guidelines
                        clipboardData->AddData("text/plain", B_MIME_TYPE, 
                                               selectedText.String(), selectedText.Length());
                        
                        // 4. Commit transaction immediately to broad-cast clipboard values globally
                        be_clipboard->Commit();
                    }
                    
                    // 5. Release access constraints safely to prevent application lock stalls
                    be_clipboard->Unlock();
                }
            }
            break;
        }

        case MSG_TRIGGER_REPLIES_SEARCH: {
            if (Window() != nullptr) {
                // Post our unique identifier token cleanly up to the main window thread
                BMessage searchCmd(MSG_TRIGGER_REPLIES_SEARCH);
                Window()->PostMessage(&searchCmd);
            }
            break;
        }   

        case MSG_CLEAR_CUSTOM_BUFFER: {
            // 1. Loop backward and purge only rows matching our current active room context node
            for (int32 i = fLines.CountItems() - 1; i >= 0; i--) {
                StyledLine* line = fLines.ItemAt(i);
                if (line != nullptr && line->itemNode == fActiveChannelNode) {
                    delete fLines.RemoveItemAt(i);
                }
            }

            // 2. Alert the parent main window to completely wipe out the background text string cache maps
            if (Window() != nullptr && fActiveChannelNode != nullptr) {
                BMessage clearCacheMsg('clch'); 
                clearCacheMsg.AddPointer("active_node", fActiveChannelNode); 
                Window()->PostMessage(&clearCacheMsg);
            }

            UpdateScrollRange(false);
            Invalidate();
            break;
        }
        
        

        // =========================================================================
        // SEARCH ACTION CASE EXTENSION
        // =========================================================================
        case 'gsh': {
            BString selectedText = GetSelectedText();
            
            // Trim any layout whitespace remnants or stray characters safely
            selectedText.Trim();
            selectedText.ReplaceAll("\r", "");
            selectedText.ReplaceAll("\n", " ");
            selectedText.Trim();

            if (selectedText.Length() > 0) {
                // URL-escape special network characters securely
                selectedText.ReplaceAll("%", "%25"); // Escape percent first!
                selectedText.ReplaceAll(" ", "+");
                selectedText.ReplaceAll("&", "%26");
                selectedText.ReplaceAll("?", "%3F");
                selectedText.ReplaceAll("=", "%3D");
                selectedText.ReplaceAll("#", "%23");
                selectedText.ReplaceAll("/", "%2F"); 
                
                BString baseSearchUrl = "https://duckduckgo.com"; 
				baseSearchUrl = cfg.searchEngine.c_str();

				baseSearchUrl << "/search?q=" << selectedText;

                
                // Package web link as a port-safe POSIX argument array
                char* args[] = {
                    (char*)baseSearchUrl.String(),
                    nullptr
                };

                // Command the App Roster to launch the browser using the atomic argument pass
                status_t err = be_roster->Launch("text/html", 1, args);
                
                if (err != B_OK && err != B_ALREADY_RUNNING) {
                    // Fallback: Track down the binary directly if global mapping hits a block
                    entry_ref browserRef;
                    if (be_roster->FindApp("text/html", &browserRef) == B_OK) {
                        be_roster->Launch(&browserRef, 1, args);
                    }
                }
            }
            break;
        }



        case B_COLORS_UPDATED: {
            SetViewColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
            SetLowColor(ui_color(B_DOCUMENT_BACKGROUND_COLOR));
            Invalidate();
            break;
        }
        
        default:
            BView::MessageReceived(message);
            break;
    }
}



void CustomChatView::Draw(BRect updateRect) {
    rgb_color systemBgColor = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
    rgb_color systemTextColor = ui_color(B_DOCUMENT_TEXT_COLOR);

    // Calculate system luminance to dynamically check for a Light vs Dark theme
    // Formula: 0.2126*R + 0.7152*G + 0.0722*B
    float luminance = (0.2126f * systemBgColor.red) + 
                      (0.7152f * systemBgColor.green) + 
                      (0.0722f * systemBgColor.blue);
    bool isLightTheme = (luminance > 128.0f);
    // (over a picture of the other kind the text is of the other kind: dark text means "light theme" below)
    if (gWall.textMode > 0) isLightTheme = true;
    else if (gWall.textMode < 0) isLightTheme = false;

    // --- BOX MODE (Rounded Edges): the picture of the whole box, outline and corners included ---
    BBitmap* boxPicture = nullptr;
    BBitmap* frameOverlay = nullptr;
    if (fBoxMode) {
        BRect box = Bounds();
        const int32 bw = (int32)ceilf(box.Width() + 1.0f), bh = (int32)ceilf(box.Height() + 1.0f);
        // (the Desktop's picture: the box is not made anew at every step of a move; the picture is cut out where it lies and the outline laid over it)
        if (gWall.capture && fBackgroundBitmap != nullptr && WallpaperActive() && !fResizing)
            frameOverlay = FrameOverlay(bw, bh);
        if (frameOverlay == nullptr)
            boxPicture = BoxBackdrop(bw, bh);
    }
    bool boxStretched = false;
    if (boxPicture == nullptr && fBoxMode && fResizing && fBoxCache != nullptr) {
        boxPicture = fBoxCache;         // the box of the old size, stretched, until the dragging pauses
        boxStretched = true;
    }
    if (boxPicture != nullptr) {
        SetDrawingMode(B_OP_COPY);
        if (boxStretched)
            DrawBitmap(boxPicture, Bounds());
        else
            DrawBitmap(boxPicture, Bounds().LeftTop());
    } else
    // --- BRANCH A: THE PART OF THE SHARED WALLPAPER THAT LIES UNDER THIS VIEW ---
    if (fBackgroundBitmap == nullptr || !DrawWallpaperPart(this, updateRect, ViewWindowPos(this, updateRect.LeftTop()))) {
        SetHighColor(systemBgColor); 
        FillRect(updateRect); 
    }
    if (frameOverlay != nullptr && boxPicture == nullptr) {
        SetDrawingMode(B_OP_ALPHA);
        SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        DrawBitmap(frameOverlay, updateRect & frameOverlay->Bounds(), updateRect & frameOverlay->Bounds());
        SetDrawingMode(B_OP_COPY);
    }


    // --- NEW ELEMENT: INITIAL APP BOOT EMPTY STATE OVERLAY ---
    if (fActiveChannelNode == nullptr) {
        BRect bounds = Bounds();
        float centerX = bounds.Width() / 2.0f;
        float centerY = bounds.Height() / 2.0f;

        // 1. Draw custom kIconCricket data asset dynamically via BMemoryIO
        float iconDimension = 64.0f;
        BBitmap* customIcon = new BBitmap(BRect(0, 0, iconDimension - 1.0f, iconDimension - 1.0f), B_RGBA32);

        if (customIcon != nullptr && customIcon->InitCheck() == B_OK) {
            status_t err = BIconUtils::GetVectorIcon(kIconCricket, kIconCricketSize, customIcon);
            if (err == B_OK) {
                BPoint iconDrawPoint(centerX - (iconDimension / 2.0f), centerY - (iconDimension / 2.0f) - 45.0f);
                SetDrawingMode(B_OP_ALPHA);
                DrawBitmap(customIcon, iconDrawPoint);
                SetDrawingMode(B_OP_COPY);
            }
        }
        delete customIcon;

        // 2. Draw "Welcome to Cricket IRC Client" Main Heading
        BString welcomeText = "Welcome to Cricket IRC Client";
        BFont titleFont;
        GetFont(&titleFont);
        titleFont.SetSize(15.0f);
        titleFont.SetFace(B_BOLD_FACE);
        SetFont(&titleFont);
        
        // Dynamic Check: Dark text for Light theme, bright text for Dark theme
        if (isLightTheme) {
            SetHighColor(40, 40, 40, 255); 
        } else {
            SetHighColor(220, 220, 220, 255); 
        }

        float titleWidth = titleFont.StringWidth(welcomeText.String());
        font_height tfh;
        titleFont.GetHeight(&tfh);
        
        BPoint titleDrawPoint(centerX - (titleWidth / 2.0f), centerY + 15.0f);
        SetDrawingMode(B_OP_ALPHA);
        DrawString(welcomeText.String(), titleDrawPoint);

        // 3. Draw Subtitle Note About Icons Panel
        BString infoText = "Dum Vivimus Vivamus";
        BFont infoFont;
        GetFont(&infoFont);
        infoFont.SetSize(12.0f); 
        infoFont.SetFace(B_BOLD_FACE | B_ITALIC_FACE);
        SetFont(&infoFont);
        
        // Muted gray shift depending on contrast direction
        if (isLightTheme) {
            SetHighColor(100, 100, 100, 255);
        } else {
            SetHighColor(140, 140, 140, 255); 
        }

        float infoWidth = infoFont.StringWidth(infoText.String());
        font_height ifh;
        infoFont.GetHeight(&ifh);

        BPoint infoDrawPoint(centerX - (infoWidth / 2.0f), centerY + 40.0f);
        DrawString(infoText.String(), infoDrawPoint);

        // 4. Draw Centered Link Action Prompt String "Join #Haiku"
        BString promptText = "Join #Haiku";
        BFont promptFont;
        GetFont(&promptFont);
        promptFont.SetSize(13.0f);
        promptFont.SetFace(B_BOLD_FACE);
        SetFont(&promptFont);
        
        // Deeper navy blue link variant for light screens to keep text legible
        if (isLightTheme) {
            SetHighColor(25, 95, 175, 255);
        } else {
            SetHighColor(114, 172, 230, 255); 
        }

        float stringWidth = promptFont.StringWidth(promptText.String());
        font_height pfh;
        promptFont.GetHeight(&pfh);

        BPoint textDrawPoint(centerX - (stringWidth / 2.0f), centerY + 75.0f);
        DrawString(promptText.String(), textDrawPoint);
        SetDrawingMode(B_OP_COPY);

        return; // Terminate execution layout loops early
    }


    // --- BRANCH B: INLINE CHAT RENDERING ---
    float currentY = 10.0f; 
    font_height fh;
    GetFontHeight(&fh);
    float fontAscent = fh.ascent;

    SetDrawingMode(B_OP_ALPHA);

    for (int32 i = 0; i < fLines.CountItems(); i++) {
        StyledLine* line = fLines.ItemAt(i);
        if (!line || line->itemNode != fActiveChannelNode) continue;

        int32 totalRows = line->wrappedRows.CountItems();

        for (int32 rowIdx = 0; rowIdx < totalRows; rowIdx++) {
            BObjectList<StyledRunFragment, true>* row = line->wrappedRows.ItemAt(rowIdx);
            if (!row) continue;

            if (currentY + fLineHeight >= 0 && currentY <= Bounds().bottom) {
                float currentX = 10.0f;

                for (int32 fragIdx = 0; fragIdx < row->CountItems(); fragIdx++) {
                    StyledRunFragment* frag = row->ItemAt(fragIdx);
                    if (!frag) continue;

                    SetFont(&(frag->font));

                    if (frag->type == FRAG_TEXT) {
                        float fragLeft = currentX;
                        float fragRight = currentX + frag->width;
                        
                        // =========================================================================
                        // LIVE SELECTION HIGHLIGHT PASS (Render background box BEFORE the string)
                        // =========================================================================
                        if (fSelectionStart != fSelectionEnd) {
                            BRect selRect;
                            selRect.left = min_c(fSelectionStart.x, fSelectionEnd.x);
                            selRect.right = max_c(fSelectionStart.x, fSelectionEnd.x);
                            selRect.top = min_c(fSelectionStart.y, fSelectionEnd.y);
                            selRect.bottom = max_c(fSelectionStart.y, fSelectionEnd.y);

                            // Check if this explicit fragment row falls inside selection coordinate box
                            if (currentY + fLineHeight >= selRect.top && currentY <= selRect.bottom) {
                                if (fragRight >= selRect.left && fragLeft <= selRect.right) {
                                    // Math boundary clipping for single row precision
                                    float hLeft = max_c(fragLeft, selRect.left);
                                    float hRight = min_c(fragRight, selRect.right);
                                    
                                    // Snaps Haiku's standard document selection color securely
                                    SetHighColor(ui_color(B_LIST_SELECTED_BACKGROUND_COLOR));
                                    FillRect(BRect(hLeft, currentY, hRight, currentY + fLineHeight));
                                }
                            }
                        }

                        // Determine render text coloring cleanly
                        rgb_color renderColor = frag->color;
                        if ((renderColor.red == 255 && renderColor.green == 255 && renderColor.blue == 255) ||
                            (renderColor.red == 0   && renderColor.green == 0   && renderColor.blue == 0)) {
                            renderColor = systemTextColor;
                        }
                        SetHighColor(WallInk(renderColor));       // (over a picture of the other kind than the theme's)
                        
                        // Draw text over the highlighted background tint layer safely
                        DrawString(frag->subText.String(), BPoint(currentX, currentY + fLineHeight - 2.0f));
                        
                        currentX += frag->width;
                    } 
                    else if (frag->type == FRAG_ICON) {
                        BRect iconRect(currentX, 
                                       currentY + fLineHeight - fontAscent - 2.0f, 
                                       currentX + fLineHeight, 
                                       currentY + fLineHeight + fh.descent - 2.0f);
                        
                        if (frag->cachedBitmap != nullptr) {
                            DrawBitmap(frag->cachedBitmap, iconRect);
                        }
                        currentX += frag->width + 2.0f;
                    }
                }
            }
            currentY += fLineHeight;
        }
    }
    
    SetDrawingMode(B_OP_COPY);
}



void CustomChatView::MouseUp(BPoint point) {
    if (fBarGrab) {
        fBarGrab = false;
        FlatScrollBar* bar = dynamic_cast<FlatScrollBar*>(ScrollBar(B_VERTICAL));
        if (bar != nullptr) bar->EndGrab();
        return;
    }
    if (fIsSelecting) {
        fIsSelecting = false;
        // Keep the selection coordinates so right-clicking can grab the cached selection text!
    }
}



// Scoped layout mouse hover tracking engine for dynamic cursor feedback and selection highlighting
void CustomChatView::MouseMoved(BPoint point, uint32 transit, const BMessage* dragMessage) {
    if (fBarGrab) {
        FlatScrollBar* bar = dynamic_cast<FlatScrollBar*>(ScrollBar(B_VERTICAL));
        if (bar != nullptr) bar->GrabMoved(bar->ConvertFromScreen(ConvertToScreen(point)));
        return;
    }
    
    // =========================================================================
    // NEW: LIVE SELECTION HIGHLIGHT TRACKING INTERCEPTION
    // =========================================================================
    if (fIsSelecting) {
        fSelectionEnd = point;
        Invalidate(); // Smoothly triggers paint refreshes as you sweep the mouse cursor!
        
        // Change cursor to standard text I-BEAM during selecting sweeps for visual polish
        BCursor textCursor(B_CURSOR_ID_I_BEAM);
        SetViewCursor(&textCursor);
        
        BView::MouseMoved(point, transit, dragMessage);
        return;
    }

    // 1. Handle clean exit trajectories right away to prevent stuck cursors
    if (transit == B_EXITED_VIEW) {
        BCursor defaultCursor(B_CURSOR_ID_SYSTEM_DEFAULT);
        SetViewCursor(&defaultCursor);
        BView::MouseMoved(point, transit, dragMessage);
        return;
    }

    // =========================================================================
    // NEW: INITIAL APP BOOT HOVER CURSOR TRACKER CHECK
    // =========================================================================
    if (fActiveChannelNode == nullptr) {
        BRect bounds = Bounds();
        float centerX = bounds.Width() / 2.0f;
        float centerY = bounds.Height() / 2.0f;

        // Map out the exact combined interactive box wrapping both the icon and text fields
        BRect clickTargetBox(
            centerX - 60.0f,
            centerY + 60.0f, // Narrowed precisely over the new Blue Link location
            centerX + 60.0f,
            centerY + 95.0f
        );

        if (clickTargetBox.Contains(point)) {
            BCursor linkCursor(B_CURSOR_ID_FOLLOW_LINK);
            SetViewCursor(&linkCursor);
            BView::MouseMoved(point, transit, dragMessage);
            return;
        }
    }

    bool isHoveringOverLink = false;
    float currentY = 10.0f;

    // 2. Spatial matching mirror layout loop from MouseDown implementation
    for (int32 i = 0; i < fLines.CountItems(); i++) {
        StyledLine* line = fLines.ItemAt(i);
        
        // --- CHANNEL ISOLATION CHECK ---
        if (!line || line->itemNode != fActiveChannelNode) continue;

        for (int32 rowIdx = 0; rowIdx < line->wrappedRows.CountItems(); rowIdx++) {
            BObjectList<StyledRunFragment, true>* row = line->wrappedRows.ItemAt(rowIdx);
            if (!row) continue;

            // Check if mouse Y coordinate aligns with this row's bounding box
            if (point.y >= currentY && point.y <= (currentY + fLineHeight)) {
                float currentX = 10.0f;

                for (int32 fragIdx = 0; fragIdx < row->CountItems(); fragIdx++) {
                    StyledRunFragment* frag = row->ItemAt(fragIdx);
                    if (!frag) continue;

                    // Measure font segment width dynamically
                    SetFont(&(frag->font));
                    float segmentWidth = frag->width; // OPTIMIZATION: Read calculated width directly

                    // Check if segment is a link (Underlined) and X intersects
                    if (frag->font.Face() & B_UNDERSCORE_FACE) {
                        if (point.x >= currentX && point.x <= (currentX + segmentWidth)) {
                            isHoveringOverLink = true;
                            break;
                        }
                    }
                    currentX += segmentWidth;
                }
                break;
            }
            currentY += fLineHeight;
        }
        if (isHoveringOverLink) break;
    }

    // 3. Swap the system cursor icon state seamlessly based on coordinates matching outcome
    if (isHoveringOverLink) {
        BCursor linkCursor(B_CURSOR_ID_FOLLOW_LINK);
        SetViewCursor(&linkCursor);
    } else {
        // Switch to an explicit I-BEAM text selector cursor when hovering over normal chat text rows
        BCursor textCursor(B_CURSOR_ID_I_BEAM);
        SetViewCursor(&textCursor);
    }

    // Call the base class implementation to preserve default system drag/drop pipelines
    BView::MouseMoved(point, transit, dragMessage);
}




// Scoped layout mouse click tracker logic implementation with Channel Filtering Isolation and Text Selection
// The scroll bar lies over the right edge of this view, and the window gives this view the clicks
// on it: the bar gets them from here.
static FlatScrollBar* OverlayBarAt(CustomChatView* view, BPoint point, BPoint* inBar) {
    FlatScrollBar* bar = dynamic_cast<FlatScrollBar*>(view->ScrollBar(B_VERTICAL));
    if (bar == nullptr || !bar->IsOverlay() || bar->Parent() == nullptr)
        return nullptr;
    BPoint where = bar->ConvertFromScreen(view->ConvertToScreen(point));
    if (!bar->Bounds().Contains(where))
        return nullptr;
    *inBar = where;
    return bar;
}

void CustomChatView::MouseDown(BPoint point) {
    if (Window() == nullptr) return;
    {
        int32 buttons = 0;
        Window()->CurrentMessage()->FindInt32("buttons", &buttons);
        BPoint inBar;
        FlatScrollBar* bar = OverlayBarAt(this, point, &inBar);
        if (bar != nullptr && (buttons & B_PRIMARY_MOUSE_BUTTON) != 0 && bar->BeginGrab(inBar)) {
            fBarGrab = true;
            SetMouseEventMask(B_POINTER_EVENTS, B_NO_POINTER_HISTORY);
            return;
        }
    }
	// MakeFocus(true);
    // =========================================================================
    // NEW: INITIAL APP BOOT HOVER CLICK TARGET CHECK
    // =========================================================================
    if (fActiveChannelNode == nullptr) {
        BRect bounds = Bounds();
        float centerX = bounds.Width() / 2.0f;
        float centerY = bounds.Height() / 2.0f;

        // Map out the exact combined interactive box wrapping both the icon and text fields
        BRect clickTargetBox(
            centerX - 60.0f,
            centerY + 60.0f, // Narrowed precisely over the new Blue Link location
            centerX + 60.0f,
            centerY + 95.0f
        );

        if (clickTargetBox.Contains(point)) {
            int32 buttons = 0;
            Window()->CurrentMessage()->FindInt32("buttons", &buttons);
            
            // Only fire the initialization routine on primary left clicks
            if (buttons == B_PRIMARY_MOUSE_BUTTON) {
                BWindow* parentWindow = Window();
                if (parentWindow != nullptr) {
                    BMessage joinNotice(MSG_START_SIRC);
                    parentWindow->PostMessage(&joinNotice);
                }
            }
            return; // Terminate early so context menus don't intercept this empty-state zone
        }
    }
    
    int32 buttons = 0;
    Window()->CurrentMessage()->FindInt32("buttons", &buttons);

    // =========================================================================
    // RIGHT-CLICK CONTEXT MENU: Trigger on secondary mouse clicks
    // =========================================================================
    if (buttons == B_SECONDARY_MOUSE_BUTTON) {
        BPopUpMenu* contextMenu = new BPopUpMenu("ChatViewContext", false, false);
        
        BString selectedText = GetSelectedText();
        if (selectedText.Length() > 0) {
            BString labelText = selectedText;
            labelText.Trim();
            labelText.ReplaceAll("\r", "");
            labelText.ReplaceAll("\n", " ");
            
            if (labelText.Length() > 15) {
                labelText.Truncate(15);
                labelText << "...\"";
            } else {
                labelText << "\"";
            }


            //  Search Option choice row
            BString srcLabel = "Search: \"";
            srcLabel << labelText;
            contextMenu->AddItem(new BMenuItem(srcLabel.String(), new BMessage('gsh')));

            // =========================================================================
            // INTEGRATED TEXT-SELECTION NICKNAME COLOR ASSIGNMENT (WITH DEBUGGING)
            // =========================================================================
            BString cleanNick = selectedText;
            cleanNick.Trim();
            cleanNick.ReplaceAll("\r", "");
            cleanNick.ReplaceAll("\n", "");
            
            // --- STRIP ANGLE BRACKETS FROM NICKNAME ONLY FOR COLOR SELECTION ---
            if (cleanNick.StartsWith("<") && cleanNick.EndsWith(">")) {
                cleanNick.Remove(0, 1);                  // Remove leading '<'
                cleanNick.Truncate(cleanNick.Length() - 1);  // Remove trailing '>'
                cleanNick.Trim();                        // Final clean pass
            }
            
            // Only show the color option if they highlighted an actual single word/nickname
            if (cleanNick.Length() > 0 && cleanNick.FindFirst(" ") == B_ERROR) {
                BString colorLabel;
                colorLabel << "Add Color: \"" << cleanNick << "\"";
                BMessage* colorMsg = new BMessage(MSG_CONTEXT_ADD_COLOR);
                colorMsg->AddString("target_nick", cleanNick);
                colorMsg->AddInt64("server_network_id", static_cast<int64>(fServerIdx));
                colorMsg->AddBool("is_custom_server", fIsCustom);
                
                contextMenu->AddItem(new BMenuItem(colorLabel.String(), colorMsg));
            }
            // =========================================================================

            
            // =========================================================================
            // DYNAMIC TRANSLATION SUBMENU WITH EMBEDDED TITLE LAYOUT
            // =========================================================================
            // 1. Build a clean, safely truncated label for the main sub-menu header row
            BString subMenuHeaderLabel = "Translate: \"";
            BString truncatedLabelText = selectedText;
            truncatedLabelText.Trim();
            truncatedLabelText.ReplaceAll("\r", "");
            truncatedLabelText.ReplaceAll("\n", " ");

            if (truncatedLabelText.Length() > 15) {
                truncatedLabelText.Truncate(15);
                subMenuHeaderLabel << truncatedLabelText << "...\"";
            } else {
                subMenuHeaderLabel << truncatedLabelText << "\"";
            }

            // 2. Instantiate the sub-menu container using our dynamic header label string
            BMenu* translateSubMenu = new RoundSubMenu(subMenuHeaderLabel.String());

            BString labelEng = BString("English");
            BString labelSpa = BString("Spanish");
            BString labelFre = BString("French");
            BString labelGer = BString("German");
            BString labelJap = BString("Japanese");
            BString labelChi = BString("Chinese");
            BString labelIta = BString("Italian");
            BString labelPor = BString("Portuguese");
            BString labelRus = BString("Russian");
            BString labelKor = BString("Korean");
            BString labelAra = BString("Arabic");
            BString labelHin = BString("Hindi");
            BString labelDut = BString("Dutch");
            BString labelPol = BString("Polish");
            BString labelSwe = BString("Swedish");
            BString labelFin = BString("Finnish");
            BString labelTur = BString("Turkish");

            BMessage* msgEng = new BMessage('trns'); msgEng->AddString("lang", "English");    msgEng->AddString("text", selectedText);
            BMessage* msgSpa = new BMessage('trns'); msgSpa->AddString("lang", "Spanish");    msgSpa->AddString("text", selectedText);
            BMessage* msgFre = new BMessage('trns'); msgFre->AddString("lang", "French");     msgFre->AddString("text", selectedText);
            BMessage* msgGer = new BMessage('trns'); msgGer->AddString("lang", "German");     msgGer->AddString("text", selectedText);
            BMessage* msgJap = new BMessage('trns'); msgJap->AddString("lang", "Japanese");   msgJap->AddString("text", selectedText);
            BMessage* msgChi = new BMessage('trns'); msgChi->AddString("lang", "Chinese");    msgChi->AddString("text", selectedText);
            BMessage* msgIta = new BMessage('trns'); msgIta->AddString("lang", "Italian");    msgIta->AddString("text", selectedText);
            BMessage* msgPor = new BMessage('trns'); msgPor->AddString("lang", "Portuguese"); msgPor->AddString("text", selectedText);
            BMessage* msgRus = new BMessage('trns'); msgRus->AddString("lang", "Russian");    msgRus->AddString("text", selectedText);
            BMessage* msgKor = new BMessage('trns'); msgKor->AddString("lang", "Korean");     msgKor->AddString("text", selectedText);
            BMessage* msgAra = new BMessage('trns'); msgAra->AddString("lang", "Arabic");     msgAra->AddString("text", selectedText);
            BMessage* msgHin = new BMessage('trns'); msgHin->AddString("lang", "Hindi");      msgHin->AddString("text", selectedText);
            BMessage* msgDut = new BMessage('trns'); msgDut->AddString("lang", "Dutch");      msgDut->AddString("text", selectedText);
            BMessage* msgPol = new BMessage('trns'); msgPol->AddString("lang", "Polish");     msgPol->AddString("text", selectedText);
            BMessage* msgSwe = new BMessage('trns'); msgSwe->AddString("lang", "Swedish");    msgSwe->AddString("text", selectedText);
            BMessage* msgFin = new BMessage('trns'); msgFin->AddString("lang", "Finnish");    msgFin->AddString("text", selectedText);
            BMessage* msgTur = new BMessage('trns'); msgTur->AddString("lang", "Turkish");    msgTur->AddString("text", selectedText);
            
            BMenuItem* itemEng = new BMenuItem(labelEng.String(), msgEng);
            BMenuItem* itemSpa = new BMenuItem(labelSpa.String(), msgSpa);
            BMenuItem* itemFre = new BMenuItem(labelFre.String(), msgFre);
            BMenuItem* itemGer = new BMenuItem(labelGer.String(), msgGer);
            BMenuItem* itemJap = new BMenuItem(labelJap.String(), msgJap);            
            BMenuItem* itemChi = new BMenuItem(labelChi.String(), msgChi);
            BMenuItem* itemIta = new BMenuItem(labelIta.String(), msgIta);
            BMenuItem* itemPor = new BMenuItem(labelPor.String(), msgPor);
            BMenuItem* itemRus = new BMenuItem(labelRus.String(), msgRus);
            BMenuItem* itemKor = new BMenuItem(labelKor.String(), msgKor);
            BMenuItem* itemAra = new BMenuItem(labelAra.String(), msgAra);
            BMenuItem* itemHin = new BMenuItem(labelHin.String(), msgHin);
            BMenuItem* itemDut = new BMenuItem(labelDut.String(), msgDut);
            BMenuItem* itemPol = new BMenuItem(labelPol.String(), msgPol);
            BMenuItem* itemSwe = new BMenuItem(labelSwe.String(), msgSwe);
            BMenuItem* itemFin = new BMenuItem(labelFin.String(), msgFin);
            BMenuItem* itemTur = new BMenuItem(labelTur.String(), msgTur);


            // FORCE TARGETING TO THE MAIN WINDOW (Matches top-level 'gsh' behavior)
            if (this->Window() != nullptr) {
                itemEng->SetTarget(this->Window());
                itemSpa->SetTarget(this->Window());
                itemFre->SetTarget(this->Window());
                itemGer->SetTarget(this->Window());
                itemJap->SetTarget(this->Window());                
                itemChi->SetTarget(this->Window());
	            itemIta->SetTarget(this->Window());
	            itemPor->SetTarget(this->Window());
	            itemRus->SetTarget(this->Window());
	            itemKor->SetTarget(this->Window());
	            itemAra->SetTarget(this->Window());
	            itemHin->SetTarget(this->Window());
	            itemDut->SetTarget(this->Window());
	            itemPol->SetTarget(this->Window());
	            itemSwe->SetTarget(this->Window());
	            itemFin->SetTarget(this->Window());
	            itemTur->SetTarget(this->Window());

            }

            translateSubMenu->AddItem(itemEng);
            translateSubMenu->AddItem(itemSpa);
            translateSubMenu->AddItem(itemFre);
            translateSubMenu->AddItem(itemGer);
            translateSubMenu->AddItem(itemJap);    
            translateSubMenu->AddItem(itemChi);
            translateSubMenu->AddItem(itemIta);
            translateSubMenu->AddItem(itemPor);
            translateSubMenu->AddItem(itemRus);
            translateSubMenu->AddItem(itemKor);
            translateSubMenu->AddItem(itemAra);
            translateSubMenu->AddItem(itemHin);
            translateSubMenu->AddItem(itemDut);
            translateSubMenu->AddItem(itemPol); 
            translateSubMenu->AddItem(itemSwe);
            translateSubMenu->AddItem(itemFin); 
            translateSubMenu->AddItem(itemTur);                     
            
            contextMenu->AddItem(translateSubMenu);

            contextMenu->AddSeparatorItem();
            contextMenu->AddItem(new BMenuItem("Copy to Clipboard", new BMessage(B_COPY)));
            contextMenu->AddSeparatorItem();
        }

           
        // --- PASSIVE CATCH UP ROW (Injected right above Clear Buffer) ---
        // Uses a soft, human-centric name instead of rigid terms like "Mentions"
        BMenuItem* repliesItem = new BMenuItem("Catch Up on Replies", new BMessage(MSG_TRIGGER_REPLIES_SEARCH));
        contextMenu->AddItem(repliesItem);
        
        // Add the Clear option tied to our unique identifier token constant
        BMenuItem* clearItem = new BMenuItem("Clear Buffer", new BMessage(MSG_CLEAR_CUSTOM_BUFFER));
        contextMenu->AddItem(clearItem);

        // Fullscreen: a toggle with a checkmark, handled by the window
        contextMenu->AddSeparatorItem();
        BMenuItem* fullScreenItem = new BMenuItem("Fullscreen", new BMessage(MSG_TOGGLE_FULLSCREEN));
        fullScreenItem->SetMarked(gMainWindowFullScreen);
        contextMenu->AddItem(fullScreenItem);
        
        contextMenu->SetTargetForItems(this);
        fullScreenItem->SetTarget(Window());
        { BPoint where = ConvertToScreen(point); RoundMenus::BeginPopup(contextMenu, where); contextMenu->Go(where, true, true, true); }
        return;
    }


    // =========================================================================
    // LEFT-CLICK LINK TRACKER, SELECTION DRAG, & DOUBLE-CLICK WORD SELECTOR
    // =========================================================================
    if (buttons != B_PRIMARY_MOUSE_BUTTON) return;

    // Fetch the raw system click event counter from the incoming window message package
    int32 clickCount = 1;
    if (Window()->CurrentMessage()->FindInt32("clicks", &clickCount) != B_OK) {
        clickCount = 1;
    }

    if (clickCount == 2) {
        // --- DOUBLE CLICK MODE: Snap selection to the targeted word boundaries ---
        fIsSelecting = false; // Disable background drag tracking during explicit snaps
        
        float currentY = 10.0f;
        for (int32 i = 0; i < fLines.CountItems(); i++) {
            StyledLine* line = fLines.ItemAt(i);
            if (!line || line->itemNode != fActiveChannelNode) continue;

            for (int32 rowIdx = 0; rowIdx < line->wrappedRows.CountItems(); rowIdx++) {
                BObjectList<StyledRunFragment, true>* row = line->wrappedRows.ItemAt(rowIdx);
                if (!row) continue;

                // Check if our cursor height matches this row layout block boundary
                if (point.y >= currentY && point.y <= (currentY + fLineHeight)) {
                    float currentX = 10.0f;

                    for (int32 fragIdx = 0; fragIdx < row->CountItems(); fragIdx++) {
                        StyledRunFragment* frag = row->ItemAt(fragIdx);
                        if (!frag || frag->type != FRAG_TEXT) {
                            if (frag) currentX += frag->width;
                            continue;
                        }

                        float fragLeft = currentX;
                        float fragRight = currentX + frag->width;

                        // Check if the cursor X coordinate intersects this explicit fragment zone
                        if (point.x >= fragLeft && point.x <= fragRight) {
                            BFont font = frag->font;
                            const char* rawStr = frag->subText.String();
                            int32 textLen = frag->subText.Length();
                            float charLeft = fragLeft;

                            // Step safely through text byte boundaries to identify the targeted character index
                            for (int32 c = 1; c <= textLen; c++) {
                                if (c < textLen && ((rawStr[c] & 0xC0) == 0x80)) {
                                    continue; // Skip multi-byte UTF-8 continuation segments
                                }

                                float charRight = fragLeft + font.StringWidth(rawStr, c);

                                if (point.x >= charLeft && point.x <= charRight) {
                                    // Target index found! Now expand left and right to map the full word boundaries
                                    int32 wordStart = c - 1;
                                    int32 wordEnd = c - 1;

                                    // Scan backwards to find the start of the word block layout
                                    while (wordStart > 0 && rawStr[wordStart - 1] != ' ' && 
                                           rawStr[wordStart - 1] != '\t' && rawStr[wordStart - 1] != '[') {
                                        wordStart--;
                                    }

                                    // Scan forwards to find the end of the word block layout
                                    while (wordEnd < textLen && rawStr[wordEnd] != ' ' && 
                                           rawStr[wordEnd] != '\t' && rawStr[wordEnd] != ']') {
                                        wordEnd++;
                                    }

                                    // =========================================================================
                                    // AUTOMATIC IRC ANGLE BRACKET STRIPPING PASSTHROUGH
                                    // =========================================================================
                                    // Check if the mapped word boundaries are perfectly encapsulated by IRC brackets
                                    if (wordStart < wordEnd && rawStr[wordStart] == '<' && rawStr[wordEnd - 1] == '>') {
                                        wordStart++; // Step past the opening '<'
                                        wordEnd--;   // Step behind the closing '>'
                                    }
                                    // =========================================================================

                                    // Calculate the exact bounding coordinates of our target word
                                    float selectPixelLeft = fragLeft + font.StringWidth(rawStr, wordStart);
                                    float selectPixelRight = fragLeft + font.StringWidth(rawStr, wordEnd);

                                    // Snap selection parameters to wrap the calculated text pixel constraints perfectly
                                    fSelectionStart = BPoint(selectPixelLeft, currentY + 2.0f);
                                    fSelectionEnd   = BPoint(selectPixelRight, currentY + 2.0f);
                                    
                                    Invalidate(); // Trigger a canvas redraw pass instantly
                                    return;
                                }
                                charLeft = charRight;
                            }
                        }
                        currentX += frag->width;
                    }
                    return;
                }
                currentY += fLineHeight;
            }
        }
        return;
    }


    // --- SINGLE CLICK MODE: Fallback to manual selection dragging logic ---
    fIsSelecting = true;
    fSelectionStart = point;
    fSelectionEnd = point;
    
    SetMouseEventMask(B_POINTER_EVENTS, 0);
    Invalidate();

    float currentY = 10.0f;
    for (int32 i = 0; i < fLines.CountItems(); i++) {
        StyledLine* line = fLines.ItemAt(i);
        if (!line || line->itemNode != fActiveChannelNode) continue;

        for (int32 rowIdx = 0; rowIdx < line->wrappedRows.CountItems(); rowIdx++) {
            BObjectList<StyledRunFragment, true>* row = line->wrappedRows.ItemAt(rowIdx);
            if (!row) continue;

            if (point.y >= currentY && point.y <= (currentY + fLineHeight)) {
                float currentX = 10.0f;

                for (int32 fragIdx = 0; fragIdx < row->CountItems(); fragIdx++) {
                    StyledRunFragment* frag = row->ItemAt(fragIdx);
                    if (!frag) continue;

                    float segmentWidth = frag->width;

                    if (frag->font.Face() & B_UNDERSCORE_FACE) {
                        if (point.x >= currentX && point.x <= (currentX + segmentWidth)) {
                            fIsSelecting = false;
                            
                            // --- LOCAL LINK RECONSTRUCTION ONLY ---
                            BString reconstructedUrl = "";
                            
                            // Track exact location indexes where the mouse pointer clicked
                            int32 clickedRowIdx = rowIdx;
                            int32 clickedFragIdx = fragIdx;
                            
                            // 1. Gather all consecutive links moving FORWARD from our click
                            bool continuous = true;
                            for (int32 r = clickedRowIdx; r < line->wrappedRows.CountItems() && continuous; r++) {
                                BObjectList<StyledRunFragment, true>* checkRow = line->wrappedRows.ItemAt(r);
                                if (!checkRow) continue;
                                
                                int32 startF = (r == clickedRowIdx) ? clickedFragIdx : 0;
                                for (int32 f = startF; f < checkRow->CountItems(); f++) {
                                    StyledRunFragment* cf = checkRow->ItemAt(f);
                                    if (cf && (cf->font.Face() & B_UNDERSCORE_FACE)) {
                                        reconstructedUrl << cf->subText;
                                    } else {
                                        continuous = false; // Met plain text or an icon; stop merging!
                                        break;
                                    }
                                }
                            }
                            
                            // 2. Gather all consecutive links moving BACKWARD from our click
                            BString prependPart = "";
                            continuous = true;
                            for (int32 r = clickedRowIdx; r >= 0 && continuous; r--) {
                                BObjectList<StyledRunFragment, true>* checkRow = line->wrappedRows.ItemAt(r);
                                if (!checkRow) continue;
                                
                                int32 startF = (r == clickedRowIdx) ? clickedFragIdx - 1 : checkRow->CountItems() - 1;
                                for (int32 f = startF; f >= 0; f--) {
                                    StyledRunFragment* cf = checkRow->ItemAt(f);
                                    if (cf && (cf->font.Face() & B_UNDERSCORE_FACE)) {
                                        // Put these at the beginning of a separate string buffer
                                        prependPart.Prepend(cf->subText);
                                    } else {
                                        continuous = false; // Met plain text or an icon; stop merging!
                                        break;
                                    }
                                }
                            }
                            
                            // Combine the left and right pieces cleanly
                            reconstructedUrl.Prepend(prependPart);
                            reconstructedUrl.Trim();
                            
                            if (reconstructedUrl.Length() > 0) {
                                char* args[] = { const_cast<char*>(reconstructedUrl.String()), nullptr };
                                be_roster->Launch("text/html", 1, args);
                            }
                            return;
                        }
                    }
                    currentX += segmentWidth;


                }
                return;
            }
            currentY += fLineHeight;
        }
    }
}




void CustomChatView::SetBackgroundImage(const char* filePath)
{
    // A picture is read from disk once; the same one again (every channel switch asks) costs nothing
    std::string wanted(filePath != nullptr ? filePath : "");
    if (BString(wanted.c_str()) == fBackgroundPath && (fBackgroundBitmap != nullptr || wanted.empty()))
        return;

    fBackgroundBitmap = nullptr;
    fBackgroundPath = wanted.c_str();

    if (!wanted.empty()) {
        auto it = fPictureCache.find(wanted);
        if (wanted == kDesktopPicture) {
            // the Desktop as it is now (taken again by RefreshDesktopWallpaper() when the Desktop changes)
            BBitmap* desktop = it != fPictureCache.end() ? it->second : CricketDesktopWallpaper::Render();
            if (desktop != nullptr) {
                if (it == fPictureCache.end()) {
                    fPictureCache[wanted] = desktop;
                    fDesktopKey = CricketDesktopWallpaper::Key();
                }
                fBackgroundBitmap = desktop;
            } else {
                fBackgroundPath = "";    // not possible now: try again next time
            }
        } else if (it != fPictureCache.end()) {
            fBackgroundBitmap = it->second;
        } else {
            BBitmap* loaded = BTranslationUtils::GetBitmap(wanted.c_str());
            if (loaded != nullptr) {
                fPictureCache[wanted] = loaded;
                fBackgroundBitmap = loaded;
            } else {
                fBackgroundPath = "";    // not readable: try again next time
            }
        }
    }

    gWall.source = fBackgroundBitmap;
    gWall.capture = fBackgroundBitmap != nullptr && fBackgroundPath == BString(kDesktopPicture);
    gWall.cacheSource = nullptr;
    WallpaperChanged();
    Invalidate();
    if (fBoxMode && Parent() != nullptr) Parent()->Invalidate();    // the bar shows part of it
}

// The Desktop's picture is made again when what the Desktop shows has changed (its picture or its placing, the colour behind
// it, the workspace, the screen): the window shows the new one at once, as the dock of hDesktop does.
void CustomChatView::RefreshDesktopWallpaper()
{
    if (fBackgroundPath != BString(kDesktopPicture) || fBackgroundBitmap == nullptr) return;
    const std::string key = CricketDesktopWallpaper::Key();
    if (key == fDesktopKey) return;
    BBitmap* fresh = CricketDesktopWallpaper::Render();
    if (fresh == nullptr) return;
    fDesktopKey = key;
    auto it = fPictureCache.find(kDesktopPicture);
    BBitmap* old = it != fPictureCache.end() ? it->second : nullptr;
    fPictureCache[kDesktopPicture] = fresh;
    fBackgroundBitmap = fresh;
    gWall.source = fresh;
    gWall.cacheSource = nullptr;
    delete old;
    gWall.serial++;
    for (int i = 0; i < 2; i++) gWall.bars[i].serial = 0;
    WallpaperChanged();
    Invalidate();
    if (fBoxMode && Parent() != nullptr) Parent()->Invalidate();
}

void CustomChatView::SetBoxMode(bool on) {
    if (fBoxMode == on) return;
    fBoxMode = on;
    Invalidate();
}

// The whole box as one picture: the wallpaper (dimmed) or the document color, a one pixel outline
// and the corners rounded, so the view can fill the box and the scroll bar can show the part of
// it under its thumb. The corners outside the curve are the panel color.
// The box's outline and rounded corners as a picture with alpha: the same look as BoxBackdrop makes (the corners outside the curve
// are the panel color, on it the outline, inside it the picture), but laid over the picture instead of made with it
BBitmap* CustomChatView::FrameOverlay(int32 w, int32 h)
{
    if (w < 24 || h < 24) return nullptr;
    rgb_color panel = ui_color(B_PANEL_BACKGROUND_COLOR);
    rgb_color border = tint_color(panel, B_DARKEN_2_TINT);
    const uint32 colors = ((uint32)panel.red << 24) ^ ((uint32)panel.green << 16) ^ ((uint32)panel.blue << 8)
        ^ ((uint32)border.red << 18) ^ ((uint32)border.blue << 2);
    if (fFrameOverlay != nullptr && fFrameW == w && fFrameH == h && fFrameColors == colors)
        return fFrameOverlay;
    delete fFrameOverlay;
    fFrameOverlay = nullptr;
    BBitmap* off = new BBitmap(BRect(0, 0, w - 1, h - 1), B_RGBA32);
    if (off->InitCheck() != B_OK) {
        delete off;
        return nullptr;
    }
    uint8* bits = (uint8*)off->Bits();
    const int32 bpr = off->BytesPerRow();
    memset(bits, 0, (size_t)bpr * h);
    const float radius = RoundedFrame::kRadius;
    const int32 ri = (int32)radius;
    auto setPixel = [&](int32 x, int32 y, float r, float g, float b, float a) {
        uint8* p = bits + y * bpr + x * 4;
        p[0] = (uint8)(b + 0.5f); p[1] = (uint8)(g + 0.5f); p[2] = (uint8)(r + 0.5f); p[3] = (uint8)(a * 255.0f + 0.5f);
    };
    for (int32 x = ri; x < w - ri; x++) {
        setPixel(x, 0, border.red, border.green, border.blue, 1.0f);
        setPixel(x, h - 1, border.red, border.green, border.blue, 1.0f);
    }
    for (int32 y = ri; y < h - ri; y++) {
        setPixel(0, y, border.red, border.green, border.blue, 1.0f);
        setPixel(w - 1, y, border.red, border.green, border.blue, 1.0f);
    }
    for (int32 corner = 0; corner < 4; corner++) {
        for (int32 ly = 0; ly < ri; ly++) {
            for (int32 lx = 0; lx < ri; lx++) {
                float dx = radius - (lx + 0.5f);
                float dy = radius - (ly + 0.5f);
                float d = sqrtf(dx * dx + dy * dy);
                float outer = radius - d + 0.5f;
                float inner = radius - 1.0f - d + 0.5f;
                outer = outer < 0.0f ? 0.0f : (outer > 1.0f ? 1.0f : outer);
                inner = inner < 0.0f ? 0.0f : (inner > 1.0f ? 1.0f : inner);
                // result = picture * (inner * outer) + border * ((1 - inner) * outer) + panel * (1 - outer)
                const float keep = inner * outer;
                const float alpha = 1.0f - keep;
                if (alpha <= 0.0f) continue;
                const float wb = (1.0f - inner) * outer, wp = 1.0f - outer;
                const int32 px = (corner & 1) ? (w - 1 - lx) : lx;
                const int32 py = (corner & 2) ? (h - 1 - ly) : ly;
                setPixel(px, py, (border.red * wb + panel.red * wp) / alpha, (border.green * wb + panel.green * wp) / alpha,
                    (border.blue * wb + panel.blue * wp) / alpha, alpha);
            }
        }
    }
    fFrameOverlay = off;
    fFrameW = w; fFrameH = h; fFrameColors = colors;
    return fFrameOverlay;
}

BBitmap* CustomChatView::BoxBackdrop(int32 w, int32 h)
{
    if (w < 24 || h < 24) return nullptr;
    rgb_color panel = ui_color(B_PANEL_BACKGROUND_COLOR);
    rgb_color doc = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
    rgb_color border = tint_color(panel, B_DARKEN_2_TINT);
    float luminance = 0.2126f * doc.red + 0.7152f * doc.green + 0.0722f * doc.blue;
    bool isLight = (luminance > 128.0f);
    uint32 colors = ((uint32)panel.red << 24) ^ ((uint32)panel.green << 16) ^ ((uint32)panel.blue << 8)
        ^ ((uint32)doc.red << 20) ^ ((uint32)doc.green << 12) ^ ((uint32)doc.blue << 4)
        ^ ((uint32)border.red << 18) ^ ((uint32)border.blue << 2);

    const BPoint pos = Window() != nullptr ? ViewWindowPos(this, Bounds().LeftTop()) : BPoint(0, 0);
    if (fBoxCache != nullptr && fBoxW == w && fBoxH == h && fBoxSource == fBackgroundBitmap
            && fBoxDim == fBackgroundDimmingLevel && fBoxLight == isLight && fBoxColors == colors
            && fBoxPos == pos && fBoxSerial == gWall.serial)
        return fBoxCache;
    // while the window is resized the box of the old size stands in (Draw stretches it); nothing is made at every step
    // (not when only the box changed, with the picture the same size: the panes of the window are dragged; the box is made again then)
    if (fResizing && fBoxCache != nullptr && fBoxSource == fBackgroundBitmap && fBoxDim == fBackgroundDimmingLevel
            && fBoxLight == isLight && fBoxColors == colors && !(fBackgroundBitmap != nullptr && WallpaperCacheCurrent()))
        return nullptr;

    delete fBoxCache;
    fBoxCache = nullptr;
    fBoxSource = fBackgroundBitmap;
    fBoxW = w; fBoxH = h; fBoxDim = fBackgroundDimmingLevel; fBoxLight = isLight; fBoxColors = colors;
    fBoxPos = pos;

    BRect r(0, 0, w - 1, h - 1);
    BBitmap* off = new BBitmap(r, B_RGB32, true);
    if (off->InitCheck() != B_OK || !off->Lock()) {
        delete off;
        return nullptr;
    }
    BView* v = new BView(r, "box", B_FOLLOW_NONE, 0);
    off->AddChild(v);
    // (the part of the shared picture that lies under the box)
    if (fBackgroundBitmap == nullptr || !DrawWallpaperPart(v, r, pos)) {
        v->SetHighColor(doc);
        v->FillRect(r);
    }
    v->Sync();
    off->Unlock();

    uint8* bits = (uint8*)off->Bits();
    const int32 bpr = off->BytesPerRow();
    const float radius = RoundedFrame::kRadius;
    const int32 ri = (int32)radius;

    // the straight parts of the outline
    for (int32 x = ri; x < w - ri; x++) {
        for (int32 side = 0; side < 2; side++) {
            uint8* p = bits + (side == 0 ? 0 : (h - 1)) * bpr + x * 4;
            p[0] = border.blue; p[1] = border.green; p[2] = border.red; p[3] = 255;
        }
    }
    for (int32 y = ri; y < h - ri; y++) {
        for (int32 side = 0; side < 2; side++) {
            uint8* p = bits + y * bpr + (side == 0 ? 0 : (w - 1)) * 4;
            p[0] = border.blue; p[1] = border.green; p[2] = border.red; p[3] = 255;
        }
    }
    // the corners: outside the curve the panel color, on it the outline, inside the picture
    for (int32 corner = 0; corner < 4; corner++) {
        for (int32 ly = 0; ly < ri; ly++) {
            for (int32 lx = 0; lx < ri; lx++) {
                float dx = radius - (lx + 0.5f);
                float dy = radius - (ly + 0.5f);
                float d = sqrtf(dx * dx + dy * dy);
                float outer = radius - d + 0.5f;
                float inner = radius - 1.0f - d + 0.5f;
                outer = outer < 0.0f ? 0.0f : (outer > 1.0f ? 1.0f : outer);
                inner = inner < 0.0f ? 0.0f : (inner > 1.0f ? 1.0f : inner);
                int32 px = (corner & 1) ? (w - 1 - lx) : lx;
                int32 py = (corner & 2) ? (h - 1 - ly) : ly;
                uint8* p = bits + py * bpr + px * 4;
                float pic[3] = { (float)p[2], (float)p[1], (float)p[0] };
                float bd[3] = { (float)border.red, (float)border.green, (float)border.blue };
                float pn[3] = { (float)panel.red, (float)panel.green, (float)panel.blue };
                float out[3];
                for (int c = 0; c < 3; c++) {
                    float mixed = bd[c] + (pic[c] - bd[c]) * inner;
                    out[c] = pn[c] + (mixed - pn[c]) * outer;
                }
                p[2] = (uint8)(out[0] + 0.5f);
                p[1] = (uint8)(out[1] + 0.5f);
                p[0] = (uint8)(out[2] + 0.5f);
                p[3] = 255;
            }
        }
    }
    fBoxSerial = gWall.serial;
    fBoxCache = off;
    return fBoxCache;
}







static void LogDebugStream(const char* serverName, const char* direction, const char* rawData, int32 dataLength) {
	
	// Currently needs updating but low priority
	return;
	
    if (!cfg.debugEnable || rawData == nullptr || dataLength <= 0) return;

    // Use static thread-local string buffers to accumulate single-byte streams into full lines
    static std::map<BString, BString> sLineAccumulators;
    BString keyKey = BString(serverName) << "_" << direction;
    
    sLineAccumulators[keyKey].Append(rawData, dataLength);
    
    // SAFE PARSE GUARD: If we have data but no newline, and the accumulated buffer 
    // grows larger than a standard network packet window (1KB), force a flush pass.
    bool hasNewline = (sLineAccumulators[keyKey].FindFirst("\n") != B_ERROR);
    if (!hasNewline && sLineAccumulators[keyKey].Length() < 1024) {
        return; 
    }

    BPath path;
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) == B_OK) {
        path.Append("cricket/cricket_debug_log.txt");
        
        std::ofstream logFile(path.Path(), std::ios::out | std::ios::app);
        if (logFile.is_open()) {
            
            // Process completed lines or clean up a full buffer pass
            while (sLineAccumulators[keyKey].Length() > 0) {
                int32 newlinePos = sLineAccumulators[keyKey].FindFirst("\n");
                BString line;
                
                if (newlinePos != B_ERROR) {
                    sLineAccumulators[keyKey].CopyInto(line, 0, newlinePos + 1);
                    sLineAccumulators[keyKey].Remove(0, newlinePos + 1);
                } else {
                    // Fallback pass: No newline found, flush out the rest of the stream chunk safely
                    line = sLineAccumulators[keyKey];
                    sLineAccumulators[keyKey].Truncate(0);
                }
                
                BString cleanBuffer = line;
                cleanBuffer.ReplaceAll("\r", "");
                cleanBuffer.ReplaceAll("\n", "");
                cleanBuffer.Trim();
                
                if (cleanBuffer.Length() == 0) continue;

                // Timestamp Generation
                bigtime_t currentTime = real_time_clock_usecs();
                time_t rawTime = (time_t)(currentTime / 1000000);
                struct tm* timeInfo = localtime(&rawTime);
                char timeBuffer[32] = {0};
                if (timeInfo != nullptr) {
                    strftime(timeBuffer, sizeof(timeBuffer), "[%Y-%m-%d %H:%M:%S] ", timeInfo);
                    logFile << timeBuffer;
                }

                // Write the clean, un-mangled structural text transaction line
                logFile << "[" << serverName << "] " << direction << ": " << cleanBuffer.String() << "\n";
            }
            logFile.close();
        }
    }
}




class AddServerWindow : public BWindow {
public:
    AddServerWindow(BWindow* targetWindow) 
        // Replaced hardcoded dimensions with a (0,0,1,1) dummy rect to let B_AUTO_UPDATE_SIZE_LIMITS auto-scale height
        : BWindow(BRect(0, 0, 350, 1), "Add Custom Server", 
                  B_TITLED_WINDOW, B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS) {
        
        fTarget = targetWindow;

        // 1. Initialize modern, auto-aligning input layout fields
        fNameField = new BTextControl("name", "Network Name:", "My IRC Server", nullptr);
        fHostField = new BTextControl("host", "Server Host:", "irc.example.com", nullptr);
        fPortField = new BTextControl("port", "Port:", "6697", nullptr);
        fNickField = new BTextControl("nick", "Nickname:", "HaikuUser", nullptr);
        
        // NEW: Instantiate two new alternative nickname fields with clean template defaults
        fAltNickField  = new BTextControl("altnick", "Alt Nick 1:", "HaikuUser+", nullptr);
        fAltNick2Field = new BTextControl("altnick2", "Alt Nick 2:", "HaikuUser__", nullptr);
        
        fPassField = new BTextControl("pass", "Password (Optional):", "", nullptr);
        
        // Hide password characters automatically
        fPassField->TextView()->HideTyping(true);

        // 2. Control Form Buttons
        fCancelButton = new BButton("cancel", "Cancel", new BMessage(B_QUIT_REQUESTED));
        fSaveButton   = new BButton("save", "Add Server", new BMessage(MSG_ADD_CUSTOM_SERVER_SUBMIT));
        
        // Set the save button as the default highlight action on hitting 'Enter' key
        fSaveButton->MakeDefault(true);

        // 3. Build UI Architecture via Group Layouts
        BLayoutBuilder::Group<>(this, B_VERTICAL, 10)
            .SetInsets(12)
            .AddGrid(5.0f, 5.0f) // Vertically aligns the colons of the text inputs perfectly
                .Add(fNameField->CreateLabelLayoutItem(), 0, 0)
                .Add(fNameField->CreateTextViewLayoutItem(), 1, 0)
                
                .Add(fHostField->CreateLabelLayoutItem(), 0, 1)
                .Add(fHostField->CreateTextViewLayoutItem(), 1, 1)
                
                .Add(fPortField->CreateLabelLayoutItem(), 0, 2)
                .Add(fPortField->CreateTextViewLayoutItem(), 1, 2)
                
                .Add(fNickField->CreateLabelLayoutItem(), 0, 3)
                .Add(fNickField->CreateTextViewLayoutItem(), 1, 3)
                
                // Placed new input fields into their own grid coordinates cleanly
                .Add(fAltNickField->CreateLabelLayoutItem(), 0, 4)
                .Add(fAltNickField->CreateTextViewLayoutItem(), 1, 4)
                
                .Add(fAltNick2Field->CreateLabelLayoutItem(), 0, 5)
                .Add(fAltNick2Field->CreateTextViewLayoutItem(), 1, 5)
                
                // Shifted password down to row 6 to clear the room
                .Add(fPassField->CreateLabelLayoutItem(), 0, 6)
                .Add(fPassField->CreateTextViewLayoutItem(), 1, 6)
            .End()
            .AddGlue() // Pushes inputs up and action control buttons down
            .AddGroup(B_HORIZONTAL, 10)
                .AddGlue() // Right-aligns buttons cleanly
                .Add(fCancelButton)
                .Add(fSaveButton)
            .End();

        // 4. Center this modal dynamically directly over the main application
        CenterIn(targetWindow->Frame());
    }

    void MessageReceived(BMessage* message) override {
        switch (message->what) {
        	
        	
            case MSG_ADD_CUSTOM_SERVER_SUBMIT: {
                // Perform quick sanitization constraints check
                if (strlen(fNameField->Text()) == 0 || strlen(fHostField->Text()) == 0) {
                    return; 
                }

                // Pack everything securely into a payload carrier message
                BMessage reply(MSG_ADD_CUSTOM_SERVER_SUBMIT);
                reply.AddString("name", fNameField->Text());
                reply.AddString("host", fHostField->Text());
                reply.AddInt32("port", atoi(fPortField->Text()));
                reply.AddString("nick", fNickField->Text());
                
                // Pack the alternate fields text strings safely into transmission payload
                reply.AddString("altNick", fAltNickField->Text());
                reply.AddString("altNick2", fAltNick2Field->Text());
                
                reply.AddString("pass", fPassField->Text());

                // Post asynchronous message back to the main UI frame
                fTarget->PostMessage(&reply);
                
                // Close dialog
                PostMessage(B_QUIT_REQUESTED);
                break;
            }
            default:
                BWindow::MessageReceived(message);
                break;
        }
    }

private:
    BWindow*       fTarget;
    BTextControl*  fNameField;
    BTextControl*  fHostField;
    BTextControl*  fPortField;
    BTextControl*  fNickField;
    BTextControl*  fAltNickField; 
    BTextControl*  fAltNick2Field; 
    BTextControl*  fPassField;
    BButton*       fCancelButton;
    BButton*       fSaveButton;
};




// 1. DECLARE HELPER ITEM FIRST: Put ChannelRowItem at the top so the window can see it
class ChannelRowItem : public BStringItem {
public:
    ChannelRowItem(const char* channel, const char* users, const char* topic)
        : BStringItem(channel), fChannel(channel), fUsers(users), fTopic(topic) {
        fRawUserCount = atoi(users); 	
        fUsers << " users";
    }

    BString GetChannelName() const { return fChannel; }
    int32   GetUserCount() const { return fRawUserCount; } 
    
    

    void DrawItem(BView* owner, BRect itemRect, bool drawEverything) override {
        owner->PushState();

        if (IsSelected()) {
            owner->SetLowColor(ui_color(B_LIST_SELECTED_BACKGROUND_COLOR));
            owner->SetHighColor(ui_color(B_LIST_SELECTED_ITEM_TEXT_COLOR));
            owner->FillRect(itemRect, B_SOLID_LOW);
        } else {
            owner->SetLowColor(ui_color(B_LIST_BACKGROUND_COLOR));
            owner->SetHighColor(PaneInk(owner, ui_color(B_LIST_ITEM_TEXT_COLOR)));
            owner->FillRect(itemRect, B_SOLID_LOW);
        }

        // Read the true runtime font scale from the parent view context container
        BFont dynamicListFont;
        owner->GetFont(&dynamicListFont);
        owner->SetFont(&dynamicListFont);
        
        font_height fh;
        dynamicListFont.GetHeight(&fh); 
        float baselineY = itemRect.bottom - (fh.descent + fh.leading);

        // Column A: Channel Name (Starts at pixel 10, strictly limited to 140px wide)
        BString truncatedChannel = fChannel;
        owner->TruncateString(&truncatedChannel, B_TRUNCATE_END, 140.0f);
        owner->MovePenTo(itemRect.left + 10, baselineY);
        owner->DrawString(truncatedChannel.String());

        if (!IsSelected()) {
            rgb_color forestGreen = {0, 180, 0, 255};
            owner->SetHighColor(forestGreen); 
        }
        
        // Column B: User Count (Starts at pixel 160, strictly limited to 80px wide)
        BString truncatedUsers = fUsers;
        owner->TruncateString(&truncatedUsers, B_TRUNCATE_END, 80.0f);
        owner->MovePenTo(itemRect.left + 160, baselineY);
        owner->DrawString(truncatedUsers.String());

        // --- ROBUST VISIBLE CLIPPING BOUNDARY TRACKER CALCULATION ---
        if (IsSelected()) {
            owner->SetHighColor(ui_color(B_LIST_SELECTED_ITEM_TEXT_COLOR));
        } else {
            owner->SetHighColor(PaneInk(owner, ui_color(B_LIST_ITEM_TEXT_COLOR)));
        }
        
        // Extract the exact layout width directly via the parent window frame.
        // This is 100% self-contained and avoids incomplete type/header errors.
        float visibleViewportWidth = owner->Bounds().Width();
        if (owner->Window() != nullptr) {
            // Subtract the default horizontal scrollbar width if needed, or fallback gracefully
            visibleViewportWidth = owner->Window()->Frame().Width() - 30.0f;
        }
        
        float remainingTopicWidth = visibleViewportWidth - 275.0f;
        if (remainingTopicWidth > 15.0f) {
            BString truncatedTopic = fTopic;
            owner->TruncateString(&truncatedTopic, B_TRUNCATE_END, remainingTopicWidth);
            owner->MovePenTo(itemRect.left + 250, baselineY);
            owner->DrawString(truncatedTopic.String());
        }



        owner->PopState();
    }

private:
    BString fChannel;
    BString fUsers;
    BString fTopic;
    int32   fRawUserCount;
};



// Sorts items so that the highest user count bubbles up to the top
// Use const void* to match the native BListView API
static int SortChannelsByUsers(const void* first, const void* second) {
    // 1. Cast the generic raw pointers to constant BListItem pointers safely
    const BListItem* itemPtrA = *static_cast<const BListItem* const*>(first);
    const BListItem* itemPtrB = *static_cast<const BListItem* const*>(second);

    // 2. Perform dynamic_cast checks to verify these are indeed ChannelRowItems
    const ChannelRowItem* itemA = dynamic_cast<const ChannelRowItem*>(itemPtrA);
    const ChannelRowItem* itemB = dynamic_cast<const ChannelRowItem*>(itemPtrB);

    if (itemA == nullptr || itemB == nullptr) return 0;

    // Descending order sort (highest count first)
    if (itemA->GetUserCount() > itemB->GetUserCount()) return -1;
    if (itemA->GetUserCount() < itemB->GetUserCount()) return 1;
    return 0;
}






// Structure to preserve master data for instant filtering
struct ChannelDataRecord {
    BString name;
    BString users;
    BString topic;
};

class IRCChannelListWindow : public BWindow {
public:
    IRCChannelListWindow(BWindow* owner, BNetEndpoint* targetSocket, ServerTreeItem* serverItem, IRCChannelListWindow** tracker)
        : BWindow(BRect(150, 150, 800, 650), "Network Channel List", 
                  B_DOCUMENT_WINDOW, B_ASYNCHRONOUS_CONTROLS) {

        fOwnerWindow = owner;
        fSocket = targetSocket;
        fServerContext = serverItem; 
        fTracker = tracker;

        fListView = new BListView("chan_list_view");
        fListView->SetInvocationMessage(new BMessage('join'));
        BScrollView* scrollPane = new BScrollView("scroll_list", fListView, 0, false, true);

        fFilterControl = new BTextControl("filter_bar", "Filter by Keyword:", "", new BMessage('fltr'));
        fFilterControl->SetModificationMessage(new BMessage('fltr'));

        BLayoutBuilder::Group<>(this, B_VERTICAL, 5)
            .SetInsets(8)
            .Add(fFilterControl, 0.0) 
            .Add(scrollPane, 1.0)     
            .End();

        // =========================================================================
        // MULTI-SERVER SSL_WRITE CHANNEL LIST REQUEST GATE
        // =========================================================================
        if (fServerContext != nullptr) {
            // Check the static global matrix map registry for a live OpenSSL session handle
            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(fServerContext)];
            
            if (activeSslHandle != nullptr) {
                // Transmit straight down the open background pipe safely!
                SSL_write(activeSslHandle, "LIST\r\n", 6);
            } else if (fSocket != nullptr) {
                // Flat native fallback path for unmanaged legacy connections
                fSocket->Send("LIST\r\n", 6);
            }
        }
        // =========================================================================
    }

    BNetEndpoint* GetTargetSocket() const { return fSocket; }
    ServerTreeItem* GetServerContext() const { return fServerContext; }
    
    void FrameResized(float newWidth, float newHeight) override {
        BWindow::FrameResized(newWidth, newHeight);
        if (fListView != nullptr) {
            fListView->InvalidateLayout();
            fListView->Invalidate();
        }
    }

    void DispatchMessage(BMessage* message, BHandler* handler) override {
        if (message->what == B_MOUSE_DOWN && handler == fListView) {
            int32 buttons;
            BPoint point;
            
            if (message->FindInt32("buttons", &buttons) == B_OK && buttons == B_SECONDARY_MOUSE_BUTTON) {
                message->FindPoint("be:view_where", &point);
                int32 index = fListView->IndexOf(point);
                
                if (index >= 0) {
                    fListView->Select(index);
                    ChannelRowItem* selectedItem = dynamic_cast<ChannelRowItem*>(fListView->ItemAt(index));
                    
                    if (selectedItem != nullptr) {
                        BPopUpMenu* menu = new BPopUpMenu("ChannelActions", false, false);
                        menu->AddItem(new BMenuItem("Join Channel", new BMessage('join')));
                        
                        // =========================================================================
                        // INTEGRATED CONTEXT ITEM: ADD TO AUTOJOIN WITH CHANNEL LABEL MATCH
                        // =========================================================================
                        BString autojoinLabel = "Add ";
                        autojoinLabel << selectedItem->GetChannelName() << " to Autojoin";
                        menu->AddItem(new BMenuItem(autojoinLabel.String(), new BMessage('autj')));
                        // =========================================================================
                        
                        menu->AddItem(new BMenuItem("Clear Filter Bar", new BMessage('clrf')));
                        
                        menu->SetTargetForItems(this);
                        { BPoint where = fListView->ConvertToScreen(point); RoundMenus::BeginPopup(menu, where); menu->Go(where, true, true, true); }
                        return; 
                    }
                }
            }
        }
        BWindow::DispatchMessage(message, handler);
    }

    void MessageReceived(BMessage* message) override {
        switch (message->what) {
 
            case MSG_ADD_LIST_ROW: {
                const char* channelName;
                const char* userCount;
                const char* topic;
        
                if (message->FindString("channel", &channelName) == B_OK &&
                    message->FindString("users", &userCount) == B_OK &&
                    message->FindString("topic", &topic) == B_OK) {
            
                    ChannelDataRecord record = { channelName, userCount, topic };
                    fMasterRecords.push_back(record);

                    BString keyword = fFilterControl->Text();
                    keyword.Trim();
                    
                    if (keyword.Length() == 0 || 
                        BString(channelName).IFindFirst(keyword) != B_ERROR || 
                        BString(topic).IFindFirst(keyword) != B_ERROR) {
                        
                        fListView->AddItem(new ChannelRowItem(channelName, userCount, topic));
                        fListView->SortItems(SortChannelsByUsers); 
                    }
                }
                break;
            }

            case 'fltr': { 
                ApplyFilter();
                break;
            }

            case 'clrf': { 
                fFilterControl->SetText(""); 
                break;
            }

            // =========================================================================
            // INTEGRATED CONFIG CHECK & DYNAMIC VECTOR PUSH AUTOJOIN HANDLER
            // =========================================================================
            case 'autj': {
                int32 selectedIdx = fListView->CurrentSelection();
                if (selectedIdx >= 0 && fServerContext != nullptr) {
                    ChannelRowItem* selectedItem = dynamic_cast<ChannelRowItem*>(fListView->ItemAt(selectedIdx));
                    if (selectedItem != nullptr && selectedItem->GetChannelName() != nullptr) {
                        
                        BString channelNameTarget(selectedItem->GetChannelName());
                        std::string stdChanString = channelNameTarget.String();
                        
                        // FIXED VIA REINTERPRET_CAST: Bypasses forward-declaration constraints 
                        // to expose the underlying BStringItem base class methods safely.
                        BStringItem* baseServerItem = reinterpret_cast<BStringItem*>(fServerContext);
                        
                        if (baseServerItem != nullptr && baseServerItem->Text() != nullptr) {
                            std::string targetServerName = baseServerItem->Text();
                            bool foundAndSynced = false;

                            // 1. Loop through configurations using your working vector rules
                            for (auto& srv : cfg.servers) {
                                if (srv.name == targetServerName) {
                                    auto& vec = srv.autojoin;
                                    if (std::find(vec.begin(), vec.end(), stdChanString) == vec.end()) {
                                        vec.push_back(stdChanString);
                                    }
                                    foundAndSynced = true;
                                    break;
                                }
                            }
                            
                            // 2. Fallback check against custom server profiles
                            if (!foundAndSynced) {
                                for (auto& srv : cfg.customServers) {
                                    if (srv.name == targetServerName) {
                                        auto& vec = srv.autojoin;
                                        if (std::find(vec.begin(), vec.end(), stdChanString) == vec.end()) {
                                            vec.push_back(stdChanString);
                                        }
                                        break;
                                    }
                                }
                            }

                            // 3. Force commit changes directly onto your JSON configuration file disk
                            save_config();
                        }
                    }
                }
                break;
            }
            // =========================================================================



            case 'join': {
                int32 selectedIdx = fListView->CurrentSelection();
                if (selectedIdx >= 0) {
                    ChannelRowItem* selectedItem = dynamic_cast<ChannelRowItem*>(fListView->ItemAt(selectedIdx));
                    if (selectedItem != nullptr && fServerContext != nullptr) {
                        BString joinCmd;
                        joinCmd << "JOIN " << selectedItem->GetChannelName() << "\r\n";

                        SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(fServerContext)];
                        
                        if (activeSslHandle != nullptr) {
                            SSL_write(activeSslHandle, joinCmd.String(), joinCmd.Length());
                        } else if (fSocket != nullptr) {
                            fSocket->Send(joinCmd.String(), joinCmd.Length());
                        }
                        // =========================================================================
                        
                        if (fOwnerWindow) fOwnerWindow->Activate(true);
                        PostMessage(B_QUIT_REQUESTED); 
                    }
                }
                break;
            }

            default:
                BWindow::MessageReceived(message);
                break;
        }
    }

    bool QuitRequested() override {
        while (fListView->CountItems() > 0) {
            delete fListView->RemoveItem((int32)0);
        }
        fMasterRecords.clear(); 

        if (fTracker != nullptr) {
            *fTracker = nullptr;
        }
        return true; 
    }

private:
    void ApplyFilter() {
        if (fListView->LockLooper()) {
            while (fListView->CountItems() > 0) {
                delete fListView->RemoveItem((int32)0);
            }

            BString keyword = fFilterControl->Text();
            keyword.Trim();

            for (const auto& rec : fMasterRecords) {
                if (keyword.Length() == 0 || 
                    rec.name.IFindFirst(keyword) != B_ERROR || 
                    rec.topic.IFindFirst(keyword) != B_ERROR) {
                    
                    fListView->AddItem(new ChannelRowItem(rec.name.String(), rec.users.String(), rec.topic.String()));
                }
            }
            
            fListView->SortItems(SortChannelsByUsers);
            fListView->UnlockLooper();
        }
    }

    BWindow*                      fOwnerWindow;
    BListView*                    fListView;
    BTextControl*                 fFilterControl; 
    BNetEndpoint*                 fSocket;
    ServerTreeItem*               fServerContext; 
    IRCChannelListWindow**        fTracker;
    std::vector<ChannelDataRecord> fMasterRecords; 
};




// @ChannelTreeItem
class ChannelTreeItem : public WideRowItem {
public:


    // Accept an additional bool isCustom parameter (defaults to false)
    ChannelTreeItem(const char* text, size_t serverIndex, bool isCustom = false) 
        : WideRowItem(text), fServerIndex(serverIndex), fIsCustom(isCustom), fHasUnread(false), fAutoJoin(false) {
        
        BString chanName(text);
        
        // Route the initial autojoin check to the correct config vector array
        if (fIsCustom) {
            if (fServerIndex < cfg.customServers.size()) {
                for (const auto& chan : cfg.customServers[fServerIndex].autojoin) {
                    if (chanName.ICompare(chan.c_str()) == 0) {
                        fAutoJoin = true;
                        break;
                    }
                }
            }
        } else {
            if (fServerIndex < cfg.servers.size()) {
                for (const auto& chan : cfg.servers[fServerIndex].autojoin) {
                    if (chanName.ICompare(chan.c_str()) == 0) {
                        fAutoJoin = true;
                        break;
                    }
                }
            }
        }
    }

    void SetUnread(bool unread) { fHasUnread = unread; }
    bool HasUnread() const { return fHasUnread; }
    
    void SetAutoJoin(bool autoJoin) { fAutoJoin = autoJoin; }
    bool IsAutoJoin() const { return fAutoJoin; }
    size_t GetServerIndex() const { return fServerIndex; }
    bool   IsCustom() const { return fIsCustom; } 


    // Override the native drawing framework loop
    void DrawItem(BView* owner, BRect itemRect, bool drawEverything) override {
        owner->PushState();

        BString pillLabel = Text();
        if (fAutoJoin) pillLabel << " [A]";
        FillListRowBackground(owner, itemRect, IsSelected(),
            itemRect.left + 20 - LevelIndentTrim(this) + owner->StringWidth(pillLabel.String()));
        owner->SetLowColor(ui_color(IsSelected() ? B_LIST_SELECTED_BACKGROUND_COLOR : B_LIST_BACKGROUND_COLOR));
        owner->SetHighColor(IsSelected() ? ui_color(B_LIST_SELECTED_ITEM_TEXT_COLOR) : PaneInk(owner, ui_color(B_LIST_ITEM_TEXT_COLOR)));

        BFont dynamicFont;
        owner->GetFont(&dynamicFont);

        if (fHasUnread && !IsSelected()) {
            dynamicFont.SetFace(B_BOLD_FACE);
            owner->SetHighColor(PaneInk(owner, ui_color(B_LINK_TEXT_COLOR))); 
        } else {
            dynamicFont.SetFace(B_REGULAR_FACE);
        }
        owner->SetFont(&dynamicFont);

        font_height fh;
        dynamicFont.GetHeight(&fh);
        float textBaseline = itemRect.top + fh.ascent + (itemRect.Height() - (fh.ascent + fh.descent + fh.leading)) / 2.0f;
        
        owner->MovePenTo(itemRect.left + 20 - LevelIndentTrim(this), textBaseline);
        
        BString displayString = Text();
        if (fAutoJoin) displayString << " [A]";
        owner->DrawString(displayString.String());

        owner->PopState();
    }

private:
    size_t fServerIndex;
    bool   fIsCustom; 
    bool   fHasUnread;
    bool   fAutoJoin;
};


class ServerTreeItem : public WideRowItem {
public:
    ServerTreeItem(const char* text, size_t configIndex, bool isChannel = false, bool isCustom = false) 
        : WideRowItem(text), 
          fConfigIndex(configIndex), 
          fIsChannel(isChannel), 
          fIsCustom(isCustom),
          fHasIdentifiedThisSession(false),
          fHasFinalizedCap(false),
          fEnableColorCodes(false) {
        	
        // --- DATA-DRIVEN CAPABILITIES INIT ---
        fTypeAModes = "eIbq"; // Type A: Lists (Bans, Quiets, Exceptions)
        fTypeBModes = "k";    // Type B: Channel Password Access Keys
        fTypeCModes = "l";    // Type C: User Count Maximum Limits
        fTypeDModes = "cimnpstz"; // Type D: Parameterless Flags

        // Safety bounds check to pull structural configs securely
        if (fIsCustom) {
            if (fConfigIndex < cfg.customServers.size()) {
                fAutoConnect = cfg.customServers[fConfigIndex].autoConnect;
                fAutoReconnect = cfg.customServers[fConfigIndex].autoReconnect;
                fHideStatus = cfg.customServers[fConfigIndex].hideStatusMessages;
            } else {
                fAutoConnect = false;
                fAutoReconnect = false;
                fHideStatus = false;
            }
        } else {
            if (fConfigIndex < cfg.servers.size()) {
                fAutoConnect = cfg.servers[fConfigIndex].autoConnect;
                fAutoReconnect = cfg.servers[fConfigIndex].autoReconnect;
                fHideStatus = cfg.servers[fConfigIndex].hideStatusMessages;
            } else {
                fAutoConnect = false;
                fAutoReconnect = false;
                fHideStatus = false;
            }
        }
    }
        
    BString GetHost() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return BString(cfg.customServers[fConfigIndex].host.c_str());
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return BString(cfg.servers[fConfigIndex].host.c_str());
        return BString("");
    }

    uint16 GetPort() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return cfg.customServers[fConfigIndex].port;
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return cfg.servers[fConfigIndex].port;
        return 6697;
    }

    BString GetNick() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return BString(cfg.customServers[fConfigIndex].nick.c_str());
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return BString(cfg.servers[fConfigIndex].nick.c_str());
        return BString("HaikuUser");
    }
    
    BString GetAltNick() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return BString(cfg.customServers[fConfigIndex].altNick.c_str());
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return BString(cfg.servers[fConfigIndex].altNick.c_str());
        return BString(cfg.servers[0].nick.c_str()) << "+";
    }

    BString GetAltNick2() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return BString(cfg.customServers[fConfigIndex].altNick2.c_str());
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return BString(cfg.servers[fConfigIndex].altNick2.c_str());
        return BString(cfg.servers[0].nick.c_str()) << "__";
    }

    BString GetPass() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return BString(cfg.customServers[fConfigIndex].pass.c_str());
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return BString(cfg.servers[fConfigIndex].pass.c_str());
        return BString("");
    }

    std::vector<std::string> GetAutojoin() const { 
        if (fIsCustom && fConfigIndex < cfg.customServers.size())
            return cfg.customServers[fConfigIndex].autojoin;
        if (!fIsCustom && fConfigIndex < cfg.servers.size())
            return cfg.servers[fConfigIndex].autojoin;
        return std::vector<std::string>();
    }
	
    size_t GetIndex() const { return fConfigIndex; }
    bool   IsCustom() const { return fIsCustom; }
    bool   IsChannel() const { return fIsChannel; }
    
    bool IsAutoConnect() const { return fAutoConnect; }
    void SetAutoConnect(bool autoConnect) { fAutoConnect = autoConnect; }
    bool IsAutoReconnect() const { return fAutoReconnect; }
    void SetAutoReconnect(bool autoReconnect) { fAutoReconnect = autoReconnect; }
    bool IsHideStatus() const { return fHideStatus; }
    void SetHideStatus(bool hide) { fHideStatus = hide; }
    void SetIndex(size_t idx) { fConfigIndex = idx; }
    
    // --- CLASS MEMBERS PROPERTY FIELDS ---
    bool fHasIdentifiedThisSession;
    bool fHasFinalizedCap;
    bool fEnableColorCodes;
    BString fSupportedCaps;
    bool fSASLSuccess;

    bool fUserRequestedDisconnect = false; // set by MSG_DISCONNECT_SERVER; suppresses auto-reconnect for that one drop
    int32 fReconnectAttempts = 0;          // consecutive failed auto-reconnect attempts, for backoff/give-up


    std::vector<std::string> fRuntimeIgnoreList;
    std::vector<std::string> fRuntimeColorNicks;
    std::vector<rgb_color>   fRuntimeColorValues;
    
    // Dynamic server modes mapping
    BString fTypeAModes; 
    BString fTypeBModes; 
    BString fTypeCModes; 
    BString fTypeDModes; 

    void DrawItem(BView* owner, BRect itemRect, bool drawEverything) override {
        owner->PushState();

        // (what the row says is worked out first: the highlight ends where the text does)
        BString displayString = Text();
        if (!fIsChannel) {
            bool liveAutoConnect = false;
            bool liveAutoReconnect = false;
            if (fIsCustom) {
                if (fConfigIndex < cfg.customServers.size()) {
                    liveAutoConnect = cfg.customServers[fConfigIndex].autoConnect;
                    liveAutoReconnect = cfg.customServers[fConfigIndex].autoReconnect;
                }
            } else {
                if (fConfigIndex < cfg.servers.size()) {
                    liveAutoConnect = cfg.servers[fConfigIndex].autoConnect;
                    liveAutoReconnect = cfg.servers[fConfigIndex].autoReconnect;
                }
            }
            if (liveAutoConnect) displayString << " [AC]";
            if (liveAutoReconnect) displayString << " [AR]";
        }
        float leftPadding = fIsChannel ? 24.0f : 4.0f;
        leftPadding -= LevelIndentTrim(this);

        FillListRowBackground(owner, itemRect, IsSelected(), itemRect.left + leftPadding + owner->StringWidth(displayString.String()));
        owner->SetLowColor(ui_color(IsSelected() ? B_LIST_SELECTED_BACKGROUND_COLOR : B_LIST_BACKGROUND_COLOR));
        owner->SetHighColor(IsSelected() ? ui_color(B_LIST_SELECTED_ITEM_TEXT_COLOR) : PaneInk(owner, ui_color(B_LIST_ITEM_TEXT_COLOR)));

        BFont dynamicFont;
        owner->GetFont(&dynamicFont);
        owner->SetFont(&dynamicFont);

        font_height fh;
        dynamicFont.GetHeight(&fh);
        float textBaseline = itemRect.top + fh.ascent + (itemRect.Height() - (fh.ascent + fh.descent + fh.leading)) / 2.0f;
        
        owner->MovePenTo(itemRect.left + leftPadding, textBaseline);
        owner->DrawString(displayString.String());

        owner->PopState();
    }

private:
    size_t fConfigIndex;
    bool   fAutoConnect;
    bool   fAutoReconnect;
    bool   fHideStatus;
    bool   fIsChannel; 
    bool   fIsCustom; 
};



//@con

class ServerConfigWindow : public BWindow {
public:
    virtual ~ServerConfigWindow() {
        PreviewWallpaper(true);         // (what was tried out and not saved goes: the saved picture and dimming are shown again)
        delete fDccDirPanel;
    }

    ServerConfigWindow(BWindow* parent, ServerTreeItem* item, size_t serverIdx, bool isCustom = false)
        : BWindow(BRect(0, 0, 450, 600), "Server Properties", B_MODAL_WINDOW_LOOK, 
                  B_MODAL_SUBSET_WINDOW_FEEL, B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS) { // Removed B_NOT_RESIZABLE so users can expand the channel list box comfortably

        fParentWindow = parent;
        fItem = item;
        fServerIdx = serverIdx;
        fIsCustom = isCustom; 
        AddToSubset(parent);
        ServerConfig& srv = GetActiveConfig();
		
        std::string saslUser;
	    fLocalSearchEngineChoice = cfg.searchEngine.c_str();


        // Deep copy active server configuration autojoin and autocmd fields onto local tracking array space
        fLocalAutojoinList = srv.autojoin;
        fLocalCmdList      = srv.autocmdlist;

		
        // --- Core Entry Fields ---
        fNickInput = new BTextControl("nick", "Nickname:", srv.nick.c_str(), nullptr);
        fAltNickInput  = new BTextControl("altnick", "Alt Nick 1:", srv.altNick.c_str(), nullptr);
        fAltNick2Input = new BTextControl("altnick2", "Alt Nick 2:", srv.altNick2.c_str(), nullptr);
        
        fPassInput = new BTextControl("pass", "Password:", "", nullptr);
        BTextView* passTextView = fPassInput->TextView();
        if (passTextView != nullptr) {
            passTextView->HideTyping(true);
        }
        fPassInput->SetText(srv.pass.c_str());

        // --- SASL Authentication UI Controls ---
        fUseSASLCheck = new BCheckBox("usesasl", "Enable SASL Authentication", new BMessage('sasl'));
        fUseSASLCheck->SetValue(srv.useSASL ? B_CONTROL_ON : B_CONTROL_OFF);
        
        fSASLUserInput = new BTextControl("sasluser", "SASL Username:", srv.saslUser.c_str(), nullptr);
        fSASLUserInput->SetEnabled(srv.useSASL);

        // --- CertFP Authentication UI Controls ---
        fUseCertFPCheck = new BCheckBox("usecertfp", "Enable TLS CertFP Authentication", new BMessage('cfpa'));
        fUseCertFPCheck->SetValue(srv.useCertFP ? B_CONTROL_ON : B_CONTROL_OFF);
        
        fCertProfileInput = new BTextControl("certprofile", "SASL Cert/Profile (.pem):", srv.certProfileName.c_str(), nullptr);
        fCertProfileInput->SetEnabled(srv.useCertFP);

        fCertFileInput = new BTextControl("certfile", "Public Cert File (.crt):", srv.certFileName.c_str(), nullptr);
        fCertFileInput->SetEnabled(srv.useCertFP);

        fKeyFileInput = new BTextControl("keyfile", "Private Key File (.key):", srv.keyFileName.c_str(), nullptr);
        fKeyFileInput->SetEnabled(srv.useCertFP);
        
        // Instantiate the click button action item natively
        fGenerateCertsButton = new BButton("gencertbtn", "Generate Fresh CertFP Keypair", new BMessage(MSG_GENERATE_CERTFP_KEYPAIR));
        fGenerateCertsButton->SetEnabled(srv.useCertFP); // Only let them click it if CertFP is checked on!

        BStringView* certLocationNotice = new BStringView("cert_notice", 
            "💡 (.pem, .crt, .key) files automatically stored in ~/config/settings/cricket/certs/ folder.");


        fAwayInput = new BTextControl("awaymsg", "AWAY Message:", cfg.awayMessage.c_str(), nullptr);
        fQuitInput = new BTextControl("quitmsg", "QUIT Message:", cfg.quitMessage.c_str(), nullptr);



        fServerListFontMenu = CreateFontMenu("Server List Font:", srv.serverListFontSize);
        fChatLogFontMenu    = CreateFontMenu("Chat Log Font:", srv.chatLogFontSize);
        fUserListFontMenu   = CreateFontMenu("User List Font:", srv.userListFontSize);


        fBgOpacitySlider = new BSlider("bg_opacity_sld", "Wallpaper Dimming Level:", nullptr, 0, 100, B_HORIZONTAL);
        fBgOpacitySlider->SetValue(srv.backgroundOpacity);
        fBgOpacitySlider->SetHashMarks(B_HASH_MARKS_BOTTOM);
        fBgOpacitySlider->SetHashMarkCount(11); 
        fBgOpacitySlider->SetModificationMessage(new BMessage('bgsl'));     // (the window shows the dimming while the slider moves)

        // --- Wallpaper tab controls ---
        fWpCurrentPicture = srv.backgroundImagePath;
        fWpIndex = srv.wallpaperIndex;
        fWpIntervalIndex = srv.wallpaperInterval;
        fWpShowCheck = new BCheckBox("wp_show", "Show the wallpaper", new BMessage('wpsh'));
        fWpShowCheck->SetValue(srv.wallpaperShow ? B_CONTROL_ON : B_CONTROL_OFF);
        fWpCaptureCheck = new BCheckBox("wp_capture", "Capture desktop wallpaper", new BMessage('wpcp'));
        fWpCaptureCheck->SetValue(srv.wallpaperCapture ? B_CONTROL_ON : B_CONTROL_OFF);
        fWpCaptureCheck->SetToolTip("Shows the picture the Desktop has, where it lies on the screen, behind the panes, so that the window looks\n"
            "see-through. It follows the window as it is moved, and changes when the Desktop's wallpaper does.");
        fWpOnCheck = new BCheckBox("wp_on", "Change the wallpaper automatically", nullptr);
        fWpOnCheck->SetValue(srv.wallpaperOn ? B_CONTROL_ON : B_CONTROL_OFF);
        {
            const std::vector<std::string>& keys = CricketWallpaper::SourceKeys();
            for (size_t k = 0; k < keys.size(); k++) {
                BString name("wp_src_"); name << keys[k].c_str();
                BCheckBox* box = new BCheckBox(name.String(), CricketWallpaper::SourceTitle(keys[k]).c_str(), new BMessage('wpsc'));
                bool on = std::find(srv.wallpaperSources.begin(), srv.wallpaperSources.end(), keys[k]) != srv.wallpaperSources.end();
                box->SetValue(on ? B_CONTROL_ON : B_CONTROL_OFF);
                fWpSourceKeys.push_back(keys[k]);
                fWpSourceChecks.push_back(box);
            }
        }
        fWpFolderList = new BListView("wp_folders");
        for (size_t k = 0; k < srv.wallpaperFolders.size(); k++)
            fWpFolderList->AddItem(new BStringItem(srv.wallpaperFolders[k].c_str()));
        fWpFolderScroll = new BScrollView("wp_folders_scroll", fWpFolderList, 0, false, true);
        fWpFolderScroll->SetExplicitMinSize(BSize(150, 45));
        fWpFolderScroll->SetExplicitMaxSize(BSize(B_SIZE_UNLIMITED, 80));
        fWpAddFolderBtn = new BButton("wp_add", "Add folder" B_UTF8_ELLIPSIS, new BMessage('wpfa'));
        fWpRemoveFolderBtn = new BButton("wp_remove", "Remove", new BMessage('wpfr'));
        {
            BPopUpMenu* wpMenu = new BPopUpMenu("wp_interval_select");
            const std::vector<int>& minutes = CricketWallpaper::IntervalMinutes();
            for (size_t k = 0; k < minutes.size(); k++) {
                BMessage* msg = new BMessage('wpiv');
                msg->AddInt32("index", (int32)k);
                BMenuItem* item = new BMenuItem(CricketWallpaper::IntervalTitle(minutes[k]).c_str(), msg);
                if ((int32)k == fWpIntervalIndex) item->SetMarked(true);
                wpMenu->AddItem(item);
            }
            fWpIntervalMenu = new BMenuField("wp_interval", "Change:", wpMenu);
        }
        fWpRandomCheck = new BCheckBox("wp_random", "Random order (my folders)", nullptr);
        fWpRandomCheck->SetValue(srv.wallpaperRandom ? B_CONTROL_ON : B_CONTROL_OFF);
        fWpChangeBtn = new BButton("wp_now", "Change now", new BMessage('wpnw'));
        fWpClearBtn = new BButton("wp_none", "No wallpaper", new BMessage('wpnn'));
        fWpStatusView = new BTextView("wp_status");
        fWpStatusView->MakeEditable(false);
        fWpStatusView->SetWordWrap(true);
        fWpStatusView->SetViewUIColor(B_PANEL_BACKGROUND_COLOR);
        fWpStatusView->SetExplicitMinSize(BSize(150, 38));
        UpdateWallpaperStatus();
        UpdateWallpaperSources(false);
        UpdateWallpaperCapture();

        // --- Checkbox Options ---
        fAutoConnectCheck = new BCheckBox("autoconnect", "Automatically connect at startup", nullptr);
        fAutoConnectCheck->SetValue(srv.autoConnect ? B_CONTROL_ON : B_CONTROL_OFF);
        fAutoConnectCheck->SetToolTip("Automatically connect to this IRC server when Cricket starts up.");

        fAutoReconnectCheck = new BCheckBox("autoreconnect", "Automatically reconnect on drop", nullptr);
        fAutoReconnectCheck->SetValue(srv.autoReconnect ? B_CONTROL_ON : B_CONTROL_OFF);
        fAutoReconnectCheck->SetToolTip("Attempt to automatically reconnect if the network connection drops unexpectedly.");

        fHideStatusCheck = new BCheckBox("hidestatus", "Hide All Channel Status Messages", nullptr);
        fHideStatusCheck->SetValue(srv.hideStatusMessages ? B_CONTROL_ON : B_CONTROL_OFF);
        fHideStatusCheck->SetToolTip("Hides the joins, parts, quits, nick changes, kicks and topic changes of other users.");

        fDebugEnableCheck = new BCheckBox("debug", "Enable Debug log to termnial", nullptr);
        fDebugEnableCheck->SetValue(cfg.debugEnable ? B_CONTROL_ON : B_CONTROL_OFF);
        fDebugEnableCheck->SetToolTip("Outputs detailed raw socket traffic data to the system console for debugging connection issues.");

        fEnableEmoticonsCheck = new BCheckBox("enable_emotes", "Enable custom inline emoticons for this server", nullptr);
        fEnableEmoticonsCheck->SetValue(srv.enableEmoticons ? B_CONTROL_ON : B_CONTROL_OFF);
        fEnableEmoticonsCheck->SetToolTip("Renders text emoticons as custom inline graphical emoticons in your chat logs.");

        fUseCustomDrawCheck = new BCheckBox("use_custom_draw", "Enable High Performance Draw Engine", nullptr);
        fUseCustomDrawCheck->SetValue(srv.useCustomDrawFunction ? B_CONTROL_ON : B_CONTROL_OFF);
        fRoundedEdgesCheck = new BCheckBox("rounded_edges", "Rounded Edges on the boxes", nullptr);
        fRoundedEdgesCheck->SetValue(cfg.roundedEdges ? B_CONTROL_ON : B_CONTROL_OFF);
        fRoundedEdgesCheck->SetToolTip("Rounded corners on the server list, chat, user list, topic and input boxes. Applies to every server.");

        fUseCustomDrawCheck->SetToolTip("Bypasses standard layout constraints, using Cricket's optimized direct canvas drawing engine for faster line rendering and smooth log scrolling.");

        fLogChatsToFileCheck = new BCheckBox("log_chats", "Log server chats to file", nullptr);
        fLogChatsToFileCheck->SetValue(srv.logChatsToFile ? B_CONTROL_ON : B_CONTROL_OFF);
        fLogChatsToFileCheck->SetToolTip("Saves plain text history logs of all conversations and channel text onto your local system disk.");

        fEnableColorCodesCheck = new BCheckBox("enable_color_codes", "Enable Visual Block Tags for mIRC color codes", nullptr);
        fEnableColorCodesCheck->SetValue(srv.enableColorCodes ? B_CONTROL_ON : B_CONTROL_OFF);
        fEnableColorCodesCheck->SetToolTip("Parses legacy mIRC rich color code tags into colored block backgrounds inside the window.");

        // --- NEW: AUTOJOIN CHANNELS INTERFACE COMPONENTS ---
        fAutojoinListView = new BListView("autojoin_list");
        BScrollView* autojoinScroll = new BScrollView("autojoin_scroll", fAutojoinListView, 0, false, true);
        autojoinScroll->SetExplicitMinSize(BSize(150, 55));
        autojoinScroll->SetExplicitMaxSize(BSize(B_SIZE_UNLIMITED, 95));

        // Populate the interactive list view using our tracking vector elements
        for (const auto& chan : fLocalAutojoinList) {
            if (!chan.empty()) {
                fAutojoinListView->AddItem(new BStringItem(chan.c_str()));
            }
        }

        fAutojoinInput = new BTextControl("chan_input", "", "", nullptr);
        fAddAutojoinBtn = new BButton("add_chan", "Add", new BMessage('ajad'));
        fRemoveAutojoinBtn = new BButton("rem_chan", "Remove", new BMessage('ajrm'));
        
        
                // --- AUTOJOIN COMMANDS INTERFACE COMPONENTS ---
        fCmdListView = new BListView("autocmd_list");
        BScrollView* cmdScroll = new BScrollView("autocmd_scroll", fCmdListView, 0, false, true);
        cmdScroll->SetExplicitMinSize(BSize(150, 55));
        cmdScroll->SetExplicitMaxSize(BSize(B_SIZE_UNLIMITED, 95));

        // Populate the interactive list view using our tracking vector elements
        for (const auto& cmd : fLocalCmdList) {
            if (!cmd.empty()) {
                fCmdListView->AddItem(new BStringItem(cmd.c_str()));
            }
        }

        fCmdInput = new BTextControl("cmd_input", "", "", nullptr);
        fAddCmdBtn = new BButton("add_cmd", "Add", new BMessage('acad'));
        fRemoveCmdBtn = new BButton("rem_cmd", "Remove", new BMessage('acrm'));

        
        // --- Center Aligned Server Title Header ---
		BString displayTitle(srv.name.c_str());
		displayTitle << " Settings"; 		
		BStringView* titleHeader = new BStringView("server_title_header", displayTitle.String());

        titleHeader->SetAlignment(B_ALIGN_CENTER);
        
        // Make the text stand out slightly by setting its font style to Bold
        BFont titleFont;
        titleHeader->GetFont(&titleFont);
        titleFont.SetFace(B_BOLD_FACE);
        titleHeader->SetFont(&titleFont, B_FONT_FACE);

         // --- Window Actions ---
        BButton* cancelBtn = new BButton("cancel", "Cancel", new BMessage('cfcn'));
        BButton* saveBtn = new BButton("save", "Save", new BMessage('cfsv'));
        saveBtn->MakeDefault(true);


        // --- NEW: IGNORE FILTERS INTERFACE COMPONENTS ---
        fIgnoreListView = new BListView("ignore_list");
        BScrollView* ignoreScroll = new BScrollView("ignore_scroll", fIgnoreListView, 0, false, true);
        ignoreScroll->SetExplicitMinSize(BSize(150, 55));
        ignoreScroll->SetExplicitMaxSize(BSize(B_SIZE_UNLIMITED, 95));

        // Populate the interactive ignore list from configuration data
        fLocalIgnoreList = srv.ignoredNicks; 
        for (const auto& nick : fLocalIgnoreList) {
            if (!nick.empty()) {
                fIgnoreListView->AddItem(new BStringItem(nick.c_str()));
            }
        }

        // Custom action triggers
        fIgnoreInput = new BTextControl("ignore_input", "", "", nullptr);
        fAddIgnoreBtn = new BButton("add_ignore", "Add", new BMessage('igad'));
        fRemoveIgnoreBtn = new BButton("rem_ignore", "Remove", new BMessage('igrm'));

        // --- NEW: CUSTOM NICKNAME COLORS INTERFACE COMPONENTS ---
        fColorListView = new BListView("color_nicks_list");
        BScrollView* colorScroll = new BScrollView("color_scroll", fColorListView, 0, false, true);
        colorScroll->SetExplicitMinSize(BSize(150, 55));
        colorScroll->SetExplicitMaxSize(BSize(B_SIZE_UNLIMITED, 110));
        fColorListView->SetSelectionMessage(new BMessage(0xCC005544));

        // Populate color entries from configuration data arrays
        // (Assumes srv.nickColors and srv.nickColorValues vectors exist in ServerConfig structure)
        fLocalColorNicknames = srv.nickColors;
        fLocalColorValues = srv.nickColorValues;
        for (const auto& nick : fLocalColorNicknames) {
            if (!nick.empty()) {
                fColorListView->AddItem(new BStringItem(nick.c_str()));
            }
        }

        fColorNickInput = new BTextControl("color_nick_input", "Target:", "", nullptr);
        // Instantiates a layout-compact 32-cell native Haiku block palette picker
        fColorPicker = new BColorControl(BPoint(0, 0), B_CELLS_32x8, 1.0f, "color_picker");
         fColorPicker->SetMessage(new BMessage('clpv')); 

        fColorPreviewBox = new BView("color_preview", B_WILL_DRAW);
        fColorPreviewBox->SetExplicitMinSize(BSize(35, 22)); 
        fColorPreviewBox->SetExplicitMaxSize(BSize(35, 22));
        
        // --- MANUAL UNPACK FOR THE CONSTRUCTOR STARTING VALUE ---
        int32 initColorVal = fColorPicker->Value();
        rgb_color initColor;
        initColor.red   = (initColorVal >> 24) & 0xFF;
        initColor.green = (initColorVal >> 16) & 0xFF;
        initColor.blue  = (initColorVal >> 8)  & 0xFF;
        initColor.alpha = initColorVal & 0xFF;
        
        fColorPreviewBox->SetViewColor(initColor); 

        fAddColorBtn = new BButton("add_color", "Assign Color", new BMessage('clad'));
        fRemoveColorBtn = new BButton("rem_color", "Remove Color", new BMessage('clrm'));
        
        
	    // Instantiate the toggle checkbox, loading the current configuration state
	    fNickAlertCheckbox = new BCheckBox("nick_alert_box", "Enable Desktop Notifications on Mention", 
	                                       new BMessage(MSG_TOGGLE_NICK_ALERT));
	    
	    // Set the checkbox status dynamically from your active profile state
	    fNickAlertCheckbox->SetValue(srv.nickAlert ? B_CONTROL_ON : B_CONTROL_OFF);
	    
	    
	    fShowUpdateCheck = new BCheckBox("show_updates_box", "Enable Updates Available Notifications", 
                                  new BMessage(MSG_TOGGLE_SHOW_UPDATES));
		fShowUpdateCheck->SetValue(cfg.showUpdateNotifications ? B_CONTROL_ON : B_CONTROL_OFF);
		
		
		
		// =========================================================================
        //  SpellCheck---
        // =========================================================================        
        fEnableSpellCheck = new BCheckBox("enable_spell_check", "Enable Spell Checking", nullptr);
        fEnableSpellCheck->SetValue(cfg.enableSpellCheck ? B_CONTROL_ON : B_CONTROL_OFF);
        fEnableSpellCheck->SetToolTip("Enables Spell checking.");
		
        // --- Create Tab View Architecture ---
        BTabView* tabView = new BTabView("config_tabs", B_WIDTH_AS_USUAL);

        // --- TAB 1: IDENTITY & CREDS ---
        BGroupView* identityTab = new BGroupView(B_VERTICAL, 5);
        identityTab->SetName("Identity");
        BLayoutBuilder::Group<>(identityTab, B_VERTICAL, 0)
            .SetInsets(10)
            .AddGrid(8.0f, 5.0f)
                .Add(fNickInput->CreateLabelLayoutItem(), 0, 0)
                .Add(fNickInput->CreateTextViewLayoutItem(), 1, 0)
                .Add(fPassInput->CreateLabelLayoutItem(), 2, 0)
                .Add(fPassInput->CreateTextViewLayoutItem(), 3, 0)

                .Add(fAltNickInput->CreateLabelLayoutItem(), 0, 1)
                .Add(fAltNickInput->CreateTextViewLayoutItem(), 1, 1)
                .Add(fAltNick2Input->CreateLabelLayoutItem(), 2, 1)
                .Add(fAltNick2Input->CreateTextViewLayoutItem(), 3, 1)

                .Add(fNickAlertCheckbox, 0, 2, 4, 1)

                .Add(fUseSASLCheck, 0, 3, 2, 1)
                .Add(fSASLUserInput->CreateLabelLayoutItem(), 2, 3)
                .Add(fSASLUserInput->CreateTextViewLayoutItem(), 3, 3)

                .Add(fUseCertFPCheck, 0, 4, 4, 1)

                .Add(fCertProfileInput->CreateLabelLayoutItem(), 0, 5)
                .Add(fCertProfileInput->CreateTextViewLayoutItem(), 1, 5)
                .Add(fCertFileInput->CreateLabelLayoutItem(), 2, 5)
                .Add(fCertFileInput->CreateTextViewLayoutItem(), 3, 5)

                .Add(fKeyFileInput->CreateLabelLayoutItem(), 0, 6)
                .Add(fKeyFileInput->CreateTextViewLayoutItem(), 1, 6)
                .Add(fGenerateCertsButton, 2, 6, 2, 1)

                .Add(certLocationNotice, 0, 7, 4, 1)
                .SetColumnWeight(1, 1.0f)
                .SetColumnWeight(3, 1.0f)
            .End()
            .AddGlue();




        // --- TAB 2: PREFERENCES & THEMING (COMPACT LAYOUT WITH TIMESTAMP OPTION) ---
        BGroupView* prefsTab = new BGroupView(B_VERTICAL, 5);
        prefsTab->SetName("Preferences");
        
        BGroupView* scrollableCheckboxes = new BGroupView(B_VERTICAL, 4);
        BLayoutBuilder::Group<>(scrollableCheckboxes, B_VERTICAL, 4)
            .Add(fAutoConnectCheck)
            .Add(fAutoReconnectCheck)
            .Add(fHideStatusCheck)
            .Add(fEnableEmoticonsCheck)
            .Add(fUseCustomDrawCheck)
            .Add(fLogChatsToFileCheck)
            .Add(fEnableColorCodesCheck)
            .AddGlue();

        // --- INSTANTIATE THE TIMESTAMP INTERVAL POPUP MENU ---
        BPopUpMenu* tsMenu = new BPopUpMenu("timestamp_select");
        int32 intervals[] = { 5, 10, 15, 30, 60 };
        
        for (int32 i = 0; i < 5; i++) {
            BString label;
            label << "Every " << intervals[i] << " minutes";
            
            // Create item message containing the target minutes integer token payload
            BMessage* msg = new BMessage('tsch'); // Timestamp changed token constant
            msg->AddInt32("minutes", intervals[i]);
            
            BMenuItem* item = new BMenuItem(label.String(), msg);
            if (intervals[i] == srv.timestampInterval) {
                item->SetMarked(true); // Pre-select their active saved choice matching disk
            }
            tsMenu->AddItem(item);
        }
        fTimestampMenu = new BMenuField("ts_menu", "Timestamp Frequency:", tsMenu);

        // --- NEW: INSTANTIATE THE DEFAULT SEARCH ENGINE POPUP MENU ---        
        BPopUpMenu* seMenu = new BPopUpMenu("search_engine_select");
        const char* engines[] = { "Bing", "DuckDuckGo", "Google", "Yahoo" };
        const char* urls[] = {
            "https://bing.com",
            "https://duckduckgo.com",
            "https://google.com",
            "https://yahoo.com"
        };
        
        for (int32 i = 0; i < 4; i++) {
            BMessage* msg = new BMessage('sech'); 
            msg->AddString("engine_url", urls[i]); // --- CHANGED: PASS STRING URL AS PAYLOAD ---
            
            BMenuItem* item = new BMenuItem(engines[i], msg);
            
            // Direct text comparison comparison to check which option to pre-select
            if (fLocalSearchEngineChoice == urls[i]) {
                item->SetMarked(true);
            }
            seMenu->AddItem(item);
        }

        fSearchEngineMenu = new BMenuField("se_menu", "Default Search Engine:", seMenu);

        BLayoutBuilder::Group<>(prefsTab, B_HORIZONTAL, 15)
            .SetInsets(12)
            .AddGroup(B_VERTICAL, 5, 0.55)
                // 3-COLUMN CONTROL GRID MATRIX
                .AddGrid(5.0f, 5.0f)
                    .Add(fServerListFontMenu->CreateLabelLayoutItem(), 0, 0)
                    .Add(fServerListFontMenu->CreateMenuBarLayoutItem(), 1, 0, 2, 1)
                    .Add(fChatLogFontMenu->CreateLabelLayoutItem(), 0, 1)
                    .Add(fChatLogFontMenu->CreateMenuBarLayoutItem(), 1, 1, 2, 1)
                    .Add(fUserListFontMenu->CreateLabelLayoutItem(), 0, 2)
                    .Add(fUserListFontMenu->CreateMenuBarLayoutItem(), 1, 2, 2, 1)
                .End()
                .AddStrut(5.0f) // Soft micro-padding gap separator spacer
                .Add(fTimestampMenu)
                // --- NEW: INJECTED DIRECTLY UNDERNEATH TIMESTAMP FREQUENCY ---
                .AddStrut(5.0f) 
                //.Add(fSearchEngineMenu)
                .AddGlue() 
            .End()
            .Add(scrollableCheckboxes, 0.45);


        // --- TAB 3: AUTOJOIN INTERFACE ---
        BGroupView* autojoinTab = new BGroupView(B_VERTICAL, 5);
        autojoinTab->SetName("Autojoin");
        
        // 1. Top Section: Existing Autojoin Channels Box
        BBox* autojoinBox = new BBox(B_FANCY_BORDER);
        autojoinBox->SetLabel("Autojoin Channels");
        BLayoutBuilder::Group<>(autojoinBox, B_VERTICAL, 5)
            .SetInsets(10, 20, 10, 10)
            .Add(autojoinScroll, 1.0)
            .AddGroup(B_HORIZONTAL, 5)
                .Add(fAutojoinInput, 1.0)
                .Add(fAddAutojoinBtn, 0.0)
                .Add(fRemoveAutojoinBtn, 0.0)
            .End();

        // Build the Autojoin Commands Box
        BBox* cmdBox = new BBox(B_FANCY_BORDER);
        cmdBox->SetLabel("Autoconnect Commands");
        BLayoutBuilder::Group<>(cmdBox, B_VERTICAL, 5)
            .SetInsets(10, 20, 10, 10)
            .Add(cmdScroll, 1.0)
            .AddGroup(B_HORIZONTAL, 5)
                .Add(fCmdInput, 1.0)
                .Add(fAddCmdBtn, 0.0)
                .Add(fRemoveCmdBtn, 0.0)
            .End();

        // 3. Stack both boxes vertically inside the tab view
        BLayoutBuilder::Group<>(autojoinTab, B_VERTICAL, 8)
            .SetInsets(10)
            .Add(autojoinBox, 0.0)
            .Add(cmdBox, 0.0)
            .AddGlue();
         

        // --- TAB 4: FILTERS & COLORS INTERFACE ---
        BGroupView* filtersTab = new BGroupView(B_VERTICAL, 5);
        filtersTab->SetName("Filters");
        
        // A. Top Box Section: Color Setup Matrix
        BBox* colorBox = new BBox(B_FANCY_BORDER);
        colorBox->SetLabel("Colored Nicknames / Text Filter");
        BLayoutBuilder::Group<>(colorBox, B_HORIZONTAL, 10)
            .SetInsets(10, 20, 10, 10)
            .Add(colorScroll, 1.0)
            .AddGroup(B_VERTICAL, 5, 1.0)
                .Add(fColorNickInput)
                .Add(fColorPicker)
                .AddGroup(B_HORIZONTAL, 5)
                    .AddGlue()
                    .Add(fColorPreviewBox) 
                    .Add(fRemoveColorBtn)
                    .Add(fAddColorBtn)
                .End()
            .End();

        // B. Bottom Box Section: Spam / Wildcard Ignorers
        BBox* filtersBox = new BBox(B_FANCY_BORDER);
        filtersBox->SetLabel("Ignored Nicknames / Text Filter");
        BLayoutBuilder::Group<>(filtersBox, B_VERTICAL, 5)
            .SetInsets(10, 20, 10, 10) 
            .Add(ignoreScroll, 1.0)
            .AddGroup(B_HORIZONTAL, 5)
                .Add(fIgnoreInput, 1.0)
                .Add(fAddIgnoreBtn, 0.0)
                .Add(fRemoveIgnoreBtn, 0.0)
            .End();

        // Unified layout notice string positioned as a clean master header element
        BStringView* wildcardNotice = new BStringView("wildcard_notice", 
            "💡 Filters support wildcards: use * for multiple characters and ? for a single character.");

        // Combine all layout blocks vertically from top to bottom
        BLayoutBuilder::Group<>(filtersTab, B_VERTICAL, 8)
            .SetInsets(10)
            .Add(wildcardNotice, 0.0) // Positioned directly above both configurations boxes
            .Add(colorBox, 0.0)
            .Add(filtersBox, 0.0)
            .AddGlue();

        // =========================================================================
        // --- TAB 5: AI TRANSLATOR INTERFACE TAB WITH LANGUAGE & MODEL SELECTION ---
        // =========================================================================
        BGroupView* translatorTab = new BGroupView(B_VERTICAL, 5);
        translatorTab->SetName("Translator");

        // 1. Live Translation Toggle Checkbox
        fEnableLiveTranslationCheck = new BCheckBox("enable_live_translation",
            "Enable Real-Time Live AI Inbound Translation", new BMessage('tltg'));
        // UPDATED: Now pulls right out of your active server structural references
        fEnableLiveTranslationCheck->SetValue(srv.enableInboundTranslation ? B_CONTROL_ON : B_CONTROL_OFF);
        fEnableLiveTranslationCheck->SetToolTip("Automatically translates incoming chat foreign languages to your chosen language.");

        // 2. Gemini API Key Input Field
        // UPDATED: Evaluates using the target server-isolated configuration string object properties
        fTranslationKeyInput = new BTextControl("trans_key", "Gemini API Token Key:", srv.geminiApiKey.c_str(), nullptr);
        fTranslationKeyInput->SetToolTip("Paste your active API string token generated inside Google AI Studio.");
        fTranslationKeyInput->SetModificationMessage(new BMessage('tlch'));

        // 3a. Model Selection Dropdown Menu
        BPopUpMenu* modelPopUp = new BPopUpMenu("model_popup");
        const char* models[] = {
            "gemini-3.5-flash-lite",
            "gemini-3.6-flash",
            "gemini-3.7-flash", 
            "gemini-3.7-pro"           
        };
        
        for (int i = 0; i < 4; i++) {
            BMessage* modelMsg = new BMessage('tmdl');
            modelMsg->AddString("model", models[i]);
            BMenuItem* modelItem = new BMenuItem(models[i], modelMsg);
            
            // UPDATED: Validates selection strings strictly against per-server definitions
            if (srv.geminiModel == models[i]) {
                modelItem->SetMarked(true);
            }
            modelPopUp->AddItem(modelItem);
        }
        fModelMenuField = new BMenuField("model_field", "Gemini Model:", modelPopUp);
        fModelMenuField->SetToolTip("gemini-3.5-flash-lite (Default): Ultra-low latency model tailored for instant translation with minimal processing lag\ngemini-3.6-flash: Reliable and highly efficient text processing engine from the previous generation.\ngemini-3.7-flash: Ultra-fast, highly intelligent workhorse optimized for real-time chat translation.\ngemini-3.7-pro: Deep reasoning and advanced accuracy; best for complex chat contexts at higher token usage.");
       


        // 3b. Expanded Target Language Picker Dropdown List
        BPopUpMenu* langPopUp = new BPopUpMenu("lang_popup");
        const char* languages[] = {
            "English", "Spanish", "French", "German", "Japanese", "Chinese", 
            "Italian", "Portuguese", "Russian", "Korean", "Arabic", "Hindi", 
            "Dutch", "Polish", "Swedish", "Finnish", "Turkish"   
        };
        
        for (int i = 0; i < 17; i++) {
            BMessage* langMsg = new BMessage('tlng');
            langMsg->AddString("language", languages[i]);
            BMenuItem* langItem = new BMenuItem(languages[i], langMsg);
            
            // UPDATED: Validates against server-isolated context attributes
            if (srv.targetLanguage == languages[i]) {
                langItem->SetMarked(true);
            }
            langPopUp->AddItem(langItem);
        }
        fLanguageMenuField = new BMenuField("lang_field", "Target Language:", langPopUp);

        // 3c. Outbound Translation Toggle Checkbox
        fEnableOutboundTranslationCheck = new BCheckBox("enable_outbound_translation",
            "Enable Real-Time Live AI Outbound Translation", new BMessage('tlog'));
        fEnableOutboundTranslationCheck->SetValue(srv.enableOutboundTranslation ? B_CONTROL_ON : B_CONTROL_OFF);
        fEnableOutboundTranslationCheck->SetToolTip("Translates what you type into the language below before it's sent. "
            "By default the translation is placed in the input box for you to review or edit before sending; "
            "enable auto-send below to skip that step.");

        // 3d. Outbound Target Language Picker Dropdown List (shares the same language list as inbound)
        BPopUpMenu* outboundLangPopUp = new BPopUpMenu("outbound_lang_popup");
        for (int i = 0; i < 17; i++) {
            BMessage* outLangMsg = new BMessage('tolg');
            outLangMsg->AddString("language", languages[i]);
            BMenuItem* outLangItem = new BMenuItem(languages[i], outLangMsg);

            if (srv.outboundTargetLanguage == languages[i]) {
                outLangItem->SetMarked(true);
            }
            outboundLangPopUp->AddItem(outLangItem);
        }
        fOutboundLanguageMenuField = new BMenuField("outbound_lang_field", "Outgoing Target Language:", outboundLangPopUp);

        // 3e. Auto-Send Translated Outgoing Messages Checkbox
        fAutoSendTranslatedCheck = new BCheckBox("auto_send_translated",
            "Automatically Send Translated Outgoing Messages (skip review)", new BMessage('tlas'));
        fAutoSendTranslatedCheck->SetValue(srv.autoSendTranslatedOutbound ? B_CONTROL_ON : B_CONTROL_OFF);
        fAutoSendTranslatedCheck->SetToolTip("When off (default), the translated text is placed in the input box "
            "for you to review or edit before sending. When on, the translation is sent immediately with no review step.");

        // 4. User Helper / Instructions Text Notice
        BStringView* studioLinkNotice = new BStringView("studio_notice", 
            "💡 You can generate an API key for free at: https://aistudio.google.com/api-keys");
        
        BFont noticeFont;
        studioLinkNotice->GetFont(&noticeFont);
        noticeFont.SetFace(B_ITALIC_FACE);
        studioLinkNotice->SetFont(&noticeFont, B_FONT_FACE);

        // 5. Assemble components into a structured BBox container grid
        BBox* transBox = new BBox(B_FANCY_BORDER);
        transBox->SetLabel("Google Gemini Translation Engine Configuration");
        
        BLayoutBuilder::Group<>(transBox, B_VERTICAL, 10)
            .SetInsets(12, 24, 12, 12)
            .Add(fEnableLiveTranslationCheck)
            .AddStrut(5.0f)
            .AddGrid(8.0f, 5.0f)
                .Add(fTranslationKeyInput->CreateLabelLayoutItem(), 0, 0)
                .Add(fTranslationKeyInput->CreateTextViewLayoutItem(), 1, 0, 3, 1)

                .Add(fModelMenuField->CreateLabelLayoutItem(), 0, 1)
                .Add(fModelMenuField->CreateMenuBarLayoutItem(), 1, 1)
                .Add(fLanguageMenuField->CreateLabelLayoutItem(), 2, 1)
                .Add(fLanguageMenuField->CreateMenuBarLayoutItem(), 3, 1)
                .SetColumnWeight(1, 1.0f)
                .SetColumnWeight(3, 1.0f)
            .End()
            .AddStrut(8.0f)
            .Add(fEnableOutboundTranslationCheck)
            .AddGrid(8.0f, 5.0f)
                .Add(fOutboundLanguageMenuField->CreateLabelLayoutItem(), 0, 0)
                .Add(fOutboundLanguageMenuField->CreateMenuBarLayoutItem(), 1, 0)
                .SetColumnWeight(1, 1.0f)
            .End()
            .Add(fAutoSendTranslatedCheck)
            .Add(studioLinkNotice);

        // 6. Package layout vertically inside the container frame tab view
        BLayoutBuilder::Group<>(translatorTab, B_VERTICAL, 8)
            .SetInsets(10)
            .Add(transBox, 0.0)
            .AddGlue();
 

        // --- TAB 6: DCC FILE TRANSFERS (global settings) ---
        BGroupView* dccTab = new BGroupView(B_VERTICAL, 5);
        dccTab->SetName("DCC");

        DccSettings dccNow = CurrentDccSettings();
        fDccDirInput = new BTextControl("dcc_dir", "Download folder:", dccNow.downloadDir.String(), nullptr);
        fDccBrowseBtn = new BButton("dcc_browse", "Browse\xE2\x80\xA6", new BMessage(MSG_DCC_BROWSE_DIR));
        BString portText;
        portText << (int32)dccNow.firstPort;
        fDccPortInput = new BTextControl("dcc_port", "First listen port:", portText.String(), nullptr);
        fDccPortInput->SetToolTip("Cricket listens on this port and the next 4 for incoming DCC connections.");
        fDccPortMapCheck = new BCheckBox("dcc_portmap",
            "Forward the DCC ports on my router automatically (UPnP / NAT-PMP)", nullptr);
        fDccPortMapCheck->SetValue(cfg.dccUsePortMapping ? B_CONTROL_ON : B_CONTROL_OFF);
        fDccPassiveCheck = new BCheckBox("dcc_passive",
            "Always offer files with passive DCC (the receiver listens and you connect to them)", nullptr);
        fDccPassiveCheck->SetValue(cfg.dccForcePassive ? B_CONTROL_ON : B_CONTROL_OFF);
        fDccExternalIPInput = new BTextControl("dcc_extip", "External IP override:", cfg.dccExternalIP.c_str(), nullptr);
        fDccExternalIPInput->SetToolTip("Leave empty to detect it automatically. Set it only if you forwarded the ports by hand.");
        BStringView* dccNote = new BStringView("dcc_note",
            "Incoming files always ask before downloading. If others can't reach you, Cricket switches to passive DCC.");

        BBox* dccBox = new BBox(B_FANCY_BORDER);
        dccBox->SetLabel("DCC File Transfers");
        BLayoutBuilder::Group<>(dccBox, B_VERTICAL, 6)
            .SetInsets(10, 20, 10, 10)
            .AddGrid(5.0f, 5.0f)
                .Add(fDccDirInput->CreateLabelLayoutItem(), 0, 0)
                .Add(fDccDirInput->CreateTextViewLayoutItem(), 1, 0)
                .Add(fDccBrowseBtn, 2, 0, 2, 1)
                .Add(fDccPortInput->CreateLabelLayoutItem(), 0, 1)
                .Add(fDccPortInput->CreateTextViewLayoutItem(), 1, 1)
                .Add(fDccExternalIPInput->CreateLabelLayoutItem(), 2, 1)
                .Add(fDccExternalIPInput->CreateTextViewLayoutItem(), 3, 1)
                .SetColumnWeight(1, 1.0f)
                .SetColumnWeight(3, 1.0f)
            .End()
            .Add(fDccPortMapCheck)
            .Add(fDccPassiveCheck)
            .Add(dccNote);

        BLayoutBuilder::Group<>(dccTab, B_VERTICAL, 8)
            .SetInsets(10)
            .Add(dccBox, 0.0)
            .AddGlue();

        // --- TAB: WALLPAPER ---
        BGroupView* wallpaperTab = new BGroupView(B_VERTICAL, 5);
        wallpaperTab->SetName("Wallpaper");
        BBox* wpSourceBox = new BBox(B_FANCY_BORDER);
        wpSourceBox->SetLabel("Pictures from");
        {
            BGridLayout* sourceLayout = new BGridLayout(12.0f, 2.0f);
            wpSourceBox->SetLayout(sourceLayout);
            sourceLayout->SetInsets(10, 18, 10, 8);
            const int32 perColumn = (int32)((fWpSourceChecks.size() + 1) / 2);
            for (size_t k = 0; k < fWpSourceChecks.size(); k++)
                sourceLayout->AddView(fWpSourceChecks[k], (int32)k / perColumn, (int32)k % perColumn);
        }
        BBox* wpFolderBox = new BBox(B_FANCY_BORDER);
        wpFolderBox->SetLabel("My folders");
        BLayoutBuilder::Group<>(wpFolderBox, B_VERTICAL, 5)
            .SetInsets(10, 18, 10, 8)
            .Add(fWpFolderScroll, 1.0)
            .AddGroup(B_HORIZONTAL, 5)
                .Add(fWpAddFolderBtn)
                .Add(fWpRemoveFolderBtn)
                .AddGlue()
            .End();
        // A screen less than 768 pixels high (a netbook's 1024 x 600) cannot hold the window as it is laid out
        // for a desktop: the boxes of the wallpaper tab go side by side, the global settings get a tab of their
        // own and the margins get smaller.
        const bool compact = BScreen(this).Frame().Height() + 1 < 768;
        if (compact) {
            BLayoutBuilder::Group<>(wallpaperTab, B_VERTICAL, 4)
                .SetInsets(8)
                .AddGroup(B_HORIZONTAL, 10)
                    .Add(fWpCaptureCheck)
                    .Add(fWpShowCheck)
                    .AddGlue()
                .End()
                .Add(fWpOnCheck)
                .AddGroup(B_HORIZONTAL, 6, 1.0)
                    .Add(wpSourceBox)
                    .Add(wpFolderBox, 1.0)
                .End()
                .AddGroup(B_HORIZONTAL, 10)
                    .Add(fWpIntervalMenu->CreateLabelLayoutItem())
                    .Add(fWpIntervalMenu->CreateMenuBarLayoutItem())
                    .Add(fWpRandomCheck)
                    .AddGlue()
                .End()
                .Add(fBgOpacitySlider)
                .AddGroup(B_HORIZONTAL, 5)
                    .AddGroup(B_VERTICAL, 5, 0.0)
                        .Add(fWpChangeBtn)
                        .Add(fWpClearBtn)
                    .End()
                    .Add(fWpStatusView, 1.0)
                .End();
        } else {
        BLayoutBuilder::Group<>(wallpaperTab, B_VERTICAL, 6)
            .SetInsets(10)
            .Add(fWpCaptureCheck)
            .Add(fWpShowCheck)
            .Add(fWpOnCheck)
            .Add(wpSourceBox)
            .Add(wpFolderBox, 1.0)
            .AddGroup(B_HORIZONTAL, 10)
                .Add(fWpIntervalMenu->CreateLabelLayoutItem())
                .Add(fWpIntervalMenu->CreateMenuBarLayoutItem())
                .Add(fWpRandomCheck)
                .AddGlue()
            .End()
            .Add(fBgOpacitySlider)
            .AddGroup(B_HORIZONTAL, 5)
                .Add(fWpChangeBtn)
                .Add(fWpClearBtn)
                .AddGlue()
            .End()
            .Add(fWpStatusView);
        }

        // --- Assemble ALL Tabs into the Master Tab Container ---
        tabView->AddTab(identityTab);
        tabView->AddTab(prefsTab);
        tabView->AddTab(wallpaperTab);
        tabView->AddTab(autojoinTab);
        tabView->AddTab(filtersTab); 
        tabView->AddTab(translatorTab);
        tabView->AddTab(dccTab);



		// 1. Create the BBox container and its internal grid layout
		BBox* messageBox = new BBox(B_PLAIN_BORDER, NULL);
		messageBox->SetLabel("Global Settings");
		
		BGridLayout* boxGrid = new BGridLayout(5.0f, 5.0f);
		messageBox->SetLayout(boxGrid);
		
		// Explicitly anchor column scaling metrics cleanly outside the continuous builder loop
		
		// Dynamically populate the layout sequentially without static numeric position coordinates
		BLayoutBuilder::Grid<>(boxGrid)
		    .SetInsets(12, 22, 12, 10)
		    .SetSpacing(10.0f, 4.0f)

		    .Add(fDebugEnableCheck, 0, 0, 2, 1)
		    .Add(fShowUpdateCheck, 2, 0, 2, 1)
		    .Add(fEnableSpellCheck, 0, 1, 2, 1)
		    .Add(fRoundedEdgesCheck, 2, 1, 2, 1)
		    .Add(fSearchEngineMenu, 0, 2, 2, 1)

		    .Add(fAwayInput->CreateLabelLayoutItem(), 0, 3)
		    .Add(fAwayInput->CreateTextViewLayoutItem(), 1, 3)
		    .Add(fQuitInput->CreateLabelLayoutItem(), 2, 3)
		    .Add(fQuitInput->CreateTextViewLayoutItem(), 3, 3)

		    .SetColumnWeight(1, 1.0f)
		    .SetColumnWeight(3, 1.0f)
		;
		
		if (compact) {
			// The global settings as the last tab (the others keep their indexes)
			BGroupView* globalTab = new BGroupView(B_VERTICAL, 5);
			globalTab->SetName("Global");
			messageBox->SetLabel((const char*)NULL);
			messageBox->SetBorder(B_NO_BORDER);
			boxGrid->SetInsets(0, 0, 0, 0);
			BLayoutBuilder::Group<>(globalTab, B_VERTICAL, 8)
				.SetInsets(10)
				.Add(messageBox, 0.0)
				.AddGlue();
			tabView->AddTab(globalTab);

			BLayoutBuilder::Group<>(this, B_VERTICAL, 6)
			    .SetInsets(8)
			    .Add(titleHeader, 0.0)
			    .Add(tabView, 1.0)
			    .AddGroup(B_HORIZONTAL, 5)
			        .AddGlue()
			        .Add(cancelBtn)
			        .Add(saveBtn)
			    .End();
		} else {
		// 2. Build the Master Window layout
		BLayoutBuilder::Group<>(this, B_VERTICAL, 10)
		    .SetInsets(12)
		    .Add(titleHeader, 0.0) 
		    .Add(tabView, 1.0)     
		    
		    // Add the fully-configured, auto-sizing BBox
		    .Add(messageBox, 0.0)
		    
		    // Keep action buttons grouped together at the bottom right
		    .AddGroup(B_HORIZONTAL, 5)
		        .AddGlue() 
		        .Add(cancelBtn)
		        .Add(saveBtn)
		    .End();
		}
		
		
		ResizeTo(560, 420);

            
        if (parent) {
            CenterIn(parent->Frame()); 
        } else {
            CenterOnScreen(); 
        }
        FitOnScreen();
    }


    // Keeps the whole window, title tab included, inside the screen; it shrinks to its minimum size first
    // when it is too big for the screen
    void FitOnScreen() {
        BRect screen = BScreen(this).Frame();
        BRect decorator = DecoratorFrame();
        float top = Frame().top - decorator.top;            // (the title tab above the window)
        float border = Frame().left - decorator.left;
        if (!decorator.IsValid() || top <= 0) {
            top = 24;
            border = 5;
        }
        // The tab view does not count its tabs in its minimum width: wide enough for all of them to be seen
        BTabView* tabs = dynamic_cast<BTabView*>(FindView("config_tabs"));
        if (tabs != nullptr && tabs->CountTabs() > 0)
            tabs->SetExplicitMinSize(BSize(tabs->TabFrame(tabs->CountTabs() - 1).right + 8, B_SIZE_UNSET));
        // (the size limits follow the layout only once the window is shown: ask the layout itself)
        BSize minSize = GetLayout()->MinSize();
        float width = std::max(Bounds().Width(), minSize.width);
        float height = std::max(Bounds().Height(), minSize.height);
        width = std::min(width, std::max(minSize.width, screen.Width() - 2 * border));
        height = std::min(height, std::max(minSize.height, screen.Height() - top - border));
        ResizeTo(width, height);
        BRect frame = Frame();
        float x = std::max(screen.left + border, std::min(frame.left, screen.right - border - frame.Width()));
        float y = std::max(screen.top + top, std::min(frame.top, screen.bottom - border - frame.Height()));
        MoveTo(x, y);
    }

    void MessageReceived(BMessage* message) override {
    	
     ServerConfig& srv = GetActiveConfig(); 
     
     switch (message->what) {
        	
      case MSG_TOGGLE_SHOW_UPDATES: {
            if (fShowUpdateCheck != nullptr) {
                cfg.showUpdateNotifications = (fShowUpdateCheck->Value() == B_CONTROL_ON);
                save_config(); // Flush parameter change straight to disk instantly
            }
            break;
        }
        
        
        // =========================================================================
        // --- TRANSLATOR CONFIGURATION LIVE UPDATE HANDLERS (STEP 3) ---
        // =========================================================================        
        case 'tlng': { // Language Selection Changed Event
            const char* chosenLang;
            if (message->FindString("language", &chosenLang) == B_OK) {
                srv.targetLanguage = chosenLang;
                save_config();
                if (cfg.debugEnable) {
                    printf("[GeminiDebug] [%s] Language Updated to: %s\n", srv.name.c_str(), srv.targetLanguage.c_str());
                }
            }
            break;
        }

        case 'tltg': { // Toggle inbound translation checkbox event
            if (fEnableLiveTranslationCheck != nullptr) {
                srv.enableInboundTranslation = (fEnableLiveTranslationCheck->Value() == B_CONTROL_ON);
                save_config();
                if (cfg.debugEnable) {
                    printf("[GeminiDebug] [%s] Inbound Translation Checkbox Toggled: %s\n",
                        srv.name.c_str(), srv.enableInboundTranslation ? "ON" : "OFF");
                }
            }
            break;
        }

        case 'tlog': { // Toggle outbound translation checkbox event
            if (fEnableOutboundTranslationCheck != nullptr) {
                srv.enableOutboundTranslation = (fEnableOutboundTranslationCheck->Value() == B_CONTROL_ON);
                save_config();
                if (cfg.debugEnable) {
                    printf("[GeminiDebug] [%s] Outbound Translation Checkbox Toggled: %s\n",
                        srv.name.c_str(), srv.enableOutboundTranslation ? "ON" : "OFF");
                }
            }
            break;
        }

        case 'tolg': { // Outbound Language Selection Changed Event
            const char* chosenOutLang;
            if (message->FindString("language", &chosenOutLang) == B_OK) {
                srv.outboundTargetLanguage = chosenOutLang;
                save_config();
                if (cfg.debugEnable) {
                    printf("[GeminiDebug] [%s] Outbound Language Updated to: %s\n", srv.name.c_str(), srv.outboundTargetLanguage.c_str());
                }
            }
            break;
        }

        case 'tlas': { // Toggle auto-send translated outbound checkbox event
            if (fAutoSendTranslatedCheck != nullptr) {
                srv.autoSendTranslatedOutbound = (fAutoSendTranslatedCheck->Value() == B_CONTROL_ON);
                save_config();
                if (cfg.debugEnable) {
                    printf("[GeminiDebug] [%s] Auto-Send Translated Outbound Toggled: %s\n",
                        srv.name.c_str(), srv.autoSendTranslatedOutbound ? "ON" : "OFF");
                }
            }
            break;
        }

        case 'tlch': { // Text field modification event
            if (fTranslationKeyInput != nullptr) {
                BString activeKey = fTranslationKeyInput->Text();
                activeKey.Trim();
                srv.geminiApiKey = activeKey.String(); 
                save_config(); 
            }
            break;
        }

        case 'tmdl': { // Model Selection Changed Event
            const char* SelectedModel;
            if (message->FindString("model", &SelectedModel) == B_OK) {
                srv.geminiModel = SelectedModel; 
                save_config();
                if (cfg.debugEnable) {
                    printf("[GeminiDebug] [%s] Engine Model Updated to: %s\n", srv.name.c_str(), srv.geminiModel.c_str());
                }
            }
            break;
        }



     	
       // =========================================================================
       // Notifications
       // =========================================================================        	
        case MSG_TOGGLE_NICK_ALERT: {
            if (fNickAlertCheckbox != nullptr) {
                bool isChecked = (fNickAlertCheckbox->Value() == B_CONTROL_ON);
                
                // RESOLVED: Query global vectors safely using your verified scope tokens
                if (fIsCustom) {
                    if (fServerIdx < cfg.customServers.size()) {
                        cfg.customServers[fServerIdx].nickAlert = isChecked;
                    }
                } else {
                    if (fServerIdx < cfg.servers.size()) {
                        cfg.servers[fServerIdx].nickAlert = isChecked;
                    }
                }
            }
            break;
        }

  	
        	
        case 'clpv': {
            if (fColorPicker != nullptr && fColorPreviewBox != nullptr) {
                // Extract the raw 32-bit color integer value from the widget
                int32 colorVal = fColorPicker->Value();
                
                // Manually unpack the 8-bit channels using standard bitwise operators
                rgb_color currentColor;
                currentColor.red   = (colorVal >> 24) & 0xFF;
                currentColor.green = (colorVal >> 16) & 0xFF;
                currentColor.blue  = (colorVal >> 8)  & 0xFF;
                currentColor.alpha = colorVal & 0xFF;
                
                // Assign the background color to the swatch preview box
                fColorPreviewBox->SetViewColor(currentColor);
                fColorPreviewBox->Invalidate();
            }
            break;
        }

      	
	     case 'sasl': {
	         fSASLUserInput->SetEnabled(fUseSASLCheck->Value() == B_CONTROL_ON);
	         break;
	     }
        case 'cfpa': { // CertFP Toggle Message
            fCertProfileInput->SetEnabled(fUseCertFPCheck->Value() == B_CONTROL_ON);
            fCertFileInput->SetEnabled(fUseCertFPCheck->Value() == B_CONTROL_ON);
            fKeyFileInput->SetEnabled(fUseCertFPCheck->Value() == B_CONTROL_ON);
            fGenerateCertsButton->SetEnabled(fUseCertFPCheck->Value() == B_CONTROL_ON);
            break;
        }

        case MSG_GENERATE_CERTFP_KEYPAIR: {
            // =========================================================================
            // 1. EXTRACT AND SANITIZE THE SERVER NETWORK NAME VIA GLOBAL VECTOR INDEX
            // =========================================================================
            BString serverNameToken = "";
            
            // Look up the name safely by checking your global profile arrays using known variables
            if (fIsCustom) {
                if (fServerIdx < cfg.customServers.size()) {
                    serverNameToken = cfg.customServers[fServerIdx].name.c_str();
                }
            } else {
                if (fServerIdx < cfg.servers.size()) {
                    serverNameToken = cfg.servers[fServerIdx].name.c_str();
                }
            }
            
            // Final safety fallback: use the window title frame if arrays skip it
            if (serverNameToken.Length() == 0 && this->Title() != nullptr) {
                serverNameToken = this->Title();
                serverNameToken.ReplaceAll("Configure", "");
                serverNameToken.ReplaceAll("Settings", "");
                serverNameToken.ReplaceAll("Server", "");
                serverNameToken.ReplaceAll("Properties", "");
                serverNameToken.ReplaceAll("-", "");
                serverNameToken.ReplaceAll(":", "");
            }
            
            serverNameToken.Trim();
            serverNameToken.ReplaceAll(" ", "_"); // Strip spaces out of file handles
            serverNameToken.ReplaceAll("/", "-"); // Strip filesystem path breaking markers
            
            if (serverNameToken.Length() == 0) {
                serverNameToken = "generic_irc_network";
            }
            serverNameToken.ToLower();

            // Fetch active nickname string to embed inside the certificate subject metadata
            BString activeNickToken = fNickInput->Text();
            activeNickToken.Trim();
            if (activeNickToken.Length() == 0 || activeNickToken == "HaikuIRCUser") {
                activeNickToken = "cricket_user";
            }

            // =========================================================================
            // 2. EXTRAPOLATE STANDARD TARGET FILE DIRECTORIES PROFILE STRUCTURES
            // =========================================================================
            BPath certDirectoryPath;
            if (find_directory(B_USER_SETTINGS_DIRECTORY, &certDirectoryPath) == B_OK) {
                certDirectoryPath.Append("cricket/certs");
                create_directory(certDirectoryPath.Path(), 0755); // Safeguard creation pass

                BString pemFilename = BString("cert_") << serverNameToken << ".pem"; 
                BString crtFilename = BString("cert_") << serverNameToken << ".crt";
                BString keyFilename = BString("cert_") << serverNameToken << ".key";

                BString fullPemPath = BString(certDirectoryPath.Path()) << "/" << pemFilename; 
                BString fullCrtPath = BString(certDirectoryPath.Path()) << "/" << crtFilename;
                BString fullKeyPath = BString(certDirectoryPath.Path()) << "/" << keyFilename;

                // 3. Assemble the unified native command parameter execution string block
                BString openSslCmdString;
                openSslCmdString.SetToFormat(
                    "openssl req -new -newkey rsa:2048 -days 3650 -nodes -x509 "
                    "-subj \"/CN=%s/O=CricketClient/OU=IRC_Network_%s/\" "
                    "-keyout \"%s\" -out \"%s\" > /dev/null 2>&1",
                    activeNickToken.String(), serverNameToken.String(), fullKeyPath.String(), fullCrtPath.String()
                );

                if (cfg.debugEnable) printf("[DEBUG_CERT] Executing network-isolated system cryptographic generation tool pass...\n");
                
                int systemResultCode = system(openSslCmdString.String());

                if (systemResultCode == 0) {
                    // Bundle the crt and key together into the .pem file for backwards compatibility
                    BString bundleCmdString;
                    bundleCmdString.SetToFormat("cat \"%s\" \"%s\" > \"%s\"", 
                        fullCrtPath.String(), fullKeyPath.String(), fullPemPath.String());
                    system(bundleCmdString.String());

                    // =========================================================================
                    //  AUTOMATED SHA-1 FINGERPRINT EXTRACTION ENGINE
                    // =========================================================================
                    BString fingerprintCmd;
                    fingerprintCmd.SetToFormat(
                        "openssl x509 -noout -fingerprint -sha1 -in \"%s\" | "
                        "sed 's/SHA1 Fingerprint=//g' | tr -d ':' | tr '[:upper:]' '[:lower:]' | tr -d '\\n' > \"%s/hash.tmp\"",
                        fullCrtPath.String(), certDirectoryPath.Path()
                    );
                    system(fingerprintCmd.String());

                    // Read the hash string output back out of the temporary file cache
                    BString cleanFingerprint = "";
                    BString tmpFilePath = BString(certDirectoryPath.Path()) << "/hash.tmp";
                    FILE* hashFile = fopen(tmpFilePath.String(), "r");
                    if (hashFile != nullptr) {
                        char readBuffer[64] = {0};
                        if (fgets(readBuffer, sizeof(readBuffer), hashFile) != nullptr) {
                            cleanFingerprint = readBuffer;
                            cleanFingerprint.Trim();
                        }
                        fclose(hashFile);
                        remove(tmpFilePath.String()); 
                    }
                    // =========================================================================
                    
                    // 2. Auto-populate the preference input fields immediately
                    fCertProfileInput->SetText(pemFilename.String());
                    fCertFileInput->SetText(crtFilename.String());
                    fKeyFileInput->SetText(keyFilename.String());
                    
                    // 3. Dispatch auto-registration package downstream
                    if (this->fTarget != nullptr && cleanFingerprint.Length() == 40) {
                        BMessage* regMessage = new BMessage(MSG_AUTO_REGISTER_FINGERPRINT);
                        regMessage->AddString("fingerprint", cleanFingerprint);
                        this->fTarget->PostMessage(regMessage);
                    }
                    
                    // Pre-calculate BString body completely to match constructor requirements
                    BString alertText;
                    alertText << "Success! Generated your secure 2048-bit CertFP keypair profile for [" << serverNameToken << "].\n\n"
                              << "Clean Fingerprint: " << cleanFingerprint << "\n\n"
                              << "🚀 Cricket has automatically dispatched the 'CERT ADD' registration command to NickServ!\n\n"
                              << "Please click 'Save' and restart Cricket IRC for your secure certificate passport to apply completely.";

                    BAlert* successNotification = new BAlert("CertFP Security Setup",
                        alertText.String(), "Excellent", nullptr, nullptr, B_WIDTH_AS_USUAL, B_INFO_ALERT);
                    successNotification->Go();
                } else {
                    if (cfg.debugEnable) printf("[DEBUG_CERT] CRITICAL FAIL: OpenSSL generation process returned error status code: %d\n", systemResultCode);
                    BAlert* errorNotification = new BAlert("CertFP Security Error",
                        "Failed to generate certificates. Please ensure the 'openssl' command-line packages "
                        "are installed natively via HaikuDepot on your device.",
                        "Understood", nullptr, nullptr, B_WIDTH_AS_USUAL, B_STOP_ALERT);
                    errorNotification->Go();
                }
            }
            break;
        }





         case 'tsch': {
            int32 minutes = 30;
            if (message->FindInt32("minutes", &minutes) == B_OK) {
                if (fIsCustom) {
                    if (fServerIdx < cfg.customServers.size()) cfg.customServers[fServerIdx].timestampInterval = minutes;
                } else {
                    if (fServerIdx < cfg.servers.size()) cfg.servers[fServerIdx].timestampInterval = minutes;
                }
                save_config();
            }
            break;
        }
 
        // =========================================================================
        // PROPERTIES DIALOG ACTION: SELECTION CHANGED IN COLOR ROSTER
        // =========================================================================
        case 0xCC005544: {
            int32 selection = fColorListView->CurrentSelection();
            if (selection >= 0) {
                BStringItem* item = static_cast<BStringItem*>(fColorListView->ItemAt(selection));
                if (item != nullptr && item->Text() != nullptr) {
                    
                    // 1. Pre-populate the text input box with the selected nickname handle
                    fColorNickInput->SetText(item->Text());

                    // 2. Safeguard bounds check against our local parallel configuration vectors
                    if (selection >= 0 && selection < (int32)fLocalColorValues.size()) {
                        rgb_color savedColor = fLocalColorValues[selection];
                        
                        // 3. Force the native BColorControl sliders to update their visual states instantly
                        fColorPicker->SetValue(savedColor);

                        // =========================================================================
                        // INTEGRATED PREVIEW SWATCH REPAINT ENGINE
                        // =========================================================================
                        if (fColorPreviewBox != nullptr) {
                            // Extract the raw 32-bit color integer value from the newly updated widget
                            int32 colorVal = fColorPicker->Value();
                            
                            // Manually unpack the 8-bit channels using standard bitwise operators
                            rgb_color currentColor;
                            currentColor.red   = (colorVal >> 24) & 0xFF;
                            currentColor.green = (colorVal >> 16) & 0xFF;
                            currentColor.blue  = (colorVal >> 8)  & 0xFF;
                            currentColor.alpha = colorVal & 0xFF;
                            
                            // Assign the background color to the swatch preview box and refresh it
                            fColorPreviewBox->SetViewColor(currentColor);
                            fColorPreviewBox->Invalidate();
                        }
                        // =========================================================================
                    }
                }
            }
            break;
        }


 
  
        // =========================================================================
        // HANDLER FOR WINDOW SYNCHRONIZATION: PRE-FILL COLOR TARGET NICKNAME ('fllc')
        // =========================================================================
        case 'fllc': {
            BString targetNick;
            if (message->FindString("nick", &targetNick) == B_OK) {
                // 1. Force the Tab View layout to select TAB 3 (Index 3 is Filters)
                // (Assumes tabView pointer is tracked or findable via FindView)
                BTabView* tabs = dynamic_cast<BTabView*>(FindView("config_tabs"));
                for (int32 i = 0; tabs != nullptr && i < tabs->CountTabs(); i++) {
                    BView* tabContent = tabs->ViewForTab(i);
                    if (tabContent != nullptr && strcmp(tabContent->Name(), "Filters") == 0) {
                        tabs->Select(i);
                        break;
                    }
                }

                // 2. Pre-fill text and snap cursor focus to the user coloring controls
                if (fColorNickInput != nullptr) {
                    fColorNickInput->SetText(targetNick.String());
                    fColorNickInput->MakeFocus(true);
                }
            }
            break;
        }

  
  
        	
          // --- ADD / UPDATE CUSTOM NICKNAME COLOR ('clad') ---
        case 'clad': {
            BString targetNick = fColorNickInput->Text();
            targetNick.Trim();
            if (targetNick.Length() > 0) {
                rgb_color chosenColor = fColorPicker->ValueAsColor();
                
                // 1. Scan local vector array using a true BString conversion
                int32 existingIndex = -1;
                for (size_t i = 0; i < fLocalColorNicknames.size(); ++i) {
                    BString existingNick(fLocalColorNicknames[i].c_str());
                    if (targetNick.ICompare(existingNick) == 0) {
                        existingIndex = static_cast<int32>(i);
                        break;
                    }
                }

                if (existingIndex != -1) {
                    // --- PATH A: OVERWRITE EXISTING RULE COLOR ---
                    fLocalColorValues[existingIndex] = chosenColor;
                    fColorListView->InvalidateItem(existingIndex);
                } else {
                    // --- PATH B: APPEND A BRAND NEW NICKNAME RULE ---
                    // Force clean conversion to standard std::string object explicitly
                    fLocalColorNicknames.push_back(std::string(targetNick.String()));
                    fLocalColorValues.push_back(chosenColor);
                    
                    // Explicitly pass targetNick directly into the constructor
                    fColorListView->AddItem(new BStringItem(targetNick));
                }


                fColorNickInput->SetText(""); // Clear box input field

                // 2. Sync modifications directly down to the running server row item
                if (fItem != nullptr) {
                    fItem->fRuntimeColorNicks = fLocalColorNicknames;
                    fItem->fRuntimeColorValues = fLocalColorValues;
                }

                // 3. Sync changes directly into the global app config engine vectors
                if (fIsCustom) {
                    if (fServerIdx < cfg.customServers.size()) {
                        cfg.customServers[fServerIdx].nickColors = fLocalColorNicknames;
                        cfg.customServers[fServerIdx].nickColorValues = fLocalColorValues;
                    }
                } else {
                    if (fServerIdx < cfg.servers.size()) {
                        cfg.servers[fServerIdx].nickColors = fLocalColorNicknames;
                        cfg.servers[fServerIdx].nickColorValues = fLocalColorValues;
                    }
                }

                // 4. Export the data immediately out to text file on the hard disk
                save_config();
            }
            break;
        }


        // --- REMOVE CUSTOM NICKNAME COLOR ('clrm') ---
        case 'clrm': {
            int32 selection = fColorListView->CurrentSelection();
            if (selection >= 0) {
                fLocalColorNicknames.erase(fLocalColorNicknames.begin() + selection);
                fLocalColorValues.erase(fLocalColorValues.begin() + selection);
                BStringItem* item = static_cast<BStringItem*>(fColorListView->RemoveItem(selection));
                delete item;

                // 1. Sync right to the runtime node
                if (fItem != nullptr) {
                    fItem->fRuntimeColorNicks = fLocalColorNicknames;
                    fItem->fRuntimeColorValues = fLocalColorValues;
                }

                // 2.  Remove directly from the global config arrays via index bounds
                if (fIsCustom) {
                    if (fServerIdx < cfg.customServers.size()) {
                        cfg.customServers[fServerIdx].nickColors = fLocalColorNicknames;
                        cfg.customServers[fServerIdx].nickColorValues = fLocalColorValues;
                    }
                } else {
                    if (fServerIdx < cfg.servers.size()) {
                        cfg.servers[fServerIdx].nickColors = fLocalColorNicknames;
                        cfg.servers[fServerIdx].nickColorValues = fLocalColorValues;
                    }
                }

                // 3. Save clean layout tables out to disk
                save_config();
            }
            break;
        }


        // =========================================================================
        // PROPERTIES DIALOG ACTION: ADD TYPED NICK TO LIST BOX ('igad')
        // =========================================================================
        case 'igad': {
            BString newNick = fIgnoreInput->Text();
            newNick.Trim();
            if (newNick.Length() > 0) {
                // 1. Prevent adding duplicate entries case-insensitively
                bool duplicate = false;
                for (auto& n : fLocalIgnoreList) {
                    if (newNick.ICompare(n.c_str()) == 0) {
                        duplicate = true;
                        break;
                    }
                }
                
                if (!duplicate) {
                    // 2. Add to local workspace tracking array
                    fLocalIgnoreList.push_back(newNick.String());
                    fIgnoreListView->AddItem(new BStringItem(newNick.String()));
                    fIgnoreInput->SetText(""); // Clear box input field execution frame row

                    // 3. Force synchronization back to runtime ServerTreeItem instantly
                    if (fItem != nullptr) {
                        fItem->fRuntimeIgnoreList = fLocalIgnoreList;
                    }

                    // 4. Update back-end persistent config data structures
                    ServerConfig& srv = GetActiveConfig();
                    srv.ignoredNicks = fLocalIgnoreList;
                    
                    // 5. Instantly save the updated settings file out to the hard disk
                    save_config();
                }
            }
            break;
        }

        // =========================================================================
        // PROPERTIES DIALOG ACTION: REMOVE NICK FROM LIST BOX ('igrm')
        // =========================================================================
        case 'igrm': {
            int32 selection = fIgnoreListView->CurrentSelection();
            if (selection >= 0) {
                BStringItem* item = static_cast<BStringItem*>(fIgnoreListView->ItemAt(selection));
                if (item != nullptr && item->Text() != nullptr) {
                    
                    // 1. Isolate the target nickname string from the selected row
                    std::string targetNick(item->Text());
                    
                    // 2. Erase the name from the local layout tracking vector array
                    fLocalIgnoreList.erase(
                        std::remove(fLocalIgnoreList.begin(), fLocalIgnoreList.end(), targetNick),
                        fLocalIgnoreList.end()
                    );
                    
                    // 3. Remove the graphic element row from the BListView and delete its memory allocation
                    fIgnoreListView->RemoveItem(selection);
                    delete item;

                    // 4. Force synchronization back to runtime ServerTreeItem instantly
                    if (fItem != nullptr) {
                        fItem->fRuntimeIgnoreList = fLocalIgnoreList;
                    }

                    // 5. Update back-end persistent config data structures
                    ServerConfig& srv = GetActiveConfig();
                    srv.ignoredNicks = fLocalIgnoreList;
                    
                    // 6. Instantly save the settings file map out to the hard disk
                    save_config();
                }
            }
            break;
        }

            
            case 'ajad': {
                BString inputChan = fAutojoinInput->Text();
                inputChan.Trim();
                
                // SAFETY GUARD: Ignore the operation if the field is blank or unchanged from the placeholder hint
                if (inputChan.Length() > 0 && inputChan != "#EnterChannelName") {
                    
                    // Automatically append typical IRC channel prefix notation if missing
                    if (!inputChan.StartsWith("#") && !inputChan.StartsWith("&")) {
                        inputChan.Prepend("#");
                    }
                    
                    // Prevent pushing exact structural duplicate channel entries onto list
                    bool isDuplicate = false;
                    for (int32 i = 0; i < fAutojoinListView->CountItems(); i++) {
                        BStringItem* it = static_cast<BStringItem*>(fAutojoinListView->ItemAt(i));
                        if (it && inputChan.ICompare(it->Text()) == 0) {
                            isDuplicate = true;
                            break;
                        }
                    }
                    
                    if (!isDuplicate) {
                        fAutojoinListView->AddItem(new BStringItem(inputChan.String()));
                        fLocalAutojoinList.push_back(inputChan.String());
                        fAutojoinInput->SetText(""); // Reset text field completely empty
                    }
                }
                break;
            }


            // --- REMOVE SELECTED CHANNEL FROM VECTOR LOOP ---
            case 'ajrm': {
                int32 selectedIdx = fAutojoinListView->CurrentSelection();
                if (selectedIdx >= 0) {
                    BStringItem* item = static_cast<BStringItem*>(fAutojoinListView->RemoveItem(selectedIdx));
                    if (item != nullptr) {
                        BString targetText = item->Text();
                        delete item; // Safe deletion avoids storage heap memory leakage
                        
                        // Erase match out of our local copy tracking vector
                        for (auto it = fLocalAutojoinList.begin(); it != fLocalAutojoinList.end(); ++it) {
                            if (targetText.ICompare(it->c_str()) == 0) {
                                fLocalAutojoinList.erase(it);
                                break;
                            }
                        }
                    }
                }
                break;
            }


			// --- Autojoin Commands ---
            case 'acad': {
                BString inputCmd = fCmdInput->Text();
                inputCmd.Trim();
                
                // SAFETY GUARD: Ignore the operation if the field is completely blank
                if (inputCmd.Length() > 0) {
                    
                    // Prevent pushing exact structural duplicate command entries onto list
                    bool isDuplicate = false;
                    for (int32 i = 0; i < fCmdListView->CountItems(); i++) {
                        BStringItem* it = static_cast<BStringItem*>(fCmdListView->ItemAt(i));
                        if (it && inputCmd.ICompare(it->Text()) == 0) {
                            isDuplicate = true;
                            break;
                        }
                    }
                    
                    if (!isDuplicate) {
                        fCmdListView->AddItem(new BStringItem(inputCmd.String()));
                        fLocalCmdList.push_back(inputCmd.String());
                        fCmdInput->SetText(""); // Reset text field completely empty
                    }
                }
                break;
            }
            
            case 'acrm': {
                int32 selectedIdx = fCmdListView->CurrentSelection();
                if (selectedIdx >= 0) {
                    // Remove item out of the Haiku UI layout list view container memory frame
                    BStringItem* item = static_cast<BStringItem*>(fCmdListView->RemoveItem(selectedIdx));
                    if (item != nullptr) {
                        // Locate and purge the structural string entry element out of your local backing vector storage array
                        std::string targetText = item->Text();
                        auto it = std::find(fLocalCmdList.begin(), fLocalCmdList.end(), targetText);
                        if (it != fLocalCmdList.end()) {
                            fLocalCmdList.erase(it);
                        }
                        delete item; // Prevent a memory leak
                    }
                }
                break;
            }

            case 'sech': {
                const char* targetUrl;
                if (message->FindString("engine_url", &targetUrl) == B_OK) {
                    fLocalSearchEngineChoice = targetUrl; // Simple direct assignment!
                }
                break;
            }


        	
            case MSG_DCC_BROWSE_DIR: {
                if (fDccDirPanel == nullptr) {
                    BMessage chosen(MSG_DCC_DIR_CHOSEN);
                    fDccDirPanel = new BFilePanel(B_OPEN_PANEL, new BMessenger(this), nullptr,
                        B_DIRECTORY_NODE, false, &chosen);
                    fDccDirPanel->SetButtonLabel(B_DEFAULT_BUTTON, "Select");
                }
                fDccDirPanel->Show();
                break;
            }

            case MSG_DCC_DIR_CHOSEN: {
                entry_ref ref;
                if (message->FindRef("refs", &ref) == B_OK) {
                    BEntry entry(&ref, true);
                    BPath path;
                    if (entry.GetPath(&path) == B_OK)
                        fDccDirInput->SetText(path.Path());
                }
                break;
            }

            case 'wpsc':
                UpdateWallpaperSources(true);
                break;

            case 'wpiv': {
                int32 index;
                if (message->FindInt32("index", &index) == B_OK)
                    fWpIntervalIndex = index;
                break;
            }

            case 'wpfa': {
                if (fWpFolderPanel == nullptr) {
                    BMessage chosen('wpfd');
                    fWpFolderPanel = new BFilePanel(B_OPEN_PANEL, new BMessenger(this), nullptr,
                        B_DIRECTORY_NODE, false, &chosen);
                    fWpFolderPanel->SetButtonLabel(B_DEFAULT_BUTTON, "Add");
                }
                fWpFolderPanel->Show();
                break;
            }

            case 'wpfd': {
                entry_ref ref;
                if (message->FindRef("refs", &ref) == B_OK) {
                    BEntry entry(&ref, true);
                    BPath path;
                    if (entry.GetPath(&path) == B_OK) {
                        bool have = false;
                        for (int32 k = 0; k < fWpFolderList->CountItems(); k++) {
                            BStringItem* item = dynamic_cast<BStringItem*>(fWpFolderList->ItemAt(k));
                            if (item != nullptr && strcmp(item->Text(), path.Path()) == 0) have = true;
                        }
                        if (!have) fWpFolderList->AddItem(new BStringItem(path.Path()));
                    }
                }
                break;
            }

            case 'wpfr': {
                int32 selected = fWpFolderList->CurrentSelection();
                if (selected >= 0)
                    delete fWpFolderList->RemoveItem(selected);
                break;
            }

            case 'wpnn':
                fWpCurrentPicture.clear();
                UpdateWallpaperStatus();
                PreviewWallpaper(false);
                break;

            case 'wpcp':
                UpdateWallpaperCapture();
                PreviewWallpaper(false);
                break;

            case 'bgsl':
            case 'wpsh':
                PreviewWallpaper(false);
                break;

            case 'wpnw': {
                if (fWpBusy) break;
                CricketWallpaper::Settings w;
                w.sources = WallpaperSourceKeys();
                for (int32 k = 0; k < fWpFolderList->CountItems(); k++) {
                    BStringItem* item = dynamic_cast<BStringItem*>(fWpFolderList->ItemAt(k));
                    if (item != nullptr) w.folders.push_back(item->Text());
                }
                w.random = (fWpRandomCheck->Value() == B_CONTROL_ON);
                w.index = fWpIndex;
                if (w.sources.size() == 1 && w.sources[0] == "folders" && w.folders.empty()) {
                    fWpStatusView->SetText("Add a folder with pictures first.");
                    break;
                }
                fWpBusy = true;
                fWpChangeBtn->SetEnabled(false);
                fWpStatusView->SetText("Getting a picture" B_UTF8_ELLIPSIS);
                BMessenger me(this);
                const std::string current = fWpCurrentPicture;
                std::thread([me, w, current]() {
                    CricketWallpaper::Result r = CricketWallpaper::PickOne(w, current);
                    BMessage done('wpcd');
                    done.AddBool("ok", r.ok);
                    done.AddString("path", r.path.c_str());
                    done.AddString("error", r.error.c_str());
                    done.AddInt32("next", r.nextIndex);
                    BMessenger target(me);
                    target.SendMessage(&done);
                }).detach();
                break;
            }

            case 'wpcd': {
                fWpBusy = false;
                fWpChangeBtn->SetEnabled(true);
                bool ok = false;
                message->FindBool("ok", &ok);
                if (!ok) {
                    const char* error = nullptr;
                    message->FindString("error", &error);
                    fWpStatusView->SetText(error != nullptr && error[0] != '\0' ? error : "No picture could be had");
                    break;
                }
                const char* path = nullptr;
                int32 next = 0;
                message->FindString("path", &path);
                message->FindInt32("next", &next);
                if (path != nullptr) fWpCurrentPicture = path;
                fWpIndex = next;
                UpdateWallpaperStatus();
                PreviewWallpaper(false);        // (the new picture is shown in the window at once, not when this one is closed)
                break;
            }

            case 'cfcn': {
                // Clear and free item pointers from the local list box view to prevent memory leaking
                while (fAutojoinListView->CountItems() > 0) {
                    delete fAutojoinListView->RemoveItem((int32)0);
                }

                // --- NEW: CLEANUP PASS FOR COMMANDS LIST VIEW ITEMS ON CANCEL ---
                while (fCmdListView->CountItems() > 0) {
                    delete fCmdListView->RemoveItem((int32)0);
                }
                
                delete fWpFolderPanel;
                Quit();
                break;
            }

                
	        // =========================================================================
	        // PROPERTIES DIALOG ACTION: MASTER SAVE ENGINE (STEP 4)
	        // =========================================================================
	        case 'cfsv': {
	            ServerConfig& srv = GetActiveConfig();
	
	            // 1. Flush Core Identity & Security Credentials Fields
	            srv.nick = fNickInput->Text();
	            srv.altNick  = fAltNickInput->Text();
	            srv.altNick2 = fAltNick2Input->Text();
	            srv.pass 	 = fPassInput->Text();             
	            
	            srv.useSASL = (fUseSASLCheck->Value() == B_CONTROL_ON);
	            srv.saslUser = fSASLUserInput->Text();
	            
	            srv.useCertFP = (fUseCertFPCheck->Value() == B_CONTROL_ON);
	            srv.certProfileName = fCertProfileInput->Text();
	            srv.certFileName = fCertFileInput->Text();
	            srv.keyFileName  = fKeyFileInput->Text();
	            
	            // 2. Flush Appearance, Wallpaper, and Dimming Level Data
	            srv.backgroundImagePath = fWpCurrentPicture;
	            srv.backgroundOpacity = fBgOpacitySlider->Value(); 
	            srv.wallpaperShow = (fWpShowCheck->Value() == B_CONTROL_ON);
	            srv.wallpaperCapture = (fWpCaptureCheck->Value() == B_CONTROL_ON);
	            srv.wallpaperOn = (fWpOnCheck->Value() == B_CONTROL_ON);
	            srv.wallpaperSources = WallpaperSourceKeys();
	            srv.wallpaperFolders.clear();
	            for (int32 k = 0; k < fWpFolderList->CountItems(); k++) {
	                BStringItem* item = dynamic_cast<BStringItem*>(fWpFolderList->ItemAt(k));
	                if (item != nullptr) srv.wallpaperFolders.push_back(item->Text());
	            }
	            srv.wallpaperInterval = fWpIntervalIndex;
	            srv.wallpaperRandom = (fWpRandomCheck->Value() == B_CONTROL_ON);
	            srv.wallpaperIndex = fWpIndex;
	
	            // 3. Synchronize Global Profile Configurations
	            cfg.debugEnable = (fDebugEnableCheck->Value() == B_CONTROL_ON);
	            cfg.enableSpellCheck = (fEnableSpellCheck->Value() == B_CONTROL_ON);
	            cfg.searchEngine = fLocalSearchEngineChoice.String();                
	            cfg.awayMessage = fAwayInput->Text();
	            cfg.quitMessage = fQuitInput->Text();
	            cfg.roundedEdges = (fRoundedEdgesCheck->Value() == B_CONTROL_ON);

	            // DCC settings (global), applied immediately
	            {
	                BString dccDir(fDccDirInput->Text());
	                dccDir.Trim();
	                cfg.dccDownloadDir = dccDir.String();
	                int32 dccPort = atoi(fDccPortInput->Text());
	                cfg.dccFirstPort = (dccPort >= 1024 && dccPort <= 65530) ? dccPort : 59200;
	                cfg.dccUsePortMapping = (fDccPortMapCheck->Value() == B_CONTROL_ON);
	                cfg.dccForcePassive = (fDccPassiveCheck->Value() == B_CONTROL_ON);
	                BString dccIP(fDccExternalIPInput->Text());
	                dccIP.Trim();
	                cfg.dccExternalIP = dccIP.String();
	                if (gDccManager != nullptr)
	                    gDccManager->ApplySettings(CurrentDccSettings());
	            }
	            
	            // =========================================================================
	            // --- INTEGRATED TRANSLATOR TAB RUNTIME SAVE PERSISTENCE (STEP 4) ---
	            // =========================================================================
	            if (fTranslationKeyInput != nullptr) {
	                srv.geminiApiKey = fTranslationKeyInput->Text();
	            }
	
	            if (fLanguageMenuField != nullptr && fLanguageMenuField->Menu() != nullptr) {
	                BMenuItem* markedLang = fLanguageMenuField->Menu()->FindMarked();
	                if (markedLang != nullptr) {
	                    srv.targetLanguage = markedLang->Label();
	                }
	            }

	            if (fOutboundLanguageMenuField != nullptr && fOutboundLanguageMenuField->Menu() != nullptr) {
	                BMenuItem* markedOutLang = fOutboundLanguageMenuField->Menu()->FindMarked();
	                if (markedOutLang != nullptr) {
	                    srv.outboundTargetLanguage = markedOutLang->Label();
	                }
	            }

	            // =========================================================================


	
	            // 4. Parse Selected Fonts Sizes from PopUp Menus
	            BMenuItem* fontItem = fServerListFontMenu->Menu()->FindMarked();
	            if (fontItem && fontItem->Message()) srv.serverListFontSize = fontItem->Message()->FindInt32("size");
	
	            fontItem = fChatLogFontMenu->Menu()->FindMarked();
	            if (fontItem && fontItem->Message()) srv.chatLogFontSize = fontItem->Message()->FindInt32("size");
	
	            fontItem = fUserListFontMenu->Menu()->FindMarked();
	            if (fontItem && fontItem->Message()) srv.userListFontSize = fontItem->Message()->FindInt32("size");
	
	            // 5. Save Connection and Interface Toggle Flags
	            srv.autoConnect = (fAutoConnectCheck->Value() == B_CONTROL_ON);
	            srv.autoReconnect = (fAutoReconnectCheck->Value() == B_CONTROL_ON);
	            srv.hideStatusMessages = (fHideStatusCheck->Value() == B_CONTROL_ON);         
	            srv.enableEmoticons = (fEnableEmoticonsCheck->Value() == B_CONTROL_ON);
	            srv.useCustomDrawFunction = (fUseCustomDrawCheck->Value() == B_CONTROL_ON);
	            srv.enableColorCodes = (fEnableColorCodesCheck->Value() == B_CONTROL_ON);
	            srv.logChatsToFile = (fLogChatsToFileCheck->Value() == B_CONTROL_ON);
	            
	            // 6. Deep Copy Workspaces Vectors and Protect against Connection Script Stalls
	            if (fLocalAutojoinList.empty()) {
	                srv.autojoin = {""};
	            } else {
	                srv.autojoin = fLocalAutojoinList;
	            }
	
	            if (fLocalCmdList.empty()) {
	                srv.autocmdlist = {""};
	            } else {
	                srv.autocmdlist = fLocalCmdList;
	            }
	
	            srv.ignoredNicks = fLocalIgnoreList;
	            srv.nickColors = fLocalColorNicknames;
	            srv.nickColorValues = fLocalColorValues;
	
	            // 7. Sync Modifications Directly to Running Node Objects Instantly
	            if (fItem != nullptr) {
	                fItem->fEnableColorCodes = srv.enableColorCodes;
	                fItem->fRuntimeColorNicks = fLocalColorNicknames;
	                fItem->fRuntimeColorValues = fLocalColorValues;
	                fItem->fRuntimeIgnoreList = fLocalIgnoreList;
	            }
	
	            // 8. Commit Final Config Configuration Parameters to Local Hard Disk
	            save_config();
	
	            // 9. UI Layout List Memory Cleanup Passes to Prevent Memory Leaks
	            while (fAutojoinListView->CountItems() > 0) {
	                delete fAutojoinListView->RemoveItem((int32)0);
	            }
	            while (fCmdListView->CountItems() > 0) {
	                delete fCmdListView->RemoveItem((int32)0);
	            }
	
	            // Dispatch update notification package downstream to parent view looper
	            BMessage updateNotify('mscf'); 
	            if (fParentWindow) fParentWindow->PostMessage(&updateNotify);
	            
	            delete fWpFolderPanel;
	            Quit();
	            break;
	        }

            
            default:
                BWindow::MessageReceived(message);
                break;
        }
    }


private:


	// Window & Target State
	BWindow*					fTarget;
	BWindow*					fParentWindow;
	ServerTreeItem*				fItem;
	size_t						fServerIdx;
	bool						fIsCustom;

	// Identity & Authentication
	BTextControl*				fNickInput;
	BTextControl*				fAltNickInput;
	BTextControl*				fAltNick2Input;
	BTextControl*				fPassInput;

	// TLS / Certificates
	BButton*					fGenerateCertsButton;
	BTextControl*				fCertFileInput;
	BTextControl*				fKeyFileInput;
	BCheckBox*					fUseCertFPCheck;
	BTextControl*				fCertProfileInput;

	// SASL Authentication
	BCheckBox*					fUseSASLCheck;
	BTextControl*				fSASLUserInput;

	// Messages & Status
	BTextControl*				fQuitInput;
	BTextControl*				fDccDirInput = nullptr;
	BButton*					fDccBrowseBtn = nullptr;
	BTextControl*				fDccPortInput = nullptr;
	BTextControl*				fDccExternalIPInput = nullptr;
	BCheckBox*					fDccPortMapCheck = nullptr;
	BCheckBox*					fDccPassiveCheck = nullptr;
	BFilePanel*					fDccDirPanel = nullptr;
	BTextControl*				fAwayInput;

	// Connection Behavior
	BCheckBox*					fAutoConnectCheck;
	BCheckBox*					fAutoReconnectCheck;
	BCheckBox*					fDebugEnableCheck;
	BCheckBox*					fHideStatusCheck;
	BCheckBox*					fLogChatsToFileCheck;

	// Fonts & UI Elements
	BMenuField*					fTimestampMenu;
	BMenuField*         		fSearchEngineMenu; 
	BString						fLocalSearchEngineChoice;
	BMenuField*					fServerListFontMenu;
	BMenuField*					fChatLogFontMenu;
	BMenuField*					fUserListFontMenu;

	// Appearance & Custom Draw
	BSlider*					fBgOpacitySlider;
	// Wallpaper tab
	BCheckBox*					fWpShowCheck = nullptr;
	BCheckBox*					fWpOnCheck = nullptr;
	BCheckBox*					fWpCaptureCheck = nullptr;
	std::vector<std::string>	fWpSourceKeys;
	std::vector<BCheckBox*>		fWpSourceChecks;
	BListView*					fWpFolderList = nullptr;
	BScrollView*				fWpFolderScroll = nullptr;
	BButton*					fWpAddFolderBtn = nullptr;
	BButton*					fWpRemoveFolderBtn = nullptr;
	BMenuField*					fWpIntervalMenu = nullptr;
	BCheckBox*					fWpRandomCheck = nullptr;
	BButton*					fWpChangeBtn = nullptr;
	BButton*					fWpClearBtn = nullptr;
	BTextView*					fWpStatusView = nullptr;
	BFilePanel*					fWpFolderPanel = nullptr;
	// Shows the picture and the dimming chosen in this window on the server that is on screen, before they are saved (revert:
	// the saved ones, which is what is wanted when the window closes).
	void PreviewWallpaper(bool revert) {
		if (fParentWindow == nullptr) return;
		if (fIsCustom ? fServerIdx >= cfg.customServers.size() : fServerIdx >= cfg.servers.size()) return;
		ServerConfig& srv = GetActiveConfig();
		BMessage preview('wpvw');
		preview.AddString("server", srv.name.c_str());
		const bool capture = fWpCaptureCheck != nullptr && fWpCaptureCheck->Value() == B_CONTROL_ON;
		const char* shownPicture = revert ? PictureToShow(srv)
			: capture ? kDesktopPicture
			: ((fWpShowCheck == nullptr || fWpShowCheck->Value() == B_CONTROL_ON) ? fWpCurrentPicture.c_str() : "");
		preview.AddString("path", shownPicture != nullptr ? shownPicture : "");
		preview.AddInt32("dim", revert ? srv.backgroundOpacity : (fBgOpacitySlider != nullptr ? fBgOpacitySlider->Value() : srv.backgroundOpacity));
		fParentWindow->PostMessage(&preview);
	}

	std::string					fWpCurrentPicture;
	int32						fWpIndex = 0;
	int32						fWpIntervalIndex = 2;
	bool						fWpBusy = false;

	// The sources that are ticked (at least one stays on)
	std::vector<std::string> WallpaperSourceKeys() const {
		std::vector<std::string> keys;
		for (size_t k = 0; k < fWpSourceChecks.size(); k++)
			if (fWpSourceChecks[k]->Value() == B_CONTROL_ON) keys.push_back(fWpSourceKeys[k]);
		if (keys.empty()) keys.push_back("folders");
		return keys;
	}

	// Keeps one source on and enables the folder controls only when "my folders" is one of them
	void UpdateWallpaperSources(bool fromClick) {
		bool any = false;
		for (size_t k = 0; k < fWpSourceChecks.size(); k++)
			if (fWpSourceChecks[k]->Value() == B_CONTROL_ON) any = true;
		if (!any && !fWpSourceChecks.empty()) fWpSourceChecks[0]->SetValue(B_CONTROL_ON);
		(void)fromClick;
		const std::vector<std::string> keys = WallpaperSourceKeys();
		const bool folders = std::find(keys.begin(), keys.end(), "folders") != keys.end();
		fWpAddFolderBtn->SetEnabled(folders);
		fWpRemoveFolderBtn->SetEnabled(folders);
		fWpRandomCheck->SetEnabled(folders);
	}

	// With "Capture desktop wallpaper" on the picture is the Desktop's: the choices of pictures have nothing to do
	void UpdateWallpaperCapture() {
		const bool capture = fWpCaptureCheck->Value() == B_CONTROL_ON;
		fWpShowCheck->SetEnabled(!capture);
		fWpOnCheck->SetEnabled(!capture);
		for (size_t k = 0; k < fWpSourceChecks.size(); k++) fWpSourceChecks[k]->SetEnabled(!capture);
		fWpIntervalMenu->SetEnabled(!capture);
		fWpChangeBtn->SetEnabled(!capture && !fWpBusy);
		fWpClearBtn->SetEnabled(!capture);
		if (!capture) {
			UpdateWallpaperSources(false);
		} else {
			fWpAddFolderBtn->SetEnabled(false);
			fWpRemoveFolderBtn->SetEnabled(false);
			fWpRandomCheck->SetEnabled(false);
		}
	}

	void UpdateWallpaperStatus() {
		if (fWpCurrentPicture.empty()) {
			fWpStatusView->SetText("No wallpaper picture.");
			return;
		}
		std::string title, credit;
		CricketWallpaper::Describe(fWpCurrentPicture, &title, &credit);
		if (title.empty()) {
			const size_t slash = fWpCurrentPicture.rfind('/');
			title = slash == std::string::npos ? fWpCurrentPicture : fWpCurrentPicture.substr(slash + 1);
		}
		std::string text = "Picture: " + title;
		if (!credit.empty()) text += "\n" + credit;
		fWpStatusView->SetText(text.c_str());
	}
	BCheckBox*					fEnableEmoticonsCheck;
	BCheckBox*					fUseCustomDrawCheck;
	BCheckBox*					fRoundedEdgesCheck;
	BCheckBox*					fEnableColorCodesCheck;
    BView*              		fColorPreviewBox; 
	// Color Management
	BListView*					fColorListView;
	BTextControl*				fColorNickInput;
	BColorControl*				fColorPicker;
	BButton*					fAddColorBtn;
	BButton*					fRemoveColorBtn;
	std::vector<std::string>	fLocalColorNicknames;
	std::vector<rgb_color>		fLocalColorValues;

	// Autojoin Channels
	BListView*					fAutojoinListView;
	BTextControl*				fAutojoinInput;
	BButton*					fAddAutojoinBtn;
	BButton*					fRemoveAutojoinBtn;
	std::vector<std::string>	fLocalAutojoinList;
	
	// Autojoin Commands	
    BListView*               	fCmdListView; 
    BTextControl*            	fCmdInput;
    BButton*                 	fAddCmdBtn;
    BButton*                 	fRemoveCmdBtn;
    std::vector<std::string> 	fLocalCmdList;
    
	// Ignore List
	BListView*					fIgnoreListView;
	BTextControl*				fIgnoreInput;
	BButton*					fAddIgnoreBtn;
	BButton*					fRemoveIgnoreBtn;
	std::vector<std::string>	fLocalIgnoreList;
	
	// Notifications
	BCheckBox* fNickAlertCheckbox;
	BCheckBox* fShowUpdateCheck;

	// Translator
	BCheckBox*    fEnableLiveTranslationCheck;
	BTextControl* fTranslationKeyInput;
	BMenuField* fLanguageMenuField;
	BMenuField*     fModelMenuField;
	BCheckBox*    fEnableOutboundTranslationCheck;
	BMenuField*   fOutboundLanguageMenuField;
	BCheckBox*    fAutoSendTranslatedCheck;

	// Spellcheck
	BCheckBox*    fEnableSpellCheck;
	
    //  Safe helper function to fetch correct active reference target safely
    ServerConfig& GetActiveConfig() {
        if (fIsCustom && fServerIdx < cfg.customServers.size()) {
            return cfg.customServers[fServerIdx];
        }
        // Fallback or standard hardcoded element reference loop block
        return cfg.servers[fServerIdx];
    }

    BMenuField* CreateFontMenu(const char* label, int32 currentSize) {
        BPopUpMenu* menu = new BPopUpMenu("font_popup");
        int32 sizes[] = {9, 10, 11, 12, 14, 16, 18, 20, 24};
        
        for (int i = 0; i < 9; i++) {
            BString sizeStr;
            sizeStr << sizes[i];
            
            BMessage* msg = new BMessage('fntc');
            msg->AddInt32("size", sizes[i]);
            
            BMenuItem* item = new BMenuItem(sizeStr.String(), msg);
            if (sizes[i] == currentSize) {
                item->SetMarked(true);
            }
            menu->AddItem(item);
        }
        return new BMenuField("font_field", label, menu);
    }
};




// Sorts users by rank (@ on top, then +, then regular users), then alphabetically
static int SortUsersByRank(const void* first, const void* second) {
    const BListItem* itemPtrA = *static_cast<const BListItem* const*>(first);
    const BListItem* itemPtrB = *static_cast<const BListItem* const*>(second);

    const BStringItem* userA = dynamic_cast<const BStringItem*>(itemPtrA);
    const BStringItem* userB = dynamic_cast<const BStringItem*>(itemPtrB);

    if (userA == nullptr || userB == nullptr) return 0;

    BString nameA(userA->Text());
    BString nameB(userB->Text());

    // 1. Assign numeric rank weights (higher numbers = higher priority)
    int32 rankA = 0;
    int32 rankB = 0;

    if (nameA.StartsWith("@")) rankA = 2;
    else if (nameA.StartsWith("+")) rankA = 1;

    if (nameB.StartsWith("@")) rankB = 2;
    else if (nameB.StartsWith("+")) rankB = 1;

    // 2. If ranks are different, sort by rank weight descending
    if (rankA != rankB) {
        return (rankA > rankB) ? -1 : 1;
    }

    // 3. If ranks are identical, strip prefixes and sort alphabetically
    if (rankA > 0) nameA.Remove(0, 1);
    if (rankB > 0) nameB.Remove(0, 1);

    return nameA.ICompare(nameB);
}



// The popup's background. With Rounded Edges on, the popup is a plain window over the picture of
// the screen taken just before it opened, so its outline can be anything: the top-right corner
// is rounded, and where the popup meets the box behind it (top-left and bottom-right) the box's
// own corner is rounded instead, which takes a fillet that reaches a little beyond the popup. The
// window is therefore kRadius larger than the popup, at the top and on the right.
class EmotePopupBg : public BView {
public:
    static const float kRadius;

    EmotePopupBg(BRect frame)
        : BView(frame, "popBg", B_FOLLOW_ALL, B_WILL_DRAW), fBackdrop(nullptr)
    {
        SetViewColor(B_TRANSPARENT_COLOR);
    }
    virtual ~EmotePopupBg() { delete fBackdrop; }

    static float Reach() { return cfg.roundedEdges ? kRadius : 0.0f; }

    void SetBackdrop(BBitmap* backdrop) {
        delete fBackdrop;
        fBackdrop = backdrop;
        Invalidate();
    }

    virtual void Draw(BRect) override {
        const float r = Reach();
        BRect bounds = Bounds();
        rgb_color panel = ui_color(B_PANEL_BACKGROUND_COLOR);
        if (fBackdrop == nullptr || r <= 0.0f) {
            SetHighColor(panel);
            FillRect(bounds);
            return;
        }
        // the popup itself
        BRect body(bounds.left, bounds.top + r, bounds.right - r, bounds.bottom);

        SetDrawingMode(B_OP_COPY);
        DrawBitmap(fBackdrop, BPoint(0, 0));

        SetHighColor(panel);
        SetDrawingMode(B_OP_ALPHA);
        SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        FillRoundRect(body, r, r);
        // only the top-right corner of the body is rounded
        SetDrawingMode(B_OP_COPY);
        FillRect(BRect(body.left, body.top, body.left + r, body.top + r));
        FillRect(BRect(body.left, body.bottom - r, body.left + r, body.bottom));
        FillRect(BRect(body.right - r, body.bottom - r, body.right, body.bottom));

        // the fillets: the corner of the box behind, where the popup's edge meets it, rounded
        SetDrawingMode(B_OP_ALPHA);
        SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        FillFillet(BPoint(body.left, body.top), r);
        FillFillet(BPoint(body.right, body.bottom), r);
        SetDrawingMode(B_OP_COPY);
    }

private:
    // The piece of an r x r square that lies outside the quarter circle whose center is at
    // (corner.x + r, corner.y - r): it reaches from the corner up the left side and along
    // the bottom. Filled with the popup's color it rounds the box's corner at the corner.
    void FillFillet(BPoint corner, float r) {
        const BPoint center(corner.x + r, corner.y - r);
        BShape shape;
        shape.MoveTo(BPoint(corner.x, corner.y - r));
        shape.LineTo(corner);
        shape.LineTo(BPoint(corner.x + r, corner.y));
        const int steps = 24;
        for (int i = 1; i <= steps; i++) {
            float angle = (float)M_PI / 2.0f + (float)M_PI / 2.0f * i / steps;
            shape.LineTo(BPoint(center.x + r * cosf(angle), center.y + r * sinf(angle)));
        }
        shape.Close();
        FillShape(&shape);
    }

    BBitmap* fBackdrop;
};
const float EmotePopupBg::kRadius = 9.0f;

// ==================== NATIVE HAIKU ICON POPUP CANVAS ====================
class EmotePopupWindow : public BWindow {
public:
    EmotePopupWindow(BPoint screenPos, BMessenger targetWindowMessenger, BRect openerScreenFrame)
        : BWindow(BRect(0, 0, 100, 50), "", B_NO_BORDER_WINDOW_LOOK, B_FLOATING_APP_WINDOW_FEEL, 
                  B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS | B_AVOID_FOCUS),
          fTargetMessenger(targetWindowMessenger), fOpenerFrame(openerScreenFrame), fBackground(nullptr)
    {
        EmotePopupBg* bgPanel = new EmotePopupBg(Bounds());
        fBackground = bgPanel;
        bgPanel->SetLowColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        AddChild(bgPanel);

        BGridView* grid = new BGridView();
        BGridLayout* gridLayout = grid->GridLayout();
        gridLayout->SetHorizontalSpacing(2.0f);
        gridLayout->SetVerticalSpacing(2.0f);
        gridLayout->SetInsets(4, 4, 4, 4);

        struct EmoteButtonMap { const char* trigger; const uint8* iconData; const char* tooltip; };
        EmoteButtonMap barEmotes[] = {
            {":)", kIconSmile, "Smile"},       {":(", kIconFrown, "Frown"},
            {";)", kIconWink, "Wink"},         {":P", kIconTongue, "Tongue"},
            {"lol", kIconLaughing, "Laughing"},{":O", kIconAstonished, "Shocked"},
            {"<3", kIconHeart, "Heart"},       {":|", kIconConfused, "Confused"}
        };

        for (int32 i = 0; i < 8; i++) {
            BMessage* clickMsg = new BMessage('emcl');
            clickMsg->AddString("trigger", barEmotes[i].trigger);
            clickMsg->AddPointer("popup_window_ref", this);

            BButton* btn = new BButton(barEmotes[i].trigger, "", clickMsg);
            
            BBitmap* btnIcon = new BBitmap(BRect(0, 0, 15, 15), B_RGBA32);
            if (BIconUtils::GetVectorIcon(barEmotes[i].iconData, 1024, btnIcon) == B_OK) {
                btn->SetIcon(btnIcon);
            }
            delete btnIcon;

            btn->SetFlat(true);
            btn->SetToolTip(barEmotes[i].tooltip);
            btn->SetExplicitPreferredSize(BSize(22, 22));
            btn->SetTarget(fTargetMessenger);

            int32 column = i % 4;
            int32 row = i / 4;
            gridLayout->AddView(btn, column, row, 1, 1);
        }

        const float reach = EmotePopupBg::Reach();      // room for the fillets (top and right)
        BLayoutBuilder::Group<>(bgPanel, B_VERTICAL, 2)
            .SetInsets(4, 4 + reach, 4 + reach, 4) 
            .Add(grid)
            .End();
        
        BSize optimalSize = bgPanel->MinSize();
        ResizeTo(optimalSize.width, optimalSize.height);
        MoveTo(screenPos.x, screenPos.y - Bounds().Height() - 5.0f);

        if (cfg.roundedEdges) {
            BScreen screen(this);
            BBitmap* backdrop = nullptr;
            BRect where = Frame();
            if (screen.GetBitmap(&backdrop, false, &where) == B_OK)
                bgPanel->SetBackdrop(backdrop);
        }
    }

    virtual void WindowActivated(bool active) {
        BWindow::WindowActivated(active);
        if (!active) {
            // A click on the Emots button takes the focus from the popup first. The popup closes,
            // and tells the window so, so that the same click does not open it again.
            if (fBackground != nullptr) {
                BPoint where;
                uint32 buttons = 0;
                fBackground->GetMouse(&where, &buttons, false);
                where = fBackground->ConvertToScreen(where);
                if (buttons != 0 && fOpenerFrame.Contains(where))
                    fTargetMessenger.SendMessage(MSG_POPUP_CLOSED_BY_BUTTON);
            }
            PostMessage(B_QUIT_REQUESTED);
        }
    }

    // Fires right before the window closes to alert our parent window thread
    virtual void Quit() {
        // Send a notification message thread-safely across the boundary 
        fTargetMessenger.SendMessage(MSG_POPUP_WAS_DESTROYED);
        BWindow::Quit();
    }

private:
    BMessenger  fTargetMessenger;
    BRect       fOpenerFrame;        // the Emots button, on the screen
    BView*      fBackground;
};





class RightClickSingleClickFilter : public BMessageFilter {
public:
    RightClickSingleClickFilter(BHandler* targetHandler) 
        : BMessageFilter(B_MOUSE_DOWN), fTargetHandler(targetHandler) {}

    virtual filter_result Filter(BMessage* message, BHandler** target) {
        int32 buttons;
        BPoint point;
        
        // 1. Intercept ONLY the right mouse button click
        if (message->FindInt32("buttons", &buttons) == B_OK && (buttons & B_SECONDARY_MOUSE_BUTTON)) {
            if (message->FindPoint("where", &point) == B_OK) {
                
                // 2. Package the point up and bypass the list view logic completely
                BMessage contextMsg(MSG_USER_LIST_CONTEXT_CLICK);
                contextMsg.AddPoint("where", point);
                fTargetHandler->Looper()->PostMessage(&contextMsg, fTargetHandler);
                
                return B_SKIP_MESSAGE; // Swallow it so BListView won't mess with selection or require double-clicks!
            }
        }
        return B_DISPATCH_MESSAGE; // Let normal left clicks select items safely
    }
private:
    BHandler* fTargetHandler;
};



class ChannelModesDialog : public BWindow {
public:
    virtual ~ChannelModesDialog() {}

    ChannelModesDialog(BWindow* parent, void* contextServer, const BString& channelName, bool isOperator)
        : BWindow(BRect(0, 0, 460, 360), "Channel Modes Management", B_TITLED_WINDOW_LOOK, 
                  B_MODAL_SUBSET_WINDOW_FEEL, B_NOT_ZOOMABLE | B_NOT_RESIZABLE) {
        
        fParentWindow = parent;
        fContextServer = contextServer;
        fChannelName = channelName;
        fIsOperator = isOperator;

        AddToSubset(parent);

        BRect parentFrame = parent->Frame();
        MoveTo(parentFrame.left + (parentFrame.Width() - 460) / 2,
               parentFrame.top + (parentFrame.Height() - 360) / 2);

        BView* panel = new BView(Bounds(), "modesPanel", B_FOLLOW_ALL, B_WILL_DRAW);
        panel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        AddChild(panel);

        BString titleStr = "Manage Modes for ";
        titleStr << fChannelName;
        BTextView* titleText = new BTextView(BRect(15, 15, 445, 40), "title", BRect(0,0,430,20), B_FOLLOW_ALL, B_WILL_DRAW);
        titleText->SetText(titleStr.String());
        titleText->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        titleText->MakeEditable(false);
        titleText->MakeSelectable(false);
        panel->AddChild(titleText);

        fModeratedCheck = new BCheckBox(BRect(20, 50, 210, 75), "mod", "Moderated (+m)", nullptr);
        fSecretCheck    = new BCheckBox(BRect(20, 80, 210, 105), "sec", "Secret Channel (+s)", nullptr);
        fInviteCheck    = new BCheckBox(BRect(20, 110, 210, 135), "inv", "Invite Only (+i)", nullptr);
        fTopicCheck     = new BCheckBox(BRect(20, 140, 210, 165), "top", "Ops Topic Only (+t)", nullptr);
        fNoExtCheck     = new BCheckBox(BRect(20, 170, 210, 195), "noext", "No Ext. Msgs (+n)", nullptr);
        fNoColorCheck   = new BCheckBox(BRect(20, 200, 210, 225), "nocol", "Block Colors (+c)", nullptr);

        panel->AddChild(fModeratedCheck);
        panel->AddChild(fSecretCheck);
        panel->AddChild(fInviteCheck);
        panel->AddChild(fTopicCheck);
        panel->AddChild(fNoExtCheck);
        panel->AddChild(fNoColorCheck);

        fKeyInput   = new BTextControl(BRect(230, 50, 440, 75), "key_in", "Room Key:", "", nullptr);
        fLimitInput = new BTextControl(BRect(230, 90, 440, 115), "lim_in", "User Limit:", "", nullptr);
        
        fKeyInput->SetDivider(panel->StringWidth("Room Key: ") + 5);
        fLimitInput->SetDivider(panel->StringWidth("User Limit: ") + 5);
        
        panel->AddChild(fKeyInput);
        panel->AddChild(fLimitInput);

        if (!fIsOperator) {
            fModeratedCheck->SetEnabled(false);
            fSecretCheck->SetEnabled(false);
            fInviteCheck->SetEnabled(false);
            fTopicCheck->SetEnabled(false);
            fNoExtCheck->SetEnabled(false);
            fNoColorCheck->SetEnabled(false);
            fKeyInput->SetEnabled(false);
            fLimitInput->SetEnabled(false);

            BTextView* warnText = new BTextView(BRect(20, 240, 440, 280), "warn", BRect(0,0,420,40), B_FOLLOW_ALL, B_WILL_DRAW);
            warnText->SetText("Warning: You must have operator status (@) to change these flags.");
            warnText->SetFont(be_plain_font);
            warnText->SetHighColor(220, 100, 100);
            warnText->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
            warnText->MakeEditable(false);
            warnText->MakeSelectable(false);
            panel->AddChild(warnText);
        }

        BButton* cancelBtn = new BButton(BRect(240, 315, 335, 342), "cancel", "Cancel", new BMessage('mdcn'));
        BButton* applyBtn = new BButton(BRect(345, 315, 440, 342), "apply", "Apply", new BMessage('mdap'));
        
        cancelBtn->SetTarget(this);
        applyBtn->SetTarget(this);
        applyBtn->MakeDefault(true);

        if (!fIsOperator) {
            applyBtn->SetEnabled(false);
        }

        panel->AddChild(cancelBtn);
        panel->AddChild(applyBtn);

        if (fParentWindow != nullptr) {
            BMessage registerMsg('rgmd');
            registerMsg.AddPointer("dialog_ptr", this);
            registerMsg.AddString("channel_target", fChannelName);
            fParentWindow->PostMessage(&registerMsg);
        }

        BString queryCmd;
        queryCmd << "MODE " << fChannelName << "\r\n";
        SendSecurePayload(queryCmd);
    }

    void UpdateCheckedStates(bool m, bool s, bool i, bool t, bool n, bool c, const char* key, const char* limit) {
        if (Lock()) {
            fModeratedCheck->SetValue(m ? B_CONTROL_ON : B_CONTROL_OFF);
            fSecretCheck->SetValue(s ? B_CONTROL_ON : B_CONTROL_OFF);
            fInviteCheck->SetValue(i ? B_CONTROL_ON : B_CONTROL_OFF);
            fTopicCheck->SetValue(t ? B_CONTROL_ON : B_CONTROL_OFF);
            fNoExtCheck->SetValue(n ? B_CONTROL_ON : B_CONTROL_OFF);
            fNoColorCheck->SetValue(c ? B_CONTROL_ON : B_CONTROL_OFF);
            
            fKeyInput->SetText(key ? key : "");
            fLimitInput->SetText(limit ? limit : "");
            Unlock();
        }
    }
    
    // Public getter accessors with automated lock protection to stop thread race crashes
    bool IsModerated()  { bool v = false; if (Lock()) { v = (fModeratedCheck->Value() == B_CONTROL_ON); Unlock(); } return v; }
    bool IsSecret()     { bool v = false; if (Lock()) { v = (fSecretCheck->Value() == B_CONTROL_ON); Unlock(); } return v; }
    bool IsInviteOnly() { bool v = false; if (Lock()) { v = (fInviteCheck->Value() == B_CONTROL_ON); Unlock(); } return v; }
    bool IsTopicOps()   { bool v = false; if (Lock()) { v = (fTopicCheck->Value() == B_CONTROL_ON); Unlock(); } return v; }
    bool IsNoExt()      { bool v = false; if (Lock()) { v = (fNoExtCheck->Value() == B_CONTROL_ON); Unlock(); } return v; }
    bool IsBlockColor() { bool v = false; if (Lock()) { v = (fNoColorCheck->Value() == B_CONTROL_ON); Unlock(); } return v; }

    // Returning BString objects instead of const char* prevents memory freeing violations
    BString GetKeyText() {
        BString text = "";
        if (Lock()) {
            text = fKeyInput->Text();
            Unlock();
        }
        return text;
    }

    BString GetLimitText() {
        BString text = "";
        if (Lock()) {
            text = fLimitInput->Text();
            Unlock();
        }
        return text;
    }

    virtual bool QuitRequested() override {
        if (fParentWindow != nullptr) {
            BMessage unregisterMsg('unmd');
            
            // SYNCHRONOUS FIX: Blocks the dialog thread until CricketWindow 
            // runs the 'unmd' case and sets fActiveModesDialog = nullptr!
            BMessenger messenger(fParentWindow);
            messenger.SendMessage(&unregisterMsg);
        }
        return BWindow::QuitRequested();
    }


    void MessageReceived(BMessage* message) override {
        switch (message->what) {
            case 'mdcn': {
                Quit();
                break;
            }
            case 'mdap': {
                if (fIsOperator) {
                    BString cmdM; cmdM << "MODE " << fChannelName << " " << ((fModeratedCheck->Value() == B_CONTROL_ON) ? "+m" : "-m") << "\r\n"; SendSecurePayload(cmdM);
                    BString cmdS; cmdS << "MODE " << fChannelName << " " << ((fSecretCheck->Value() == B_CONTROL_ON) ? "+s" : "-s") << "\r\n"; SendSecurePayload(cmdS);
                    BString cmdI; cmdI << "MODE " << fChannelName << " " << ((fInviteCheck->Value() == B_CONTROL_ON) ? "+i" : "-i") << "\r\n"; SendSecurePayload(cmdI);
                    BString cmdT; cmdT << "MODE " << fChannelName << " " << ((fTopicCheck->Value() == B_CONTROL_ON) ? "+t" : "-t") << "\r\n"; SendSecurePayload(cmdT);
                    BString cmdN; cmdN << "MODE " << fChannelName << " " << ((fNoExtCheck->Value() == B_CONTROL_ON) ? "+n" : "-n") << "\r\n"; SendSecurePayload(cmdN);
                    BString cmdC; cmdC << "MODE " << fChannelName << " " << ((fNoColorCheck->Value() == B_CONTROL_ON) ? "+c" : "-c") << "\r\n"; SendSecurePayload(cmdC);

                    BString keyStr = fKeyInput->Text();
                    keyStr.Trim();
                    BString cmdKey;
                    if (keyStr.Length() > 0) {
                        cmdKey << "MODE " << fChannelName << " +k " << keyStr << "\r\n";
                    } else {
                        cmdKey << "MODE " << fChannelName << " -k *\r\n";
                    }
                    SendSecurePayload(cmdKey);

                    BString limStr = fLimitInput->Text();
                    limStr.Trim();
                    BString cmdLim;
                    if (limStr.Length() > 0) {
                        cmdLim << "MODE " << fChannelName << " +l " << limStr << "\r\n";
                    } else {
                        cmdLim << "MODE " << fChannelName << " -l\r\n";
                    }
                    SendSecurePayload(cmdLim);
                }
                Quit();
                break;
            }
            default:
                BWindow::MessageReceived(message);
                break;
        }
    }

private:
    void SendSecurePayload(const BString& payload) {
        if (fContextServer == nullptr) return;
        SSL* activeSslHandle = gServerSslHandles[fContextServer];
        if (activeSslHandle != nullptr) {
            SSL_write(activeSslHandle, payload.String(), payload.Length());
        }
    }

    BWindow*        fParentWindow;
    void*           fContextServer;
    BString         fChannelName;
    bool            fIsOperator;

public:
    BCheckBox*      fModeratedCheck;
    BCheckBox*      fSecretCheck;
    BCheckBox*      fInviteCheck;
    BCheckBox*      fTopicCheck;
    BCheckBox*      fNoExtCheck;
    BCheckBox*      fNoColorCheck;
    BTextControl*   fKeyInput;
    BTextControl*   fLimitInput;
};



class OpDurationWindow : public BWindow {
public:
    // Updated constructor to explicitly accept the target server context pointer
    OpDurationWindow(BRect frame, const char* title, const BString& nick, BHandler* mainWin, ChannelTreeItem* contextItem, void* contextServer)
        : BWindow(frame, title, B_MODAL_WINDOW, B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS),
          fTargetNick(nick), fMainWindow(mainWin), fContextItem(contextItem), fContextServer(contextServer) {
        
        BWindow* parentWin = dynamic_cast<BWindow*>(mainWin);
        if (parentWin != nullptr) {
            BRect parentFrame = parentWin->Frame();
            float centerX = parentFrame.left + (parentFrame.Width() - frame.Width()) / 2.0f;
            float centerY = parentFrame.top + (parentFrame.Height() - frame.Height()) / 2.0f;
            MoveTo(centerX, centerY);
        }

        BView* panel = new BView(Bounds(), "bgPanel", B_FOLLOW_ALL, B_WILL_DRAW);
        panel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        AddChild(panel);

        BTextView* promptLabel = new BTextView(BRect(15, 10, 385, 35), "prompt", BRect(0, 0, 370, 25), B_FOLLOW_LEFT | B_FOLLOW_TOP, B_WILL_DRAW);
        BString promptText;
        promptText << "Select how long to grant Operator status to '" << fTargetNick << "':";
        promptLabel->SetText(promptText.String());
        promptLabel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        promptLabel->MakeEditable(false);
        promptLabel->MakeSelectable(false);
        panel->AddChild(promptLabel);

        fTimeMenu = new BPopUpMenu("OpDurations");
        
        // 1. Add "No time set" at the top as the default choice
        fTimeMenu->AddItem(new BMenuItem("No time set", nullptr));
        
        // 2. Add your standard timed intervals
        fTimeMenu->AddItem(new BMenuItem("5 Minutes", nullptr));
        fTimeMenu->AddItem(new BMenuItem("1 Hour", nullptr));
        fTimeMenu->AddItem(new BMenuItem("1 Day", nullptr));
        
        // 3. Add a separation bar for clean grouping
        fTimeMenu->AddSeparatorItem();
        
        // 4. Add "Permanently" at the very bottom
        fTimeMenu->AddItem(new BMenuItem("Permanently", nullptr));
        
        // 5. Default the checkmark to "No time set" (Index 0)
        fTimeMenu->ItemAt(0)->SetMarked(true);

        BMenuField* durationField = new BMenuField(BRect(15, 45, 385, 70), "opDurationDropdown", "Duration: ", fTimeMenu);
        durationField->SetDivider(panel->StringWidth("Duration: ") + 5);
        panel->AddChild(durationField);

        BButton* cancelBtn = new BButton(BRect(200, 100, 285, 125), "cancel", "Cancel", new BMessage(B_QUIT_REQUESTED));
        BButton* opBtn = new BButton(BRect(295, 100, 385, 125), "op", "Grant Op", new BMessage('opsv'));
        
        cancelBtn->SetTarget(this);
        opBtn->SetTarget(this);
        
        panel->AddChild(cancelBtn);
        panel->AddChild(opBtn);

        opBtn->MakeFocus(true);
    }

	void MessageReceived(BMessage* message) override {
	    if (message->what == 'opsv') {
	        // Change the default fallback to "No time set"
	        BString selectedDuration = "No time set"; 
	        BMenuItem* markedItem = fTimeMenu->FindMarked();
	        if (markedItem != nullptr) {
	            selectedDuration = markedItem->Label();
	        }
	
	        BMessage finalPayload(MSG_CONTEXT_OP_SUBMIT);
	        finalPayload.AddString("target_nick", fTargetNick);
	        finalPayload.AddString("op_duration", selectedDuration);
	        
	        if (fContextItem != nullptr) {
	            finalPayload.AddPointer("channel_item", fContextItem);
	        }
	        
	        if (fContextServer != nullptr) {
	            finalPayload.AddPointer("server_context", fContextServer);
	        }
	        
	        fMainWindow->Looper()->PostMessage(&finalPayload, fMainWindow);
	        BMessenger(this).SendMessage(B_QUIT_REQUESTED);
	
	    } else {
	        BWindow::MessageReceived(message);
	    }
	}


private:
    BString           fTargetNick;
    BHandler*         fMainWindow;
    BPopUpMenu*       fTimeMenu;
    ChannelTreeItem*  fContextItem;
    void*             fContextServer; // Added tracking pointer field
};


class SpellPopup : public BWindow {
public:
    SpellPopup(BPoint screenPos, BMessage* suggestionsMsg)
        : BWindow(BRect(screenPos.x, screenPos.y, screenPos.x + 190, screenPos.y + 65),
                  "SpellPopup", B_NO_BORDER_WINDOW_LOOK, B_FLOATING_ALL_WINDOW_FEEL,
                  B_NOT_MOVABLE | B_NOT_RESIZABLE | B_AVOID_FOCUS)
    {
        // Force a crisp light-amber tooltip background color
        BView* bgView = new BView(Bounds(), "bg", B_FOLLOW_ALL, B_WILL_DRAW);
        bgView->SetViewColor(255, 255, 225); 
        AddChild(bgView);

        // Position the text view inside the border bounds
        BRect textRect = Bounds().InsetBySelf(6, 4);
        BTextView* textView = new BTextView(textRect, "text", textRect, B_FOLLOW_ALL, B_WILL_DRAW);
        textView->SetViewColor(255, 255, 225);
        textView->MakeEditable(false);
        textView->MakeSelectable(false);

        // Build the text display
        BString label("Did you mean:\n");
        const char* suggestion;
        int32 index = 0;
        
        while (suggestionsMsg->FindString("suggestion", index, &suggestion) == B_OK && index < 3) {
            label << " " << (index + 1) << ". " << suggestion << "\n";
            index++;
        }
        
        if (index == 0) label << " (No suggestions found)";

        // Set the text into the view buffer first
        textView->SetText(label.String());

        // CRITICAL FIX FOR DARK THEME: Force absolute color values onto the character buffer
        rgb_color blackColor = {0, 0, 0, 255};
        
        // 1. Force the entire text block to render as crisp black font
        BFont plainFont(be_plain_font);
        textView->SetFontAndColor(0, textView->TextLength(), &plainFont, B_FONT_ALL, &blackColor);

        // 2. Overwrite the first 14 characters ("Did you mean:\n") to be bold and black
        BFont boldFont(be_plain_font);
        boldFont.SetFace(B_BOLD_FACE);
        textView->SetFontAndColor(0, 14, &boldFont, B_FONT_FACE, &blackColor);

        bgView->AddChild(textView);
    }
};



#ifndef MSG_SHOW_SPELLCHECK_POPUP
#define MSG_SHOW_SPELLCHECK_POPUP    'mSSh'
#define MSG_DISMISS_SPELLCHECK_POPUP 'mDSh'
#endif

class InputFieldKeyFilter : public BMessageFilter {
public:
    InputFieldKeyFilter(BTextControl* inputControl, BObjectList<BString, true>* list, int32* index, BListView* userList) 
        // FIX 1: Shift delivery mode to B_PROGRAMMED_DELIVERY to manage event ordering
        : BMessageFilter(B_PROGRAMMED_DELIVERY, B_ANY_SOURCE, B_KEY_DOWN), 
          fInputControl(inputControl), 
          fHistoryList(list), 
          fHistoryIndex(index),
          fUserList(userList),
          fInCompletionMode(false),
          fLastMatchIndex(-1),
          fCompletionStartPos(0) 
    {
        // Set up the local Aspell configuration safely
        fAspellConfig = new_aspell_config();
        aspell_config_replace(fAspellConfig, "lang", "en_US"); 
        
        AspellCanHaveError* possibleError = new_aspell_speller(fAspellConfig);
        if (aspell_error_number(possibleError) != 0) {
            fSpeller = nullptr;
        } else {
            fSpeller = to_aspell_speller(possibleError);
        }
    }

    virtual ~InputFieldKeyFilter() {
        if (fSpeller) delete_aspell_speller(fSpeller);
        delete_aspell_config(fAspellConfig);
    }

    virtual filter_result Filter(BMessage* message, BHandler** target) {
        int32 key = 0;
        if (message->FindInt32("key", &key) != B_OK || fInputControl == nullptr || fHistoryList == nullptr || fHistoryIndex == nullptr) {
            return B_DISPATCH_MESSAGE;
        }

        int32 totalItems = fHistoryList->CountItems();

        // --- TAB KEY DETECTED (Haiku Raw Key: 0x26) ---
        if (key == 0x26) {
            HandleTabCompletion();
            return B_SKIP_MESSAGE; 
        }

        fInCompletionMode = false;

        // --- UP ARROW KEY DETECTED (Haiku Raw Key: 0x57) ---
        if (key == 0x57) { 
            if (totalItems > 0 && *fHistoryIndex > 0) {
                (*fHistoryIndex)--; // Move backwards in time
                
                BString* historicalText = fHistoryList->ItemAt(*fHistoryIndex);
                if (historicalText != nullptr) {
                    BTextView* tv = fInputControl->TextView();
                    if (tv != nullptr) {
                        tv->SetText(historicalText->String(), historicalText->Length());
                        int32 len = tv->TextLength();
                        tv->Select(len, len); 
                        tv->Invalidate();
                    }
                }
                return B_SKIP_MESSAGE; // Swallow key event
            }
        }
        // --- DOWN ARROW KEY DETECTED (Haiku Raw Key: 0x62) ---
        else if (key == 0x62) {
            if (totalItems > 0 && *fHistoryIndex < totalItems) {
                (*fHistoryIndex)++; // Move forwards in time
                
                BTextView* tv = fInputControl->TextView();
                if (tv != nullptr) {
                    if (*fHistoryIndex == totalItems) {
                        tv->SetText("");
                    } else {
                        BString* historicalText = fHistoryList->ItemAt(*fHistoryIndex);
                        if (historicalText != nullptr) {
                            tv->SetText(historicalText->String(), historicalText->Length());
                        }
                    }
                    int32 len = tv->TextLength();
                    tv->Select(len, len); 
                    tv->Invalidate();
                }
                return B_SKIP_MESSAGE; // Swallow key event
            }
        }
        
        // --- ENTER/RETURN KEY CHECK ---
        int32 rawChar = 0;
        if (message->FindInt32("raw_char", &rawChar) == B_OK && rawChar == '\n') {
            BMessage sendMsg(MSG_SEND_MESSAGE);
            sendMsg.AddBool("explicit_enter_keypress", true);
            
            if (fInputControl->Window() != nullptr) {
                fInputControl->Window()->PostMessage(&sendMsg);
            }
            
            // Inform layout loop to close old popups when submitting a line
            if ((*target) && (*target)->Looper()) {
                (*target)->Looper()->PostMessage(MSG_DISMISS_SPELLCHECK_POPUP);
            }
            
            return B_SKIP_MESSAGE; 
        }

        // =========================================================================
        // FIX 2: FORCE CHARACTER INTO THE TEXT BUFFER FIRST
        // =========================================================================
        BTextView* textView = fInputControl->TextView();
        if (textView != nullptr) {
            // Commit the keystroke right now so textView->Text() is perfectly updated
            textView->MessageReceived(message);
        }

        // =========================================================================
        // LIVE ASPELL SPELLCHECK INJECTION
        // =========================================================================
        if (!cfg.enableSpellCheck) {
            if ((*target) && (*target)->Looper()) {
                (*target)->Looper()->PostMessage(MSG_DISMISS_SPELLCHECK_POPUP);
            }

            return B_SKIP_MESSAGE; 
        }

        if (textView != nullptr && fSpeller != nullptr) {
            BString currentText(textView->Text());
            
            if (currentText.Length() > 0) {
                int32 lastSpace = currentText.FindLast(' ');
                BString lastWord;

                
                if (lastSpace == B_ERROR) {
                    lastWord = currentText;
                } else {
                    currentText.CopyInto(lastWord, lastSpace + 1, currentText.Length() - (lastSpace + 1));
                }
                lastWord.Trim();

                // Only perform checks on multi-character words
                if (lastWord.Length() > 1) {
                    int isCorrect = aspell_speller_check(fSpeller, lastWord.String(), lastWord.Length());
                    
                    if (cfg.debugEnable) printf("[SpellCheck Debug] Checking word: '%s' -> Correct: %d\n", lastWord.String(), isCorrect);

                    if (isCorrect == 0) { // Typo caught!
                        const AspellWordList* suggestions = aspell_speller_suggest(fSpeller, lastWord.String(), lastWord.Length());
                        AspellStringEnumeration* elements = aspell_word_list_elements(suggestions);
                        
                        BMessage popupMsg(MSG_SHOW_SPELLCHECK_POPUP);
                        
                        int32 startSel, finishSel;
                        textView->GetSelection(&startSel, &finishSel);
                        
                        float lineHeight = 0.0;
                        BPoint caretPoint = textView->PointAt(startSel, &lineHeight);
                        caretPoint.y += lineHeight; 
                        textView->ConvertToScreen(&caretPoint);
                        
                        popupMsg.AddPoint("position", caretPoint);
                        popupMsg.AddString("misspelled", lastWord);

                        int count = 0;
                        const char* word;
                        while ((word = aspell_string_enumeration_next(elements)) != nullptr && count < 3) {
                            popupMsg.AddString("suggestion", word);
                            count++;
                        }
                        delete_aspell_string_enumeration(elements);
                        
                        if ((*target) && (*target)->Looper()) {
                            (*target)->Looper()->PostMessage(&popupMsg);
                        }
                    } else {
                        if ((*target) && (*target)->Looper()) {
                            (*target)->Looper()->PostMessage(MSG_DISMISS_SPELLCHECK_POPUP);
                        }
                    }
                } else {
                    if ((*target) && (*target)->Looper()) {
                        (*target)->Looper()->PostMessage(MSG_DISMISS_SPELLCHECK_POPUP);
                    }
                }
            } else {
                if ((*target) && (*target)->Looper()) {
                    (*target)->Looper()->PostMessage(MSG_DISMISS_SPELLCHECK_POPUP);
                }
            }
        }

        // Return B_SKIP_MESSAGE since we manually forced delivery via MessageReceived above
        return B_SKIP_MESSAGE;
    }


private:
    void UpdateInputBox(const char* text) {
        fInputControl->SetText(text);
        BTextView* tv = fInputControl->TextView();
        if (tv != nullptr) {
            int32 textLen = tv->TextLength();
            tv->Select(textLen, textLen); 
        }
    }

    void HandleTabCompletion() {
        if (fUserList == nullptr) return;

        BTextView* textView = fInputControl->TextView();
        if (textView == nullptr) return;

        int32 start, end;
        textView->GetSelection(&start, &end);

        if (!fInCompletionMode) {
            BString currentText(textView->Text());
            
            int32 i = start - 1;
            while (i >= 0 && currentText.ByteAt(i) != ' ') {
                i--;
            }
            fCompletionStartPos = i + 1;
            
            currentText.CopyInto(fOriginalPrefix, fCompletionStartPos, start - fCompletionStartPos);
            
            if (fOriginalPrefix.Length() == 0) return;

            fInCompletionMode = true;
            fLastMatchIndex = -1; 
        }

        int32 totalUsers = fUserList->CountItems();
        if (totalUsers == 0) return;

        BString nextMatch = "";
        
        for (int32 i = 0; i < totalUsers; ++i) {
            int32 checkIndex = (fLastMatchIndex + 1 + i) % totalUsers;
            
            BStringItem* item = static_cast<BStringItem*>(fUserList->ItemAt(checkIndex));
            if (item == nullptr || item->Text() == nullptr) continue;

            BString nick(item->Text());
            
            if (nick.Length() > 0 && (nick.ByteAt(0) == '@' || nick.ByteAt(0) == '+' || nick.ByteAt(0) == '%')) {
                nick.Remove(0, 1);
            }

            if (nick.ICompare(fOriginalPrefix, fOriginalPrefix.Length()) == 0) {
                nextMatch = nick;
                fLastMatchIndex = checkIndex; 
                break;
            }
        }

        if (nextMatch.Length() > 0) {
            if (fCompletionStartPos == 0) {
                nextMatch << ": ";
            } else {
                nextMatch << " ";
            }

            textView->GetSelection(&start, &end);
            textView->Select(fCompletionStartPos, start);
            textView->Delete();
			textView->Insert(nextMatch.String());
		}
	}
	BTextControl*               fInputControl;
	BObjectList<BString, true>* fHistoryList;
	int32*                      fHistoryIndex;
	BListView*                  fUserList;
	bool                        fInCompletionMode;
	BString                     fOriginalPrefix;
	int32                       fLastMatchIndex;
	int32                       fCompletionStartPos;
	// Aspell Local Engine Items
	AspellConfig*               fAspellConfig;
	AspellSpeller*              fSpeller;
};


class ChannelKeyPromptWindow : public BWindow {
public:
    // Updated constructor signature accepting a void* context server token instead of a socket reference
    ChannelKeyPromptWindow(BWindow* parent, void* contextServer, const BString& channelName)
        : BWindow(BRect(0, 0, 360, 130), "Channel Key Required", B_MODAL_WINDOW_LOOK, 
                  B_MODAL_SUBSET_WINDOW_FEEL, B_NOT_ZOOMABLE | B_NOT_RESIZABLE) {
        
        fContextServer = contextServer;
        fChannelName = channelName;

        AddToSubset(parent);

        // Center smoothly relative to the main app window layout bounds
        BRect parentFrame = parent->Frame();
        MoveTo(parentFrame.left + (parentFrame.Width() - 360) / 2,
               parentFrame.top + (parentFrame.Height() - 130) / 2);

        BView* panel = new BView(Bounds(), "bgPanel", B_FOLLOW_ALL, B_WILL_DRAW);
        panel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        AddChild(panel);

        // Informative Label
        BString promptText;
        promptText << "'" << fChannelName << "' requires an access key to join:";
        BTextView* promptLabel = new BTextView(BRect(15, 12, 345, 35), "prompt", BRect(0, 0, 330, 20), B_FOLLOW_LEFT | B_FOLLOW_TOP, B_WILL_DRAW);
        promptLabel->SetText(promptText.String());
        promptLabel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        promptLabel->MakeEditable(false);
        promptLabel->MakeSelectable(false);
        panel->AddChild(promptLabel);

        // Key Input Field (Masks typing for password privacy)
        fKeyInput = new BTextControl(BRect(15, 45, 345, 75), "key_field", "Key / Password:", "", nullptr);
        fKeyInput->SetDivider(panel->StringWidth("Key / Password: ") + 5);
        BTextView* tv = fKeyInput->TextView();
        if (tv != nullptr) {
            tv->HideTyping(true); // Masks input as bullets/asterisks
        }
        panel->AddChild(fKeyInput);

        // Buttons
        BButton* cancelBtn = new BButton(BRect(155, 90, 245, 115), "cancel", "Cancel", new BMessage(B_QUIT_REQUESTED));
        BButton* joinBtn = new BButton(BRect(255, 90, 345, 115), "join", "Join", new BMessage('jkey'));
        
        cancelBtn->SetTarget(this);
        joinBtn->SetTarget(this);
        joinBtn->MakeDefault(true);

        panel->AddChild(cancelBtn);
        panel->AddChild(joinBtn);
        
        fKeyInput->MakeFocus(true);
    }

    void MessageReceived(BMessage* message) override {
        if (message->what == 'jkey') {
            BString key = fKeyInput->Text();
            key.Trim();

            if (fContextServer != nullptr && key.Length() > 0) {
                // 1. Lookup live encrypted connection handle via global map context tracking
                SSL* activeSslHandle = gServerSslHandles[fContextServer];

                // 2. Verification step
                if (activeSslHandle != nullptr) {
                    // 3. Construct and transmit the passworded JOIN payload over OpenSSL
                    BString joinCmd;
                    joinCmd << "JOIN " << fChannelName << " " << key << "\r\n";
                    SSL_write(activeSslHandle, joinCmd.String(), joinCmd.Length());
                }
            }
            Quit();
        } else {
            BWindow::MessageReceived(message);
        }
    }

private:
    void*          fContextServer; // Replaced BSecureSocket* 
    BString        fChannelName;
    BTextControl*  fKeyInput;
};


class ChannelInviteOnlyWindow : public BWindow {
public:
    // Correctly pass parameters into the base BWindow constructor call
    ChannelInviteOnlyWindow(BWindow* parent, void* contextServer, const BString& channelName)
        : BWindow(BRect(0, 0, 380, 180), "Channel Entry Bounced", B_MODAL_WINDOW_LOOK, 
                  B_MODAL_SUBSET_WINDOW_FEEL, B_NOT_ZOOMABLE | B_NOT_RESIZABLE) {
        
        fContextServer = contextServer;
        fChannelName = channelName;

        AddToSubset(parent);

        BRect parentFrame = parent->Frame();
        MoveTo(parentFrame.left + (parentFrame.Width() - 380) / 2,
               parentFrame.top + (parentFrame.Height() - 180) / 2);

        BView* panel = new BView(Bounds(), "bgPanel", B_FOLLOW_ALL, B_WILL_DRAW);
        panel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        AddChild(panel);

        BTextView* promptLabel = new BTextView(BRect(15, 15, 365, 110), "prompt", BRect(0, 0, 340, 105), B_FOLLOW_LEFT | B_FOLLOW_TOP, B_WILL_DRAW);
        BString alertText;
        alertText << "Cannot join '" << fChannelName << "' because it is marked Invite-Only (+i).\n\n"
                  << "Would you like to send a KNOCK request to the channel operators?";
        promptLabel->SetText(alertText.String());
        promptLabel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
        promptLabel->MakeEditable(false);
        promptLabel->MakeSelectable(false);
        panel->AddChild(promptLabel);

        BButton* cancelBtn = new BButton(BRect(175, 135, 265, 160), "cancel", "Cancel", new BMessage(B_QUIT_REQUESTED));
        BButton* knockBtn = new BButton(BRect(275, 135, 365, 160), "knock", "Knock", new BMessage('knok'));
        
        cancelBtn->SetTarget(this);
        knockBtn->SetTarget(this);
        knockBtn->MakeDefault(true);

        panel->AddChild(cancelBtn);
        panel->AddChild(knockBtn);
    }

    void MessageReceived(BMessage* message) override {
        if (message->what == 'knok') {
            if (fContextServer != nullptr) {
                SSL* activeSslHandle = gServerSslHandles[fContextServer];

                if (activeSslHandle != nullptr) {
                    BString knockCmd;
                    knockCmd << "KNOCK " << fChannelName << " :Requesting entry via Cricket client\r\n";
                    SSL_write(activeSslHandle, knockCmd.String(), knockCmd.Length());
                }
            }
            Quit();
        } else {
            BWindow::MessageReceived(message);
        }
    }

private:
    void*   fContextServer; 
    BString fChannelName;
};








class CricketWindow : public BWindow {
private:
SpellPopup* fSpellPopup = nullptr;
    BRect fSavedFrame = BRect(0, 0, -1, -1);          // where the window was before Fullscreen (invalid when not in it)
    window_look fSavedLook = B_DOCUMENT_WINDOW_LOOK;
    BMessageRunner* fWallpaperRunner = nullptr;
    BMessageRunner* fDesktopRunner = nullptr;          // every second: has the Desktop's wallpaper changed?
    BMessageRunner* fMoveSettle = nullptr;             // once, a moment after the window stopped moving
    std::map<std::string, time_t> fWallpaperLast;     // server name -> when its picture was asked for last
    std::set<std::string> fWallpaperBusy;             // server names a picture is being got for
public:
    // (the Desktop's wallpaper behind the window is another part of the screen's wherever the window is)
    virtual void FrameMoved(BPoint origin) override {
        BWindow::FrameMoved(origin);
        gWall.dragHide = gWall.capture && CompositedDragTransparent();
        WallpaperMoved();
        // the last steps of a drag can reach the bars' text views out of order and leave a piece of the old picture:
        // everything is made anew once more when the window has been still for a moment
        delete fMoveSettle;
        BMessage settle('wpms');
        fMoveSettle = new BMessageRunner(BMessenger(this), &settle, 150000, 1);
    }

    // --- Restore flexible window border decoration masks ---
    CricketWindow() : BWindow(BRect(100, 100, 900, 600), "Cricket IRC Client", 
                        B_DOCUMENT_WINDOW, B_ASYNCHRONOUS_CONTROLS),
   
      fServerIdx(0),
      fIsCustom(false)
                        
    {
        //@constructor

        SetFlags(Flags() | B_QUIT_ON_WINDOW_CLOSE);        

        // the wallpaper tab's timer: every 20 seconds, see which server profile is due a new picture
        {
            BMessage tick('wptk');
            fWallpaperRunner = new BMessageRunner(BMessenger(this), &tick, 20000000);
        }
        // "Capture desktop wallpaper": a second's look at whether the Desktop shows another picture now (it costs nothing
        // while no profile captures it)
        {
            BMessage look('dkpl');
            fDesktopRunner = new BMessageRunner(BMessenger(this), &look, 1000000);
        }

        // the window cannot be made smaller than this: below it the lists, the chat and the input box have no room left
        SetSizeLimits(600, B_SIZE_UNLIMITED, 380, B_SIZE_UNLIMITED);
        
        if (gTranslatorService == nullptr) {
    		gTranslatorService = new GeminiTranslationService();
		}	        
        
        BString windowTitle;
        windowTitle << AppInfo::VERSION_STRING;
        SetTitle(windowTitle.String());
		fActiveIconPopup = nullptr;
		fActiveListWindow = nullptr;
	    fHistoryIndex = 0;
		

        
        // 1. Setup Channel Tree View (Left Side)
        fChannelTree = new ChannelTreeView("channel_tree");
        // redrawn whole when the pane is resized (the selection pill is as wide as the list)
        fChannelTree->SetFlags(fChannelTree->Flags() | B_FULL_UPDATE_ON_RESIZE);
        BView* channelScroll = new FlatScrollView("scroll_channels", fChannelTree, B_LIST_BACKGROUND_COLOR, false, 0.0f, true);
        
        
        
        
        // --- NEW COMPACT ICON DROPDOWN LAUNCHER CONTROLS ---
        fIconToggleButton = new BButton("iconToggleBtn", "Emots ▾", new BMessage(MSG_TOGGLE_ICON_POPUP));
        fIconToggleButton->SetExplicitAlignment(BAlignment(B_ALIGN_LEFT, B_ALIGN_VERTICAL_CENTER));
        fIconToggleButton->SetTarget(this);
        // --- END OF GRID SELECTION SETUP ---

       
        // 2. Load Config and Populate Servers Tree ONCE
        load_config(); 

        // DCC file transfers: the manager runs its own looper and starts the
        // router port mappers for its listen ports.
        if (gDccManager == nullptr) {
            gDccManager = new DccManager(BMessenger(this));
            gDccManager->ApplySettings(CurrentDccSettings());
        }
        
        
        // =========================================================================
        // AUTOMATED BACKGROUND UPDATE CHECKER THREAD INITIALIZATION
        // =========================================================================
        thread_id updateThread = spawn_thread(BackgroundUpdateChecker, "UpdateCheckerThread", B_NORMAL_PRIORITY, this);
        if (updateThread >= 0) {
            resume_thread(updateThread);
        }
        // =========================================================================



        // Loop A: Populate hardcoded default servers (Libera / OFTC)
        for (size_t i = 0; i < cfg.servers.size(); i++) {
            ServerTreeItem* serverNode = new ServerTreeItem(cfg.servers[i].name.c_str(), i, false, false);
            serverNode->SetHideStatus(cfg.servers[i].hideStatusMessages);
            
            // =========================================================================
            // STARTUP SYNC: Push the config setting into runtime tree node!
            // =========================================================================
            serverNode->fEnableColorCodes = cfg.servers[i].enableColorCodes;
            // =========================================================================
            
            fChannelTree->AddItem(serverNode);
            
            if (i == 0) fLiberaNode = serverNode;
            if (i == 1) fOftcNode = serverNode;
        }

        // Loop B: Populate user-defined custom servers dynamically
        for (size_t i = 0; i < cfg.customServers.size(); i++) {
            ServerTreeItem* customNode = new ServerTreeItem(cfg.customServers[i].name.c_str(), i, false, true);
            customNode->SetHideStatus(cfg.customServers[i].hideStatusMessages);
            
            // =========================================================================
            // STARTUP SYNC: Push the custom config setting into the runtime tree node!
            // =========================================================================
            customNode->fEnableColorCodes = cfg.customServers[i].enableColorCodes;
            // =========================================================================
            
            fChannelTree->AddItem(customNode);
        }

        
        // 3. Create Topic View bar Control
        // REMOVED: MakeEditable(false) to allow typing inside the field
        fTopicView = new FlatTextControl("topic_view", "Topic:", "No topic set.", new BMessage(MSG_TOPIC_CHANGED));
        
        // Ensure that this text field sends its messaging packet back into main window context
        fTopicView->SetTarget(this);
        
        // 4. Setup Middle & Right Components
        fChatLog = new BTextView("chat_log");
        fChatLog->MakeEditable(false);
        fChatLog->SetStylable(true);

		new FlatScrollView("scroll_chat", fChatLog, B_DOCUMENT_BACKGROUND_COLOR, false, RoundedFrame::kPad);
		
        // --- NEW: Custom Draw Engine View Canvas Instantiation ---
        //  Added B_NAVIGABLE so this layout surface can accept keyboard events!
        fCustomChatLog = new CustomChatView(BRect(), "custom_draw_view", B_FOLLOW_ALL, B_WILL_DRAW | B_NAVIGABLE);
        
        // Note: Wrapping a direct BView inside a scrollview requires explicit scroll implementation.
        // For simple presentation management, we swap whole container view hierarchies.
		new FlatScrollView("scroll_custom", fCustomChatLog, B_DOCUMENT_BACKGROUND_COLOR, true);
        
        

        // --- NEW: Layout-Safe Group View Container Setup ---
        fChatContainer = new BGroupView(B_VERTICAL, 0);
        
        fUserList = new UserListView("user_list");
        fUserList->SetFlags(fUserList->Flags() | B_FULL_UPDATE_ON_RESIZE);
        
        // 1. Change the Selection Message so it doesn't trick the app into thinking a context click happened on every left-click
        fUserList->SetSelectionMessage(new BMessage('usr_')); // Or use a generic selection message
        fUserList->SetInvocationMessage(nullptr); 

        // 2. UNCOMMENT THIS LINE: This is the actual shield preventing focus shifting and accidental text sending!
        fUserList->AddFilter(new RightClickSingleClickFilter(this));      

       
        BView* userScroll = new FlatScrollView("scroll_users", fUserList, B_LIST_BACKGROUND_COLOR);

		//@here
		fInputControl = new FlatTextControl("input", "", "", nullptr);
		
		BTextView* inputTextView = fInputControl->TextView();
		if (inputTextView != nullptr) {
		    // Keep passing your history pointers alongside the control!
		    inputTextView->AddFilter(new InputFieldKeyFilter(
		        fInputControl, 
		        &fHistoryList, 
		        &fHistoryIndex, 
		        fUserList
		    ));
		}


        // Ensure we have at least one server available to read initial sizes from safely
        int32 initialServerListSize = cfg.serverListFontSize;
        int32 initialChatLogSize    = cfg.chatLogFontSize;
        int32 initialUserListSize   = cfg.userListFontSize;

        if (!cfg.servers.empty()) {
            initialServerListSize = cfg.servers[0].serverListFontSize;
            initialChatLogSize    = cfg.servers[0].chatLogFontSize;
            initialUserListSize   = cfg.servers[0].userListFontSize;
        }

        // Apply saved font choices on startup based on the active server's settings
        BFont initialFont;

        fChannelTree->GetFont(&initialFont);
        initialFont.SetSize(initialServerListSize);
        fChannelTree->SetFont(&initialFont, B_FONT_SIZE); // Pass B_FONT_SIZE flag to force invalidate/redraw

        fChatLog->GetFont(&initialFont);
        initialFont.SetSize(initialChatLogSize);
        fChatLog->SetFont(&initialFont, B_FONT_SIZE);

        // Also push text size preferences right down to custom engine tracker
        fCustomChatLog->SetLineHeight(initialChatLogSize + 4.0f); 

        fUserList->GetFont(&initialFont);
        initialFont.SetSize(initialUserListSize);
        fUserList->SetFont(&initialFont, B_FONT_SIZE);
        
        fTopicView->GetFont(&initialFont);
        initialFont.SetSize(initialChatLogSize);
        fTopicView->SetFont(&initialFont, B_FONT_SIZE);
        fTopicView->TextView()->SetFontAndColor(&initialFont, B_FONT_SIZE);


       // 5. Layout Architecture using Adjustable Split Panes
        BSplitView* mainSplitter = new BSplitView(B_HORIZONTAL, 5.0f);
        
        // Each box is in a RoundedFrame (rounded corners; see the Rounded Edges setting)
        RoundedFrame* topicFrame   = new RoundedFrame(fTopicView);
        RoundedFrame* chatFrame    = new RoundedFrame(fChatContainer, 0.0f);   // the views inside have their own margin
        RoundedFrame* channelFrame = new RoundedFrame(channelScroll);
        RoundedFrame* userFrame    = new RoundedFrame(userScroll);
        RoundedFrame* inputFrame   = new RoundedFrame(fInputControl);
        fRoundFrames.push_back(topicFrame);
        fRoundFrames.push_back(chatFrame);
        fRoundFrames.push_back(channelFrame);
        fRoundFrames.push_back(userFrame);
        fRoundFrames.push_back(inputFrame);

        BView* centerStackView = BLayoutBuilder::Group<>(B_VERTICAL, 5)
            .Add(topicFrame, 0.0)         
            .Add(chatFrame, 1.0)     
            .View();

        mainSplitter->AddChild(channelFrame, 0.16f);  
        mainSplitter->AddChild(centerStackView, 0.73f); 
        mainSplitter->AddChild(userFrame, 0.11f);     

        // the wallpaper is one picture across the three panes and the input row
        gWall.canvas = mainSplitter;
        gWall.panes[0] = fChannelTree;
        gWall.panes[1] = fUserList;
        gWall.bars[0].control = fTopicView;
        gWall.bars[1].control = fInputControl;
        gWall.below = inputFrame;

        channelFrame->SetExplicitPreferredSize(BSize(130, B_SIZE_UNLIMITED)); 
        userFrame->SetExplicitPreferredSize(BSize(110, B_SIZE_UNLIMITED));    

        BLayoutBuilder::Group<>(this, B_VERTICAL, 5)
            // 2 pixels more at the right: the window's resize corner reaches into the input box's
            // corner; the user list ends there too, so they line up
            .SetInsets(10, 10, 12, 10)
            .Add(mainSplitter, 1.0) 
            .AddGroup(B_HORIZONTAL, 5, 0.0) 
                .Add(fIconToggleButton, 0.0) //  Places the layout-safe toggle button here
                .Add(inputFrame, 1.0)     
            .End();
        ApplyRoundedEdges();




        // 6. Initialize State Properties
        fChannelTree->SetSelectionMessage(new BMessage('slch'));
        fActiveBufferItem = nullptr;        
        fLiberaThread = -1;
        fOftcThread = -1;
        fLiberaSocket = nullptr;
        fOftcSocket = nullptr;
        fCurrentServerNode = nullptr;
        
        if (!cfg.servers.empty()) {
            fMyNick = cfg.servers[0].nick.c_str();
        } else {
            // High-precision clock backup fallback to generate matching unique IDs anywhere
            srand(static_cast<unsigned int>(real_time_clock_usecs()));
            int randomSuffix = 1000 + (rand() % 9000);
            fMyNick.SetToFormat("HaikuIRCUser%d", randomSuffix);
        }
        
        // 7. Process Automatic Startup Connections instantly
        for (int32 i = 0; i < fChannelTree->CountItems(); i++) {
            ServerTreeItem* srvNode = dynamic_cast<ServerTreeItem*>(fChannelTree->ItemAt(i));
            if (srvNode != nullptr) {
                bool triggerConnect = false;
                size_t idx = srvNode->GetIndex();

                // Check the configuration storage location based on the server node classification type
                if (srvNode->IsCustom()) {
                    if (idx < cfg.customServers.size()) {
                        triggerConnect = cfg.customServers[idx].autoConnect;
                    }
                } else {
                    if (idx < cfg.servers.size()) {
                        triggerConnect = cfg.servers[idx].autoConnect;
                    }
                }

                if (triggerConnect) {
                    ConnectToServer(srvNode);
                }
            }
        }              
    }




	
	void Show()
	{
	    // 1. Allow the base Haiku window engine to map layout sub-containers first
	    BWindow::Show();
	
	    // 2. DYNAMIC BACKGROUND INITIALIZATION ON BOOT
	    if (fCustomChatLog != nullptr) {
	        std::string targetServerName = "";
	
	        // If a server is actively highlighted on launch, grab its name
	        if (fCurrentServerNode != nullptr) {
	            targetServerName = fCurrentServerNode->Text();
	        } 
	        // Fallback: If nothing is selected yet, default to the first server in the tree
	        else if (fChannelTree != nullptr && fChannelTree->CountItems() > 0) {
	            ServerTreeItem* firstServer = dynamic_cast<ServerTreeItem*>(fChannelTree->ItemAt(0));
	            if (firstServer != nullptr) {
	                targetServerName = firstServer->Text();
	            }
	        }
	
	        // Apply background matching configurations
	        if (!targetServerName.empty()) {
	            bool found = false;
	            for (size_t i = 0; i < cfg.servers.size(); i++) {
	                if (cfg.servers[i].name == targetServerName) {
	                    if (!cfg.servers[i].backgroundImagePath.empty()) {
	                        fCustomChatLog->SetBackgroundImage(PictureToShow(cfg.servers[i]));
	                        fCustomChatLog->SetBackgroundDimming(cfg.servers[i].backgroundOpacity);
	                    }
	                    found = true;
	                    break;
	                }
	            }
	            if (!found) {
	                for (size_t i = 0; i < cfg.customServers.size(); i++) {
	                    if (cfg.customServers[i].name == targetServerName) {
	                        if (!cfg.customServers[i].backgroundImagePath.empty()) {
	                            fCustomChatLog->SetBackgroundImage(PictureToShow(cfg.customServers[i]));
	                            fCustomChatLog->SetBackgroundDimming(cfg.customServers[i].backgroundOpacity);
	                        }
	                        break;
	                    }
	                }
	            }
	        }
	    }
	    
	    // --- ADD THE LOOKUP BLOCK ---
	    size_t activeIdx = (size_t)selectedConfig;
	    ServerConfig* activeSrv = nullptr;
	    if (activeIdx < cfg.servers.size()) {
	        activeSrv = &cfg.servers[activeIdx];
	    } else {
	        size_t customIdx = activeIdx - cfg.servers.size();
	        if (customIdx < cfg.customServers.size()) {
	            activeSrv = &cfg.customServers[customIdx];
	        }
	    }
	
	    // 3. Trigger the high-performance engine swap pass after the initial draw cycle
	    bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;
		if (drawEngineActive) { 
	        BMessage initDrawMsg(MSG_TOGGLE_CUSTOM_DRAW);
	        initDrawMsg.AddBool("initial_boot_pass", true);
	        this->PostMessage(&initDrawMsg);
	    }
	    
	    if (fCustomChatLog != nullptr && fCurrentServerNode == nullptr) {
	        // Force the custom chat view to repaint itself with our default graphic
	        fCustomChatLog->Invalidate(); 
	    }
	    
	    
	}


    int32 GetServerIndexFromNode(BStringItem* node);

    ~CricketWindow() {
        delete fWallpaperRunner;
        fWallpaperRunner = nullptr;
        delete fDesktopRunner;
        fDesktopRunner = nullptr;
        delete fMoveSettle;
        fMoveSettle = nullptr;
        gWall.canvas = nullptr;
        gWall.below = nullptr;
        gWall.panes[0] = gWall.panes[1] = nullptr;
        gWall.bars[0].control = gWall.bars[1].control = nullptr;
        // 0. Stop DCC first: cancels transfers and removes the router port mappings.
        if (gDccManager != nullptr) {
            gDccManager->Shutdown();
            if (gDccManager->Lock())
                gDccManager->Quit();
            gDccManager = nullptr;
        }
        delete fDccFilePanel;
        fDccFilePanel = nullptr;

        // 1. Prepare the custom sign-off message payload
        BString quitPayload;
        {
            // The reason, then the program and version in brackets, as the Linux version sends it
            BString reason(cfg.quitMessage.c_str());
            reason.Trim();
            if (reason.Length() > 0)
                quitPayload << "QUIT :" << reason << " [" << AppInfo::VERSION_STRING << "]\r\n";
            else
                quitPayload << "QUIT :[" << AppInfo::VERSION_STRING << "]\r\n";
        }

        std::vector<std::pair<thread_id, BNetEndpoint*>> shutdownSnapshot;
        
        Lock();
        for (auto const& [serverNode, socketPtr] : fServerSockets) {
            if (socketPtr != nullptr) {
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(serverNode)];
                if (activeSslHandle != nullptr) {
                    ssize_t written = SSL_write(activeSslHandle, quitPayload.String(), quitPayload.Length());
                    if (cfg.debugEnable) {
                        printf("[DEBUG_QUIT] [%s] SSL_write wrote %ld of %d bytes: %s",
                               serverNode->Text(), (long)written, quitPayload.Length(), quitPayload.String());
                    }
                } else {
                    ssize_t written = socketPtr->Send(quitPayload.String(), quitPayload.Length());
                    if (cfg.debugEnable) {
                        printf("[DEBUG_QUIT] [%s] socket Send wrote %ld of %d bytes: %s",
                               serverNode->Text(), (long)written, quitPayload.Length(), quitPayload.String());
                    }
                }

                // Half-close the write side now, instead of a full close a moment later:
                // if there's still unread inbound data sitting in this socket's receive
                // buffer when we hard-close it (very likely -- the reader thread is still
                // alive and other users' traffic/PINGs keep arriving), the kernel sends a
                // RST instead of a clean FIN, and that RST discards the QUIT bytes we just
                // wrote before the peer ever sees them. Closing only the write side lets
                // the QUIT go out as a proper FIN without racing that unread data.
                int rawFd = gServerRawSockets.count(static_cast<void*>(serverNode)) > 0
                                ? gServerRawSockets[static_cast<void*>(serverNode)] : -1;
                if (rawFd >= 0) {
                    shutdown(rawFd, SHUT_WR);
                }

                thread_id tid = (fServerThreads.count(serverNode) > 0) ? fServerThreads[serverNode] : -1;
                shutdownSnapshot.push_back({tid, socketPtr});
            }
        }
        Unlock();

        // Give the networking hardware a brief moment to flush the QUIT strings out
        snooze(50000); // 50ms

        // 2. Disconnect all sockets to tell the threads to drop out of their loops
        for (auto const& [tid, socketPtr] : shutdownSnapshot) {
            if (socketPtr != nullptr) {
                socketPtr->Close();
            }
        }

        // Give the background worker threads a quick window to wake up and close on their own
        snooze(50000); // 50ms

        // 3. FORCE KILL STUBBORN THREADS: Completely breaks any deadlocks
        for (auto const& [tid, socketPtr] : shutdownSnapshot) {
            if (tid >= 0) {
                // If the thread is still alive and didn't close gracefully, kill it instantly!
                // This stops it from trapping wait_for_thread in a deadlock.
                thread_info info;
                if (get_thread_info(tid, &info) == B_OK) {
                    kill_thread(tid); 
                }
            }
        }

        // 4. Clean up memory collections safely now that threads are guaranteed dead
        for (auto const& [key, listPtr] : fChannelUsers) {
            delete listPtr;
        }

        // Flush command history string allocations out of the heap database safely on application close
        fHistoryList.MakeEmpty(); 

        // 5. Force the application process to instantly terminate and leave the Deskbar
        be_app->PostMessage(B_QUIT_REQUESTED); 
}




	//  Updated method signature to accept 3 arguments, resolving the compiler mismatch
	void DisplayBanListDialog(ServerTreeItem* serverContext, BString channelName, BObjectList<BString, true>* harvestList)
	{
	    if (serverContext == nullptr) return;
	
	    BRect windowFrame(0, 0, 450, 300);
	    BRect screenFrame = Frame();
	    windowFrame.OffsetTo(
	        screenFrame.left + (screenFrame.Width() - windowFrame.Width()) / 2,
	        screenFrame.top + (screenFrame.Height() - windowFrame.Height()) / 2
	    );
	
	    BWindow* banWin = new BWindow(windowFrame, (BString("Bans: ") << channelName).String(), 
	                                 B_TITLED_WINDOW, B_NOT_RESIZABLE | B_NOT_ZOOMABLE);
	
	    BView* panel = new BView(banWin->Bounds(), "banPanel", B_FOLLOW_ALL, B_WILL_DRAW);
	    panel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
	    banWin->AddChild(panel);
	
	    BTextView* titleText = new BTextView(BRect(15, 10, 435, 35), "title", BRect(0,0,420,20), B_FOLLOW_ALL, B_WILL_DRAW);
	    titleText->SetText((BString("Active ban mask protocols running in ") << channelName << ":").String());
	    titleText->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
	    titleText->MakeEditable(false);
	    titleText->MakeSelectable(false);
	    panel->AddChild(titleText);
	
	    BListView* banListView = new BListView(BRect(15, 40, 435, 220), "banListWidget", B_SINGLE_SELECTION_LIST);
	    
	    // ==================== REPOPULATE WITH MULTI-SERVER SECURE DATA ====================
	    if (harvestList != nullptr) {
	        for (int32 i = 0; i < harvestList->CountItems(); i++) {
	            BString* storedMask = harvestList->ItemAt(i);
	            if (storedMask != nullptr) {
	                banListView->AddItem(new BStringItem(storedMask->String()));
	            }
	        }
	        delete harvestList; 
	    }
	    // ===================================================================================
	
	    //  Wrap the list view inside a scroll view container with a vertical scroll bar
	    BScrollView* scrollView = new BScrollView("banListScroll", banListView, 
	                                              B_FOLLOW_LEFT | B_FOLLOW_TOP, 
	                                              0,      // Flags (0 is default)
	                                              false,  // Horizontal scroll bar (false = no)
	                                              true);  // Vertical scroll bar (true = yes)
	    
	    // Add the scroll view to the panel instead of adding the list view directly
	    panel->AddChild(scrollView);
	
	
	    BButton* closeBtn = new BButton(BRect(245, 260, 330, 285), "close", "Close", new BMessage(B_QUIT_REQUESTED));
	    BButton* unbanBtn = new BButton(BRect(340, 260, 435, 285), "unban", "Remove Ban", new BMessage(MSG_CONTEXT_UNBAN_SUBMIT));
	    
	    closeBtn->SetTarget(banWin);
	    unbanBtn->SetTarget(this);
	
	    // Bind the unban target parameters securely to the context server pointer
	    BMessage* unbanPayload = new BMessage(MSG_CONTEXT_UNBAN_SUBMIT);
	    unbanPayload->AddString("target_channel", channelName);
	    unbanPayload->AddPointer("window_ref", banWin);
	    unbanPayload->AddPointer("server_context", serverContext); // Ensures unban cases can find the matching socket!
	    unbanBtn->SetMessage(unbanPayload);
	
	    panel->AddChild(closeBtn);
	    panel->AddChild(unbanBtn);
	
	    banWin->Show();
	}
	
	
	// The chat view of every channel is kept while another channel is shown (the custom view keeps
	// the lines of all channels, the BTextView engine has a view of its own for each channel).
	// A switch then only adds what arrived while the channel was out of view.
	struct ChatPane {
		BView* scroll;
		BTextView*   text;
		int32        bytes;      // how much of the channel's text the view holds (-1 = nothing yet)
		int32        fontSize;
		int32        colorGen;
	};

	static bigtime_t TimingNow() { return system_time(); }
	static bool TimingOn() {
		static int on = -1;
		if (on < 0) on = (getenv("CRICKET_TIMING") != nullptr) ? 1 : 0;
		return on == 1;
	}
	static void TimingLog(const char* what, bigtime_t since) {
		if (TimingOn())
			fprintf(stderr, "[SWITCH] %-28s %6.2f ms\n", what, (system_time() - since) / 1000.0);
	}

	bool ChatEngineIsCustom() {
		size_t idx = (size_t)selectedConfig;
		if (idx < cfg.servers.size()) return cfg.servers[idx].useCustomDrawFunction;
		size_t customIdx = idx - cfg.servers.size();
		if (customIdx < cfg.customServers.size()) return cfg.customServers[customIdx].useCustomDrawFunction;
		return cfg.useCustomDrawFunction;
	}

	int32 ChatFontSizeForSelected() {
		size_t idx = (size_t)selectedConfig;
		if (idx < cfg.servers.size()) return cfg.servers[idx].chatLogFontSize;
		size_t customIdx = idx - cfg.servers.size();
		if (customIdx < cfg.customServers.size()) return cfg.customServers[customIdx].chatLogFontSize;
		return cfg.chatLogFontSize;
	}

	void ApplyChatColors(ChatPane& pane) {
		rgb_color bg = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
		rgb_color fg = ui_color(B_DOCUMENT_TEXT_COLOR);
		pane.text->SetViewColor(bg);
		pane.text->SetLowColor(bg);
		pane.text->SetFontAndColor(nullptr, 0, &fg);
		pane.scroll->SetViewColor(bg);
		pane.scroll->SetLowColor(bg);
		pane.colorGen = fChatColorGen;
	}

	// Rounded Edges on or off (live): the frames, the borders of the chat scroll views, the text boxes
	void ApplyRoundedEdges() {
		std::vector<FlatScrollView*> views = FlatScrollViews();
		for (size_t i = 0; i < views.size(); i++)
			views[i]->Apply();
		for (size_t i = 0; i < fRoundFrames.size(); i++)
			fRoundFrames[i]->Apply();
		if (fTopicView) fTopicView->Invalidate();
		if (fInputControl) fInputControl->Invalidate();
		WallpaperChanged();
	}

	// The BTextView engine's view for this channel, put in place of the one shown.
	ChatPane* EnsureChatPane(BStringItem* node) {
		if (node == nullptr || fChatContainer == nullptr) return nullptr;

		auto it = fChatPanes.find(node);
		if (it == fChatPanes.end()) {
			ChatPane fresh;
			fresh.text = new BTextView("chat_log");
			fresh.text->MakeEditable(false);
			fresh.text->SetStylable(true);
			BFont f;
			fresh.text->GetFont(&f);
			f.SetSize(ChatFontSizeForSelected());
			fresh.text->SetFont(&f, B_FONT_SIZE);
			fresh.scroll = new FlatScrollView("scroll_chat", fresh.text, B_DOCUMENT_BACKGROUND_COLOR, false, RoundedFrame::kPad);
			fresh.bytes = -1;
			fresh.fontSize = ChatFontSizeForSelected();
			fresh.colorGen = -1;
			it = fChatPanes.insert(std::make_pair(node, fresh)).first;
			ApplyChatColors(it->second);
		}
		ChatPane* pane = &it->second;

		if (fChatLog != pane->text) {
			BView* oldScroll = fChatLog ? fChatLog->Parent() : nullptr;
			BLayout* layout = fChatContainer->GetLayout();
			bool wasShown = (oldScroll != nullptr && oldScroll->Parent() == fChatContainer);
			if (wasShown && layout != nullptr) layout->RemoveView(oldScroll);

			// A view that belongs to no channel (the first one, or a closed channel's) is let go
			bool owned = false;
			for (auto p = fChatPanes.begin(); p != fChatPanes.end(); ++p)
				if (p->second.text == fChatLog) owned = true;
			if (!owned && oldScroll != nullptr) {
				oldScroll->RemoveSelf();
				delete oldScroll;
			}

			fChatLog = pane->text;
			if (wasShown && layout != nullptr) layout->AddView(pane->scroll);
		}
		if (pane->colorGen != fChatColorGen) ApplyChatColors(*pane);
		return pane;
	}

	void DropChatPane(BStringItem* node) {
		auto it = fChatPanes.find(node);
		if (it == fChatPanes.end()) return;
		ChatPane pane = it->second;
		fChatPanes.erase(it);
		if (pane.text == fChatLog) {
			pane.text->SetText("");      // still on screen: let go of it at the next switch
			return;
		}
		pane.scroll->RemoveSelf();
		delete pane.scroll;
	}

	// The shown channel's view is brought up to date with its text. Only the text that arrived since
	// the last time is parsed and added; the whole text only when the view has none of it.
	void RebuildActiveChannelBuffer() {
		fIsLoadingHistory = true;
		if (fActiveBufferItem == nullptr || !fChatLog || !fCustomChatLog) {
			fIsLoadingHistory = false;
			return;
		}
		const bigtime_t t0 = TimingNow();

		BStringItem* node = fActiveBufferItem;
		const bool custom = ChatEngineIsCustom();
		const int32 fontSize = ChatFontSizeForSelected();
		const BString& history = fTextBuffers[node];
		const int32 length = history.Length();

		ChatPane* pane = nullptr;
		int32 have;
		if (custom) {
			fCustomChatLog->SetActiveChannel(node);
			have = fCustomChatLog->RenderedBytes(node);
			if (have >= 0 && fCustomChatLog->RenderedFontSize(node) != fontSize) have = -1;
		} else {
			pane = EnsureChatPane(node);
			have = pane ? pane->bytes : -1;
		}

		if (have < 0 || have > length) {
			// Nothing of it in the view, or the text was cleared or replaced: start over
			if (custom) fCustomChatLog->RemoveLinesFor(node);
			else if (pane) pane->text->SetText("");
			have = 0;
		}

		int32 startSearch = have;
		if (length > have) {
			if (custom) fCustomChatLog->BeginBulk();
			else DisableUpdates();

			while (startSearch < length) {
				int32 nextNewline = history.FindFirst("\n", startSearch);
				if (nextNewline == B_ERROR) break;

				BString singleLine;
				history.CopyInto(singleLine, startSearch, nextNewline - startSearch);
				this->RenderLineWithoutCaching(node, singleLine);
				startSearch = nextNewline + 1;
			}

			if (custom) fCustomChatLog->EndBulk();
			else EnableUpdates();
		}

		if (custom) {
			fCustomChatLog->SetRendered(node, startSearch, fontSize);
			fCustomChatLog->Invalidate();
		} else if (pane) {
			pane->bytes = startSearch;
			pane->fontSize = fontSize;
		}
		TimingLog(custom ? "rebuild (custom view)" : "rebuild (text view)", t0);
		fIsLoadingHistory = false;
	}

	// After a line was added live to the shown channel: the view holds the text up to its end again
	void NoteLiveRendered(BStringItem* node, int32 previousLength, int32 newLength) {
		if (ChatEngineIsCustom()) {
			if (fCustomChatLog && fCustomChatLog->RenderedBytes(node) == previousLength)
				fCustomChatLog->SetRendered(node, newLength, fCustomChatLog->RenderedFontSize(node));
		} else {
			auto it = fChatPanes.find(node);
			if (it != fChatPanes.end() && it->second.bytes == previousLength && it->second.text == fChatLog)
				it->second.bytes = newLength;
		}
	}

	void RenderLineWithoutCaching(BStringItem* itemNode, BString text) {
	    if (!text.EndsWith("\n")) text << "\n";
	    if (!fChatLog || !fCustomChatLog) return;
	
	    // Fetch the context-driven active server config
	    size_t activeIdx = (size_t)selectedConfig;
	    ServerConfig* activeSrv = nullptr;
	    
	    if (activeIdx < cfg.servers.size()) {
	        activeSrv = &cfg.servers[activeIdx];
	    } else {
	        size_t customIdx = activeIdx - cfg.servers.size();
	        if (customIdx < cfg.customServers.size()) {
	            activeSrv = &cfg.customServers[customIdx];
	        }
	    }
	
	    // Determine the precise baseline font size for this stream layer
	    int32 targetChatFontSize = activeSrv ? activeSrv->chatLogFontSize : cfg.chatLogFontSize;
	
	    // Prepare Font Variations using the contextual target scale
	    BFont regularChatFont;
	    fChatLog->GetFont(&regularChatFont);
	    regularChatFont.SetSize(targetChatFontSize);
	
	    BFont boldChatFont = regularChatFont;
	    boldChatFont.SetFace(B_BOLD_FACE);
	
	    BFont urlLinkFont = regularChatFont;
	    urlLinkFont.SetFace(B_UNDERSCORE_FACE);
	
	    // Define explicit, adaptive colors matching Haiku global UI preferences
	    rgb_color textColor = ui_color(B_DOCUMENT_TEXT_COLOR);     
	    rgb_color hyperlinkColor = {51, 153, 255, 255}; 
	
	    // Find Positions
	    int32 openingBracketIdx = text.FindFirst("<");
	    int32 closingBracketIdx = text.FindFirst("> ");
	    int32 urlStartIdx = text.IFindFirst("http://");
	    if (urlStartIdx == B_ERROR) urlStartIdx = text.IFindFirst("https://");
	
        // =========================================================================
        // PROACTIVE STRUCTURAL FIX: EXPANDED MEMORY LAYOUT ALLOCATION
        // =========================================================================
        // Boost bounds to 32 to handle heavy multi-link traffic rows easily
        int32 maxRuns = 32;
        size_t arraySize = sizeof(text_run_array) + (sizeof(text_run) * (maxRuns - 1));
        
        // Use calloc instead of malloc to guarantee all fields are cleanly zeroed out 
        text_run_array* runArray = (text_run_array*)calloc(1, arraySize);
        
        if (runArray != nullptr) {
            int32 runCount = 0;

            // RULE 0: Start of line is always Regular
            runArray->runs[runCount].offset = 0;
            runArray->runs[runCount].font = regularChatFont;
            runArray->runs[runCount].color = textColor;
            runCount++;

            // =========================================================================
            // CHRONOLOGICAL LEFT-TO-RIGHT PARSING STATE ENGINE
            // =========================================================================
            int32 currentResetOffset = -1;

            // 1. NICKNAME BOLDING BLOCK (<Nick>)
            if (openingBracketIdx != B_ERROR && closingBracketIdx != B_ERROR && openingBracketIdx < closingBracketIdx) {
                if (openingBracketIdx > 0 && runCount < maxRuns) {
                    runArray->runs[runCount].offset = openingBracketIdx;
                    runArray->runs[runCount].font = boldChatFont;
                    runArray->runs[runCount].color = textColor;
                    runCount++;
                } else if (openingBracketIdx == 0) {
                    // Explicitly configure every attribute of slot 0 to avoid garbage values
                    runArray->runs[0].offset = 0;
                    runArray->runs[0].font = boldChatFont;
                    runArray->runs[0].color = textColor;
                }

                // Schedule a reset to regular text right after the closing bracket "> "
                currentResetOffset = closingBracketIdx + 2;
            } else {
                currentResetOffset = 0;
            }

            // =========================================================================
            // 2. MULTI-LINK CHRONOLOGICAL URL LOOP INJECTION ENGINE
            // =========================================================================
            int32 currentSearchPos = 0;

            while (runCount < maxRuns) {
                int32 nextUrlStart = text.IFindFirst("http://", currentSearchPos);
                int32 nextHttpsStart = text.IFindFirst("https://", currentSearchPos);

                int32 activeUrlStart = B_ERROR;
                if (nextUrlStart != B_ERROR && nextHttpsStart != B_ERROR) {
                    activeUrlStart = (nextUrlStart < nextHttpsStart) ? nextUrlStart : nextHttpsStart;
                } else if (nextUrlStart != B_ERROR) {
                    activeUrlStart = nextUrlStart;
                } else {
                    activeUrlStart = nextHttpsStart;
                }

                if (activeUrlStart == B_ERROR) break;

                // A. Apply scheduled text reset before the link
                if (currentResetOffset != -1 && activeUrlStart > currentResetOffset && runCount < maxRuns) {
                    runArray->runs[runCount].offset = currentResetOffset;
                    runArray->runs[runCount].font = regularChatFont;
                    runArray->runs[runCount].color = textColor;
                    runCount++;
                    currentResetOffset = -1;
                }

                // B. Apply URL styling directly at its starting boundary
                if (runCount < maxRuns) {
                    runArray->runs[runCount].offset = activeUrlStart;
                    runArray->runs[runCount].font = urlLinkFont;
                    runArray->runs[runCount].color = hyperlinkColor;
                    runCount++;
                    currentResetOffset = -1;
                }

                // C. Find link termination boundary
                int32 urlEndIdx = text.FindFirst(" ", activeUrlStart);
                if (urlEndIdx == B_ERROR) urlEndIdx = text.FindFirst("\n", activeUrlStart);
                if (urlEndIdx == B_ERROR) urlEndIdx = text.Length();
                
                if (urlEndIdx <= text.Length()) {
                    currentResetOffset = urlEndIdx;
                }

                currentSearchPos = urlEndIdx;
            }

            // 3. FINAL RESIDUAL TEXT STYLE RESET APPLICATION
            if (currentResetOffset != -1 && currentResetOffset <= text.Length() && runCount < maxRuns) {
                runArray->runs[runCount].offset = currentResetOffset;
                runArray->runs[runCount].font = regularChatFont;
                runArray->runs[runCount].color = textColor;
                runCount++;
            }

            runArray->count = runCount;
            // =========================================================================

	
	        // --- Route to the active view layer constraints ---
	        bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;
	        if (drawEngineActive) { 
	            // Pass incoming itemNode directly to preserve multi-room isolation routes
	            fCustomChatLog->AddStyledLine(itemNode, text, runArray);
	        } else {
	            int32 textLength = fChatLog->TextLength();
	            fChatLog->Select(textLength, textLength);
	            fChatLog->Insert(text.String(), runArray);
	        }
	        
	        free(runArray);
	    } else {
	        // Fallback insertion route if system out of memory
	        bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;
	        if (drawEngineActive) { 
	            fCustomChatLog->AddStyledLine(itemNode, text, nullptr);
	        } else {
	            int32 textLength = fChatLog->TextLength();
	            fChatLog->Select(textLength, textLength);
	            fChatLog->Insert(text.String());
	        }
	    }
	}



private:

//@Menus
	void ShowContextMenu(BPoint screenPoint, BListItem* item) {
		
		size_t activeIdx = (size_t)selectedConfig;
	    ServerConfig* activeSrv = nullptr;
	    if (activeIdx < cfg.servers.size()) {
	        activeSrv = &cfg.servers[activeIdx];
	    } else {
	        size_t customIdx = activeIdx - cfg.servers.size();
	        if (customIdx < cfg.customServers.size()) {
	            activeSrv = &cfg.customServers[customIdx];
	        }
	    }
		
	    if (item == nullptr) return; // Safety check
	    
	    // 1. Channel menu logic
	    ChannelTreeItem* chanItem = dynamic_cast<ChannelTreeItem*>(item);
	    if (chanItem != nullptr) {
	        BPopUpMenu* menu = new BPopUpMenu("ChannelOptions", false, false);

	        // Buffers that are not IRC channels (private chats, DCC chats) can only be removed
	        {
	            const char firstChar = chanItem->Text()[0];
	            if (firstChar != '#' && firstChar != '&' && firstChar != '!' && firstChar != '+') {
	                BMessage* onlyRemoveMsg = new BMessage('rmch');
	                onlyRemoveMsg->AddPointer("channel_item", chanItem);
	                menu->AddItem(new BMenuItem("Remove Channel", onlyRemoveMsg));
	                menu->SetTargetForItems(this);
	                RoundMenus::BeginPopup(menu, screenPoint);
	                menu->Go(screenPoint, true, true, true);
	                return;
	            }
	        }
	        
	        BString label = chanItem->IsAutoJoin() ? "Disable Auto-Join" : "Enable Auto-Join";
	        BMessage* toggleMsg = new BMessage(MSG_TOGGLE_AUTOJOIN);
	        toggleMsg->AddPointer("chan_item", chanItem); 
	        menu->AddItem(new BMenuItem(label.String(), toggleMsg));
	        
        // Hides the join, part and quit lines of this channel only
        BMessage* hideJoinPartMsg = new BMessage(MSG_TOGGLE_HIDE_JOINPART);
        hideJoinPartMsg->AddPointer("chan_item", chanItem);
        BMenuItem* hideJoinPartItem = new BMenuItem("Hide Channel Status Messages", hideJoinPartMsg);
        {
            ServerTreeItem* chanServer = dynamic_cast<ServerTreeItem*>(fChannelTree->Superitem(chanItem));
            BString chanName(chanItem->Text());
            int32 chanTag = chanName.FindFirst(" [");
            if (chanTag != B_ERROR) chanName.Truncate(chanTag);
            chanName.Trim();
            if (chanServer != nullptr && ServerHidesStatus(chanServer->Text(), false, chanName.String()))
                hideJoinPartItem->SetMarked(true);
        }
        menu->AddItem(hideJoinPartItem);

	        menu->AddSeparatorItem();
	        
	             // 1. Determine active Operator capability status for this specific channel tab
	        bool iamOperator = false;
	        if (fChannelUsers.count(chanItem) > 0) {
	            BObjectList<UserListItem, true>* userList = fChannelUsers[chanItem];
	            if (userList != nullptr) {
	                for (int32 i = 0; i < userList->CountItems(); i++) {
	                    UserListItem* user = userList->ItemAt(i);
	                    if (user != nullptr && user->Text() != nullptr) {
	                        BString userText(user->Text());
	                        BString cleanUserNick = GetCleanNickname(userText);
	                        
	                        // Check if this row is you, and if it starts with the operator tag
	                        if (fMyNick.ICompare(cleanUserNick) == 0) {
	                            if (userText.StartsWith("@")) {
	                                iamOperator = true;
	                            }
	                            break;
	                        }
	                    }
	                }
	            }
	        }
	        
	        // HIDE COMPLETELY ENFORCEMENT: Only generate and append these items if you are an Operator
	        if (iamOperator) {
	            
	
	            // 2. Channel Modes Controller Window Trigger
	            BMessage* modesWindowMsg = new BMessage(MSG_CONTEXT_SHOW_MODES);
	            modesWindowMsg->AddPointer("chan_item", chanItem);
	            BMenuItem* modesMenuItem = new BMenuItem("Channel Modes...", modesWindowMsg);
	            menu->AddItem(modesMenuItem);
	            
	            // 3. View Channel Ban List Option
	            BMessage* banListMsg = new BMessage(MSG_CONTEXT_SHOW_BANS);
	            banListMsg->AddPointer("chan_item", chanItem);
	            BMenuItem* banListMenuItem = new BMenuItem("View Channel Ban List...", banListMsg);
	            menu->AddItem(banListMenuItem);
	            
	            menu->AddSeparatorItem();
	        }
	
	        // Available to everyone
	        BMessage* removeMsg = new BMessage('rmch'); 
	        removeMsg->AddPointer("channel_item", chanItem);
	        menu->AddItem(new BMenuItem("Remove Channel", removeMsg));
	        
	        menu->SetTargetForItems(this);
	        RoundMenus::BeginPopup(menu, screenPoint);
	        menu->Go(screenPoint, true, true, true);
	        return;
	    }
	
	
	
	    // 2. Server menu logic
	    ServerTreeItem* srvItem = dynamic_cast<ServerTreeItem*>(item);
	    if (srvItem != nullptr) {
	        BPopUpMenu* menu = new BPopUpMenu("ServerOptions", false, false);
	        
	        //  Ensure activeSrv is mapped exactly to the tree item currently being right-clicked,
	        // rather than blindly trusting the global 'selectedConfig' index state!
	        ServerConfig* activeSrv = nullptr;
	        std::string targetServerName = srvItem->Text();
	        
	        for (auto& srv : cfg.servers) {
	            if (srv.name == targetServerName) {
	                activeSrv = &srv;
	                break;
	            }
	        }
	        if (activeSrv == nullptr) {
	            for (auto& srv : cfg.customServers) {
	                if (srv.name == targetServerName) {
	                    activeSrv = &srv;
	                    break;
	                }
	            }
	        }
	
	        bool isConnected = false;
	        if (fServerSockets.find(srvItem) != fServerSockets.end()) {
	            if (fServerSockets[srvItem] != nullptr) {
	                isConnected = true;
	            }
	        }
	
	        if (isConnected) {
	            BMessage* disconnectMsg = new BMessage(MSG_DISCONNECT_SERVER);
	            disconnectMsg->AddPointer("server_item", srvItem);
	            menu->AddItem(new BMenuItem("Disconnect", disconnectMsg));
	        } else {
	            if (srvItem->IsCustom()) {
	                BMessage* connectMsg = new BMessage(MSG_CONNECT_CUSTOM_SERVER);
	                connectMsg->AddPointer("server_item", srvItem);
	                menu->AddItem(new BMenuItem("Connect", connectMsg));
	            } else {
	                uint32 commandMsg = (srvItem == fLiberaNode) ? MSG_CONNECT_LIBERA : MSG_CONNECT_OFTC;
	                menu->AddItem(new BMenuItem("Connect", new BMessage(commandMsg)));
	            }
	        }
	        menu->AddSeparatorItem();
	
	        // Toggle Auto-Connect Option
	        BString toggleConnectLabel = "Auto-Connect on Startup";
	        BMessage* toggleConnectMsg = new BMessage(MSG_TOGGLE_AUTOCONNECT);
	        toggleConnectMsg->AddPointer("server_item", srvItem);
	        BMenuItem* connectMenuItem = new BMenuItem(toggleConnectLabel.String(), toggleConnectMsg);
	        
	        //  Pull directly from activeSrv configuration structural states
	        if (activeSrv != nullptr && activeSrv->autoConnect) {
	            connectMenuItem->SetMarked(true);
	        }
	        menu->AddItem(connectMenuItem);
	
	        // Toggle Auto-Reconnect Option
	        BString toggleReconnectLabel = "Auto-Reconnect on Disconnect";
	        BMessage* toggleReconnectMsg = new BMessage(MSG_TOGGLE_AUTORECONNECT);
	        toggleReconnectMsg->AddPointer("server_item", srvItem);
	        BMenuItem* reconnectMenuItem = new BMenuItem(toggleReconnectLabel.String(), toggleReconnectMsg);
	        
	        //  Pull directly from activeSrv configuration structural states
	        if (activeSrv != nullptr && activeSrv->autoReconnect) {
	            reconnectMenuItem->SetMarked(true);
	        }
	        menu->AddItem(reconnectMenuItem);
	        
	        // Status Messages Suppression Option
	        BString toggleStatusLabel = "Hide All Channel Status Messages";
	        BMessage* toggleStatusMsg = new BMessage(MSG_TOGGLE_HIDE_STATUS);
	        toggleStatusMsg->AddPointer("server_item", srvItem);
	        BMenuItem* statusMenuItem = new BMenuItem(toggleStatusLabel.String(), toggleStatusMsg);
	        
	        //  Pull directly from activeSrv configuration structural states (mapping hideStatusMessages)
	        if (activeSrv != nullptr && activeSrv->hideStatusMessages) {
	            statusMenuItem->SetMarked(true);
	        }
	        menu->AddItem(statusMenuItem); 
	
	
	       	menu->AddSeparatorItem();
	        BMessage* listMsg = new BMessage(MSG_CONTEXT_CHAN_LIST);
	        listMsg->AddPointer("server_item", srvItem);
	        menu->AddItem(new BMenuItem("Channel List", listMsg));
	        menu->AddSeparatorItem();
	        
	
	        BMessage* configMsg = new BMessage(MSG_CONTEXT_CONFIGURE_SERVER);
	        configMsg->AddPointer("server_item", srvItem);
	        menu->AddItem(new BMenuItem("Server Settings...", configMsg));          
	        
	      
	        // Add Server Here 
	        menu->AddSeparatorItem();
	        BMessage* addSrvMsg = new BMessage('adcs'); 
	        menu->AddItem(new BMenuItem("Add Custom Server…", addSrvMsg));
	        
	
	        if (srvItem->IsCustom()) {
	            menu->AddSeparatorItem();
	            BMessage* deleteMsg = new BMessage('dlcs'); 
	            deleteMsg->AddPointer("server_item", srvItem);
	            menu->AddItem(new BMenuItem("Delete Custom Server", deleteMsg));
	        }
	        
	        
	            // About Option
	        menu->AddSeparatorItem();
	        menu->AddItem(new BMenuItem("DCC Transfers\xE2\x80\xA6", new BMessage(MSG_DCC_SHOW_TRANSFERS)));

	        BMessage* aboutMsg = new BMessage(MSG_CONTEXT_ABOUT);
	        menu->AddItem(new BMenuItem("About...", aboutMsg));    
	        
	        menu->SetTargetForItems(this);
	        RoundMenus::BeginPopup(menu, screenPoint);
	        menu->Go(screenPoint, true, true, true);
	    }
	}



	void ConnectToServer(ServerTreeItem* targetNode) {
	    if (targetNode == nullptr) return;
	
	    // 1. Check if this specific server is already connecting/connected
	    if (fServerSockets.count(targetNode) > 0 && fServerSockets[targetNode] != nullptr) {
	        return; 
	    }
	    
	    // =========================================================================
	    //  MANUAL CONNECTION REGISTRATION SESSION STATE RESETTER
	    // =========================================================================
	    // Clear out trailing parameter parameters from a past session before 
	    // launching the worker thread, preventing capabilities lookups from stalling!
	    targetNode->fHasFinalizedCap = false;          // Unlocks the CAP engine gate
	    targetNode->fSASLSuccess = false;              // Resets SASL flag metrics
	    targetNode->fHasIdentifiedThisSession = false; // Unlocks NickServ text backup script
	    targetNode->fUserRequestedDisconnect = false;  // Fresh attempt; nothing pending to suppress

	    if (targetNode->fSupportedCaps.Length() > 0) {
	        targetNode->fSupportedCaps.Truncate(0);    // Flushes old capabilities buffer
	    }
	    
	    if (cfg.debugEnable) {
	        printf("[DEBUG_CONN] [%s] Flushed session state flags for fresh connection pass.\n", targetNode->Text());
	    }
	    // =========================================================================
	   
	    // If nothing is selected yet, make this server root item active
	    if (fActiveBufferItem == nullptr) {
	        fActiveBufferItem = targetNode;
	    }
	
	    // 2. Clear out old historical text errors directly on the targetNode tracking key
	    fTextBuffers[targetNode] = "";
	
	    // Dynamically read the name from the item text for the log buffer echo
	    BString logMessage;
	    logMessage.SetToFormat("Connecting to %s...\n", targetNode->Text());
	    fTextBuffers[targetNode] << logMessage;
	    
	    // Update the screen draw engine if the current node matches the active view focus
	    if (fActiveBufferItem == targetNode && fChatLog != nullptr) {
	        this->RebuildActiveChannelBuffer();
	    }
	
	    // 3. Generate a unique worker name thread label string dynamically
	    BString threadName;
	    threadName.SetToFormat("%sWorker", targetNode->Text());
	    threadName.ReplaceAll(" ", ""); 
	
	    // Spawn the thread and associate it natively inside our index tracker map
	    thread_id newThread = spawn_thread(NetworkLoop, threadName.String(), B_NORMAL_PRIORITY, targetNode);
	    if (newThread >= 0) {
	        fServerThreads[targetNode] = newThread;
	        
	        if (targetNode == fLiberaNode) fLiberaThread = newThread;
	        if (targetNode == fOftcNode)   fOftcThread = newThread;
	
	        resume_thread(newThread);
	    }
	}


	void LogToItemBuffer(BStringItem* itemNode, BString text) {
	    if (itemNode == nullptr) return;
	    
	    // Ensure trailing newline for layout alignment consistency
	    if (!text.EndsWith("\n")) text << "\n";
	    const int32 previousLength = fTextBuffers[itemNode].Length();
	    fTextBuffers[itemNode] << text;
	    
	    // Fire the automatic disk writer hook
	    this->WriteLogToFile(itemNode, text);
	    
	    if (fActiveBufferItem == itemNode) {
	        if (!fChatLog || !fCustomChatLog || !fChatContainer) return;
	
	        // Fetch the context-driven active server config
	        size_t activeIdx = (size_t)selectedConfig;
	        ServerConfig* activeSrv = nullptr;
	        
	        if (activeIdx < cfg.servers.size()) {
	            activeSrv = &cfg.servers[activeIdx];
	        } else {
	            size_t customIdx = activeIdx - cfg.servers.size();
	            if (customIdx < cfg.customServers.size()) {
	                activeSrv = &cfg.customServers[customIdx];
	            }
	        }
	
	        // Determine the precise baseline font size for this active buffer window
	        int32 targetChatFontSize = activeSrv ? activeSrv->chatLogFontSize : cfg.chatLogFontSize;
	
	        // Prepare Font Variations using the contextual target scale
	        BFont regularChatFont;
	        fChatLog->GetFont(&regularChatFont);
	        regularChatFont.SetSize(targetChatFontSize);
	
	        BFont boldChatFont = regularChatFont;
	        boldChatFont.SetFace(B_BOLD_FACE);
	
	        BFont urlLinkFont = regularChatFont;
	        urlLinkFont.SetFace(B_UNDERSCORE_FACE);
	
	        // Define explicit, adaptive colors matching Haiku global UI preferences
	        rgb_color textColor = ui_color(B_DOCUMENT_TEXT_COLOR);     
	        rgb_color hyperlinkColor = {51, 153, 255, 255}; 
	
	        // Find Positions
	        int32 openingBracketIdx = text.FindFirst("<");
	        int32 closingBracketIdx = text.FindFirst("> ");
	        int32 urlStartIdx = text.IFindFirst("http://");
	        if (urlStartIdx == B_ERROR) urlStartIdx = text.IFindFirst("https://");
	
	        // =========================================================================
	        // PROACTIVE STRUCTURAL FIX: EXPANDED MEMORY LAYOUT ALLOCATION
	        // =========================================================================
	        // Boost bounds to 32 to handle heavy multi-link traffic rows easily
	        int32 maxRuns = 32;
	        size_t arraySize = sizeof(text_run_array) + (sizeof(text_run) * (maxRuns - 1));
	        
	        // Use calloc instead of malloc to guarantee all fields are cleanly zeroed out 
	        text_run_array* runArray = (text_run_array*)calloc(1, arraySize);
	        
	        if (runArray != nullptr) {
	            int32 runCount = 0;
	
	            // RULE 0: Start of line is always Regular
	            runArray->runs[runCount].offset = 0;
	            runArray->runs[runCount].font = regularChatFont;
	            runArray->runs[runCount].color = textColor;
	            runCount++;
	
	            // =========================================================================
	            // CHRONOLOGICAL LEFT-TO-RIGHT PARSING STATE ENGINE
	            // =========================================================================
	            int32 currentResetOffset = -1;
	
	            // 1. NICKNAME BOLDING BLOCK (<Nick>)
	            if (openingBracketIdx != B_ERROR && closingBracketIdx != B_ERROR && openingBracketIdx < closingBracketIdx) {
	                if (openingBracketIdx > 0 && runCount < maxRuns) {
	                    runArray->runs[runCount].offset = openingBracketIdx;
	                    runArray->runs[runCount].font = boldChatFont;
	                    runArray->runs[runCount].color = textColor;
	                    runCount++;
	                } else if (openingBracketIdx == 0) {
	                    // Explicitly configure every attribute of slot 0 to avoid garbage values
	                    runArray->runs[0].offset = 0;
	                    runArray->runs[0].font = boldChatFont;
	                    runArray->runs[0].color = textColor;
	                }
	
	                // Schedule a reset to regular text right after the closing bracket "> "
	                currentResetOffset = closingBracketIdx + 2;
	            } else {
	                currentResetOffset = 0;
	            }
	
	            // =========================================================================
	            // 2. MULTI-LINK CHRONOLOGICAL URL LOOP INJECTION ENGINE
	            // =========================================================================
	            int32 currentSearchPos = 0;
	
	            while (runCount < maxRuns) {
	                int32 nextUrlStart = text.IFindFirst("http://", currentSearchPos);
	                int32 nextHttpsStart = text.IFindFirst("https://", currentSearchPos);
	
	                int32 activeUrlStart = B_ERROR;
	                if (nextUrlStart != B_ERROR && nextHttpsStart != B_ERROR) {
	                    activeUrlStart = (nextUrlStart < nextHttpsStart) ? nextUrlStart : nextHttpsStart;
	                } else if (nextUrlStart != B_ERROR) {
	                    activeUrlStart = nextUrlStart;
	                } else {
	                    activeUrlStart = nextHttpsStart;
	                }
	
	                if (activeUrlStart == B_ERROR) break;
	
	                // A. Apply scheduled text reset before the link
	                if (currentResetOffset != -1 && activeUrlStart > currentResetOffset && runCount < maxRuns) {
	                    runArray->runs[runCount].offset = currentResetOffset;
	                    runArray->runs[runCount].font = regularChatFont;
	                    runArray->runs[runCount].color = textColor;
	                    runCount++;
	                    currentResetOffset = -1;
	                }
	
	                // B. Apply URL styling directly at its starting boundary
	                if (runCount < maxRuns) {
	                    runArray->runs[runCount].offset = activeUrlStart;
	                    runArray->runs[runCount].font = urlLinkFont;
	                    runArray->runs[runCount].color = hyperlinkColor;
	                    runCount++;
	                    currentResetOffset = -1;
	                }
	
	                // C. Find link termination boundary
	                int32 urlEndIdx = text.FindFirst(" ", activeUrlStart);
	                if (urlEndIdx == B_ERROR) urlEndIdx = text.FindFirst("\n", activeUrlStart);
	                if (urlEndIdx == B_ERROR) urlEndIdx = text.Length();
	                
	                if (urlEndIdx <= text.Length()) {
	                    currentResetOffset = urlEndIdx;
	                }
	
	                currentSearchPos = urlEndIdx;
	            }
	
	            // 3. FINAL RESIDUAL TEXT STYLE RESET APPLICATION
	            if (currentResetOffset != -1 && currentResetOffset <= text.Length() && runCount < maxRuns) {
	                runArray->runs[runCount].offset = currentResetOffset;
	                runArray->runs[runCount].font = regularChatFont;
	                runArray->runs[runCount].color = textColor;
	                runCount++;
	            }
	
	            runArray->count = runCount;
	            // =========================================================================

	
	            // --- Direct View Data Routing (No View Swapping Overhead inside Data Loops!) ---
	            bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;
	            if (drawEngineActive) { 
	                fCustomChatLog->SetActiveChannel(fActiveBufferItem);
	                fCustomChatLog->AddStyledLine(itemNode, text, runArray); 
	                
	                // Repaint immediately in real time
	                fCustomChatLog->InvalidateLayout();
	                fCustomChatLog->Invalidate();
	            } else {
	                int32 textLength = fChatLog->TextLength();
	                fChatLog->Select(textLength, textLength);
	                fChatLog->Insert(text.String(), runArray);
	            }
	            
	            free(runArray);
	        } else {
	            // Fallback insertion route if system out of memory
	            bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;
	            if (drawEngineActive) { 
	                fCustomChatLog->SetActiveChannel(fActiveBufferItem);
	                fCustomChatLog->AddStyledLine(itemNode, text, nullptr);
	                fCustomChatLog->InvalidateLayout();
	                fCustomChatLog->Invalidate();
	            } else {
	                int32 textLength = fChatLog->TextLength();
	                fChatLog->Select(textLength, textLength);
	                fChatLog->Insert(text.String());
	            }
	        }
	        NoteLiveRendered(itemNode, previousLength, fTextBuffers[itemNode].Length());
	    }
	}






	BStringItem* FindServerLogNode(ServerTreeItem* serverNode) {
        if (!serverNode) return nullptr;                
        return static_cast<BStringItem*>(serverNode);
    }


    ChannelTreeItem* FindChannelNode(ServerTreeItem* serverNode, BString channelName) {
        if (!serverNode) return nullptr;
        for (int32 i = 0; i < fChannelTree->CountItemsUnder(serverNode, true); i++) {
            // CAST TO OUR NEW TYPE:
            ChannelTreeItem* item = dynamic_cast<ChannelTreeItem*>(fChannelTree->ItemUnderAt(serverNode, true, i));
            if (item && BString(item->Text()).ICompare(channelName) == 0) {
                return item;
            }
        }
        return nullptr;
    }
    
    
	void UpdateUserAwayState(ChannelTreeItem* chanNode, const char* nickname, bool isAway) {
	    if (!chanNode || fChannelUsers.find(chanNode) == fChannelUsers.end() || fChannelUsers[chanNode] == nullptr) {
	        return;
	    }
	
	    BObjectList<UserListItem, true>* users = fChannelUsers[chanNode];
	    BString cleanSearchNick = nickname;
	    cleanSearchNick.Trim();
	
	    for (int32 i = 0; i < users->CountItems(); i++) {
	        UserListItem* item = users->ItemAt(i);
	        if (item != nullptr) {
	            BString itemTxt = item->Text();
	            itemTxt.Trim();
	
	            int32 prefixCount = 0;
	            while (prefixCount < itemTxt.Length()) {
	                char c = itemTxt.ByteAt(prefixCount);
	                if (c == '~' || c == '&' || c == '%' || c == '@' || c == '+') {
	                    prefixCount++;
	                } else {
	                    break;
	                }
	            }
	            if (prefixCount > 0) {
	                itemTxt.Remove(0, prefixCount);
	            }
	
	            // If we find our target user inside the persistent cache array, toggle the flag!
	            if (itemTxt == cleanSearchNick) {
	                item->SetAway(isAway);
	
	                // --- LIVE INDIVIDUAL ROW REPAINT ---
	                if (fActiveBufferItem == chanNode) {
	                    int32 uiCount = fUserList->CountItems();
	                    for (int32 uiIdx = 0; uiIdx < uiCount; uiIdx++) {
	                        UserListItem* uiUser = dynamic_cast<UserListItem*>(fUserList->ItemAt(uiIdx));
	                        if (uiUser != nullptr) {
	                            BString uiItemTxt = uiUser->Text();
	                            while (uiItemTxt.StartsWith("~") || uiItemTxt.StartsWith("&") || 
	                                   uiItemTxt.StartsWith("%") || uiItemTxt.StartsWith("@") || 
	                                   uiItemTxt.StartsWith("+")) {
	                                uiItemTxt.Remove(0, 1);
	                            }
	
	                            if (uiItemTxt == cleanSearchNick) {
	                                uiUser->SetAway(isAway);
	                                fUserList->InvalidateItem(uiIdx); // Redraw just this single row frame!
	                                break;
	                            }
	                        }
	                    }
	                }
	                break; 
	            }
	        }
	    }
	}


	void RefreshUserListUI() {
	    if (fActiveBufferItem != nullptr && BString(fActiveBufferItem->Text()).StartsWith("#")) {
	        
	        while (fUserList->CountItems() > 0) {
	            delete fUserList->RemoveItem((int32)0);
	        }
	
	        if (fChannelUsers.find(fActiveBufferItem) != fChannelUsers.end()) {
	            BObjectList<UserListItem, true>* users = fChannelUsers[fActiveBufferItem];
	            if (users != nullptr) {
	                
	                BFont userListFont;
	                fUserList->GetFont(&userListFont);
	                userListFont.SetSize(cfg.userListFontSize);
	
	                for (int32 i = 0; i < users->CountItems(); i++) {
	                    UserListItem* cachedItem = users->ItemAt(i);
	                    if (cachedItem != nullptr) {
	                        // Read away status directly from our typed memory list object
	                        bool userIsAway = cachedItem->IsAway();
	
	                        // Instantiate our custom visual item class
	                        UserListItem* newUserItem = new UserListItem(cachedItem->Text(), userIsAway);
	                        fUserList->AddItem(newUserItem);
	                        newUserItem->Update(fUserList, &userListFont);
	                    }
	                }
	                
	                fUserList->SortItems(SortUsersByRank);
	                fUserList->InvalidateLayout();
	                fUserList->Invalidate();
	            }
	        }
	    }
	}


	static std::string base64_encode(const std::string& in) {
	    std::string out;
	    int val = 0, valb = -6;
	    for (unsigned char c : in) {
	        val = (val << 8) + c;
	        valb += 8;
	        while (valb >= 0) {
	            out.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(val >> valb) & 0x3F]);
	            valb -= 6;
	        }
	    }
	    if (valb > -6) out.push_back("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((val << 8) >> (valb + 8)) & 0x3F]);
	    while (out.size() % 4) out.push_back('=');
	    return out;
	}


  void ParseAndDisplayIRC(BString line, ServerTreeItem* contextServer) {   	
	
	    // 1. Absolute Null Check
	    if (contextServer == nullptr) return;	    
	    
    // =========================================================================
    // BRICK-WALL INTERCEPT ENGINE (ZERO-PARSING DEPENDENCY)
    // =========================================================================
    BString cleanRawLine = line;
    cleanRawLine.ToLower();

    // 1. Double-check if the phrase literally originated from NickServ / Network Services
    bool isFromNickServ = (cleanRawLine.FindFirst("nickserv!") != B_ERROR && 
                          (cleanRawLine.FindFirst(" notice ") != B_ERROR || cleanRawLine.FindFirst(" privmsg ") != B_ERROR));

    if (isFromNickServ) {
        // Resolve your server profile configurations directly within this standalone scope
        std::string targetServerName = contextServer->Text();
        bool foundProfile = false;
        ServerConfig* resolvedProfile = nullptr;

        for (auto& srv : cfg.servers) {
            if ( srv.name == targetServerName) { resolvedProfile = &srv; foundProfile = true; break; }
        }
        if (!foundProfile) {
            for (auto& srv : cfg.customServers) {
                if (srv.name  == targetServerName) { resolvedProfile = &srv; break; }
            }
        }

        if (resolvedProfile != nullptr && resolvedProfile->useCertFP) {
            
            // --- NEW: THE HARD FLOOD-GATE BLOCKER ---
            // If we already activated the blocker gate for this connection session pass, 
            // instantly drop ALL subsequent lines coming from NickServ silently!
            if (contextServer->fHasIdentifiedThisSession) {
                if (cfg.debugEnable) printf("[DEBUG_CERTFP] [%s] Dropping trailing NickServ line fragment natively.\n", contextServer->Text());
                return;
            }
            // ----------------------------------------

            // 2. Look for the exact character patterns NickServ uses when demanding identification
            bool isLiteralChallenge = (cleanRawLine.FindFirst("identify") != B_ERROR || 
                                       cleanRawLine.FindFirst("authenticate") != B_ERROR ||
                                       cleanRawLine.FindFirst("registered and protected") != B_ERROR ||
                                       cleanRawLine.FindFirst("access list") != B_ERROR);

            if (isLiteralChallenge) {
                if (cfg.debugEnable) printf("[DEBUG_CERTFP] [%s] Master Interceptor caught true NickServ prompt! Muting line.\n", contextServer->Text());

                // Post a clean, professional network authentication status line to the server tab
                BString certfpNotice = "--- [Authentication] Certificate authentication (CertFP) is active. Muting service identification prompts.\n";
                LogToItemBuffer(FindServerLogNode(contextServer), certfpNotice);
                
                contextServer->fHasIdentifiedThisSession = true; // Engage flood gate blocker
                return; 
            }
        }
    }
    // ========================================================================= 
	
	    // Multi-Server Pointer Validation Check
	    // Scan the tree layout container to confirm this pointer address still actually exists
	    bool isPointerValid = false;
	    int32 totalTreeItems = fChannelTree->CountItems();
	    
	    for (int32 i = 0; i < totalTreeItems; ++i) {
	        if (fChannelTree->ItemAt(i) == static_cast<BListItem*>(contextServer)) {
	            isPointerValid = true;
	            break;
	        }
	    }
	
	    // If the pointer is dangling or orphaned from an old connection state, drop it safely
	    if (!isPointerValid) {
	        return; 
	    }    	
	    
	    line.ReplaceAll("\r", "");
	    line.ReplaceAll("\n", ""); // Safe to clean network markers; we append gracefully later
	
	    if (line.Length() == 0 || line.StartsWith("PING")) return;
	
	    // =========================================================================
	    //  IRCv3 TAG STRIPPER (Handles server-time prefixes seamlessly)
	    // =========================================================================
	    BString msgTags = "";
	    if (line.StartsWith("@")) {
	        int32 firstSpace = line.FindFirst(" ");
	        if (firstSpace != B_ERROR) {
	            // Isolate the tags block into 'msgTags' if you want to parse timestamps later
	            line.CopyInto(msgTags, 0, firstSpace);
	            
	            // Cleanly slice the tags off the front of the active processing line
	            line.Remove(0, firstSpace + 1);
	            line.Trim();
	        }
	    }
	    // =========================================================================
	
	    BString prefix = "", command = "", trailing = "";
	    int32 trailingIdx = line.FindFirst(" :");
	    if (trailingIdx != B_ERROR) {
	        line.CopyInto(trailing, trailingIdx + 2, line.Length() - trailingIdx - 2);
	        line.Truncate(trailingIdx);
	    }
	
	    int32 firstSpace = line.FindFirst(" ");
	    if (line.StartsWith(":")) {
	        line.CopyInto(prefix, 1, firstSpace - 1);
	        line.Remove(0, firstSpace + 1);
	        firstSpace = line.FindFirst(" ");
	    }
	    if (firstSpace != B_ERROR) {
	        line.CopyInto(command, 0, firstSpace);
	        line.Remove(0, firstSpace + 1);
	    } else {
	        command = line;
	    }
 
      
        // Live MODE & Channel Feature Syncer (RPL_CHANNELMODEIS / MODE Handler)
        if (command == "324" || command == "MODE") {
            // FIX 1: Abort processing if context background socket server is completely missing 
            if (contextServer == nullptr) {
                return;
            }

            // RENAMED to prevent scope conflict/shadowing with the user list room tracker!
            BString dialogTargetChannel = ""; 
            BString activeFlags = "";
            BString tokenTrail = "";
            BString channelKey = "";
            BString channelLimit = "";

            if (command == "324") {
                // RPL_CHANNELMODEIS Format: :server 324 yournick #channel +flags [args]
                BString payload = line;
                payload.Trim();
                
                int32 firstSpace = payload.FindFirst(" ");
                if (firstSpace != B_ERROR) {
                    payload.Remove(0, firstSpace + 1); // Skip past yournick
                    
                    int32 secondSpace = payload.FindFirst(" ");
                    if (secondSpace != B_ERROR) {
                        payload.CopyInto(dialogTargetChannel, 0, secondSpace);
                        
                        BString remaining = "";
                        payload.CopyInto(remaining, secondSpace + 1, payload.Length() - (secondSpace + 1));
                        remaining.Trim();

                        // Isolate flags string from any trailing parameter args
                        int32 thirdSpace = remaining.FindFirst(" ");
                        if (thirdSpace == B_ERROR) {
                            activeFlags = remaining;
                        } else {
                            remaining.CopyInto(activeFlags, 0, thirdSpace);
                            remaining.CopyInto(tokenTrail, thirdSpace + 1, remaining.Length() - (thirdSpace + 1));
                            tokenTrail.Trim();
                        }
                    }
                }
            } 
            else if (command == "MODE") {
                // Format: :nick!user@host MODE #channel +m [args]
                dialogTargetChannel = line;
                dialogTargetChannel.Trim();
                
                int32 lineSpace = dialogTargetChannel.FindFirst(" ");
                if (lineSpace != B_ERROR) {
                    dialogTargetChannel.Truncate(lineSpace);
                }
                
                // For a live MODE command broadcast, parameters are appended in the 'trailing' or extra args context
                activeFlags = trailing;
                activeFlags.Trim();
                
                int32 flagSpace = activeFlags.FindFirst(" ");
                if (flagSpace != B_ERROR) {
                    activeFlags.CopyInto(tokenTrail, flagSpace + 1, activeFlags.Length() - (flagSpace + 1));
                    activeFlags.Truncate(flagSpace);
                    tokenTrail.Trim();
                }
            }

            // =========================================================================
            // DATA-DRIVEN TOKEN LAYER ENGINE: Extract key/limit arguments dynamically
            // =========================================================================
            if (activeFlags.Length() > 0 && tokenTrail.Length() > 0) {
                bool addingMode = true;
                int32 currentTokenIdx = 0;

                for (int32 i = 0; i < activeFlags.Length(); i++) {
                    char modeChar = activeFlags[i];
                    if (modeChar == '+') { addingMode = true; continue; }
                    if (modeChar == '-') { addingMode = false; continue; }

                    // Check if this specific character expects an argument token on this network
                    bool expectsParam = (contextServer->fTypeAModes.FindFirst(modeChar) != B_ERROR) ||
                                        (contextServer->fTypeBModes.FindFirst(modeChar) != B_ERROR) ||
                                        (addingMode && contextServer->fTypeCModes.FindFirst(modeChar) != B_ERROR);

                    if (expectsParam) {
                        // Isolate and pop the next available space-separated word parameter out of the trail
                        BString paramWord = "";
                        int32 nextSpace = tokenTrail.FindFirst(" ", currentTokenIdx);
                        
                        if (nextSpace == B_ERROR) {
                            tokenTrail.CopyInto(paramWord, currentTokenIdx, tokenTrail.Length() - currentTokenIdx);
                            currentTokenIdx = tokenTrail.Length();
                        } else {
                            tokenTrail.CopyInto(paramWord, currentTokenIdx, nextSpace - currentTokenIdx);
                            currentTokenIdx = nextSpace + 1;
                        }
                        paramWord.Trim();

                        // Map extracted word parameters to our dialog inputs securely
                        if (paramWord.Length() > 0) {
                            if (modeChar == 'k') {
                                channelKey = paramWord;
                            } else if (modeChar == 'l') {
                                channelLimit = paramWord;
                            }
                        }
                    }
                }
            }

            // Sync the states up to the checkbox view container smoothly
            if (fActiveModesDialog != nullptr && fActiveModesChannel == dialogTargetChannel) {
                bool hasM = (activeFlags.FindFirst("m") != B_ERROR);
                bool hasS = (activeFlags.FindFirst("s") != B_ERROR);
                bool hasI = (activeFlags.FindFirst("i") != B_ERROR);
                bool hasT = (activeFlags.FindFirst("t") != B_ERROR);
                bool hasN = (activeFlags.FindFirst("n") != B_ERROR);
                bool hasC = (activeFlags.FindFirst("c") != B_ERROR);

                // Pass the live extracted key and limit text parameters cleanly
                fActiveModesDialog->UpdateCheckedStates(
                    hasM, hasS, hasI, hasT, hasN, hasC,
                    channelKey.Length() > 0 ? channelKey.String() : nullptr,
                    channelLimit.Length() > 0 ? channelLimit.String() : nullptr
                );
            }
        }






	// @JOIN
     // Catch Successful Join actions (Handles Us AND Other Users)
    if (command == "JOIN") {
        if (contextServer == nullptr) {
            return;
        }

        BString channelJoined = trailing.Length() > 0 ? trailing : line;
        
        channelJoined.Trim();
        channelJoined.ReplaceAll(" ", "");
        
        BString userWhoJoined = prefix;
        int32 exclamIdx = userWhoJoined.FindFirst("!");
        if (exclamIdx != B_ERROR) userWhoJoined.Truncate(exclamIdx);
        
        
	       // WILDCARD IGNORE FUNCTION 
            
	       if (userWhoJoined.Length() > 0 && !contextServer->fRuntimeIgnoreList.empty()) {
	           bool shouldDrop = false;
	           for (const auto& ignoredNick : contextServer->fRuntimeIgnoreList) {
	               if (MatchWildcard(userWhoJoined.String(), ignoredNick.c_str())) {
	                   shouldDrop = true;
	                   break;
	               }
	           }
	           if (shouldDrop) {
	               return; // SILENTLY DROP PACKET PAYLOAD MESSAGES
	           }
	       }
        
        std::string targetServerName = contextServer->Text();
        bool foundServerInConfig = false;
        size_t resolvedIndex = 0;
        bool resolvedIsCustom = false;
        const bool hideStatusOnThisServer = ServerHidesStatus(contextServer->Text(), false, channelJoined.String());

        for (size_t i = 0; i < cfg.servers.size(); i++) {
            if (cfg.servers[i].name == targetServerName) {
                resolvedIndex = i;
                resolvedIsCustom = false;
                                foundServerInConfig = true;
                break;
            }
        }
        if (!foundServerInConfig) {
            for (size_t i = 0; i < cfg.customServers.size(); i++) {
                if (cfg.customServers[i].name == targetServerName) {
                    resolvedIndex = i;
                    resolvedIsCustom = true;
                    foundServerInConfig = true;
                    break;
                }
            }
        }

        ChannelTreeItem* chanNode = FindChannelNode(contextServer, channelJoined);
        if (!chanNode) {
            ChannelTreeItem* newChanNode = new ChannelTreeItem(channelJoined.String(), 
                                                               resolvedIndex, 
                                                               resolvedIsCustom);

            fChannelTree->AddUnder(newChanNode, contextServer); 
            fChannelTree->Expand(contextServer);
            
            LogToItemBuffer(newChanNode, BString("--- Joined channel ") << channelJoined << "\n");
            fChannelUsers[newChanNode] = new BObjectList<UserListItem, true>(20);
            
            // =========================================================================
            //  AUTOMATED INCOMING JOIN VIEW FOCUS LOCK
            // =========================================================================
            // Automatically snaps view focus to this room if it matches typed target!
            bool shouldGrabFocus = (contextServer == fCurrentServerNode);
            
            if (!fPendingFocusChannel.IsEmpty() && fPendingFocusServer == contextServer) {
                if (channelJoined.ICompare(fPendingFocusChannel) == 0) {
                    shouldGrabFocus = true;
                    fPendingFocusChannel.Truncate(0); // Clear the pending cache
                    fPendingFocusServer = nullptr;
                }
            }

            if (shouldGrabFocus) {
                fActiveBufferItem = newChanNode;
                
                int32 itemIdx = fChannelTree->IndexOf(static_cast<BListItem*>(newChanNode));
                if (itemIdx != B_ERROR) {
                    fChannelTree->Select(itemIdx); // Highlights the row visually in sidebar list drawer
                }
                
                if (fCustomChatLog != nullptr) {
                    fCustomChatLog->SetActiveChannel(fActiveBufferItem);
                }
                
                // CLEANED: Avoid double-deletions on fUserList items since they are direct tracking pointers
                while (fUserList->CountItems() > 0) {
                    fUserList->RemoveItem((int32)0);
                }
                
                fTopicView->SetText(BString("Joined ") << channelJoined << ". Awaiting topic payload...");
                
                RefreshUserListUI(); 
                if (fUserList != nullptr) {
                    fUserList->InvalidateLayout();
                    fUserList->Invalidate();
                }
            }
            // =========================================================================
            
            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
            int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];
            
            if (activeSslHandle != nullptr && activeFd >= 0) {
                BString syncWho; syncWho << "WHO " << channelJoined << "\r\n";
                SSL_write(activeSslHandle, syncWho.String(), syncWho.Length());
            } else {
                BNetEndpoint* activeSocket = GetActiveSocket(contextServer);
                if (activeSocket != nullptr) {
                    BString syncWho; syncWho << "WHO " << channelJoined << "\r\n";
                    activeSocket->Send(syncWho.String(), syncWho.Length());
                }
            }

            
        } else {
            // Someone else joined a channel we are already in!
            if (fChannelUsers[chanNode] != nullptr) {
                bool userExists = false;
                for (int32 i = 0; i < fChannelUsers[chanNode]->CountItems(); i++) {
                    BString itemTxt = fChannelUsers[chanNode]->ItemAt(i)->Text();
                    if (itemTxt.StartsWith("@") || itemTxt.StartsWith("+")) itemTxt.Remove(0, 1);
                    if (itemTxt == userWhoJoined) { userExists = true; break; }
                }
                
                if (!userExists) {
                    fChannelUsers[chanNode]->AddItem(new UserListItem(userWhoJoined.String(), false));
                    
                    if (!hideStatusOnThisServer) {
                        LogToItemBuffer(chanNode, BString("--> ") << userWhoJoined << " has joined " << channelJoined << "\n");
                    }
                    
                    if (fActiveBufferItem == chanNode) {
                        RefreshUserListUI();
                        if (fUserList != nullptr) {
                            fUserList->Invalidate();
                        }
                    }

                    // ==================== LIVE AUTO-OP INTERCEPTOR ====================
                    bool shouldAutoOp = false;

                    // 1. Check existing temporary/timed auto-ops (match by nickname)
                    for (int32 i = 0; i < fAutoOpList.CountItems(); i++) {
                        BString* storedNick = fAutoOpList.ItemAt(i);
                        if (storedNick != nullptr && *storedNick == userWhoJoined) {
                            shouldAutoOp = true;
                             if (cfg.debugEnable) printf("[Cricket Debug] Timed Auto-OP triggered for user: %s\n", userWhoJoined.String());
                            break;
                        }
                    }

                    // 2. Check new dynamic permanent auto-ops (match by nick, channel, and server instance)
                    if (!shouldAutoOp) {
                        for (int32 i = 0; i < fPermanentOpList.CountItems(); i++) {
                            PermanentOpRule* rule = fPermanentOpList.ItemAt(i);
                            if (rule != nullptr && 
                                rule->fNick == userWhoJoined && 
                                rule->fChannel == channelJoined && 
                                rule->fServer == contextServer) {
                                
                                shouldAutoOp = true;
                                 if (cfg.debugEnable) printf("[Cricket Debug] Permanent Auto-OP triggered for user: %s on channel: %s\n", 
                                       userWhoJoined.String(), channelJoined.String());
                                break;
                            }
                        }
                    }

                    if (shouldAutoOp) {
                        SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                        int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];
                        
                        if (activeSslHandle != nullptr && activeFd >= 0) {
                            BString autoOpPayload; autoOpPayload << "MODE " << channelJoined << " +o " << userWhoJoined << "\r\n";
                            SSL_write(activeSslHandle, autoOpPayload.String(), autoOpPayload.Length());
                        } else {
                            BNetEndpoint* activeSocket = GetActiveSocket(contextServer);
                            if (activeSocket != nullptr) {
                                BString autoOpPayload; autoOpPayload << "MODE " << channelJoined << " +o " << userWhoJoined << "\r\n";
                                activeSocket->Send(autoOpPayload.String(), autoOpPayload.Length());
                            }
                        }
                    }
                    // ==================================================================

                }
            }
        }
        return;
    }

    
        // =========================================================================
        // HANDLER FOR NUMERIC 042: RPL_YOURID (Unique Connection Hash)
        // =========================================================================
        if (command == "042") {
            if (contextServer == nullptr) return;

            // Incoming Format: :server 042 YourNick 1ABCDE234 :unique ID
            // 'line' contains: "YourNick 1ABCDE234"
            // 'trailing' contains: "unique ID"

            BString idPayload = line;
            idPayload.Trim();

            BString uniqueID = "";
            int32 spaceIdx = idPayload.FindFirst(" ");
            if (spaceIdx != B_ERROR) {
                // Isolate the unique ID hash token following nickname
                idPayload.CopyInto(uniqueID, spaceIdx + 1, idPayload.Length() - (spaceIdx + 1));
                uniqueID.Trim();
            } else {
                uniqueID = "UNKNOWN"; // Fallback safety
            }

            // Reconstruct a clean, informative notification string
            BString idNotice;
            idNotice.SetToFormat("--> Session Assigned: Unique ID '%s' (%s)\n", uniqueID.String(), trailing.String());

            // Route it directly to server's active logging destination
            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, idNotice);
            } else {
                LogToItemBuffer(fActiveBufferItem, idNotice);
            }
            return;
        }

    
    
         // =========================================================================
        // HANDLER FOR NUMERIC 005: RPL_ISUPPORT (Server Features List)
        // =========================================================================
        if (command == "005") {
            if (contextServer == nullptr) return;

            // Incoming Format: :server 005 YourNick NICKLEN=30 CHANMODES=I,k,l :are supported by this server
            // 'line' contains: "YourNick NICKLEN=30 CHANMODES=I,k,l ..."
            // 'trailing' contains: "are supported by this server"

            BString featuresPayload = line;
            featuresPayload.Trim();

            BString featuresOnly = "";
            int32 spaceIdx = featuresPayload.FindFirst(" ");
            if (spaceIdx != B_ERROR) {
                // Isolate the feature tokens following nickname string
                featuresPayload.CopyInto(featuresOnly, spaceIdx + 1, featuresPayload.Length() - (spaceIdx + 1));
                featuresOnly.Trim();
            }

            // Fallback safety if the line parsing yielded an empty feature block
            if (featuresOnly.Length() == 0) {
                featuresOnly = "Default capabilities";
            }

            // --- CORRECTED HAIKU BSTRING::SPLIT LOOP ---
            // 1. First include <StringList.h> at the top of cricket.cpp if you haven't yet.
            BStringList tokens;
            
            // Haiku splits directly into a string list container, dropping empty elements
            if (featuresOnly.Split(" ", true, tokens)) {
                int32 tokenCount = tokens.CountStrings();
                
                for (int32 i = 0; i < tokenCount; ++i) {
                    BString singleToken = tokens.StringAt(i);
                    
                    int32 eqIdx = singleToken.FindFirst("=");
                    if (eqIdx != B_ERROR) {
                        BString key, value;
                        singleToken.CopyInto(key, 0, eqIdx);
                        singleToken.CopyInto(value, eqIdx + 1, singleToken.Length() - (eqIdx + 1));
                        
                        // Example: Cache maximum nick length supported by Libera or OFTC
                        if (key == "NICKLEN") {
                            // contextServer->fMaxNickLength = atoi(value.String());
                        }
                    }
                }
            }

            // Reconstruct a perfectly formatted status line showcasing what was actually received
            BString supportNotice;
            supportNotice.SetToFormat("--> Server Features: %s (%s)\n", featuresOnly.String(), trailing.String());

            // Route the completed features notice straight into server's status log tab
            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, supportNotice);
            } else {
                LogToItemBuffer(fActiveBufferItem, supportNotice);
            }
            return;
        }


    
    
            // =========================================================================
        // HANDLER FOR NUMERIC 396: RPL_HOSTHIDDEN (Cloaked Hostname Update)
        // =========================================================================
        if (command == "396") {
            if (contextServer == nullptr) return;

            // Incoming Format: :server 396 YourNick user/cloakedhost :is now hidden host
            // 'line' contains: "YourNick user/cloakedhost"
            // 'trailing' contains: "is now hidden host (set by services.)"

            BString hostPayload = line;
            hostPayload.Trim();

            BString hiddenHost = "";
            int32 spaceIdx = hostPayload.FindFirst(" ");
            if (spaceIdx != B_ERROR) {
                // Isolate the cloaked hostname parameter following nickname
                hostPayload.CopyInto(hiddenHost, spaceIdx + 1, hostPayload.Length() - (spaceIdx + 1));
                hiddenHost.Trim();
            } else {
                hiddenHost = "user/cloaked"; // Structural fallback
            }

            // Reconstruct a perfectly formatted, clear, unclipped status notification line
            BString cloakedNotice;
            cloakedNotice.SetToFormat("--> Network Security: '%s' %s\n", hiddenHost.String(), trailing.String());

            // Route the completed string straight into server's status log tab
            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, cloakedNotice);
            } else {
                LogToItemBuffer(fActiveBufferItem, cloakedNotice);
            }
            return;
        }

    
    
    
  
        // =========================================================================
        // HANDLER FOR INCOMING KNOCK ALERTS (Numeric 710 For Channel Operators)
        // =========================================================================
        if (command == "710") {
            BString targetChannel = "";
            BString knockerNick = "";
            
            // Raw line contains: "YourNick #channel knocker!user@host"
            BString lineData(line);
            lineData.Trim();
            
            // 1. Strip own nickname (the first token)
            int32 firstSpace = lineData.FindFirst(" ");
            if (firstSpace != B_ERROR) {
                BString remainder;
                lineData.CopyInto(remainder, firstSpace + 1, lineData.Length() - (firstSpace + 1));
                remainder.Trim();
                
                // 2. Extract the channel (the second token)
                int32 secondSpace = remainder.FindFirst(" ");
                if (secondSpace != B_ERROR) {
                    remainder.CopyInto(targetChannel, 0, secondSpace);
                    
                    // 3. Extract the knocker identity (the third token)
                    BString knockerIdentity;
                    remainder.CopyInto(knockerIdentity, secondSpace + 1, remainder.Length() - (secondSpace + 1));
                    knockerIdentity.Trim();
                    
                    // Isolate nickname from hostmask
                    int32 nickEnd = knockerIdentity.FindFirst("!");
                    if (nickEnd != B_ERROR) {
                        knockerIdentity.CopyInto(knockerNick, 0, nickEnd);
                    } else {
                        knockerNick = knockerIdentity;
                    }
                } else {
                    targetChannel = remainder; // Fallback if line cuts short
                }
            }

            targetChannel.Trim();
            knockerNick.Trim();

            // Format a clean, standard IRC notification string
            BString styledNotice;
            styledNotice << "--> [KNOCK] " << knockerNick << " " << trailing << "\n";

            // Locate the channel node in Haiku UI tree
            ChannelTreeItem* targetedChanNode = nullptr;
            for (int32 i = 0; i < fChannelTree->CountItems(); i++) {
                ChannelTreeItem* item = dynamic_cast<ChannelTreeItem*>(fChannelTree->ItemAt(i));
                if (item != nullptr && BString(item->Text()).ICompare(targetChannel) == 0) {
                    if (fChannelTree->Superitem(item) == contextServer) {
                        targetedChanNode = item;
                        break;
                    }
                }
            }

            // Route to the specific channel tab if found, otherwise use fallback
            if (targetedChanNode != nullptr) {
                LogToItemBuffer(targetedChanNode, styledNotice);
            } else {
                LogToItemBuffer(fActiveBufferItem, styledNotice);
            }

            // =========================================================================
            // ASYNCHRONOUS BALERT POPUP DISPATCH
            // =========================================================================
            if (knockerNick.Length() > 0 && targetChannel.Length() > 0) {
                BString alertText;
                alertText << "User " << knockerNick << " is knocking on " << targetChannel 
                          << ".\nDo you want to invite them into the channel?";
                
                // Swap B_WARNING_NOTIFICATION with the correct constant B_WARNING_ALERT
                BAlert* knockAlert = new BAlert("Incoming Knock", alertText.String(), "Ignore", "Invite User", 
                    nullptr, B_WIDTH_AS_USUAL, B_WARNING_ALERT);

                    
                // Shortcut: Hitting 'Enter' fires off the Invite button automatically
                knockAlert->SetShortcut(1, B_ENTER);

                // Package target names inside the asynchronous reply tracking payload
                BMessage* replyMessage = new BMessage('hknc'); // Handle KNock Choice
                replyMessage->AddString("knocker", knockerNick);
                replyMessage->AddString("channel", targetChannel);
                
                // Pass a pointer to the active server node context so the response handler knows the origin network
                replyMessage->AddPointer("server_context", contextServer);
                
                // Go(BInvoker) fires the alert independently, fully eliminating deadlocks
                knockAlert->Go(new BInvoker(replyMessage, this));
            }
        }



    
        // =========================================================================
        // HANDLER FOR INCOMING INVITATIONS (Auto-Join Trigger)
        // =========================================================================
        if (command == "INVITE") {
            if (contextServer == nullptr) return;

            // Incoming Format: :OperatorNick!user@host INVITE YourNick :#channel
            BString invitedTarget = line;
            invitedTarget.Trim();
            
            BString targetChannel = trailing;
            targetChannel.Trim();

            if (targetChannel.StartsWith(":")) {
                targetChannel.Remove(0, 1);
                targetChannel.Trim();
            }

            BString activeMyNick = "";
            BString serverText = contextServer->Text();
            
            int32 openBracket = serverText.FindFirst("[");
            int32 closeBracket = serverText.FindFirst("]");
            
            if (openBracket != B_ERROR && closeBracket != B_ERROR && closeBracket > openBracket) {
                serverText.CopyInto(activeMyNick, openBracket + 1, closeBracket - (openBracket + 1));
            } else {
                // If there are no brackets or it's just "Libera", look for spaces
                int32 spacePos = serverText.FindFirst(" ");
                if (spacePos != B_ERROR) {
                    serverText.Truncate(spacePos);
                }
                activeMyNick = serverText;
            }
            activeMyNick.Trim();

            // CRITICAL FALLBACK: If the string parsing yielded a network name instead of a nick,
            // fall back to fMyNick or our known configuration settings
            if (activeMyNick.ICompare("Libera") == 0 || activeMyNick.ICompare("OFTC") == 0 || activeMyNick.Length() == 0) {
                activeMyNick = fMyNick;
            }

            if (cfg.debugEnable) {
                printf("[DEBUG_INVITE] Resolved True Run-time Nick -> Extracted: '%s' | Invited: '%s' | Target: '%s'\n",
                       activeMyNick.String(), invitedTarget.String(), targetChannel.String());
            }

            // Perform the case-insensitive comparison safely
            if (activeMyNick.Length() > 0 && activeMyNick.ICompare(invitedTarget) == 0 && targetChannel.Length() > 0) {
                
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];

                if (activeSslHandle != nullptr) {
                    BString autoJoinNotice;
                    autoJoinNotice.SetToFormat("--> [INVITE] Auto-joining channel '%s'...\n", targetChannel.String());
                    LogToItemBuffer(fActiveBufferItem, autoJoinNotice);

                    BString joinCommand;
                    joinCommand << "JOIN " << targetChannel << "\r\n";
                    
                    SSL_write(activeSslHandle, joinCommand.String(), joinCommand.Length());
                    
                    if (cfg.debugEnable) {
                        printf("[DEBUG OPENSSL] Automated response execution: JOIN written to secure stream for %s\n", targetChannel.String());
                    }
                }
            }
            
        }
    
    
    
        // =========================================================================
        // HANDLER FOR NUMERIC 473: ERR_INVITEONLYCHAN
        // =========================================================================
        if (command == "473") {
            // Numeric 473 structure looks like: :server 473 yournick #channel :Cannot join channel (+i)
            // 'line' holds the parameters following the code: "yournick #channel"
            BString payload = line;
            payload.Trim();

            int32 spaceIdx = payload.FindFirst(" ");
            if (spaceIdx != B_ERROR) {
                BString bouncedChannel = "";
                payload.CopyInto(bouncedChannel, spaceIdx + 1, payload.Length() - (spaceIdx + 1));
                bouncedChannel.Trim();

                // Strip out trailing server comments if present
                int32 commentIdx = bouncedChannel.FindFirst(" ");
                if (commentIdx != B_ERROR) {
                    bouncedChannel.Truncate(commentIdx);
                }

                // =========================================================================
                // OPENSSL MAPPING UPDATE: Lookup secure pipe handle via tracking maps
                // =========================================================================
                // Verify that this server pointer currently possesses a live, active secure handle
                bool serverStillConnected = false;
                Lock();
                if (gServerSslHandles.find(static_cast<void*>(contextServer)) != gServerSslHandles.end()) {
                    serverStillConnected = true;
                }
                Unlock();

                if (serverStillConnected && bouncedChannel.Length() > 0) {
                    // Log notice to the current active chat buffer buffer
                    BString notice;
                    notice.SetToFormat("(!) Network Alert: '%s' is Invite-Only. Prompting for option...\n", bouncedChannel.String());
                    LogToItemBuffer(fActiveBufferItem, notice);

                    // Launch the custom modal notification framework asynchronously
                    // NEW SIGNATURE: Hand over the contextServer pointer token instead of raw activeSocket reference
                    ChannelInviteOnlyWindow* inviteWin = new ChannelInviteOnlyWindow(this, contextServer, bouncedChannel);
                    inviteWin->Show();
                }
            }
           
        }

    
        // =========================================================================
        // HANDLER FOR NUMERIC 475: ERR_BADCHANNELKEY
        // =========================================================================
        if (command == "475") {
            // Numeric 475 structure looks like: :server 475 yournick #channel :Cannot join channel (+k)
            // 'line' holds the parameters following the code: "yournick #channel"
            BString payload = line;
            payload.Trim();

            int32 spaceIdx = payload.FindFirst(" ");
            if (spaceIdx != B_ERROR) {
                BString badChannel = "";
                payload.CopyInto(badChannel, spaceIdx + 1, payload.Length() - (spaceIdx + 1));
                badChannel.Trim();

                // Strip out trailing server comment fragments if present
                int32 commentIdx = badChannel.FindFirst(" ");
                if (commentIdx != B_ERROR) {
                    badChannel.Truncate(commentIdx);
                }

                // =========================================================================
                // OPENSSL MAPPING UPDATE: Lookup secure pipe handle via tracking maps
                // =========================================================================
                // Verify that this server pointer currently possesses a live, active secure handle
                bool serverStillConnected = false;
                Lock();
                if (gServerSslHandles.find(static_cast<void*>(contextServer)) != gServerSslHandles.end()) {
                    serverStillConnected = true;
                }
                Unlock();

                if (serverStillConnected && badChannel.Length() > 0) {
                    // Inform the local room log buffer cleanly
                    BString notice;
                    notice.SetToFormat("(!) Network Alert: '%s' requires an access key. Prompting for password...\n", badChannel.String());
                    LogToItemBuffer(fActiveBufferItem, notice);

                    // Launch the modal password collection dialog framework asynchronously
                    // Hand over contextServer and pass the correct 'badChannel' local variable string
                    ChannelKeyPromptWindow* promptWin = new ChannelKeyPromptWindow(this, contextServer, badChannel);
                    promptWin->Show();
                }
            }
           
        }


		// @needsupdating
        // ERR_ERRONEUSNICKNAME (432): Triggered if an automated nickname assignment is blocked or illegal
        if (command == "432") {
            if (contextServer == nullptr) return;

            BNetEndpoint* activeSocket = GetActiveSocket(contextServer);
            if (activeSocket != nullptr) {
                // Generate a randomized guest name configuration as an emergency fallback
                uint32 randomSeed = static_cast<uint32>(real_time_clock_usecs() & 0xFFFF);
                BString emergencyNick;
                emergencyNick.SetToFormat("Guest%u", (randomSeed % 900) + 100);

                fNickAttempts[contextServer]++; // Advance retry metrics to maintain safety layout structures
                fMyNick = emergencyNick;

                BString nickCmd;
                nickCmd << "NICK " << emergencyNick << "\r\n";
                activeSocket->Send(nickCmd.String(), nickCmd.Length());

                BStringItem* serverLogNode = FindServerLogNode(contextServer);
                BString itemNotice = "--- Illegal or blocked nickname encountered! Falling back onto emergency label: ";
                itemNotice << emergencyNick << "\n";
                LogToItemBuffer(serverLogNode ? serverLogNode : static_cast<BStringItem*>(contextServer), itemNotice);
            }
            return;
        }




          // ==================== HARVEST BAN DATA (367 RPL_BANLIST) ====================
        if (command == "367") {
            // FIX 1: Drop packet immediately if background context server tracking node is dead
            if (contextServer == nullptr) {
                return;
            }

            BString fullParams = line;
            fullParams.Trim();

            // Expected format inside line parameter: "YourNick #channel mask kicker timestamp"
            int32 firstSpace = fullParams.FindFirst(" ");  // End of YourNick
            if (firstSpace != B_ERROR) {
                // FIX 2: Replace unsafe pointer arithmetic string indexing with safe CopyInto bounds
                BString afterNick;
                fullParams.CopyInto(afterNick, firstSpace + 1, fullParams.Length() - (firstSpace + 1));
                afterNick.Trim();

                int32 secondSpace = afterNick.FindFirst(" "); // End of #channel
                if (secondSpace != B_ERROR) {
                    BString maskPart;
                    afterNick.CopyInto(maskPart, secondSpace + 1, afterNick.Length() - (secondSpace + 1));
                    maskPart.Trim();

                    // Isolate just the mask word token before kicker and timestamp spaces
                    int32 thirdSpace = maskPart.FindFirst(" ");
                    if (thirdSpace != B_ERROR) {
                        maskPart.Truncate(thirdSpace);
                    }
                    maskPart.Trim();

                    maskPart.ReplaceAll("\r", "");
                    maskPart.ReplaceAll("\n", "");

                    if (maskPart.Length() > 0) {
                        // FIX 3: PER-SERVER ISOLATED HARVEST CACHING
                        // Instead of a global array, route collected items to a map tracking per contextServer.
                        if (fServerBanHarvests.find(contextServer) == fServerBanHarvests.end()) {
                            fServerBanHarvests[contextServer] = new BObjectList<BString, true>(50);
                        }
                        fServerBanHarvests[contextServer]->AddItem(new BString(maskPart));
                    }
                }
            }
            return;
        }




        // ==================== GENERATE DIALOG (368 RPL_ENDOFBANLIST) ====================
        if (command == "368") {
            if (contextServer == nullptr) return;

            BString targetChannel = line;
            targetChannel.Trim();
            
            int32 firstSpace = targetChannel.FindFirst(" ");
            if (firstSpace != B_ERROR) {
                BString afterNick;
                targetChannel.CopyInto(afterNick, firstSpace + 1, targetChannel.Length() - (firstSpace + 1));
                afterNick.Trim();

                int32 secondSpace = afterNick.FindFirst(" ");
                if (secondSpace != B_ERROR) {
                    afterNick.Truncate(secondSpace);
                }
                targetChannel = afterNick;
            }
            targetChannel.Trim();

            BObjectList<BString, true>* harvestList = nullptr;
            if (fServerBanHarvests.find(contextServer) != fServerBanHarvests.end()) {
                harvestList = fServerBanHarvests[contextServer];
                fServerBanHarvests.erase(contextServer);
            }

            // Fire the global display window 
            DisplayBanListDialog(contextServer, targetChannel, harvestList);

            //  Removed 'delete harvestList;' from here entirely! 
            // The heap pointer is now safely deleted inside the dialog initialization sequence below.
            return;
        }


 
        // Live AWAY Handler: Catches other users changing their status in real-time (Requires CAP REQ)
        if (command == "AWAY") {
            if (contextServer == nullptr) {
                return;
            }

            BString userWhoChanged = prefix;
            int32 exclamIdx = userWhoChanged.FindFirst("!");
            if (exclamIdx != B_ERROR) {
                userWhoChanged.Truncate(exclamIdx);
            }
            userWhoChanged.Trim();

            // If trailing parameter has length, they went away. If empty, they returned.
            bool isNowAway = (trailing.Length() > 0);

            bool uiRefreshNeeded = false;
            
            // Loop through all active channel buffers
            for (auto it = fChannelUsers.begin(); it != fChannelUsers.end(); ++it) {
                ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(it->first);
                if (chanNode != nullptr) {
                    
                    BListItem* superItem = fChannelTree->Superitem(chanNode);
                    
                    // =========================================================================
                    // PRIVATE QUERY ROOT VERIFICATION (REPLACES BROKEN SUPERITEM LOGIC)
                    // =========================================================================
                    if (superItem == nullptr) {
                        bool belongsToThisServer = false;
                        if (chanNode->IsCustom() == contextServer->IsCustom()) {
                            belongsToThisServer = true;
                        }

                        if (belongsToThisServer) {
                            if (BString(chanNode->Text()).ICompare(userWhoChanged) == 0) {
                                if (fActiveBufferItem == chanNode) uiRefreshNeeded = true;
                            }
                        }
                        continue; 
                    }
                    // =========================================================================

                    if (superItem != contextServer) continue;

                    BObjectList<UserListItem, true>* userVector = it->second;
                    if (userVector != nullptr) {
                        for (int32 i = 0; i < userVector->CountItems(); i++) {
                            UserListItem* uiUser = userVector->ItemAt(i);
                            if (uiUser != nullptr) {
                                BString cleanName = GetCleanNickname(uiUser->Text());
                                if (cleanName == userWhoChanged) {
                                    UpdateUserAwayState(chanNode, userWhoChanged.String(), isNowAway);
                                    
                                    if (fActiveBufferItem == chanNode) {
                                        uiRefreshNeeded = true;
                                    }
                                    break; 
                                }
                            }
                        }
                    }
                }
            }

            if (uiRefreshNeeded) {
                //  Force an immediate graphical view repaint pass 
                // to render the color shift or away status icon instantly on screen!
                RefreshUserListUI();
                if (fUserList != nullptr) {
                    fUserList->InvalidateLayout();
                    fUserList->Invalidate();
                }
            }
            return;
        }




   
   
    

        // RPL_UNAWAY (305): Server confirms you are no longer marked away
        if (command == "305") {
            // FIX 1: Strict concurrency safety guard. Drop packet if server tracking node is dead.
            if (contextServer == nullptr) {
                return;
            }
            
            BStringItem* serverLog = FindServerLogNode(contextServer);
            BString notice = "--- Server Notification: You are no longer marked as being away.\n";
            
            // FIX 2: Fallback to the context server node directly rather than the active visual tab
            LogToItemBuffer(serverLog ? serverLog : static_cast<BStringItem*>(contextServer), notice);
            
            // DRY helper updates state across all channels on this specific server instantly
            UpdateMyGlobalAwayState(contextServer, false); // false = active/bright
            return;
        }

        // RPL_NOWAWAY (306): Server confirms you are now successfully marked away
        if (command == "306") {
            // FIX 1: Strict concurrency safety guard. Drop packet if server tracking node is dead.
            if (contextServer == nullptr) {
                return;
            }
    
            BStringItem* serverLog = FindServerLogNode(contextServer);
            BString notice;
            notice << "--- Server Notification: You are now marked as away (" << cfg.awayMessage.c_str() << ").\n";
            
            // FIX 2: Fallback to the context server node directly rather than the active visual tab
            LogToItemBuffer(serverLog ? serverLog : static_cast<BStringItem*>(contextServer), notice);
    
            // DRY helper updates state across all channels on this specific server instantly
            UpdateMyGlobalAwayState(contextServer, true); // true = away/dimmed
            return;
        }



        

        // =========================================================================
        // NUMERIC 433: ERR_NICKNAMEINUSE RESOLVER (STALL PREVENTION GATE)
        // =========================================================================
        if (command == "433") {
            if (contextServer == nullptr) return;

            // Compute and resolve alternate nickname variables out of config
            size_t srvIdx = contextServer->GetIndex();
            bool isCustom = contextServer->IsCustom();
            
            // Track collision attempts to cycle from AltNick1 to AltNick2 safely
            if (fNickAttempts.count(contextServer) == 0) fNickAttempts[contextServer] = 0;
            fNickAttempts[contextServer]++;

            std::string newTargetNick = "";
            if (fNickAttempts[contextServer] == 1) {
                newTargetNick = isCustom ? cfg.customServers[srvIdx].altNick : cfg.servers[srvIdx].altNick;
            } else {
                newTargetNick = isCustom ? cfg.customServers[srvIdx].altNick2 : cfg.servers[srvIdx].altNick2;
            }

            if (!newTargetNick.empty()) {
                BString nickPayload;
                nickPayload << "NICK " << newTargetNick.c_str() << "\r\n";
                
                //  Explicitly chain CAP END to release the new registration hold!
                BString capReleasePayload = "CAP END\r\n";

                // Pull the live background encryption reference handle natively from the map
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];

                if (activeSslHandle != nullptr && activeFd >= 0) {
                    // Send NICK update first
                    SSL_write(activeSslHandle, nickPayload.String(), nickPayload.Length());
                    // Send CAP END immediately after to release the network lock!
                    SSL_write(activeSslHandle, capReleasePayload.String(), capReleasePayload.Length());
                    
                    if (cfg.debugEnable) printf("[DEBUG_CONN] [%s] Nickname collision resolved. Sent fallback NICK & CAP END over OpenSSL.\n", 
                           contextServer->Text());
                } else {
                    // Legacy unmanaged socket fallback path
                    BNetEndpoint* activeSocket = GetActiveSocket(contextServer);
                    if (activeSocket != nullptr) {
                        activeSocket->Send(nickPayload.String(), nickPayload.Length());
                        activeSocket->Send(capReleasePayload.String(), capReleasePayload.Length());
                    }
                }

                BString statusLog;
                statusLog << "--- Nickname in use! Trying alternate identifier: " << newTargetNick.c_str() << "\n";
                LogToItemBuffer(FindServerLogNode(contextServer), statusLog);
            }
            return;
        }




        // RPL_WHOREPLY: Processes bulk channel user attributes (Bypasses trailing chunk limitations)
        if (command == "352") {
            if (contextServer == nullptr) return;

            std::vector<BString> tokens;
            int32 currentPos = 0, nextSpace;
            while ((nextSpace = line.FindFirst(" ", currentPos)) != B_ERROR) {
                BString t; line.CopyInto(t, currentPos, nextSpace - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
                currentPos = nextSpace + 1;
            }
            if (currentPos < line.Length()) {
                BString t; line.CopyInto(t, currentPos, line.Length() - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
            }

            if (tokens.size() >= 7) {
                BString channelTarget  = tokens[1]; 
                BString targetUserNick = tokens[5]; 
                BString flags          = tokens[6]; 

                channelTarget.Trim(); targetUserNick.Trim(); flags.Trim();

                ChannelTreeItem* chanNode = FindChannelNode(contextServer, channelTarget);
                if (chanNode != nullptr) {
                    bool isAway = (flags.FindFirst("G") != B_ERROR);
                    
                    // --- OPTIMIZATION STEP ---
                    // Make sure implementation of UpdateUserAwayState ONLY edits the 
                    // text string inside the userVector item object on the heap, and 
                    // DOES NOT call fUserList->Invalidate() or RefreshUserListUI() here!
                    UpdateUserAwayState(chanNode, targetUserNick.String(), isAway);
                }
            }
            return;
        }








          // RPL_AWAY: Triggered when trying to ping or query an away target user
        if (command == "301") {
            // FIX 1: Drop packet immediately if background context server tracking node is dead
            if (contextServer == nullptr) {
                return;
            }

            // 1. Declare and build the tokens vector explicitly inside this scope
            // FIX 1b: Parse 'line' (args block) instead of 'trailing' (reason block) to capture the nicknames!
            std::vector<BString> tokens;
            int32 currentPos = 0;
            int32 nextSpace;
            
            while ((nextSpace = line.FindFirst(" ", currentPos)) != B_ERROR) {
                BString t;
                line.CopyInto(t, currentPos, nextSpace - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
                currentPos = nextSpace + 1;
            }
            if (currentPos < line.Length()) {
                BString t;
                line.CopyInto(t, currentPos, line.Length() - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
            }

            // 2. Safely verify that we found our tokens
            if (tokens.size() >= 2) {
                BString awayUserNick = tokens[1]; // Index 0 is nick, 1 is the target away nick
                awayUserNick.Trim();

                if (awayUserNick.Length() > 0) {
                    // 3. FIX 2: Step through channels belonging ONLY to this server connection context node!
                    int32 totalTreeItems = fChannelTree->CountItems();
                    for (int32 c = 0; c < totalTreeItems; c++) {
                        BListItem* baseItem = fChannelTree->ItemAt(c);
                        if (baseItem == nullptr) continue;

                        // Enforce rigid server root boundaries
                        if (fChannelTree->Superitem(baseItem) != contextServer) continue;

                        ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(baseItem);
                        if (chanNode != nullptr) {
                            UpdateUserAwayState(chanNode, awayUserNick.String(), true);
                        }
                    }
                }
            }
            return;
        }




         // RPL_WELCOME: Network handshake authentication completed successfully
        if (command == "001") {
            // FIX 1: If contextServer is missing, we must abandon routing to avoid corrupting active tabs
            if (contextServer == nullptr) {
                return; 
            }
            
            // =========================================================================
            //  ENFORCE MASTER VIEW FOCUS LOCK ON VALID SERVER CONTAINER NODE
            // =========================================================================
            // Prevents asynchronous thread focus swaps from breaking screen rendering layouts!
            if (fCurrentServerNode == contextServer) {
                fActiveBufferItem = static_cast<BStringItem*>(contextServer);
                if (fCustomChatLog != nullptr) {
                    fCustomChatLog->SetActiveChannel(fActiveBufferItem);
                }
            }
            // =========================================================================
            
            // Reset nickname collision attempt metrics for this server context instance
            fNickAttempts[contextServer] = 0;

            // --- Parse the official nickname confirmed by the remote server ---
            BString officialNick = "";
            int32 firstParamSpace = line.FindFirst(" ");
            if (firstParamSpace != B_ERROR) {
                BString remainingParams = line;
                remainingParams.Remove(0, firstParamSpace + 1);
                int32 nextParamSpace = remainingParams.FindFirst(" ");
                if (nextParamSpace != B_ERROR) {
                    remainingParams.CopyInto(officialNick, 0, nextParamSpace);
                } else {
                    officialNick = remainingParams;
                }
                officialNick.Trim();
            }

            // --- FIX 2: Map the visual ServerTreeItem node down to its backend Config struct safely ---
            std::string targetServerName = contextServer->Text();
            bool foundServerInConfig = false;
            ServerConfig* resolvedProfile = nullptr;

            for (auto& srv : cfg.servers) {
                if (srv.name == targetServerName) {
                    resolvedProfile = &srv;
                    foundServerInConfig = true;
                    break;
                }
            }
            if (!foundServerInConfig) {
                for (auto& srv : cfg.customServers) {
                    if (srv.name == targetServerName) {
                        resolvedProfile = &srv;
                        foundServerInConfig = true;
                        break;
                    }
                }
            }

            // Sync the official confirmed nick straight to the per-server config slot to prevent global leakage
            if (resolvedProfile != nullptr && officialNick.Length() > 0 && officialNick != "*") {
                resolvedProfile->nick = officialNick.String(); 
                if (cfg.debugEnable) {
                    printf("[DEBUG] 001 Welcome confirmation for %s: Finalized nick as '%s'\n", 
                           resolvedProfile->name.c_str(), resolvedProfile->nick.c_str());
                }
            }

            // =========================================================================
            // RESTORED AUTO-JOIN HANDSHAKE DISPATCH ENGINE (OPENSSL STREAM SYNCHRONIZED)
            // =========================================================================
            // Automatically loop and send JOIN commands safely via active OpenSSL Context
            if (foundServerInConfig && resolvedProfile != nullptr) {
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];

                for (const auto& chan : resolvedProfile->autojoin) {
                    if (chan.empty()) continue;
                    
                    BString joinCommand;
                    joinCommand << "JOIN " << chan.c_str() << "\r\n";
                    
                    if (activeSslHandle != nullptr && activeFd >= 0) {
                        SSL_write(activeSslHandle, joinCommand.String(), joinCommand.Length());
                    } else {
                        BNetEndpoint* activeSocket = GetActiveSocket(contextServer);
                        if (activeSocket != nullptr) {
                            activeSocket->Send(joinCommand.String(), joinCommand.Length());
                        }
                    }
                    
                    if (cfg.debugEnable) {
                        LogDebugStream(contextServer->Text(), "OUTGOING", joinCommand.String(), joinCommand.Length());
                    }
                }

                // =========================================================================
                // NEW: AUTOMATED STARTUP COMMANDS ENGINE (OPENSSL SYNCHRONIZED DISPATCH)
                // =========================================================================
                for (const auto& cmd : resolvedProfile->autocmdlist) {
                    if (cmd.empty()) continue;
                    
                    BString rawCommand(cmd.c_str());
                    rawCommand.Trim();
                    
                    if (rawCommand.Length() == 0) continue;

                    // --- INLINE IRC SLASH COMMAND CONVERSION HOOK ---
                    // Translates convenience slash actions into raw IRC protocol forms
                    if (rawCommand.StartsWith("/")) {
                        rawCommand.Remove(0, 1); // Strip the leading slash
                        
                        if (rawCommand.ICompare("msg ", 4) == 0) {
                            rawCommand.Remove(0, 4); // Strip "msg "
                            
                            int32 firstSpace = rawCommand.FindFirst(" ");
                            if (firstSpace != B_ERROR) {
                                BString targetNick;
                                rawCommand.CopyInto(targetNick, 0, firstSpace);
                                
                                BString msgBody;
                                rawCommand.CopyInto(msgBody, firstSpace + 1, rawCommand.Length() - (firstSpace + 1));
                                
                                rawCommand.SetToFormat("PRIVMSG %s :%s", targetNick.String(), msgBody.String());
                            }
                        }
                    }

                    // Enforce standardized carriage return + line feed network terminator sequences
                    if (!rawCommand.EndsWith("\r\n")) {
                        if (rawCommand.EndsWith("\n")) {
                            rawCommand.Truncate(rawCommand.Length() - 1);
                        }
                        rawCommand.Append("\r\n");
                    }

                    // Network socket stream execution dispatch
                    if (activeSslHandle != nullptr && activeFd >= 0) {
                        SSL_write(activeSslHandle, rawCommand.String(), rawCommand.Length());
                    } else {
                        BNetEndpoint* activeSocket = GetActiveSocket(contextServer);
                        if (activeSocket != nullptr) {
                            activeSocket->Send(rawCommand.String(), rawCommand.Length());
                        }
                    }
                    
                    if (cfg.debugEnable) {
                        LogDebugStream(contextServer->Text(), "OUTGOING", rawCommand.String(), rawCommand.Length());
                    }
                }
            }
            // =========================================================================

            
            // Route structural confirmation status messages down into the correct network view log node
            BStringItem* serverLog = FindServerLogNode(contextServer);
            if (serverLog != nullptr) {
                LogToItemBuffer(serverLog, "--- Connection fully established with network.\n");
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), "--- Connection fully established with network.\n");
            }
            return;
        }





        // RPL_LIST: Individual channel description entry token row
        if (command == "322") { 
            // Server data line parameter syntax: <YourNick> <#Channel> <UserCount> :[Topic Text]
            BString channelName = "";
            BString userCount = "";
            
            int32 firstSpace = line.FindFirst(" ");
            if (firstSpace != B_ERROR) {
                BString argsBlock = line;
                argsBlock.Remove(0, firstSpace + 1); // Strip nickname
                
                int32 secondSpace = argsBlock.FindFirst(" ");
                if (secondSpace != B_ERROR) {
                    argsBlock.CopyInto(channelName, 0, secondSpace);
                    
                    BString countBlock = argsBlock;
                    countBlock.Remove(0, secondSpace + 1);
                    int32 thirdSpace = countBlock.FindFirst(" ");
                    if (thirdSpace != B_ERROR) {
                        countBlock.CopyInto(userCount, 0, thirdSpace);
                    } else {
                        userCount = countBlock;
                    }
                }
            }
            
            channelName.Trim();
            userCount.Trim();

            if (channelName.Length() == 0) return;

            // FIX 1: If background socket context missing, drop packet to avoid populating wrong window
            if (contextServer == nullptr) {
                return;
            }

            IRCChannelListWindow* targetWindow = fActiveListWindow;

            if (targetWindow != nullptr) {
                // FIX 2: FETCH THE ACTIVE NETWORK PIPELINE STREAM SOCKET SECURELY
                BNetEndpoint* activeNetworkSocket = nullptr;
                if (fServerSockets.count(contextServer) > 0) {
                    activeNetworkSocket = fServerSockets[contextServer];
                } else if (contextServer == fOftcNode) {
                    activeNetworkSocket = fOftcSocket;
                } else if (contextServer == fLiberaNode) {
                    activeNetworkSocket = fLiberaSocket;
                }

                bool targetMatches = false;
                
                // In Haiku, if the window is being destroyed, Lock() will return false.
                if (targetWindow->Lock()) {
                    if (targetWindow->GetTargetSocket() == activeNetworkSocket) {
                        targetMatches = true;
                    }
                    targetWindow->Unlock();
                }

                if (targetMatches) {
                    BMessage* rowPackage = new BMessage(MSG_ADD_LIST_ROW);
                    rowPackage->AddString("channel", channelName.String());
                    rowPackage->AddString("users", userCount.String());
                    rowPackage->AddString("topic", trailing.String()); 
                    
                    // PostMessage is thread-safe and won't crash even if the 
                    // target thread dies immediately after this call.
                    targetWindow->PostMessage(rowPackage);
                }
            }
            return;
        }








        // Live MODE & KICK Handlers (Tokenizer-Integrated Block)
        if (command == "MODE" || command == "KICK") {
            // FIX 1: Abort processing if context background socket server is completely missing 
            if (contextServer == nullptr) {
                return;
            }

            // Extract the channel target from the line parameter
            BString targetChannel = line;
            targetChannel.Trim();
            
            // Isolate the first token (the channel name) from the line parameter
            BString remainderParams = "";
            int32 firstSpace = targetChannel.FindFirst(" ");
            if (firstSpace != B_ERROR) {
                targetChannel.CopyInto(remainderParams, firstSpace + 1, targetChannel.Length() - firstSpace - 1);
                targetChannel.Truncate(firstSpace);
            }
            targetChannel.Trim();
            remainderParams.Trim();

            // Loop through the channel tree structure to locate the targeted channel room
            int32 totalTreeItems = fChannelTree->CountItems();
            for (int32 c = 0; c < totalTreeItems; c++) {
                BListItem* baseItem = fChannelTree->ItemAt(c);
                if (baseItem == nullptr || fChannelTree->Superitem(baseItem) != contextServer) continue;

                ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(baseItem);
                if (!chanNode || BString(chanNode->Text()) != targetChannel) continue;

                BObjectList<UserListItem, true>* userVector = fChannelUsers[chanNode];
                if (userVector == nullptr) continue;

                    // ==================== SUB-BRANCH A: MODE PROCESSING ====================
                if (command == "MODE") {
                    int32 flagSpace = remainderParams.FindFirst(" ");
                    if (flagSpace != B_ERROR) {
                        BString flagString;
                        remainderParams.CopyInto(flagString, 0, flagSpace);
                        
                        BString targetNick;
                        remainderParams.CopyInto(targetNick, flagSpace + 1, remainderParams.Length() - flagSpace - 1);
                        targetNick.ReplaceAll("\r", "");
                        targetNick.ReplaceAll("\n", "");
                        targetNick.Trim();

                        bool adding = flagString.StartsWith("+");
                        
                        // Identify mode character matching standard IRC protocol specs
                        char targetModeChar = '\0';
                        if (flagString.FindFirst("q") != B_ERROR) targetModeChar = 'q';
                        else if (flagString.FindFirst("a") != B_ERROR) targetModeChar = 'a';
                        else if (flagString.FindFirst("o") != B_ERROR) targetModeChar = 'o';
                        else if (flagString.FindFirst("h") != B_ERROR) targetModeChar = 'h';
                        else if (flagString.FindFirst("v") != B_ERROR) targetModeChar = 'v';

                        if (targetModeChar != '\0') {
                            bool itemWasUpdated = false;

                            for (int32 i = 0; i < userVector->CountItems(); i++) {
                                UserListItem* uiUser = userVector->ItemAt(i);
                                if (uiUser == nullptr) continue;

                                // Use our new safe clean nickname accessor
                                BString cleanName = uiUser->GetCleanNick();
                                if (cleanName == targetNick) {
                                    
                                    // Set or unset the specific flag. 
                                    // The class internally falls back to the next highest active prefix symbol!
                                    uiUser->SetMode(targetModeChar, adding);
                                    
                                    itemWasUpdated = true;
                                    break;
                                }
                            }

                            if (itemWasUpdated && fActiveBufferItem == chanNode) {
                                RefreshUserListUI();
                            }
                        }
                    }
                }

                // ==================== SUB-BRANCH B: KICK PROCESSING ====================
                else if (command == "KICK") {
                    BString kicker = prefix;
                    int32 exclamIdx = kicker.FindFirst("!");
                    if (exclamIdx != B_ERROR) kicker.Truncate(exclamIdx);

                    BString targetNick = remainderParams;
                    BString kickReason = trailing; 
                    
                    int32 reasonColon = targetNick.FindFirst(":");
                    if (reasonColon != B_ERROR) {
                        // FIX 2b: Safe layout copy extractor to isolate kick reason securely 
                        targetNick.CopyInto(kickReason, reasonColon + 1, targetNick.Length() - reasonColon - 1);
                        targetNick.Truncate(reasonColon);
                    }
                    targetNick.Trim();
                    kickReason.ReplaceAll("\r", "");
                    kickReason.ReplaceAll("\n", "");
                    kickReason.Trim();

                    for (int32 i = userVector->CountItems() - 1; i >= 0; i--) {
                        UserListItem* uiUser = userVector->ItemAt(i);
                        if (uiUser == nullptr) continue;

                        if (GetCleanNickname(uiUser->Text()) == targetNick) {
                            UserListItem* removedUser = userVector->RemoveItemAt(i);
                            delete removedUser;

                            BString logLine;
                            logLine << "<-- " << targetNick << " was kicked by " << kicker;
                            if (kickReason.Length() > 0) {
                                logLine << " (" << kickReason << ")\n";
                            } else {
                                logLine << "\n";
                            }
                            if (!ServerHidesStatus(contextServer->Text(), true) || targetNick.ICompare(fMyNick) == 0)
                                LogToItemBuffer(chanNode, logLine);

                            if (fActiveBufferItem == chanNode) {
                                RefreshUserListUI();
                            }
                            break;
                        }
                    }
                }
                break; 
            }
            return;
        }


        // =========================================================================
        // FULLY UN-CUT INSTRUMENTED CAP HANDLER ENGINE
        // =========================================================================
        if (command == "CAP") {
            if (contextServer == nullptr) {
                if (cfg.debugEnable) printf("[DEBUG_CAP] CRITICAL ERR: Intercepted CAP command, but contextServer is NULL!\n");
                return;
            }
            
            if (contextServer->fHasFinalizedCap) {
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] CAP line dropped: Handshake already finalized for this session.\n", contextServer->Text());
                return;
            }

            if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Inbound Line Raw: '%s' | Trailing data field: '%s'\n", 
                   contextServer->Text(), line.String(), trailing.String());

            // Fetch live static encryption handle references safely via void pointer conversions
            int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];
            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
            
            if (activeSslHandle == nullptr || activeFd < 0) {
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] CRITICAL FAIL: Active global static encryption handle reference is NULL!\n", contextServer->Text());
                return;
            } else {
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Verified tracking structures safely. (Live kernel FD: %d)\n", contextServer->Text(), activeFd);
            }

            // 1. MATCH CAP LS LISTINGS
            if (line.IFindFirst("LS") != B_ERROR) {
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Match condition found: LS capability listings menu menu layer.\n", contextServer->Text());
                
                if (contextServer->fSupportedCaps.Length() > 0) contextServer->fSupportedCaps << " ";
                contextServer->fSupportedCaps << trailing;

                bool hasMoreChunks = (line.IFindFirst(" * LS ") != B_ERROR || line.IFindFirst(" * ") != B_ERROR);
                if (line.IFindFirst(" * ") != B_ERROR && trailing.IFindFirst("multi-prefix") != B_ERROR) {
                    hasMoreChunks = false;
                }

                if (!hasMoreChunks) {
                    BString localCapBuffer;
                    localCapBuffer << " " << contextServer->fSupportedCaps << " ";
                    if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Unified Capability Menu Buffer String: '%s'\n", contextServer->Text(), localCapBuffer.String());

                    // Thread-safe dynamic hostname profile context evaluation
                    bool userWantsSASL = false;
                    BString innerHost = contextServer->GetHost();
                    for (const auto& srv : cfg.servers) {
                        if (innerHost.ICompare(srv.host.c_str()) == 0) { userWantsSASL = srv.useSASL; break; }
                    }
                    for (const auto& srv : cfg.customServers) {
                        if (innerHost.ICompare(srv.host.c_str()) == 0) { userWantsSASL = srv.useSASL; break; }
                    }

                    if (userWantsSASL && (localCapBuffer.IFindFirst(" sasl ") != B_ERROR || localCapBuffer.IFindFirst(" sasl=") != B_ERROR)) {
                        BString reqCommand = "CAP REQ :sasl away-notify\r\n";
                        SSL_write(activeSslHandle, reqCommand.String(), reqCommand.Length());
                        if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Dispatched outbound -> CAP REQ :sasl\n", contextServer->Text());
                    } else {
                        BString capEnd = "CAP END\r\n";
                        SSL_write(activeSslHandle, capEnd.String(), capEnd.Length());
                        contextServer->fHasFinalizedCap = true; 
                        if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] SASL skipped. Dispatched outbound fallback -> CAP END\n", contextServer->Text());
                    }
                    contextServer->fSupportedCaps.Truncate(0);
                }
            }
            // 2. MATCH CAP ACKNOWLEDGEMENT 
            else if (line.IFindFirst("ACK") != B_ERROR) {
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Match condition found: ACK acknowledgment confirmation token.\n", contextServer->Text());
                
                // Scans both line and trailing buffers to catch sasl on any network format variation
                if (line.IFindFirst("sasl") != B_ERROR || trailing.IFindFirst("sasl") != B_ERROR) {
                    BString authCmd = "AUTHENTICATE PLAIN\r\n";
                    ssize_t written = SSL_write(activeSslHandle, authCmd.String(), authCmd.Length());
                    if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Dispatched outbound -> AUTHENTICATE PLAIN (Written: %ld bytes)\n", contextServer->Text(), written);
                } else {
                    BString capEnd = "CAP END\r\n";
                    SSL_write(activeSslHandle, capEnd.String(), capEnd.Length());
                    contextServer->fHasFinalizedCap = true;
                    if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Non-SASL feature ACK. Dispatched outbound -> CAP END\n", contextServer->Text());
                }
            }
            // 3. MATCH CAP REJECTION 
            else if (line.IFindFirst("NAK") != B_ERROR) {
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Match condition found: NAK capability rejection frame.\n", contextServer->Text());
                BString capEnd = "CAP END\r\n";
                SSL_write(activeSslHandle, capEnd.String(), capEnd.Length());
                contextServer->fHasFinalizedCap = true; 
                if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] Dispatched outbound error release -> CAP END\n", contextServer->Text());
            }
            return;
        }



        // =========================================================================
        //  SASL COMPLETION OUTCOME RESPONSES (UNIFIED OPENSSL GATE)
        // =========================================================================
        if (command == "903" || command == "904" || command == "905") {
            if (contextServer != nullptr) {
                // Fetch the live, working background encryption handle reference
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];
                
                if (activeSslHandle != nullptr && activeFd >= 0) {
                    if (command == "903") {
                        contextServer->fSASLSuccess = true; // Blocks text identification backup scripts
                        fTextBuffers[contextServer] << ">>> SASL Authentication Successful. Logged in securely.\n";
                    } else {
                        fTextBuffers[contextServer] << ">>> SASL Authentication Failed. Falling back to legacy protocols...\n";
                    }
                    
                    //  Send CAP END natively via SSL_write to release the capability hold!
                    BString capEnd = "CAP END\r\n";
                    SSL_write(activeSslHandle, capEnd.String(), capEnd.Length());
                    contextServer->fHasFinalizedCap = true;
                    
                    if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] SASL finalized. Sent CAP END over live context.\n", contextServer->Text());
                    this->RebuildActiveChannelBuffer();
                } else {
                    if (cfg.debugEnable) printf("[DEBUG_CAP] [%s] ERROR: Outbound transmission handle is unavailable during 903 pass!\n", contextServer->Text());
                }
            }
            return;
        }





        // Live PART & QUIT Handlers (Safely removes users dynamically when they depart or disconnect)
        if (command == "PART" || command == "QUIT") {
            if (contextServer == nullptr) return;

            BString userWhoLeft = prefix;
            int32 exclamIdx = userWhoLeft.FindFirst("!");
            if (exclamIdx != B_ERROR) userWhoLeft.Truncate(exclamIdx);

            if (cfg.debugEnable) {
                printf("[DEBUG_QUITPART] [%s] command=%s prefix='%s' userWhoLeft='%s' line='%s' trailing='%s'\n",
                       contextServer->Text(), command.String(), prefix.String(), userWhoLeft.String(),
                       line.String(), trailing.String());
            }

	       // // WILDCARD IGNORE FUNCTION

	       if (userWhoLeft.Length() > 0 && !contextServer->fRuntimeIgnoreList.empty()) {
	           bool shouldDrop = false;
	           for (const auto& ignoredNick : contextServer->fRuntimeIgnoreList) {
	               if (MatchWildcard(userWhoLeft.String(), ignoredNick.c_str())) {
	                   shouldDrop = true;
	                   break;
	               }
	           }
	           if (shouldDrop) {
	               if (cfg.debugEnable) {
	                   printf("[DEBUG_QUITPART] [%s] DROPPED '%s' -- matched an entry in fRuntimeIgnoreList\n",
	                          contextServer->Text(), userWhoLeft.String());
	               }
	               return; // SILENTLY DROP PACKET PAYLOAD MESSAGES
	           }
	       }
            
            userWhoLeft.Trim();

            BString targetChannel = line;
            targetChannel.Trim();
            // Clean out everything after the first space to isolate the channel name
            int32 spacePos = targetChannel.FindFirst(" ");
            if (spacePos != B_ERROR) targetChannel.Truncate(spacePos);

            bool matchedAnyUser = false;

            // Safe Haiku BOutlineListView Sub-Item Traversal
            int32 totalTreeItems = fChannelTree->CountItems();
            for (int32 c = 0; c < totalTreeItems; c++) {
                BListItem* baseItem = fChannelTree->ItemAt(c);
                if (baseItem == nullptr) continue;

                // Explicit cast to BListItem* for comparison with Superitem
                if (fChannelTree->Superitem(baseItem) != static_cast<BListItem*>(contextServer)) continue;

                ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(baseItem);
                if (!chanNode) continue;
                
                // =========================================================================
                // ROBUST CHANNEL MATCHING (Supports ##trivia and case-insensitivity)
                // =========================================================================
                if (command == "PART") {
                    BString cleanNodeText(chanNode->Text());
                    int32 tagIdx = cleanNodeText.FindFirst(" [");
                    if (tagIdx != B_ERROR) {
                        cleanNodeText.Truncate(tagIdx);
                    }
                    cleanNodeText.Trim();
                    
                    // Corrected object method notation and completed comparison check
                    if (targetChannel.ICompare(cleanNodeText) != 0) continue;
                }

                // Corrected map validation bounds container check
                if (fChannelUsers.count(chanNode) > 0 && fChannelUsers[chanNode] != nullptr) {
                    BObjectList<UserListItem, true>* userVector = fChannelUsers[chanNode];
                    
                    for (int32 i = userVector->CountItems() - 1; i >= 0; i--) {
                        UserListItem* userItem = userVector->ItemAt(i);
                        if (userItem == nullptr) continue;

                        // =========================================================================
                        // ROBUST NICKNAME PREFIX STRIPPER (Supports OFTC ~ and &)
                        // =========================================================================
                        BString itemTxt = userItem->Text();
                        while (itemTxt.Length() > 0 && 
                              (itemTxt.ByteAt(0) == '@' || itemTxt.ByteAt(0) == '+' || 
                               itemTxt.ByteAt(0) == '%' || itemTxt.ByteAt(0) == '~' || 
                               itemTxt.ByteAt(0) == '&')) {
                            itemTxt.Remove(0, 1);
                        }
                        
                        if (itemTxt.ICompare(userWhoLeft) == 0) {
                            matchedAnyUser = true;
                            // Using RemoveItemAt(i) for indexed loop as per BObjectList API.
                            // Since the list is "Owning" (true), this automatically calls delete for you.
                            userVector->RemoveItemAt(i);
                            
                            // Check "Hide Status Messages" preference of the server and of this channel
                            BString statusChanName(chanNode->Text());
                            int32 statusTag = statusChanName.FindFirst(" [");
                            if (statusTag != B_ERROR) statusChanName.Truncate(statusTag);
                            statusChanName.Trim();
                            const bool hideStatusOnThisServer = ServerHidesStatus(contextServer->Text(), false, statusChanName.String());

                            if (!hideStatusOnThisServer) {
                                BString partNotice = (command == "PART") ? "has left" : "has quit";
                                BString logLine;
                                logLine << "<-- " << userWhoLeft << " " << partNotice;
                                if (trailing.Length() > 0) logLine << " (" << trailing << ")\n";
                                else logLine << "\n";
                                
                                LogToItemBuffer(chanNode, logLine);
                            }
                            
                            if (fActiveBufferItem == chanNode) {
                                RefreshUserListUI();
                            }
                            
                            if (command == "PART") break;
                        }
                    }
                }
            }

            if (cfg.debugEnable && !matchedAnyUser) {
                printf("[DEBUG_QUITPART] [%s] '%s' matched no user in any tracked channel list -- notice was NOT displayed\n",
                       contextServer->Text(), userWhoLeft.String());
            }

            return;
        }





        // RPL_TOPICWHOTIME (333): Identifies who set the topic and when
        if (command == "333") {
            // FIX 1: Drop packet immediately if background context server tracking node is dead
            if (contextServer == nullptr) {
                return;
            }

            // Expected format: "<YourNick> <#Channel> <WhoSetIt> <UnixTimestamp>"
            std::vector<BString> tokens;
            int32 currentPos = 0;
            int32 nextSpace;
            
            while ((nextSpace = line.FindFirst(" ", currentPos)) != B_ERROR) {
                BString t;
                line.CopyInto(t, currentPos, nextSpace - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
                currentPos = nextSpace + 1;
            }
            if (currentPos < line.Length()) {
                BString t;
                line.CopyInto(t, currentPos, line.Length() - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
            }

            // Ensure we have enough parameters parsed (Channel at index 0, User at index 1, Time at index 2)
            if (tokens.size() >= 3) {
                BString channelTarget = tokens[0];
                BString topicSetter  = tokens[1];
                BString timeString   = tokens[2];
                
                channelTarget.Trim();
                topicSetter.Trim();
                timeString.Trim();

                // Because contextServer is verified, this channel lookup is securely sandboxed
                ChannelTreeItem* chanNode = FindChannelNode(contextServer, channelTarget);
                if (chanNode != nullptr) {
                    time_t rawTime = static_cast<time_t>(atoll(timeString.String()));
                    struct tm* timeInfo = localtime(&rawTime);
                    
                    BString dateNotice = "--- Topic set by ";
                    dateNotice << topicSetter;
                    
                    if (timeInfo != nullptr) {
                        char timeBuffer[64];
                        strftime(timeBuffer, sizeof(timeBuffer), " on %Y-%m-%d %H:%M:%S", timeInfo);
                        dateNotice << timeBuffer;
                    }
                    dateNotice << "\n";

                    // Send the metadata notice strictly to the correct channel buffer
                    LogToItemBuffer(chanNode, dateNotice);
                }
            }
            return;
        }


        // =========================================================================
        // HANDLER FOR NUMERIC 311: RPL_WHOISUSER
        // =========================================================================
        if (command == "311") {
            if (contextServer == nullptr) return;

            BString whoisLogLine = "--- [WHOIS] ";
            BStringList tokens;
            
            if (line.Split(" ", true, tokens) && tokens.CountStrings() >= 4) {
                BString targetNick = tokens.StringAt(1);
                BString username   = tokens.StringAt(2);
                BString hostname   = tokens.StringAt(3);
                
                whoisLogLine.SetToFormat("--- [WHOIS] %s is %s@%s (%s)\n", 
                    targetNick.String(), username.String(), hostname.String(), trailing.String());
            } else {
                whoisLogLine << trailing << "\n"; // Safe fallback
            }

            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, whoisLogLine);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), whoisLogLine);
            }
            return;
        }

        // =========================================================================
        // HANDLER FOR NUMERIC 312: RPL_WHOISSERVER
        // =========================================================================
        if (command == "312") {
            if (contextServer == nullptr) return;

            BString whoisLogLine = "--- [WHOIS] ";
            BStringList tokens;
            
            if (line.Split(" ", true, tokens) && tokens.CountStrings() >= 3) {
                BString targetNick = tokens.StringAt(1);
                BString serverName = tokens.StringAt(2);
                
                whoisLogLine.SetToFormat("--- [WHOIS] %s is using server: %s (%s)\n", 
                    targetNick.String(), serverName.String(), trailing.String());
            } else {
                whoisLogLine << trailing << "\n";
            }

            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, whoisLogLine);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), whoisLogLine);
            }
            return;
        }

        // =========================================================================
        // HANDLER FOR NUMERIC 317: RPL_WHOISIDLE
        // =========================================================================
        if (command == "317") {
            if (contextServer == nullptr) return;

            BString whoisLogLine = "--- [WHOIS] ";
            BStringList tokens;
            
            if (line.Split(" ", true, tokens) && tokens.CountStrings() >= 3) {
                BString targetNick = tokens.StringAt(1);
                BString seconds    = tokens.StringAt(2);
                
                whoisLogLine.SetToFormat("--- [WHOIS] %s has been %s: %s seconds\n", 
                    targetNick.String(), trailing.String(), seconds.String());
            } else {
                whoisLogLine << trailing << "\n";
            }

            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, whoisLogLine);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), whoisLogLine);
            }
            return;
        }

        // =========================================================================
        // HANDLER FOR NUMERIC 319: RPL_WHOISCHANNELS
        // =========================================================================
        if (command == "319") {
            if (contextServer == nullptr) return;

            BString whoisLogLine = "--- [WHOIS] ";
            BStringList tokens;
            
            if (line.Split(" ", true, tokens) && tokens.CountStrings() >= 2) {
                BString targetNick = tokens.StringAt(1);
                whoisLogLine.SetToFormat("--- [WHOIS] %s is on channels: %s\n", 
                    targetNick.String(), trailing.String());
            } else {
                whoisLogLine << trailing << "\n";
            }

            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, whoisLogLine);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), whoisLogLine);
            }
            return;
        }

        // =========================================================================
        // HANDLER FOR NUMERIC 330: RPL_WHOISACCOUNT (Services Login Node)
        // =========================================================================
        if (command == "330") {
            if (contextServer == nullptr) return;

            BString whoisLogLine = "--- [WHOIS] ";
            BStringList tokens;
            
            if (line.Split(" ", true, tokens) && tokens.CountStrings() >= 3) {
                BString targetNick  = tokens.StringAt(1);
                BString accountName = tokens.StringAt(2);
                whoisLogLine.SetToFormat("--- [WHOIS] %s %s account: %s\n", 
                    targetNick.String(), trailing.String(), accountName.String());
            } else {
                whoisLogLine << trailing << "\n";
            }

            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, whoisLogLine);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), whoisLogLine);
            }
            return;
        }

        // =========================================================================
        // HANDLER FOR NUMERIC 671: RPL_WHOISSECURE (TLS Security Protocols)
        // =========================================================================
        if (command == "671") {
            if (contextServer == nullptr) return;

            BString whoisLogLine = "--- [WHOIS] ";
            BStringList tokens;
            
            if (line.Split(" ", true, tokens) && tokens.CountStrings() >= 2) {
                BString targetNick = tokens.StringAt(1);
                whoisLogLine.SetToFormat("--- [WHOIS] %s %s\n", targetNick.String(), trailing.String());
            } else {
                whoisLogLine << trailing << "\n";
            }

            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, whoisLogLine);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), whoisLogLine);
            }
            return;
        }

        // =========================================================================
        // HANDLER FOR NUMERIC 318: RPL_ENDOFWHOIS (Data Burst Terminus)
        // =========================================================================
        if (command == "318") {
            if (contextServer == nullptr) return;

            BString endNotice = "--- [WHOIS] End of WHOIS list.\n";
            
            BStringItem* serverLogNode = FindServerLogNode(contextServer);
            if (serverLogNode != nullptr) {
                LogToItemBuffer(serverLogNode, endNotice);
            } else {
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), endNotice);
            }
            return;
        }




        // Catch Server Topic Event Numbers (332 = Topic Set, 331 = No Topic Set) or live /TOPIC updates
        if (command == "332" || command == "331" || command == "TOPIC") {
            BString targetChannel = "";
            
            if (command == "332" || command == "331") {
                BString numericArgs = line;
                int32 chSpace = numericArgs.FindFirst(" ");
                if (chSpace != B_ERROR) numericArgs.Remove(0, chSpace + 1);
                int32 nextSpace = numericArgs.FindFirst(" ");
                if (nextSpace != B_ERROR) numericArgs.Truncate(nextSpace);
                targetChannel = numericArgs;
            } else {
                // Live /TOPIC command looks like: <#Channel>
                BString liveArgs = line;
                int32 cmdSpace = liveArgs.FindFirst(" ");
                if (cmdSpace != B_ERROR) liveArgs.Truncate(cmdSpace);
                targetChannel = liveArgs;
            }
            
            targetChannel.Trim();
            targetChannel.ReplaceAll(" ", "");

            // FIX 1: Abort if the context server background socket node is completely missing
            if (contextServer == nullptr) {
                return;
            }

            ChannelTreeItem* chanNode = FindChannelNode(contextServer, targetChannel);
            if (chanNode != nullptr) {
                BString dynamicTopic = (command == "331") ? "No topic set." : trailing;
                
                dynamicTopic.Trim();
                dynamicTopic.ReplaceAll("\r", "");
                dynamicTopic.ReplaceAll("\n", "");
                
                // === HISTORY BACKLOG PLAYBACK PROTECTION BARRIER ===
                if (fIsLoadingHistory && fChannelTopics.find(chanNode) != fChannelTopics.end()) {
                    // Skip the memory overwrite pass entirely to protect our live topic!
                } else {
                    // Cache the clean live text payload into our memory map securely
                    fChannelTopics[chanNode] = dynamicTopic;
                    
                    // FIX 2: STRICT ROOT VERIFICATION
                    // Only push changes to the active topic view banner if the channel node *exactly* matches,
                    // completely blocking text name overlaps from unrelated background networks.
                    if (fActiveBufferItem == chanNode) {
                        fTopicView->SetText(dynamicTopic.String());
                        fTopicView->InvalidateLayout();
                        fTopicView->Invalidate();
                    }
                }
                
                if (command == "332") {
                    LogToItemBuffer(chanNode, BString("--- Channel topic: ") << dynamicTopic << "\n");
                } else if (command == "TOPIC") {
                    BString changingUser = prefix;
                    int32 exclamIdx = changingUser.FindFirst("!");
                    if (exclamIdx != B_ERROR) changingUser.Truncate(exclamIdx);
                    
                    if (!ServerHidesStatus(contextServer->Text(), true))
                        LogToItemBuffer(chanNode, BString("--- ") << changingUser << " has changed the topic to: " << dynamicTopic << "\n");
                } else {
                    LogToItemBuffer(chanNode, "--- No channel topic is set.\n");
                }
            }
            return;
        }




      // RPL_ENDOFWHO: Server indicates the complete bulk user data burst is finished
        if (command == "315") {
            // FIX 1: Secure guard to drop the data payload packet immediately if the context server is unmapped
            if (contextServer == nullptr) {
                return;
            }

            // 'line' holds: "<YourNick> <#Channel>"
            std::vector<BString> tokens;
            int32 currentPos = 0;
            int32 nextSpace;
            
            while ((nextSpace = line.FindFirst(" ", currentPos)) != B_ERROR) {
                BString t;
                line.CopyInto(t, currentPos, nextSpace - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
                currentPos = nextSpace + 1;
            }
            if (currentPos < line.Length()) {
                BString t;
                line.CopyInto(t, currentPos, line.Length() - currentPos);
                if (t.Length() > 0) tokens.push_back(t);
            }

            if (tokens.size() >= 2) {
                BString channelTarget = tokens[1]; // Index 1 isolates the room name
                channelTarget.Trim();

                // Because contextServer is strictly verified, this search is safely sandboxed
                ChannelTreeItem* chanNode = FindChannelNode(contextServer, channelTarget);
                
                // BATCH EXECUTION: Only refresh the layout view grid if this specific room is the active tab frame
                if (chanNode != nullptr && fActiveBufferItem == chanNode) {
                    
                    // --- THE LAG REMOVER: ATOMIC UI REPAINT TRANSACTION ---
                    // Locks the window thread loop to apply sorting, formatting and drawing changes 
                    // concurrently in a single processing frame rather than hundreds of tiny updates.
                    if (LockLooper()) {
                        RefreshUserListUI();
                        
                        if (fUserList != nullptr) {
                            fUserList->SortItems(SortUsersByRank);
                            fUserList->Invalidate();
                        }
                        
                        UnlockLooper(); // Safely hand control back to Haiku's App Server loop
                    }
                }
            }
            return;
        }

        // =========================================================================
        // RPL_ENDOFNAMES: Completion marker for the channel names list burst
        // =========================================================================
        if (command == "366") {
            if (contextServer == nullptr) return;

            // Raw line pattern typically matches: "<YourNick> <#Channel>"
            BString targetChannel = "";
            int32 lastSpace = line.FindLast(" ");
            if (lastSpace != B_ERROR) {
                line.CopyInto(targetChannel, lastSpace + 1, line.Length() - (lastSpace + 1));
            } else {
                targetChannel = line;
            }
            targetChannel.Trim();
            targetChannel.ReplaceAll(" ", "");

            if (targetChannel.Length() == 0) return;

            ChannelTreeItem* chanNode = FindChannelNode(contextServer, targetChannel);
            if (chanNode != nullptr) {
                // AUTOMATION HOOK: If this is the active channel tab, force the user pane 
                // list view widget to immediately repaint and sort its newly parsed items.
                if (fActiveBufferItem == chanNode) {
                    if (fUserList != nullptr) {
                        fUserList->Invalidate();
                    }
                }
            }
            
            // SILENT RETURN: Intercepts packet payload to stop it from falling down 
            // into the global catch-all logging mechanism.
            return;
        }

        // =========================================================================
        // RPL_ENDOFMOTD / ERR_NOMOTD: Connection synchronization complete marker
        // =========================================================================
        if (command == "376" || command == "422") {
            if (contextServer == nullptr) return;

            // Log a clean, user-friendly notice indicating network connection is stabilized
            BString syncNotice = "--- Server connection initialization and handshake complete.\n";
            LogToItemBuffer(FindServerLogNode(contextServer), syncNotice);

            // AUTOMATION HOOK: This is the absolute best tactical home to trigger 
            // automated channel joins after network identification finishes!
            
            // SILENT BREAKOUT: Intercepts raw protocol strings from hitting server windows
            return;
        }


        // =========================================================================
        // RPL_LISTEND: Completion marker for the global server channel search list
        // =========================================================================
        if (command == "323") {
            if (contextServer == nullptr) return;

            // Log a clean user-friendly closure status to the main server window instead 
            BString cleanNotice = "--- Channel directory search completed successfully.\n";
            LogToItemBuffer(FindServerLogNode(contextServer), cleanNotice);
            
            // SILENT BREAKOUT: Discards the raw "End of /LIST" payload string
            return;
        }



        // RPL_NAMREPLY: Active channel user list payload burst
        if (command == "353") { 
            // Raw argument string syntax before the colon separator looks like:
            // "<YourNick> <Type: = or * or @> <#Channel>"
            // Since our main loop stripped prefixes, 'line' holds exactly this block.
            
            // FIX 1: Secure guard to drop the data payload packet immediately if the context server is unmapped
            if (contextServer == nullptr) {
                return;
            }

            BString targetChannel = "";
            int32 lastSpace = line.FindLast(" ");
            if (lastSpace != B_ERROR) {
                line.CopyInto(targetChannel, lastSpace + 1, line.Length() - (lastSpace + 1));
            } else {
                targetChannel = line;
            }
            targetChannel.Trim();
            targetChannel.ReplaceAll(" ", "");

            if (targetChannel.Length() == 0) return;

            // Because contextServer is strictly verified, this search is safely sandboxed
            ChannelTreeItem* chanNode = FindChannelNode(contextServer, targetChannel);
            if (chanNode != nullptr && fChannelUsers[chanNode] != nullptr) {
                BObjectList<UserListItem, true>* userVector = fChannelUsers[chanNode];
                
                // --- Isolate tokenization using a safe character loop to stop infinite freezes ---
                BString namesBuffer = trailing;
                namesBuffer.Trim(); // Strip trailing/leading space configurations
                
                int32 searchStart = 0;
                while (searchStart < namesBuffer.Length()) {
                    int32 nextSpace = namesBuffer.FindFirst(" ", searchStart);
                    BString singleUser;
                    
                    if (nextSpace != B_ERROR) {
                        namesBuffer.CopyInto(singleUser, searchStart, nextSpace - searchStart);
                        searchStart = nextSpace + 1;
                    } else {
                        namesBuffer.CopyInto(singleUser, searchStart, namesBuffer.Length() - searchStart);
                        searchStart = namesBuffer.Length(); // Terminates the loop cleanly
                    }
                    
                    singleUser.Trim();
                    if (singleUser.Length() == 0) continue;

                    // --- Duplication Guard Pass ---
                    // Verify the name handle doesn't already occupy a slot in this channel vector array
                    bool duplicateFound = false;
                    for (int32 u = 0; u < userVector->CountItems(); u++) {
                        if (userVector->ItemAt(u) != nullptr && 
                            userVector->ItemAt(u)->Text() == singleUser) {
                            duplicateFound = true;
                            break;
                        }
                    }
                    if (!duplicateFound) {
                        userVector->AddItem(new UserListItem(singleUser.String(), false));
                    }
                }

            }
            return;
        }


        else if (command == "276") { // RPL_WHOISCERTFP
            contextServer->fSASLSuccess = true; // Locks out any accidental NickServ fallbacks
            fTextBuffers[contextServer] << ">>> TLS CertFP Authentication Successful. Identified securely via nick.pem.\n";
            this->RebuildActiveChannelBuffer();
            return;
        }


         // Dynamic NICK Modification Handlers (Saves identity renames for Us and other network users)
        if (command == "NICK") {
            // FIX 1: Drop packet immediately if background context server tracking node is dead
            if (contextServer == nullptr) {
                return;
            }

            BString oldNick = prefix;
            int32 exclamIdx = oldNick.FindFirst("!");
            if (exclamIdx != B_ERROR) oldNick.Truncate(exclamIdx);

            BString newNick = trailing.Length() > 0 ? trailing : line;
            newNick.Trim();
            newNick.ReplaceAll(" ", "");

            if (newNick.Length() == 0) return;

            // --- FIX 2: Map visual ServerTreeItem node down to its backend Config struct safely ---
            std::string targetServerName = contextServer->Text();
            bool foundProfile = false;
            ServerConfig* resolvedProfile = nullptr;

            for (auto& srv : cfg.servers) {
                if (srv.name == targetServerName) {
                    resolvedProfile = &srv;
                    foundProfile = true;
                    break;
                }
            }
            if (!foundProfile) {
                for (auto& srv : cfg.customServers) {
                    if (srv.name == targetServerName) {
                        resolvedProfile = &srv;
                        foundProfile = true;
                        break;
                    }
                }
            }

            // Check nickname against the resolved specific server profile tracker
            if (resolvedProfile != nullptr && oldNick.ICompare(resolvedProfile->nick.c_str()) == 0) {
                // Safely update config vector memory slot state cleanly
                resolvedProfile->nick = newNick.String();
                
                BString itemNotice;
                itemNotice << "--- Your nickname on this server is now " << newNick << "\n";
                // FIX 4: Route the log message to the server's own tab instead of fActiveBufferItem
                LogToItemBuffer(static_cast<BStringItem*>(contextServer), itemNotice);
                
                // Backwards compatibility sync if needed elsewhere
                fMyNick = newNick;
            }

            // Safe Haiku BOutlineListView Sub-Item Traversal Loop
            int32 totalTreeItems = fChannelTree->CountItems();
            for (int32 c = 0; c < totalTreeItems; c++) {
                BListItem* baseItem = fChannelTree->ItemAt(c);
                if (baseItem == nullptr) continue;

                // Ensure this item is nested strictly under our targeted server connection node
                if (fChannelTree->Superitem(baseItem) != contextServer) continue;

                ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(baseItem);
                if (!chanNode) continue;
                
                if (fChannelUsers[chanNode] != nullptr) {
                    BObjectList<UserListItem, true>* userVector = fChannelUsers[chanNode];
                    
                    // Slicing from top to bottom is safe because we preserve vector sizes via in-place updates
                    for (int32 i = 0; i < userVector->CountItems(); i++) {
                        BStringItem* userItem = userVector->ItemAt(i);
                        if (userItem == nullptr) continue;

                        BString currentEntry = userItem->Text();
                        BString modePrefix = "";
                        
                        if (currentEntry.StartsWith("@") || currentEntry.StartsWith("+")) {
                            currentEntry.CopyInto(modePrefix, 0, 1);
                            currentEntry.Remove(0, 1);
                        }

                        if (currentEntry == oldNick) {
                            BString updatedEntry;
                            updatedEntry << modePrefix << newNick;
                            
                            // Free old memory pool allocations and re-insert the updated string element
                            BStringItem* oldItem = userVector->RemoveItemAt(i);
                            delete oldItem;
                            
                            userVector->AddItem(new UserListItem(updatedEntry.String(), false), i);                      
                            
                            BString nickNotice;
                            nickNotice << "--- " << oldNick << " is now known as " << newNick << "\n";
                            if (!ServerHidesStatus(contextServer->Text(), true))
                                LogToItemBuffer(chanNode, nickNotice);
                            
                            // Force the UI to refresh live if the nickname changed in the active channel view
                            if (fActiveBufferItem == chanNode) {
                                RefreshUserListUI();
                                fUserList->SortItems(SortUsersByRank);
                                fUserList->Invalidate();
                            }
                            break; // This user can only appear once per channel vector array
                        }
                    }
                }
            }
            return;
        }








      
        // =========================================================================
        // FRESH MULTI-SERVER CHAT & NOTICE ROUTING ENGINE (OPENSSL INTEGRATED)
        // =========================================================================
        if (command == "PRIVMSG" || command == "NOTICE") {
            if (contextServer == nullptr) return;

            BString senderNick = prefix;
            int32 exclamIdx = senderNick.FindFirst("!");
            if (exclamIdx != B_ERROR) senderNick.Truncate(exclamIdx);            

            // The nickname may carry the color tags put in before it (see MSG_IRC_RECEIVED): the line shows them, but the
            // name used for the ignore list, the tabs and the alerts is the plain one.
            BString taggedNick = senderNick;
            for (int32 tagAt = senderNick.FindFirst("[C:"); tagAt != B_ERROR; tagAt = senderNick.FindFirst("[C:")) {
                int32 tagEnd = senderNick.FindFirst("]", tagAt);
                if (tagEnd == B_ERROR) break;
                senderNick.Remove(tagAt, tagEnd - tagAt + 1);
            }
            senderNick.ReplaceAll("[B]", "");
            senderNick.ReplaceAll("[R]", "");
            
            // --- UPDATED: WILDCARD PRIVMSG / NOTICE FILTER ENGINE ---
            if (senderNick.Length() > 0 && !contextServer->fRuntimeIgnoreList.empty()) {
                bool shouldDrop = false;
                for (const auto& ignoredNick : contextServer->fRuntimeIgnoreList) {
                    if (MatchWildcard(senderNick.String(), ignoredNick.c_str())) {
                        shouldDrop = true;
                        break;
                    }
                }
                if (shouldDrop) {
                    return; // SILENTLY DROP PACKET PAYLOAD MESSAGES
                }
            }

            int32 msgTargetSpace = line.FindFirst(" ");
            BString targetRoom = line;
            if (msgTargetSpace != B_ERROR) targetRoom.Truncate(msgTargetSpace);
            targetRoom.ReplaceAll(" ", "");

            // =========================================================================
            // DCC (file transfer) requests: handed to the DCC manager, never shown as chat.
            // Only private requests count; a DCC "sent" to a whole channel is ignored.
            // =========================================================================
            if (command == "PRIVMSG" && trailing.StartsWith("\x01" "DCC ")) {
                if (gDccManager != nullptr && !targetRoom.StartsWith("#") && !targetRoom.StartsWith("&")) {
                    BString dccRequest = trailing;
                    dccRequest.RemoveAll("\x01");
                    gDccManager->HandleCtcp(contextServer, senderNick, dccRequest);
                }
                return;
            }

            // =========================================================================
            // OPENSSL INTEGRATED CTCP AUTOMATED RESPONSE ENGINE
            // =========================================================================
            if (command == "PRIVMSG" && trailing.StartsWith("\x01") && trailing.EndsWith("\x01")) {
                BString ctcpQuery = trailing;
                ctcpQuery.RemoveAll("\x01");
                
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                int activeFd = (gServerRawSockets.count(static_cast<void*>(contextServer)) > 0) ? 
                                gServerRawSockets[static_cast<void*>(contextServer)] : -1;

                if (activeSslHandle != nullptr && activeFd >= 0) {
                    BString ctcpResponse = "";
                    BString logText = "";

                    if (ctcpQuery.StartsWith("VERSION")) {
                        // (VERSION_STRING names the program, the version and the system by itself)
                        ctcpResponse << "NOTICE " << senderNick << " :\x01VERSION " << AppInfo::VERSION_STRING << "\x01\r\n";
                        logText << "--- [CTCP] Version query from " << senderNick << " answered automatically via OpenSSL.\n";
                    }
                    else if (ctcpQuery.StartsWith("PING")) {
                        ctcpResponse << "NOTICE " << senderNick << " :\x01" << ctcpQuery << "\x01\r\n";
                        logText << "--- [CTCP] PING query from " << senderNick << " replied over secure context.\n";
                    }

                    if (ctcpResponse.Length() > 0) {
                        SSL_write(activeSslHandle, ctcpResponse.String(), ctcpResponse.Length());
                        LogToItemBuffer(FindServerLogNode(contextServer), logText);
                    }
                }
            }

            // --- Map visual ServerTreeItem node down to its backend Config indices safely ---
            std::string targetServerName = contextServer->Text();
            bool foundProfile = false;
            size_t resolvedIndex = 0;
            bool resolvedIsCustom = false;
            ServerConfig* resolvedProfile = nullptr;

            for (size_t i = 0; i < cfg.servers.size(); i++) {
                if (cfg.servers[i].name == targetServerName) {
                    resolvedIndex = i;
                    resolvedIsCustom = false;
                    foundProfile = true;
                    resolvedProfile = &cfg.servers[i];
                    break;
                }
            }
            if (!foundProfile) {
                for (size_t i = 0; i < cfg.customServers.size(); i++) {
                    if (cfg.customServers[i].name == targetServerName) {
                        resolvedIndex = i;
                        resolvedIsCustom = true;
                        foundProfile = true;
                        resolvedProfile = &cfg.customServers[i];
                        break;
                    }
                }
            }

            // =========================================================================
            // NATIVE HAIKU DESKTOP NOTIFICATION ENGINE (NESTED SECURELY IN SCOPE)
            // =========================================================================
            if (command == "PRIVMSG" && contextServer != nullptr && resolvedProfile != nullptr) {
                if (resolvedProfile->nickAlert) {
                    BString currentNick = contextServer->GetNick();
                    BString lowerMsg = trailing; 
                    lowerMsg.ToLower();
                    currentNick.ToLower();

                    // Only send toast notifications if your active handle is mentioned and didn't come from you
                    if (senderNick.ICompare(contextServer->GetNick()) != 0 && 
                        lowerMsg.FindFirst(currentNick) != B_ERROR) {
                        
                        BNotification highlightAlert(B_INFORMATION_NOTIFICATION);
                        highlightAlert.SetGroup("Cricket IRC");
                        
                        BString alertTitle;
                        alertTitle << "[" << contextServer->Text() << "] " << targetRoom << " - " << senderNick;
                        highlightAlert.SetTitle(alertTitle.String());
                        highlightAlert.SetContent(trailing.String());
                        
                        highlightAlert.Send(); 
                    }
                }
            }
            // =========================================================================

            // Establish destination nodes supporting Channels AND Private Message Queries

            BStringItem* targetNode = nullptr;
            if (targetRoom.StartsWith("#")) {
                targetNode = FindChannelNode(contextServer, targetRoom);
            } else {
                // Look for an existing one-on-one query tab under this explicit server
                targetNode = FindChannelNode(contextServer, senderNick);
                
                // === AUTOMATION HOOK: Auto-create tab if someone pings us first ===
                if (targetNode == nullptr && contextServer != nullptr) {
                    size_t activeServerIdx = contextServer->GetIndex();
                    bool activeServerIsCustom = contextServer->IsCustom();

                    ChannelTreeItem* newQueryNode = new ChannelTreeItem(senderNick.String(), 
                                                                        activeServerIdx, 
                                                                        activeServerIsCustom);
                    
                    fChannelTree->AddUnder(newQueryNode, contextServer);
                    fChannelTree->Expand(contextServer);
                    
                    // Allocate an empty list container for their user panel cache matrix
                    fChannelUsers[newQueryNode] = new BObjectList<UserListItem, true>(20);
                    
                    // Log the opening initialization notice header
                    LogToItemBuffer(newQueryNode, BString("--- Incoming Private Conversation started with ") << senderNick << "\n");
                    
                    targetNode = newQueryNode;
                }
            }

            if (targetNode == nullptr) {
                targetNode = FindServerLogNode(contextServer);
            }

            // =========================================================================
            // UNREAD NOTIFICATION NOTIFIER & UI REFRESH (INTEGRATED)
            // =========================================================================
            ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(targetNode);
            if (chanNode != nullptr) {
                // Handle away state reset if the message came from us
                BString localNickToCheck = (resolvedProfile != nullptr) 
                    ? BString(resolvedProfile->nick.c_str()) 
                    : BString(fMyNick);
                    
                if (senderNick == localNickToCheck) {
                    UpdateUserAwayState(chanNode, senderNick.String(), false);
                }
                
                // Highlight the row if the user is not actively viewing this channel/query
                if (!chanNode->IsSelected()) {
                    chanNode->SetUnread(true);
                    int32 itemIdx = fChannelTree->IndexOf(chanNode);
                    if (itemIdx >= 0) {
                        fChannelTree->InvalidateItem(itemIdx);
                    }
                }
            }
            // =========================================================================

            // 2. Thread-Safe Timing Calculation Engine
            BString timestampPrefix = "";
            bigtime_t currentTime = real_time_clock_usecs(); // Native Haiku system clock   
       
            
            if (targetNode != nullptr) {
                int32 intervalMinutes = 30; // Foolproof fallback baseline standard
                int32 activeSrvIdx = GetServerIndexFromNode(targetNode); // Query server index matrix
                
                if (activeSrvIdx >= 0) {
                    if (activeSrvIdx < (int32)cfg.servers.size()) {
                        intervalMinutes = cfg.servers[activeSrvIdx].timestampInterval;
                    } else {
                        int32 cIdx = activeSrvIdx - (int32)cfg.servers.size();
                        if (cIdx >= 0 && cIdx < (int32)cfg.customServers.size()) {
                            intervalMinutes = cfg.customServers[cIdx].timestampInterval;
                        }
                    }
                }

                bigtime_t dynamicIntervalInUsecs = (bigtime_t)intervalMinutes * 60 * 1000000;

                bool needsTimestamp = false;
                if (fLastTimestampTime.count(targetNode) == 0) {
                    needsTimestamp = true;
                } else {
                    bigtime_t lastTime = fLastTimestampTime.find(targetNode)->second;
                    if ((currentTime - lastTime) >= dynamicIntervalInUsecs) {
                        needsTimestamp = true;
                    }
                }

                if (needsTimestamp) {                    
                    fLastTimestampTime[targetNode] = currentTime;
                    time_t rawTime = (time_t)(currentTime / 1000000);
                    struct tm* timeInfo = localtime(&rawTime);                    
                    if (timeInfo != nullptr) {
                        char timeBuffer[32];
                        strftime(timeBuffer, sizeof(timeBuffer), "[%H:%M] ", timeInfo);
                        timestampPrefix = timeBuffer;
                    }
                }
            }

            // =========================================================================
            // INTEGRATED HOOK: UNIVERSAL INBOUND SERVICES SCANNER & DISPATCH (ANTI-FLOOD GATE)
            // =========================================================================
            // Strict match validation layout targets service bots explicitly
            bool isServicesMessage = (prefix.IFindFirst("nickserv") != B_ERROR || 
                                      prefix.IFindFirst("services") != B_ERROR || 
                                      senderNick.ICompare("NickServ") == 0);
                                      
            bool isIdentifyChallenge = (line.IFindFirst("identify") != B_ERROR || 
                                        trailing.IFindFirst("identify") != B_ERROR ||
                                        line.IFindFirst("authenticate") != B_ERROR ||
                                        line.IFindFirst("registered and protected") != B_ERROR ||
                                        line.IFindFirst("access list") != B_ERROR ||
                                        trailing.IFindFirst("access list") != B_ERROR);

            // STRICT INTERCEPT GUARD: Only scan if it's a real chat command AND matches a known service bot prefix
            if ((command == "PRIVMSG" || command == "NOTICE") && isServicesMessage && isIdentifyChallenge) {
                if (contextServer != nullptr && !contextServer->fSASLSuccess && !contextServer->fHasIdentifiedThisSession) {                
                    
                    if (cfg.debugEnable) printf("[DEBUG_NOTICE] [%s] TRUE Fallback service request matched. Processing credentials...\n", contextServer->Text());
                    
                    if (foundProfile && resolvedProfile != nullptr) {
                        
                        // =========================================================================
                        // INTEGRATED UPPER-LEVEL CERTFP INTERCEPT ENGINE
                        // =========================================================================
                        if (resolvedProfile->useCertFP) {
                            if (cfg.debugEnable) printf("[DEBUG_NOTICE] [%s] CertFP bypass engaged. Suppressing NickServ loop.\n", contextServer->Text());
                            
                            // 1. Drop a clean, muted confirmation status note to your server view
                            BString certfpNotice = "--- [Authentication] Certificate authentication (CertFP) is active. Muting service identification prompts.\n";
                            LogToItemBuffer(FindServerLogNode(contextServer), certfpNotice);
                            
                            // 2. Hard lock the anti-flood machine state to suppress follow-up alert lines
                            contextServer->fHasIdentifiedThisSession = true;
                            
                            // 3. MUTATION PASS: Completely wipe out the strings so the rest of the layout engine lower down cannot print or process anything!
                            trailing.Truncate(0);
                            line.Truncate(0);
                            command.Truncate(0);
                        }
                        // =========================================================================

                        else if (!resolvedProfile->pass.empty()) {
                            BString autoIdentify = "";
                            BString currentTargetHost = contextServer->GetHost();

                            if (currentTargetHost.IFindFirst("oftc.net") != B_ERROR) {
                                autoIdentify << "IDENTIFY " << resolvedProfile->pass.c_str() << "\r\n";
                            } else {
                                autoIdentify << "PRIVMSG NickServ :IDENTIFY " << resolvedProfile->pass.c_str() << "\r\n";
                            }
                            
                            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                            int activeFd = (gServerRawSockets.count(static_cast<void*>(contextServer)) > 0) ? 
                                            gServerRawSockets[static_cast<void*>(contextServer)] : -1;

                            if (activeSslHandle != nullptr && activeFd >= 0) {
                                SSL_write(activeSslHandle, autoIdentify.String(), autoIdentify.Length());
                                contextServer->fHasIdentifiedThisSession = true;
                                if (cfg.debugEnable) printf("[DEBUG_NOTICE] [%s] Auto-Identify sent via SSL_write. Anti-flood gate activated.\n", contextServer->Text());
                            }

                            BString logNotice = "--- [Auto-Services] Pre-registration identification payload sent to NickServ.\n";
                            LogToItemBuffer(FindServerLogNode(contextServer), logNotice);
                        }
                    }
                }
            }
            // =========================================================================

            // --- PROTECTIVE SHORT-CIRCUIT PASSTHROUGH ---
            if (command.Length() == 0 || trailing.Length() == 0) {
                return;
            }
            // ---------------------------------------------



            // Assemble and Format Chat Log Lines
            BString formattedMessage = "";
            if (timestampPrefix.Length() > 0) {
                formattedMessage << timestampPrefix;
            }

            if (command == "PRIVMSG") {
                BString messageBody = trailing;

                // =========================================================================
                //  CTCP ACTION /me GREEDY DECODER HOOK
                // =========================================================================
                // Breaking up string literals prevents the preprocessor from misinterpreting the hex bounds!
					if (messageBody.StartsWith("\x01" "ACTION ") || messageBody.StartsWith("\001" "ACTION ")) {

                    // Strip the leading \x01ACTION marker safely
                    messageBody.Remove(0, 8);
                    
                    // Strip the trailing \x01 marker if it exists
                    if (messageBody.EndsWith("\x01") || messageBody.EndsWith("\001")) {
                        messageBody.Truncate(messageBody.Length() - 1);
                    }
                    
                    // Format as classic standard action text output style: * Nick message
                    formattedMessage << "* " << taggedNick << " " << messageBody << "\n";
                } else {
                    // Standard explicit room message delivery style
                    formattedMessage << "<" << taggedNick << "> " << messageBody << "\n";
                }
            } else {
                formattedMessage << "-!- " << taggedNick << " NOTICE: " << trailing << "\n";
            }

            // Append formatting payload to the matching memory array cell tracking keys
            LogToItemBuffer(targetNode, formattedMessage);

            // =========================================================================
            // UNIFIED INTERFACE GRAPHICS REPAINT FOR AUTOTABS & MOTD LOGS
            // =========================================================================
            if (fActiveBufferItem == targetNode) {
                if (fCustomChatLog != nullptr) {
                    fCustomChatLog->InvalidateLayout();
                    fCustomChatLog->Invalidate();
                } else if (fChatLog != nullptr) {
                    fChatLog->Invalidate();
                }
            }            
             return; 
        }   













		// LAST 
        // Bracket-Sanitized Global Server Protocol Fallback Route
        if (trailing.Length() > 0) {
            if (contextServer == nullptr) {
                contextServer = fCurrentServerNode;
            }
            
            // =========================================================================
            // STANDALONE FALLBACK SERVER LOGGING TRACK
            // =========================================================================
            // Captures all raw protocols and server numeric data bursts not managed elsewhere
            if (contextServer != nullptr) {
                BString rawLog;
                rawLog << trailing << "\n";
                LogToItemBuffer(FindServerLogNode(contextServer), rawLog);
            }
        }
    }

	
	
	

static status_t NetworkLoop(void* data) {    	
    ServerTreeItem* targetNode = static_cast<ServerTreeItem*>(data);
    if (targetNode == nullptr) {
       if (cfg.debugEnable) printf("[DEBUG_LOOP] CRITICAL: targetNode is NULL.\n");
        return B_ERROR;
    }

    CricketWindow* window = dynamic_cast<CricketWindow*>(be_app->WindowAt(0));
    if (window == nullptr) {
       if (cfg.debugEnable) printf("[DEBUG_LOOP] CRITICAL: CricketWindow context is NULL.\n");
        return B_ERROR;
    }
	
   if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Starting thread connection pipeline.\n", targetNode->Text());
    targetNode->fHasFinalizedCap = false;
    targetNode->fHasIdentifiedThisSession = false;
    targetNode->fSASLSuccess = false;
    targetNode->fUserRequestedDisconnect = false;

    BNetworkAddress address(targetNode->GetHost().String(), targetNode->GetPort());
    
    // 1. Thread-Safe Profiling Lookups (Executed once safely at the entryway!)
    bool useSASL = false;
    bool useCertFP = false;
    std::string certName = "";
    std::string cachedPass = ""; 
    std::string cachedNick = targetNode->GetNick().String();
    
    std::string cachedCertFile = "";
    std::string cachedKeyFile = "";

    BString currentLoopHost = targetNode->GetHost();
    for (const auto& srv : cfg.servers) {
        if (currentLoopHost.ICompare(srv.host.c_str()) == 0) {
            useSASL = srv.useSASL; useCertFP = srv.useCertFP; certName = srv.certProfileName; cachedPass = srv.pass;
            cachedCertFile = srv.certFileName; cachedKeyFile = srv.keyFileName;
            break;
        }
    }
    for (const auto& srv : cfg.customServers) {
        if (currentLoopHost.ICompare(srv.host.c_str()) == 0) {
            useSASL = srv.useSASL; useCertFP = srv.useCertFP; certName = srv.certProfileName; cachedPass = srv.pass;
            cachedCertFile = srv.certFileName; cachedKeyFile = srv.keyFileName;
            break;
        }
    }

    if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Target Parameters -> useSASL: %d, useCertFP: %d, cachedNick: '%s'\n", 
           targetNode->Text(), useSASL, useCertFP, cachedNick.c_str());

    // 2. Establish raw TCP connection pipeline via BNetEndpoint
    BNetEndpoint* localSocket = new BNetEndpoint();
    if (localSocket->Connect(targetNode->GetHost().String(), targetNode->GetPort()) != B_OK) {
        if (window->Lock()) {
            BMessage* reply = new BMessage(MSG_IRC_RECEIVED);
            reply->AddString("text", BString("Connection failed to ") << targetNode->GetHost() << "\n");
            reply->AddPointer("server_node", targetNode);
            window->PostMessage(reply);
            window->Unlock();
        }
        delete localSocket;
        return B_ERROR;
    }

    // 3. OpenSSL Manual TLS Handshake Layer
    SSL* globalSslHandle = nullptr;
    SSL_CTX* globalSslContext = nullptr;

    BPath certPath;
    BPath keyPath;
    bool hasValidCert = false;
    
    std::string targetCertName = (!cachedCertFile.empty()) ? cachedCertFile : "nick.crt";
    std::string targetKeyName  = (!cachedKeyFile.empty())  ? cachedKeyFile  : "nick.key";

    if (useCertFP) {
        if (find_directory(B_USER_SETTINGS_DIRECTORY, &certPath) == B_OK &&
            find_directory(B_USER_SETTINGS_DIRECTORY, &keyPath) == B_OK) {
            
            certPath.Append("cricket/certs");
            certPath.Append(targetCertName.c_str());
            
            keyPath.Append("cricket/certs");
            keyPath.Append(targetKeyName.c_str());
            
            struct stat stCert, stKey;
            if (stat(certPath.Path(), &stCert) == 0 && stat(keyPath.Path(), &stKey) == 0) {
                hasValidCert = true;
                if (cfg.debugEnable) {
                    printf("[DEBUG_LOOP] [%s] CertFP files verified -> CRT: '%s', KEY: '%s'\n", 
                           targetNode->Text(), targetCertName.c_str(), targetKeyName.c_str());
                }
            } else {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] WARNING: CertFP files missing on disk! Verification failed.\n", targetNode->Text());
            }
        }
    }

    //  Instantiate OpenSSL Context universally for all servers!
    globalSslContext = SSL_CTX_new(TLS_client_method());
    if (globalSslContext != nullptr) {
        
        //  Only load user-defined identity keys if CertFP is explicitly validated
        if (hasValidCert) {
            if (SSL_CTX_use_certificate_chain_file(globalSslContext, certPath.Path()) != 1) {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] OpenSSL Error: Failed to chain public certificate component.\n", targetNode->Text());
            }
            if (SSL_CTX_use_PrivateKey_file(globalSslContext, keyPath.Path(), SSL_FILETYPE_PEM) != 1) {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] OpenSSL Error: Failed to link private cryptographic key component.\n", targetNode->Text());
            } else {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] OpenSSL verified and locked custom private keys cleanly.\n", targetNode->Text());
            }
        }

        //  Allocation handles and encryption connection calls now run safely outside the cert file logic check!
        globalSslHandle = SSL_new(globalSslContext);
        if (globalSslHandle != nullptr) {
            SSL_set_fd(globalSslHandle, localSocket->Socket());
            
            if (SSL_connect(globalSslHandle) != 1) {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] SSL Handshake Failed via OpenSSL pipeline.\n", targetNode->Text());
            } else {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Secure TLS encryption handshake fully completed.\n", targetNode->Text());
                // A real connection made it up; reset the auto-reconnect backoff/give-up counter.
                targetNode->fReconnectAttempts = 0;
            }
        }
    }



    window->Lock(); 
    window->fServerSockets[targetNode] = localSocket;
    gServerSslHandles[static_cast<void*>(targetNode)] = globalSslHandle;
    gServerRawSockets[static_cast<void*>(targetNode)] = localSocket->Socket();
    
    if (targetNode == window->fLiberaNode) window->fLiberaSocket = localSocket;
    if (targetNode == window->fOftcNode)   window->fOftcSocket = localSocket;
    window->Unlock();

      // 4. Outbound Handshake Registrations
    if (targetNode->GetPass().Length() > 0 && !useSASL) {
        BString passHandshake; passHandshake << "PASS " << targetNode->GetPass() << "\r\n";
        SSL_write(globalSslHandle, passHandshake.String(), passHandshake.Length());
    }

    BString capHandshake = "CAP LS 302\r\n";
    SSL_write(globalSslHandle, capHandshake.String(), capHandshake.Length());

    BString nickHandshake; nickHandshake << "NICK " << targetNode->GetNick() << "\r\n";
    SSL_write(globalSslHandle, nickHandshake.String(), nickHandshake.Length());
	
    BString userHandshake; userHandshake << "USER " << targetNode->GetNick() << " 0 * :Cricket IRC Client\r\n";
    SSL_write(globalSslHandle, userHandshake.String(), userHandshake.Length());
    
    // =========================================================================
    //  CAP ENROLLMENT HANDSHAKE ASSIGNMENTS
    // =========================================================================
    if (!useSASL && !useCertFP) {
        BString finalizeCap = "CAP END\r\n";
        SSL_write(globalSslHandle, finalizeCap.String(), finalizeCap.Length());
        
        // REMOVED: targetNode->fHasFinalizedCap = true;
        // Letting this remain false allows ParseAndDisplayIRC to process 
        // the incoming server CAP lines natively without throwing them out!
        
        if (cfg.debugEnable) {
            LogDebugStream(targetNode->Text(), "OUTGOING", finalizeCap.String(), finalizeCap.Length());
        }
    }
    // =========================================================================



    // =========================================================================
    // 5. HIGH-SPEED MAIN STREAM READ LOOP (STATIC ARRAY CONTAINER)
    // =========================================================================
    //  Swapped 'char buffer;' for a true 1024-byte static block array!
    char buffer[1024]; 
    ssize_t bytesRead;
    BString lineBuffer;
    
    if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Entering data streaming loop pass (Buffer size: 1024).\n", targetNode->Text());

    while ((bytesRead = SSL_read(globalSslHandle, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytesRead] = '\0'; // Natively safe termination bounds pass!          

        lineBuffer.Append(buffer, bytesRead);

        // =========================================================================
        // DIAGNOSTIC INLINE SASL AUTHENTICATION CHALLENGE INTERCEPT ENGINE
        // =========================================================================
        if (lineBuffer.IFindFirst("AUTHENTICATE +") != B_ERROR) {
            if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] INLINE HOOK: Captured raw 'AUTHENTICATE +' challenge token!\n", targetNode->Text());
            
            std::string rawPayload = cachedNick;
            rawPayload.push_back('\0'); rawPayload += cachedNick; rawPayload.push_back('\0'); rawPayload += cachedPass;
            
            BString sendPayload;
            sendPayload << "AUTHENTICATE " << base64_encode(rawPayload).c_str() << "\r\n";
            
            if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Transmitting Base64 dynamic token frame payload down the wire...\n", targetNode->Text());
            ssize_t written = SSL_write(globalSslHandle, sendPayload.String(), sendPayload.Length());
            if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Handshake challenge payload transmitted. (Bytes written: %ld)\n", targetNode->Text(), written);
            
            lineBuffer.ReplaceAll("AUTHENTICATE +", "");
            lineBuffer.ReplaceAll("\r", ""); lineBuffer.ReplaceAll("\n", "");
            if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Line cache cleared. Resuming reader loop stream.\n", targetNode->Text());
            continue;
        }
        // =========================================================================

        int32 newlinePos;
        while ((newlinePos = lineBuffer.FindFirst("\n")) != B_ERROR) {
            BString line;
            lineBuffer.CopyInto(line, 0, newlinePos + 1);
            lineBuffer.Remove(0, newlinePos + 1);
            BString cleanLine = line;
            cleanLine.ReplaceAll("\r", ""); cleanLine.ReplaceAll("\n", ""); cleanLine.Trim();

            if (cleanLine.Length() == 0) continue;

            if (cleanLine.StartsWith("PING")) {
                BString pong = cleanLine;
                pong.Replace("PING", "PONG", 1);
                pong << "\r\n"; 
                SSL_write(globalSslHandle, pong.String(), pong.Length());
                continue;
            }

            // =========================================================================
            // IRC COMMAND TOKEN DECODER (Prevents substring false-positives)
            // =========================================================================
            bool isRegistrationLine = false;
            
            // IRC format: [ :prefix ] <command> [ params ]
            int32 commandStart = 0;
            if (cleanLine.StartsWith(":")) {
                commandStart = cleanLine.FindFirst(" ");
                if (commandStart != B_ERROR) {
                    commandStart++; // Move past the space to the start of the command
                }
            }

            if (commandStart != B_ERROR && commandStart < cleanLine.Length()) {
                // Find where the command token ends
                int32 commandEnd = cleanLine.FindFirst(" ", commandStart);
                BString commandToken;
                
                if (commandEnd != B_ERROR) {
                    cleanLine.CopyInto(commandToken, commandStart, commandEnd - commandStart);
                } else {
                    cleanLine.CopyInto(commandToken, commandStart, cleanLine.Length() - commandStart);
                }

                // Strictly validate the isolated command token
                if (commandToken == "CAP" || commandToken == "903" || commandToken == "904") {
                    isRegistrationLine = true;
                }
            }

            if (isRegistrationLine) {
                if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Forwarding to UI Handler -> '%s'\n", targetNode->Text(), cleanLine.String());                

                // If the UI handler drops messages flagged as CAP/903/904,  
                // explicitly flag this BMessage so the UI window knows, 
                // it's a registration command or handle it here.

            }
            // =========================================================================

            BMessage* reply = new BMessage(MSG_IRC_RECEIVED);
            reply->AddString("text", cleanLine.String());
            reply->AddPointer("server_node", targetNode);
            window->PostMessage(reply);

        }
    }        
     

    // A disconnect the user asked for (the "Disconnect" menu action) must never trigger
    // auto-reconnect, even though it unblocks this same read loop just like a real drop
    // does. Consume the flag here either way so it can't leak into a later, real drop.
    bool wasUserRequestedDisconnect = targetNode->fUserRequestedDisconnect;
    targetNode->fUserRequestedDisconnect = false;

    bool triggerReconnect = targetNode->IsAutoReconnect() && !wasUserRequestedDisconnect;

    if (cfg.debugEnable && wasUserRequestedDisconnect) {
        printf("[DEBUG_RECONN] [%s] Disconnect was user-requested; auto-reconnect suppressed for this drop.\n", targetNode->Text());
    }

    if (be_app->CountWindows() > 0 && be_app->WindowAt(0) == window) {
        if (window->Lock()) {
            window->fServerSockets.erase(targetNode);
            window->fServerThreads.erase(targetNode);
            gServerSslHandles.erase(static_cast<void*>(targetNode));
            gServerRawSockets.erase(static_cast<void*>(targetNode));
            if (targetNode == window->fLiberaNode) { window->fLiberaThread = -1; window->fLiberaSocket = nullptr; }
            if (targetNode == window->fOftcNode)   { window->fOftcThread = -1;   window->fOftcSocket = nullptr; }
            window->Unlock();
        }
    }

    if (triggerReconnect) {
        // --- RECONNECT BACKOFF / GIVE-UP GATE ---
        // Escalating delay per consecutive failed attempt (capped), and give up after a
        // fixed number of tries instead of hammering a dead server/network forever.
        targetNode->fReconnectAttempts++;

        const int kReconnectDelaysSecs[] = {5, 10, 20, 30, 60};
        const int kMaxDelayIndex = (int)(sizeof(kReconnectDelaysSecs) / sizeof(kReconnectDelaysSecs[0])) - 1;
        const int32 kMaxReconnectAttempts = 8;

        if (targetNode->fReconnectAttempts > kMaxReconnectAttempts) {
            if (be_app->CountWindows() > 0 && be_app->WindowAt(0) == window && window->Lock()) {
                BMessage* reply = new BMessage(MSG_IRC_RECEIVED);
                BString giveUpMsg;
                giveUpMsg << "--- [Auto-Reconnect] Gave up after " << kMaxReconnectAttempts
                          << " failed attempts. Use Connect to try again manually.\n";
                reply->AddString("text", giveUpMsg);
                reply->AddPointer("server_node", targetNode);
                window->PostMessage(reply);
                window->Unlock();
            }
            targetNode->fReconnectAttempts = 0;
        } else {
            int delayIdx = (int)targetNode->fReconnectAttempts - 1;
            if (delayIdx > kMaxDelayIndex) delayIdx = kMaxDelayIndex;
            int delaySecs = kReconnectDelaysSecs[delayIdx];

            if (cfg.debugEnable) {
                printf("[DEBUG_RECONN] [%s] Auto-reconnect attempt %d of %d: waiting %ds before retrying.\n",
                    targetNode->Text(), (int)targetNode->fReconnectAttempts, (int)kMaxReconnectAttempts, delaySecs);
            }

            // Safe to block here: this is the background connection thread on its way out,
            // not the UI thread, and it has already removed itself from every tracking map.
            snooze((bigtime_t)delaySecs * 1000000);

            if (be_app->CountWindows() > 0 && be_app->WindowAt(0) == window && window->Lock()) {
                BMessage* reconnectMessage = new BMessage(MSG_RECONNECT_SERVER);
                reconnectMessage->AddPointer("server_item", targetNode);
                window->PostMessage(reconnectMessage);
                window->Unlock();
            }
        }
    }

    if (globalSslHandle) SSL_free(globalSslHandle);
    if (globalSslContext) SSL_CTX_free(globalSslContext);
    delete localSocket;
    if (cfg.debugEnable) printf("[DEBUG_LOOP] [%s] Thread pipeline clean-up complete. Exiting.\n", targetNode->Text());
    return B_OK;
}









public:
    virtual void WindowActivated(bool active) override {
        BWindow::WindowActivated(active);
        // another window took the focus: the popup closes
        if (!active && fActiveIconPopup != nullptr)
            fActiveIconPopup->PostMessage(B_QUIT_REQUESTED);
    }

    void DispatchMessage(BMessage* message, BHandler* handler) override {
        // The Emots popup does not take the focus (so the Emots button can close it again): a click
        // anywhere else in this window closes it
        if (message->what == B_MOUSE_DOWN && fActiveIconPopup != nullptr && handler != fIconToggleButton)
            fActiveIconPopup->PostMessage(B_QUIT_REQUESTED);

        // 1. LEFT-CLICK INTERCEPTOR: Catch clicks on WebPositive URL links inside fChatLog
        if (message->what == B_MOUSE_DOWN && handler == fChatLog) {
            int32 buttons;
            BPoint point;
            
            if (message->FindInt32("buttons", &buttons) == B_OK && buttons == B_PRIMARY_MOUSE_BUTTON) {
                message->FindPoint("be:view_where", &point);
                
                int32 textOffset = fChatLog->OffsetAt(point);
                if (textOffset >= 0) {
                    BString fullChatHistory(fChatLog->Text());
                    
                    int32 urlStart = fullChatHistory.IFindLast("http://", textOffset);
                    if (urlStart == B_ERROR) {
                        urlStart = fullChatHistory.IFindLast("https://", textOffset);
                    }
                    
                    if (urlStart != B_ERROR) {
                        int32 urlEnd = fullChatHistory.FindFirst(" ", urlStart);
                        int32 newlineCheck = fullChatHistory.FindFirst("\n", urlStart);
                        
                        if (urlEnd == B_ERROR || (newlineCheck != B_ERROR && newlineCheck < urlEnd)) {
                            urlEnd = newlineCheck;
                        }
                        if (urlEnd == B_ERROR) {
                            urlEnd = fullChatHistory.Length();
                        }

                        if (textOffset >= urlStart && textOffset < urlEnd) {
                            BString targetURL;
                            fullChatHistory.CopyInto(targetURL, urlStart, urlEnd - urlStart);
                            targetURL.ReplaceAll("\r", "");
                            targetURL.ReplaceAll("\n", "");
                            targetURL.Trim();

                            if (targetURL.Length() > 0) {
                                const char* args[] = { targetURL.String(), nullptr };
                                
                                if (be_roster->Launch("application/x-vnd.WebPositive", 1, const_cast<char**>(args)) != B_OK) {
                                    be_roster->Launch("text/html", 1, const_cast<char**>(args));
                                }
                                return; // Stop early so text doesn't highlight
                            }
                        }
                    }
                }
            }
        }
        
        // 2. RIGHT-CLICK INTERCEPTOR: Triggers Context Menus on the Sidebar Tree (fChannelTree)
        if (message->what == B_MOUSE_DOWN && handler == fChannelTree) {
            int32 buttons;
            if (message->FindInt32("buttons", &buttons) == B_OK && buttons == B_SECONDARY_MOUSE_BUTTON) {
                BPoint point;
                message->FindPoint("be:view_where", &point);                
                int32 index = fChannelTree->IndexOf(point);                 
                if (index >= 0) {
                    fChannelTree->Select(index);
                    BListItem* generalItem = fChannelTree->ItemAt(index);
                    
                    if (generalItem != nullptr) {
                        ServerTreeItem* serverItem = dynamic_cast<ServerTreeItem*>(generalItem);
                        if (serverItem != nullptr) {
                            ShowContextMenu(fChannelTree->ConvertToScreen(point), serverItem);
                            return; 
                        }
                        
                        ChannelTreeItem* chanItem = dynamic_cast<ChannelTreeItem*>(generalItem);
                        if (chanItem != nullptr) {
                            ShowContextMenu(fChannelTree->ConvertToScreen(point), chanItem);
                            return; 
                        }
                    }
                }
            }
        }


        
        // Pass everything else to the default handler loop
        BWindow::DispatchMessage(message, handler);
    }




	//@messagereceived
    void MessageReceived(BMessage* message) override {
        switch (message->what) {
        	
        case MSG_TOGGLE_FULLSCREEN: {
            // As Haiku's Terminal does it: no border, the size of the screen, and neither movable nor resizable
            // until it is turned off, when the window goes back to where it was.
            if (!fSavedFrame.IsValid()) {
                BScreen screen(this);
                fSavedFrame = Frame();
                fSavedLook = Look();
                SetLook(B_NO_BORDER_WINDOW_LOOK);
                ResizeTo(screen.Frame().Width() + 1, screen.Frame().Height() + 1);
                MoveTo(screen.Frame().left, screen.Frame().top);
                SetFlags(Flags() | (B_NOT_RESIZABLE | B_NOT_MOVABLE));
                gMainWindowFullScreen = true;
            } else {
                SetFlags(Flags() & ~(B_NOT_RESIZABLE | B_NOT_MOVABLE));
                ResizeTo(fSavedFrame.Width(), fSavedFrame.Height());
                MoveTo(fSavedFrame.left, fSavedFrame.top);
                SetLook(fSavedLook);
                fSavedFrame = BRect(0, 0, -1, -1);
                gMainWindowFullScreen = false;
            }
            break;
        }

        case MSG_SHOW_SPELLCHECK_POPUP: {
            if (!cfg.enableSpellCheck) {
                if (fSpellPopup != nullptr) {
                    fSpellPopup->Lock();
                    fSpellPopup->Quit();
                    fSpellPopup = nullptr;
                }
                break;
            }

            BPoint screenPos;
            if (message->FindPoint("position", &screenPos) == B_OK) {
                if (fSpellPopup != nullptr) {
                    fSpellPopup->Lock();
                    fSpellPopup->Quit();
                    fSpellPopup = nullptr;
                }

                fSpellPopup = new SpellPopup(screenPos, message);
                fSpellPopup->Show();
            }
            break;
        }


        case MSG_DISMISS_SPELLCHECK_POPUP: {
            if (fSpellPopup != nullptr) {
                fSpellPopup->Lock();
                fSpellPopup->Quit();
                fSpellPopup = nullptr;
            }
            break;
        }
        	

        // =========================================================================
        // GOOGLE TRANSLATE SELECTION EXTENSION (MAIN WINDOW IMPLEMENTATION)
        // =========================================================================
        case 'trns': {
            BString targetLanguage = "en"; 
            if (message->FindString("lang", &targetLanguage) != B_OK) {
                targetLanguage = "en";
            }

            // Unpack the full text selection string directly from the message payload basket
            BString selectedText = "";
            if (message->FindString("text", &selectedText) != B_OK) {
                // Safe component fallback check if the text field was somehow missing
                if (fCustomChatLog != nullptr) {
                    selectedText = fCustomChatLog->GetSelectedText();
                }
            }

            // Trim any layout whitespace remnants or stray characters safely
            selectedText.Trim();
            selectedText.ReplaceAll("\r", "");
            selectedText.ReplaceAll("\n", " ");
            selectedText.Trim();

            // =========================================================================
            // UNIFIED WEB TRANSLATOR (MIMICS GOOGLE SEARCH W/ STRING APPENDING)
            // =========================================================================
            if (selectedText.Length() > 0) {
                // URL-escape special network characters securely (Matches Search engine logic)
                selectedText.ReplaceAll("%", "%25"); // Escape percent signs first
                selectedText.ReplaceAll(" ", "+");   // Google Search uses '+' for spaces
                selectedText.ReplaceAll("&", "%26");
                selectedText.ReplaceAll("?", "%3F");
                selectedText.ReplaceAll("=", "%3D");
                selectedText.ReplaceAll("#", "%23");
                selectedText.ReplaceAll("/", "%2F"); 
                
                BString translateUrl = "https://duckduckgo.com"; 
				translateUrl = cfg.searchEngine.c_str();
                translateUrl << "/search?q=translate+" << selectedText << "+in+" << targetLanguage;
                // =========================================================================


                // Package web link as a port-safe atomic argument pass array
                char* args[] = {
                    (char*)translateUrl.String(),
                    nullptr
                };

                // Command the App Roster to launch default browser cleanly via system mime-type
                status_t err = be_roster->Launch("text/html", 1, args);
                
                if (err != B_OK && err != B_ALREADY_RUNNING) {
                    // Direct Binary Signature lookup fallback if global mapping hits a block
                    entry_ref browserRef;
                    if (be_roster->FindApp("text/html", &browserRef) == B_OK) {
                        err = be_roster->Launch(&browserRef, 1, args);
                    }
                }

                // HIGH-SPEED FALLBACK ENGINE: If Haiku's Roster restricts direct query parameters,
                // this native POSIX shell utility will fire it directly into WebPositive instantly!
                if (err != B_OK && err != B_ALREADY_RUNNING) {
                    BString fallbackShellCmd = BString("open \"") << translateUrl << "\" &";
                    system(fallbackShellCmd.String());
                }
            }
            break;
        }
        
  

        // =========================================================================
        // UNIFIED HANDLER FOR CONTEXT ACTION: CHOOSE USER NICKNAME COLOR ('cxcl')
        // =========================================================================
        case MSG_CONTEXT_ADD_COLOR: {
            BString targetNick;
            void* serverPtr = nullptr;
            
            if (message->FindString("target_nick", &targetNick) == B_OK) {
                
                // Method A: Grab direct pointer (used by userlist / direct nick clicks)
                if (message->FindPointer("context_server", &serverPtr) != B_OK) {
                    
                    // Method B: Resolve text selection via currently active sidebar selection
                    if (fChannelTree != nullptr) {
                        int32 selectedRow = fChannelTree->CurrentSelection();

                        if (selectedRow >= 0) {
                            BListItem* activeItem = fChannelTree->ItemAt(selectedRow);
                            
                            ChannelTreeItem* activeChan = dynamic_cast<ChannelTreeItem*>(activeItem);
                            if (activeChan != nullptr) {
                                BListItem* parentItem = fChannelTree->Superitem(activeChan);
                                if (parentItem != nullptr) {
                                    serverPtr = static_cast<void*>(dynamic_cast<ServerTreeItem*>(parentItem));
                                }
                            } else {
                                ServerTreeItem* activeSrv = dynamic_cast<ServerTreeItem*>(activeItem);
                                if (activeSrv != nullptr) {
                                    serverPtr = static_cast<void*>(activeSrv);
                                }
                            }
                        }
                    }
                }

                // Method C: Final fallback if no selection matches
                if (serverPtr == nullptr) {
                    serverPtr = static_cast<void*>(fCurrentServerNode);
                }

                ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(serverPtr);
                if (serverItem != nullptr && targetNick.Length() > 0) {
                    ServerConfigWindow* configWin = new ServerConfigWindow(this, serverItem, serverItem->GetIndex(), serverItem->IsCustom());
                    configWin->Show();

                    BMessage fillMsg('fllc'); 
                    fillMsg.AddString("nick", targetNick);
                    configWin->PostMessage(&fillMsg);
                }
            }
            break;
        }




        // =========================================================================
        // HANDLER FOR CONTEXT ACTION: MOUSE CLICK CATCH-UP SEARCH
        // =========================================================================
        case MSG_TRIGGER_REPLIES_SEARCH: {
            if (fMyNick.Length() == 0) {
                LogToItemBuffer(fActiveBufferItem, "System Error: Cannot query replies until nickname registration is finalized.\n");
            } else if (fCustomChatLog == nullptr) {
                LogToItemBuffer(fActiveBufferItem, "System Error: Chat view engine canvas is currently unmapped.\n");
            } else {
                BString resultsSummary = "\n--- [Quiet Replies Catch-Up Search Log] ---\n";
                int32 matchCount = 0;
                
                // Read the lines safely right from the active custom draw engine canvas
                int32 totalStoredLines = fCustomChatLog->CountTotalLines(); 
                
                for (int32 i = 0; i < totalStoredLines; ++i) {
                    BString lineText = fCustomChatLog->GetLineTextAt(i);
                    
                    // Perform a case-insensitive check for nickname
                    if (lineText.IFindFirst(fMyNick) != B_ERROR) {
                        resultsSummary << "  " << lineText << "\n";
                        matchCount++;
                    }
                }

                if (matchCount == 0) {
                    resultsSummary << "No background mentions or nickname replies found across active log windows.\n";
                } else {
                    // Isolate the formatting to a temporary string object
                    BString summaryFooter;
                    summaryFooter.SetToFormat("--- Found %" B_PRId32 " total matching unread catch-up threads above ---\n\n", matchCount);
                    
                    // Safely append it to the main block
                    resultsSummary << summaryFooter;
                }


                // Append the output directly to the active channel layout node
                LogToItemBuffer(fActiveBufferItem, resultsSummary);
            }
            break;
        }


        // =========================================================================
        // HANDLER FOR CONTEXT ACTION: ADD NICK TO IGNORE FILTER ENGINE ('igad')
        // =========================================================================
        case 'igad': {
            BString targetNick;
            void* serverPtr = nullptr;
            
            if (message->FindString("target_nick", &targetNick) == B_OK &&
                message->FindPointer("context_server", &serverPtr) == B_OK) {
                
                ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(serverPtr);
                if (serverItem != nullptr && targetNick.Length() > 0) {
                    
                    // 1. Prevent duplicate entries in the live engine vector
                    bool isDuplicate = false;
                    for (const auto& ignored : serverItem->fRuntimeIgnoreList) {
                        if (targetNick.ICompare(ignored.c_str()) == 0) {
                            isDuplicate = true;
                            break;
                        }
                    }
                    
                    if (!isDuplicate) {
                        // 2. Commit the new nickname string to the live runtime engine vector
                        serverItem->fRuntimeIgnoreList.push_back(targetNick.String());
                        
                        // 3. Sync changes straight into back-end persistent config lists
                        std::string srvName = serverItem->Text();
                        bool synced = false;
                        
                        for (auto& srv : cfg.servers) {
                            if (srv.name == srvName) {
                                srv.ignoredNicks.push_back(targetNick.String());
                                synced = true;
                                break;
                            }
                        }
                        if (!synced) {
                            for (auto& srv : cfg.customServers) {
                                if (srv.name == srvName) {
                                    srv.ignoredNicks.push_back(targetNick.String());
                                    break;
                                }
                            }
                        }
                        
                        // 4. Export the updated config file layout directly to JSON settings disk
                        save_config();
                        
                        // 5. Output a visual verification log line to the status console
                        BString feedback;
                        feedback.SetToFormat("--- [Filters] User '%s' is now being ignored on this network.\n", targetNick.String());
                        LogToItemBuffer(FindServerLogNode(serverItem), feedback);
                    }
                }
            }
            break;
        }

        // =========================================================================
        // HANDLER FOR CONTEXT ACTION: REMOVE NICK FROM IGNORE FILTER ENGINE ('igrm')
        // =========================================================================
        case 'igrm': {
            BString targetNick;
            void* serverPtr = nullptr;
            
            if (message->FindString("target_nick", &targetNick) == B_OK &&
                message->FindPointer("context_server", &serverPtr) == B_OK) {
                
                ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(serverPtr);
                if (serverItem != nullptr && targetNick.Length() > 0) {
                    
                    // 1. Prune the rule completely from active runtime engine vector
                    std::string targetStr(targetNick.String());
                    serverItem->fRuntimeIgnoreList.erase(
                        std::remove_if(serverItem->fRuntimeIgnoreList.begin(), serverItem->fRuntimeIgnoreList.end(),
                            [&](const std::string& item) { return targetNick.ICompare(item.c_str()) == 0; }),
                        serverItem->fRuntimeIgnoreList.end()
                    );
                    
                    // 2. Prune the rule from back-end core config data structures
                    std::string srvName = serverItem->Text();
                    bool synced = false;
                    
                    for (auto& srv : cfg.servers) {
                        if (srv.name == srvName) {
                            srv.ignoredNicks.erase(
                                std::remove_if(srv.ignoredNicks.begin(), srv.ignoredNicks.end(),
                                    [&](const std::string& item) { return targetNick.ICompare(item.c_str()) == 0; }),
                                srv.ignoredNicks.end()
                            );
                            synced = true;
                            break;
                        }
                    }
                    if (!synced) {
                        for (auto& srv : cfg.customServers) {
                            if (srv.name == srvName) {
                                srv.ignoredNicks.erase(
                                    std::remove_if(srv.ignoredNicks.begin(), srv.ignoredNicks.end(),
                                        [&](const std::string& item) { return targetNick.ICompare(item.c_str()) == 0; }),
                                    srv.ignoredNicks.end()
                                );
                                break;
                            }
                        }
                    }
                    
                    // 3. Export the clean profile file out to JSON storage system
                    save_config();
                    
                    // 4. Output a visual removal verification line directly to the status console
                    BString feedback;
                    feedback.SetToFormat("--- [Filters] User '%s' has been unignored on this network.\n", targetNick.String());
                    LogToItemBuffer(FindServerLogNode(serverItem), feedback);
                }
            }
            break;
        }


        // =========================================================================
        // UPDATED: HANDLING BALERT BUTTON SELECTION RESPONSE PIPELINE
        // =========================================================================
        case 'hknc': {
            int32 buttonIndex;
            // Haiku BAlert: Index 0 is "Ignore", Index 1 is "Invite User"
            if (message->FindInt32("which", &buttonIndex) == B_OK && buttonIndex == 1) {
                
                BString knocker = message->FindString("knocker");
                BString channel = message->FindString("channel");
                void* serverPtr = nullptr;
                
                if (message->FindPointer("server_context", &serverPtr) == B_OK && serverPtr != nullptr) {
                    // Properly cast the pointer so we can access class methods like ->Text()
                    ServerTreeItem* serverCtx = static_cast<ServerTreeItem*>(serverPtr);
                    
                    // Lookup the live secure pipe handle using the context pointer key
                    SSL* activeSslHandle = gServerSslHandles[serverPtr];
                    
                    // Verify the OpenSSL handle and dispatch the expanded invitation payload
                    if (activeSslHandle != nullptr && knocker.Length() > 0 && channel.Length() > 0) {
                        BString rawInvite;
                        rawInvite << "INVITE " << knocker << " " << channel << "\r\n";
                        
                        // Secure transmission
                        SSL_write(activeSslHandle, rawInvite.String(), rawInvite.Length());
                        
                        if (cfg.debugEnable) {
                            // Corrected the printf syntax and added all details
                            printf("[DEBUG POPUP] Invitation dispatched -> User: %s | Channel: %s | Network: %s\n", 
                                   knocker.String(), channel.String(), serverCtx->Text());
                        }

                        // Local visual log update so you see it in your current channel buffer
                        BString feedback;
                        feedback.SetToFormat("--> System: Sending invitation for %s to join %s on %s\n", 
                                             knocker.String(), channel.String(), serverCtx->Text());
                        LogToItemBuffer(fActiveBufferItem, feedback);

                    } else {
                        if (cfg.debugEnable) {
                            printf("[DEBUG POPUP] Error: Invitation failed. Missing handle or invalid parameters.\n");
                        }
                    }
                }
            }
            break;
        }


		case 'rgmd': // Register Modes Dialog
            message->FindPointer("dialog_ptr", (void**)&fActiveModesDialog);
            message->FindString("channel_target", &fActiveModesChannel);
            break;

        case 'unmd': // Unregister Modes Dialog
            fActiveModesDialog = nullptr;
            fActiveModesChannel = "";
            break;



        case MSG_CONTEXT_SHOW_MODES: {
            ChannelTreeItem* chanItem = nullptr;
            if (message->FindPointer("chan_item", (void**)&chanItem) == B_OK && chanItem != nullptr) {
                
                BListItem* parentItem = fChannelTree->Superitem(chanItem);
                ServerTreeItem* contextServer = dynamic_cast<ServerTreeItem*>(parentItem);
                
                if (contextServer != nullptr) {
                    // ==========================================================
                    // 1. Thread-Safe OpenSSL Mapping Verification
                    // ==========================================================
                    bool serverStillConnected = false;
                    Lock();
                    if (gServerSslHandles.find(static_cast<void*>(contextServer)) != gServerSslHandles.end()) {
                        serverStillConnected = true;
                    }
                    Unlock();

                    if (serverStillConnected) {
                        // Extract clean channel name (stripping [users] tag)
                        BString cleanChanName(chanItem->Text());
                        int32 tagPos = cleanChanName.FindFirst(" [");
                        if (tagPos != B_ERROR) {
                            cleanChanName.Truncate(tagPos);
                        }
                        cleanChanName.Trim();

                        // Register global tracking variables for the live parser
                        this->fActiveModesChannel = cleanChanName;

                        // ==========================================================
                        // 2. Launch Dialog (Simplified Status)
                        // ==========================================================
                        // Passing 'true' ensures the dialog opens with controls enabled
                        // so the server query can actually populate the UI.
                        ChannelModesDialog* modesDialog = new ChannelModesDialog(this, contextServer, chanItem->Text(), true);
                        
                        this->fActiveModesDialog = modesDialog;
                        modesDialog->Show();
                    } else {
                        BString warning;
                        warning.SetToFormat("System Error: Server '%s' is disconnected. Cannot view channel modes.\n", 
                                            contextServer->Text());
                        LogToItemBuffer(fActiveBufferItem, warning);
                    }
                }
            }
            break;
        }



        // POPUP LIFECYCLE MONITOR: Resets tracking pointer cleanly whenever the popup closes
        case MSG_POPUP_WAS_DESTROYED: {
            fActiveIconPopup = nullptr;
            break;
        }

        // The popup closed because the Emots button was clicked: that click must not open it again
        case MSG_POPUP_CLOSED_BY_BUTTON: {
            fIconPopupClosedByButtonAt = system_time();
            break;
        }



        // ICON GRID MANAGER LAUNCHER: Toggles the custom borderless icon canvas on and off
        case MSG_TOGGLE_ICON_POPUP: {
            if (fIconToggleButton != nullptr) {
                // 1. TOGGLE: If the window is already active, close it and break out
                if (fActiveIconPopup != nullptr) {
                    fActiveIconPopup->PostMessage(B_QUIT_REQUESTED);
                    fActiveIconPopup = nullptr;
                    break;
                }

                // The click that took the focus from the popup (and so closed it) is this one
                if (system_time() - fIconPopupClosedByButtonAt < 700000) {
                    fIconPopupClosedByButtonAt = 0;
                    break;
                }

                // 2. Safe layout geometry extraction relative to our parent window context
                BRect buttonFrame = fIconToggleButton->Frame();
                BPoint buttonWindowPos(buttonFrame.left, buttonFrame.top);
                BPoint screenCoordinate = ConvertToScreen(buttonWindowPos);
                BRect buttonScreenFrame(ConvertToScreen(buttonFrame.LeftTop()), ConvertToScreen(buttonFrame.RightBottom()));
                
                // 3. Spin up the popup passing ONLY the messenger target thread handle.
                // We completely remove any reference to fEmoticonGrid to bypass pointer corruption crashes!
                EmotePopupWindow* popWin = new EmotePopupWindow(screenCoordinate, BMessenger(this), buttonScreenFrame);
                
                // 4. Update our active class reference tracker
                fActiveIconPopup = popWin;
                popWin->Show();
            }
            break;
        }





        // EMOTICON SELECTION HANDLER: Inserts text smileys into the typing control field
        case 'emcl': {
            void* popWinPtr = nullptr;
            if (message->FindPointer("popup_window_ref", &popWinPtr) == B_OK && popWinPtr != nullptr) {
                BWindow* popupWindow = static_cast<BWindow*>(popWinPtr);
                popupWindow->PostMessage(B_QUIT_REQUESTED);
                fActiveIconPopup = nullptr;
            }

            BString emoteTrigger;
            if (message->FindString("trigger", &emoteTrigger) == B_OK) {
                BTextView* inputTextView = fInputControl->TextView();
                if (inputTextView != nullptr) {
                    fInputControl->MakeFocus(true);
                    
                    BString insertionText = emoteTrigger;
                    insertionText << " ";
                    
                    // Safe Haiku cursor tracking using the standard GetSelection method parameters
                    int32 startPos = 0;
                    int32 endPos = 0;
                    inputTextView->GetSelection(&startPos, &endPos);
                    
                    // Insert the emoticon code bytes straight into the active cursor point location
                    inputTextView->Insert(startPos, insertionText.String(), insertionText.Length());
                    
                    // Reposition the blinking cursor bar right after the newly inserted text
                    int32 newCursorPos = startPos + insertionText.Length();
                    inputTextView->Select(newCursorPos, newCursorPos);
                }
            }
            break;
        }




        // REMOVE BAN EXECUTOR: Transmits the unban command string out over the network connection
        case MSG_CONTEXT_UNBAN_SUBMIT: {
            BString targetChannel;
            void* winPtr = nullptr;

            if (message->FindString("target_channel", &targetChannel) == B_OK &&
                message->FindPointer("window_ref", &winPtr) == B_OK && winPtr != nullptr) {
                
                BWindow* modalWindow = static_cast<BWindow*>(winPtr);
                BString selectedMask = "";

                if (modalWindow->Lock()) {
                    BListView* listWidget = dynamic_cast<BListView*>(modalWindow->FindView("banListWidget"));
                    if (listWidget != nullptr) {
                        int32 selectionIdx = listWidget->CurrentSelection();
                        if (selectionIdx >= 0) {
                            BStringItem* selectedRow = dynamic_cast<BStringItem*>(listWidget->ItemAt(selectionIdx));
                            if (selectedRow != nullptr) {
                                selectedMask = selectedRow->Text();
                            }
                        }
                    }
                    modalWindow->Unlock();
                }

                // Verify a valid list row selection was established before building network payload
                if (selectedMask.Length() > 0) {
                    
                    // =========================================================================
                    // TRACE NETWORK via EXPLICIT TARGETED CHANNEL MATCH
                    // =========================================================================
                    // Instead of risking a race condition with fCurrentServerNode, look through
                    // the dynamic tree hierarchy to discover which server owns this channel.
                    ServerTreeItem* contextServer = nullptr;
                    
                    if (fChannelTree != nullptr) {
                        for (int32 idx = 0; idx < fChannelTree->CountItems(); idx++) {
                            ChannelTreeItem* item = dynamic_cast<ChannelTreeItem*>(fChannelTree->ItemAt(idx));
                            if (item != nullptr) {
                                BString itemChanName(item->Text());
                                int32 spaceIdx = itemChanName.FindLast(" ");
                                if (spaceIdx != B_ERROR) {
                                    itemChanName.Truncate(spaceIdx);
                                }
                                int32 tagPos = itemChanName.FindFirst(" [");
                                if (tagPos != B_ERROR) {
                                    itemChanName.Truncate(tagPos);
                                }

                                if (targetChannel.ICompare(itemChanName) == 0) {
                                    contextServer = static_cast<ServerTreeItem*>(fChannelTree->Superitem(item));
                                    break;
                                }
                            }
                        }
                    }

                    // Fallback safe assignment to current if tree scanning turned up empty
                    if (contextServer == nullptr) {
                        contextServer = (fCurrentServerNode != nullptr) ? fCurrentServerNode : fLiberaNode;
                    }

                    if (contextServer != nullptr) {
                        // =========================================================================
                        // OPENSSL MAPPING UPDATE: Lookup secure pipe handle via tracking maps
                        // =========================================================================
                        SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];

                        if (activeSslHandle != nullptr) {
                            BString outgoingPayload;
                            outgoingPayload << "MODE " << targetChannel << " -b " << selectedMask << "\r\n";
                            
                            // Transmit securely using OpenSSL write instead of raw socket write
                            SSL_write(activeSslHandle, outgoingPayload.String(), outgoingPayload.Length());
                            
                            // Close window frame cleanly
                            modalWindow->PostMessage(B_QUIT_REQUESTED);
                        }
                    }
                } else {
                    // Fallback helper notice alert box if no item row row highlight index was targeted
                    BAlert* alert = new BAlert("SelectionMissing", "Please select a ban entry mask row element to remove first.", "OK");
                    alert->Go();
                }
            }
            break;
        }


        case MSG_CONTEXT_TIMED_UNBAN_TRIGGER: {
            BString targetChannel;
            BString banMask;
            ServerTreeItem* serverCtx = nullptr;

            if (message->FindString("target_channel", &targetChannel) == B_OK &&
                message->FindString("ban_mask", &banMask) == B_OK &&
                message->FindPointer("server_node", (void**)&serverCtx) == B_OK && serverCtx != nullptr) {
                
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(serverCtx)];
                if (activeSslHandle != nullptr) {
                    BString clearBanPayload;
                    clearBanPayload << "MODE " << targetChannel << " -b " << banMask << "\r\n";
                    SSL_write(activeSslHandle, clearBanPayload.String(), clearBanPayload.Length());
                    
                    if (cfg.debugEnable) {
                        printf("[DEBUG] Automated timed unban executed: %s on %s\n", banMask.String(), targetChannel.String());
                    }
                }
            }
            break;
        }





        // BAN DUMP ENGINE: Requests the raw server ban list data structure
        case MSG_CONTEXT_SHOW_BANS: {
            void* chanPtr = nullptr;
            ChannelTreeItem* targetedChanNode = nullptr;
            
            if (message->FindPointer("chan_item", &chanPtr) == B_OK && chanPtr != nullptr) {
                targetedChanNode = static_cast<ChannelTreeItem*>(chanPtr);
            } else {
                // Use static_cast instead of dynamic_cast to match tree's node guarantees
                targetedChanNode = static_cast<ChannelTreeItem*>(fActiveBufferItem);
            }
            
            if (targetedChanNode == nullptr) break;

            // =========================================================================
            //  TRACE SERVER AND CLEAN CHANNEL STRINGS VIA HIERARCHY
            // =========================================================================
            ServerTreeItem* contextServer = nullptr;
            if (fChannelTree != nullptr) {
                contextServer = static_cast<ServerTreeItem*>(fChannelTree->Superitem(targetedChanNode));
            }
            if (contextServer == nullptr) break;

            // Clean tracking tags from channel name safely
            BString activeChannel(targetedChanNode->Text());
            int32 spaceIdx = activeChannel.FindLast(" ");
            if (spaceIdx != B_ERROR) {
                BString extractedChannel;
                activeChannel.CopyInto(extractedChannel, spaceIdx + 1, activeChannel.Length() - spaceIdx);
                activeChannel = extractedChannel;
            }
            int32 tagPos = activeChannel.FindFirst(" [");
            if (tagPos != B_ERROR) {
                activeChannel.Truncate(tagPos);
            }

            if (!activeChannel.StartsWith("#") && !activeChannel.StartsWith("&") && !activeChannel.StartsWith("!")) break;

            // =========================================================================
            // OPENSSL MAPPING UPDATE: Lookup secure pipe handle via tracking maps
            // =========================================================================
            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];

            if (activeSslHandle != nullptr) {
                BString outgoingPayload;
                outgoingPayload << "MODE " << activeChannel << " b\r\n";
                
                // Transmit using OpenSSL write instead of raw socket write
                SSL_write(activeSslHandle, outgoingPayload.String(), outgoingPayload.Length());
            }
            break;
        }





       // CHANNEL MODE EXECUTOR: Dispatches mode modifications (-o, +v, -v) to the server
        case MSG_CONTEXT_DEOP:
        case MSG_CONTEXT_VOICE:
        case MSG_CONTEXT_DEVOICE: {
            BString targetNick;
            if (message->FindString("target_nick", &targetNick) == B_OK && targetNick.Length() > 0) {
                
                // Ensure an active chat buffer room is actually targeted
                if (fActiveBufferItem == nullptr) break;

                // =========================================================================
                //  TRACE SERVER AND CLEAN CHANNEL STRINGS VIA HIERARCHY
                // =========================================================================
                ServerTreeItem* contextServer = nullptr;
                if (fChannelTree != nullptr) {
                    contextServer = static_cast<ServerTreeItem*>(fChannelTree->Superitem(fActiveBufferItem));
                }
                if (contextServer == nullptr) break;

                // Clean tracking tags from channel name safely
                BString activeChannel(fActiveBufferItem->Text());
                int32 spaceIdx = activeChannel.FindLast(" ");
                if (spaceIdx != B_ERROR) {
                    BString extractedChannel;
                    activeChannel.CopyInto(extractedChannel, spaceIdx + 1, activeChannel.Length() - spaceIdx);
                    activeChannel = extractedChannel;
                }
                int32 tagPos = activeChannel.FindFirst(" [");
                if (tagPos != B_ERROR) {
                    activeChannel.Truncate(tagPos);
                }

                if (!activeChannel.StartsWith("#") && !activeChannel.StartsWith("&") && !activeChannel.StartsWith("!")) break; 

                BString flag;
                switch (message->what) {
                    case MSG_CONTEXT_DEOP:    flag = "-o"; break;
                    case MSG_CONTEXT_VOICE:   flag = "+v"; break;
                    case MSG_CONTEXT_DEVOICE: flag = "-v"; break;
                    default:                  break; // Guards unexpected fallthroughs safely
                }
                if (flag.Length() == 0) break;

                // =========================================================================
                // OPENSSL MAPPING UPDATE: Lookup secure pipe handle via tracking maps
                // =========================================================================
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];

                if (activeSslHandle != nullptr) {
                    BString outgoingPayload;
                    outgoingPayload << "MODE " << activeChannel << " " << flag << " " << targetNick << "\r\n";
                    
                    // Transmit using OpenSSL write instead of raw socket write
                    SSL_write(activeSslHandle, outgoingPayload.String(), outgoingPayload.Length());
                }
            }
            break;
        }
 
 
          case MSG_CONTEXT_OP: {
            BString targetNick;
            if (message->FindString("target_nick", &targetNick) == B_OK && targetNick.Length() > 0) {
                
                // 1. Resolve channel and server context
                ChannelTreeItem* chanItem = static_cast<ChannelTreeItem*>(fActiveBufferItem);
                if (chanItem == nullptr) break;

                BListItem* parentItem = fChannelTree->Superitem(chanItem);
                ServerTreeItem* contextServer = dynamic_cast<ServerTreeItem*>(parentItem);
                if (contextServer == nullptr) break;

                // 2. USE WORKING LOGIC: Determine if YOU are an operator in this channel
                bool iamOperator = false;
                if (fChannelUsers.count(chanItem) > 0) {
                    BObjectList<UserListItem, true>* userList = fChannelUsers[chanItem];
                    if (userList != nullptr) {
                        for (int32 i = 0; i < userList->CountItems(); i++) {
                            UserListItem* user = userList->ItemAt(i);
                            if (user != nullptr && user->Text() != nullptr) {
                                BString userText(user->Text());
                                BString cleanUserNick = GetCleanNickname(userText);
                                
                                // Dynamic nickname comparison (works for guest or real nicks)
                                if (fMyNick.ICompare(cleanUserNick) == 0) {
                                    if (userText.StartsWith("@")) {
                                        iamOperator = true;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }

                // 3. Security Guard: Warn if attempting to OP without permission
                if (!iamOperator) {
                    LogToItemBuffer(chanItem, "System Warning: You must be an Operator (@) to grant Op status.\n");
                    break; 
                }

                // 4. Open the Duration Window passing the context server for OpenSSL lookup later
                BRect windowFrame(0, 0, 400, 140);
                OpDurationWindow* inputWin = new OpDurationWindow(windowFrame, "Give Operator Status", 
                                                                  targetNick, this, chanItem, contextServer);
                inputWin->Show();
            }
            break;
        }





		case MSG_CONTEXT_OP_SUBMIT: {
		    BString targetNick;
		    BString opDuration = "No time set"; // Default to No Time Set
		    
		    if (message->FindString("target_nick", &targetNick) == B_OK) {
		        message->FindString("op_duration", &opDuration);
		
		        ChannelTreeItem* targetItem = nullptr;
		        if (message->FindPointer("channel_item", (void**)&targetItem) != B_OK || targetItem == nullptr) {
		            targetItem = static_cast<ChannelTreeItem*>(fActiveBufferItem);
		        }
		
		        if (targetItem == nullptr) break;
		
		        ServerTreeItem* contextServer = nullptr;
		        if (message->FindPointer("server_context", (void**)&contextServer) != B_OK || contextServer == nullptr) {
		            if (fChannelTree != nullptr) {
		                contextServer = static_cast<ServerTreeItem*>(fChannelTree->Superitem(targetItem));
		            }
		        }
		        
		        if (contextServer == nullptr) break;
		
		        BString activeChannel(targetItem->Text());
		        
		        int32 spaceIdx = activeChannel.FindLast(" ");
		        if (spaceIdx != B_ERROR) {
		            BString extractedChannel;
		            activeChannel.CopyInto(extractedChannel, spaceIdx + 1, activeChannel.Length() - spaceIdx);
		            activeChannel = extractedChannel;
		        }
		        
		        int32 tagPos = activeChannel.FindFirst(" [");
		        if (tagPos != B_ERROR) {
		            activeChannel.Truncate(tagPos);
		        } 
		
		        if (!activeChannel.StartsWith("#") && !activeChannel.StartsWith("&") && !activeChannel.StartsWith("!")) {
		            break;
		        }
		
		        SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
		        
		        if (activeSslHandle != nullptr) {
		            // Initial OP command transmission
		            BString outgoingPayload;
		            outgoingPayload << "MODE " << activeChannel << " +o " << targetNick << "\r\n";
		            SSL_write(activeSslHandle, outgoingPayload.String(), outgoingPayload.Length());
		
		            // Handle timed options
		            bigtime_t delayMicroseconds = 0;
		            if (opDuration == "5 Minutes") delayMicroseconds = 5LL * 60LL * 1000000LL;
		            else if (opDuration == "1 Hour") delayMicroseconds = 60LL * 60LL * 1000000LL;
		            else if (opDuration == "1 Day")  delayMicroseconds = 24LL * 60LL * 60LL * 1000000LL;
		
		            if (delayMicroseconds > 0) {
		                BString* trackedNick = new BString(targetNick);
		                fAutoOpList.AddItem(trackedNick);
		
		                BMessage* deopTrigger = new BMessage(MSG_CONTEXT_TIMED_DEOP_TRIGGER);
		                deopTrigger->AddString("target_channel", activeChannel);
		                deopTrigger->AddString("target_nick", targetNick);
		                deopTrigger->AddPointer("server_node", contextServer);
		
		                new BMessageRunner(BMessenger(this), deopTrigger, delayMicroseconds, 1);
		            }
		            // Handle explicit "Permanently" selection
		            else if (opDuration == "Permanently") {
		                // Instantiates the rule and passes ownership to the list
		                PermanentOpRule* rule = new PermanentOpRule(activeChannel.String(), targetNick.String(), contextServer);
		                fPermanentOpList.AddItem(rule); 
		            }

		            // "No time set" simply falls through here, executing the +o once without tracking.
		        }
		    }
		    break;
		}







  
  
          // TIMED DEOP EVENT: Automatically executes when the scheduled BMessageRunner countdown expires
        case MSG_CONTEXT_TIMED_DEOP_TRIGGER: {
            BString targetChannel;
            BString targetNick;
            void* serverPtr = nullptr;

            if (message->FindString("target_channel", &targetChannel) == B_OK &&
                message->FindString("target_nick", &targetNick) == B_OK &&
                message->FindPointer("server_node", &serverPtr) == B_OK && serverPtr != nullptr) {

                // WIPE FROM AUTO-OP LIST: They are no longer protected by the automatic interceptor
                for (int32 i = fAutoOpList.CountItems() - 1; i >= 0; i--) {
                    BString* storedNick = fAutoOpList.ItemAt(i);
                    if (storedNick != nullptr && *storedNick == targetNick) {
                        delete fAutoOpList.RemoveItemAt(i);
                    }
                }

                ServerTreeItem* targetServer = static_cast<ServerTreeItem*>(serverPtr);
                
                // =========================================================================
                // CRASH PROTECTION PASS: VERIFY THE SERVER NODE STILL EXISTS IN MEMORY
                // =========================================================================
                // Check our active network OpenSSL handle map to ensure this server pointer wasn't 
                // deleted or freed due to a user disconnection while the timer was running.
                bool serverStillExists = false;
                
                Lock(); // Keep map exploration thread-safe
                if (gServerSslHandles.find(static_cast<void*>(targetServer)) != gServerSslHandles.end()) {
                    serverStillExists = true;
                }
                Unlock();

                if (!serverStillExists) {
                    if (cfg.debugEnable) {
                        printf("[DEBUG] Timed de-op aborted. Target server node was destroyed before timer expired.\n");
                    }
                    break; 
                }

                // 1. Lookup our active secure handle using the validated context key
                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(targetServer)];
                
                // 2. Verify connection viability and transmit over OpenSSL infrastructure
                if (activeSslHandle != nullptr) {
                    BString stripPayload;
                    stripPayload << "MODE " << targetChannel << " -o " << targetNick << "\r\n";
                    
                    // 3. Secure transmission
                    SSL_write(activeSslHandle, stripPayload.String(), stripPayload.Length());
                }
            }
            break;
        }




        
        
          // KICK & BAN ENVELOPE GENERATOR: Prompts window with time ban option settings
        case MSG_CONTEXT_KICK: {
            BString targetNick;
            if (message->FindString("target_nick", &targetNick) == B_OK && targetNick.Length() > 0) {
                
                // Tallied the box height frame from 110 to 180 to fit new control elements cleanly
                BRect windowFrame(0, 0, 400, 180);
                BRect screenFrame = Frame();
                windowFrame.OffsetTo(
                    screenFrame.left + (screenFrame.Width() - windowFrame.Width()) / 2,
                    screenFrame.top + (screenFrame.Height() - windowFrame.Height()) / 2
                );

                BWindow* inputWin = new BWindow(windowFrame, "Kick / Ban User Control", 
                                               B_MODAL_WINDOW, 
                                               B_NOT_RESIZABLE | B_NOT_ZOOMABLE | B_AUTO_UPDATE_SIZE_LIMITS);

                BView* panel = new BView(inputWin->Bounds(), "bgPanel", B_FOLLOW_ALL, B_WILL_DRAW);
                panel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
                inputWin->AddChild(panel);

                BTextView* promptLabel = new BTextView(BRect(15, 10, 385, 35), "prompt", 
                                                      BRect(0, 0, 370, 25), B_FOLLOW_LEFT | B_FOLLOW_TOP, B_WILL_DRAW);
                BString promptText;
                promptText << "Enter administration criteria for user '" << targetNick << "':";
                promptLabel->SetText(promptText.String());
                promptLabel->SetViewColor(ui_color(B_PANEL_BACKGROUND_COLOR));
                promptLabel->MakeEditable(false);
                promptLabel->MakeSelectable(false);
                panel->AddChild(promptLabel);

                // Initialize the structural base text entry field configuration box
                BMessage* enterPayload = new BMessage(MSG_CONTEXT_KICK_SUBMIT);
                enterPayload->AddString("target_nick", targetNick);
                
                BTextControl* reasonInput = new BTextControl(BRect(15, 45, 385, 70), "reasonField", 
                                                            "Reason: ", "", enterPayload);
                reasonInput->SetDivider(panel->StringWidth("Reason: ") + 5);
                panel->AddChild(reasonInput);

                // 1. ADD BAN CHECKBOX (Uses 'CheckBox.h' interface properties natively)
                BCheckBox* banCheck = new BCheckBox(BRect(15, 80, 150, 105), "banCheckbox", "Also Ban User", nullptr);
                panel->AddChild(banCheck);

                // 2. ADD DURATION DROPDOWN (Uses 'MenuField.h' and 'PopUpMenu.h' controls)
                BPopUpMenu* timeMenu = new BPopUpMenu("Durations");
                timeMenu->AddItem(new BMenuItem("Forever", nullptr));
                timeMenu->AddItem(new BMenuItem("5 Minutes", nullptr));
                timeMenu->AddItem(new BMenuItem("1 Hour", nullptr));
                timeMenu->AddItem(new BMenuItem("1 Day", nullptr));
                
                // Select default configuration item marker
                if (timeMenu->ItemAt(0) != nullptr) timeMenu->ItemAt(0)->SetMarked(true);

                BMenuField* durationField = new BMenuField(BRect(160, 80, 385, 105), "durationDropdown", 
                                                         "Duration: ", timeMenu);
                durationField->SetDivider(panel->StringWidth("Duration: ") + 5);
                panel->AddChild(durationField);

                // Move operational button widgets safely down to bottom edge rows
                BButton* cancelBtn = new BButton(BRect(200, 140, 285, 165), "cancel", "Cancel", new BMessage(B_QUIT_REQUESTED));
                BButton* kickBtn = new BButton(BRect(295, 140, 385, 165), "kick", "Execute", new BMessage(MSG_CONTEXT_KICK_SUBMIT));
                
                cancelBtn->SetTarget(inputWin);
                panel->AddChild(cancelBtn);
                panel->AddChild(kickBtn);

                enterPayload->AddPointer("window_ref", inputWin);
                
                BMessage* buttonPayload = new BMessage(MSG_CONTEXT_KICK_SUBMIT);
                buttonPayload->AddString("target_nick", targetNick);
                buttonPayload->AddPointer("window_ref", inputWin);
                kickBtn->SetMessage(buttonPayload);
                
                reasonInput->SetTarget(this);
                kickBtn->SetTarget(this);

                reasonInput->MakeFocus(true);
                inputWin->Show();
            }
            break;
        }






        // KICK & BAN TRANSMITTER: Dispatches eviction and ban parameters to the network
        case MSG_CONTEXT_KICK_SUBMIT: {
            if (cfg.debugEnable) {
                printf("[DEBUG_KICK_SUBMIT] MSG_CONTEXT_KICK_SUBMIT triggered.\n");
            }

            BString targetNick;
            BString kickReason = "";
            bool shouldBan = false;
            BString banDuration = "Forever";
            ChannelTreeItem* targetItem = nullptr; // Track specific context channel item
            
            if (message->FindString("target_nick", &targetNick) == B_OK) {
                void* winPtr = nullptr;
                
                if (message->FindPointer("window_ref", &winPtr) == B_OK && winPtr != nullptr) {
                    BWindow* modalWindow = static_cast<BWindow*>(winPtr);
                    
                    if (modalWindow->Lock()) {
                        BTextControl* reasonField = dynamic_cast<BTextControl*>(modalWindow->FindView("reasonField"));
                        if (reasonField != nullptr) {
                            kickReason = reasonField->Text();
                        }
                        
                        BCheckBox* banCheck = dynamic_cast<BCheckBox*>(modalWindow->FindView("banCheckbox"));
                        if (banCheck != nullptr) {
                            shouldBan = (banCheck->Value() == B_CONTROL_ON);
                        }

                        BMenuField* durationField = dynamic_cast<BMenuField*>(modalWindow->FindView("durationDropdown"));
                        if (durationField != nullptr && durationField->Menu() != nullptr) {
                            BMenuItem* markedItem = durationField->Menu()->FindMarked();
                            if (markedItem != nullptr) {
                                banDuration = markedItem->Label();
                            }
                        }
                        
                        modalWindow->Unlock();
                        modalWindow->PostMessage(B_QUIT_REQUESTED);
                    }
                }
                
                kickReason.Trim();
                if (kickReason.Length() == 0) {
                    kickReason = "No reason specified";
                }

                // =========================================================================
                // CONTEXT MATCHING LAYER: Pull accurate context items out of message
                // =========================================================================
                if (message->FindPointer("channel_item", (void**)&targetItem) != B_OK || targetItem == nullptr) {
                    targetItem = static_cast<ChannelTreeItem*>(fActiveBufferItem);
                }
                if (targetItem == nullptr) break;

                ServerTreeItem* contextServer = nullptr;
                if (message->FindPointer("server_context", (void**)&contextServer) != B_OK || contextServer == nullptr) {
                    // Trace up using structural layout instead of assuming global fallback nodes
                    if (fChannelTree != nullptr) {
                        contextServer = static_cast<ServerTreeItem*>(fChannelTree->Superitem(targetItem));
                    }
                }
                if (contextServer == nullptr) break;

                BString activeChannel(targetItem->Text());

                // Clean tracking parameters off the channel target room string safely
                int32 spaceIdx = activeChannel.FindLast(" ");
                if (spaceIdx != B_ERROR) {
                    BString extractedChannel;
                    activeChannel.CopyInto(extractedChannel, spaceIdx + 1, activeChannel.Length() - spaceIdx);
                    activeChannel = extractedChannel;
                }
                int32 tagPos = activeChannel.FindFirst(" [");
                if (tagPos != B_ERROR) {
                    activeChannel.Truncate(tagPos);
                }

                if (!activeChannel.StartsWith("#") && !activeChannel.StartsWith("&") && !activeChannel.StartsWith("!")) break;

                SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                
                if (activeSslHandle != nullptr) {
                    BString outgoingPayload;
                    BString banMask;
                    banMask << targetNick << "!*@*";

                    

                    // ==================== LIVE BAN PROCESSING ====================
                    if (shouldBan) {
                        outgoingPayload << "MODE " << activeChannel << " +b " << banMask << "\r\n";
                        kickReason << " [Banned: " << banDuration << "]";
                    }

                    // Append the standard KICK instruction payload string
                    outgoingPayload << "KICK " << activeChannel << " " << targetNick << " :" << kickReason << "\r\n";
                    
                    if (cfg.debugEnable) {
                        printf("[DEBUG_KICK_SUBMIT] Writing out raw encrypted OpenSSL payload lines:\n%s", outgoingPayload.String());
                    }

                    SSL_write(activeSslHandle, outgoingPayload.String(), outgoingPayload.Length());

                    // ==================== AUTOMATED UNBAN TIMER ====================
                    if (shouldBan && banDuration != "Forever") {
                        bigtime_t delayMicroseconds = 0;
                        if (banDuration == "5 Minutes") delayMicroseconds = 5LL * 60LL * 1000000LL;
                        else if (banDuration == "1 Hour") delayMicroseconds = 60LL * 60LL * 1000000LL;
                        else if (banDuration == "1 Day")  delayMicroseconds = 24LL * 60LL * 60LL * 1000000LL;

                        if (delayMicroseconds > 0) {
                            // Package an asynchronous message to undo this specific ban mask when time expires
                            BMessage* unbanTrigger = new BMessage(MSG_CONTEXT_TIMED_UNBAN_TRIGGER);
                            unbanTrigger->AddString("target_channel", activeChannel);
                            unbanTrigger->AddString("ban_mask", banMask);
                            unbanTrigger->AddPointer("server_node", contextServer);

                            // Instantiate a self-destructing runner to safely deliver the timed unban callback
                            new BMessageRunner(BMessenger(this), unbanTrigger, delayMicroseconds, 1);
		                            
		                    // Fix line 11556: Use %ld or B_PRId64 for bigtime_t types
		                    if (cfg.debugEnable) {
		                        printf("[DEBUG_KICK_SUBMIT] Scheduled automated unban in %ld µs\n", delayMicroseconds);
		                    }

                        }
                    }
                } else {
                    if (cfg.debugEnable) {
                        printf("[DEBUG_KICK_SUBMIT] Error: Found null activeSslHandle context token.\n");
                    }
                }
            }
            break;
        }








        // PRIVATE QUERY EXECUTOR: Opens a new chat session branch for one-on-one chats
        case MSG_CONTEXT_PRIVMSG: {
            BString targetNick;
            if (message->FindString("target_nick", &targetNick) == B_OK && targetNick.Length() > 0) {
                
                // 1. Resolve which server connection context is currently active: the one of the tab in front (the last server
                //    to send a line is not it when two servers are connected)
                ServerTreeItem* contextServer = nullptr;
                if (fActiveBufferItem != nullptr && fChannelTree != nullptr) {
                    contextServer = dynamic_cast<ServerTreeItem*>(fActiveBufferItem);
                    if (contextServer == nullptr && dynamic_cast<ChannelTreeItem*>(fActiveBufferItem) != nullptr)
                        contextServer = dynamic_cast<ServerTreeItem*>(fChannelTree->Superitem(fActiveBufferItem));
                }
                if (contextServer == nullptr)
                    contextServer = (fCurrentServerNode != nullptr) ? fCurrentServerNode : fLiberaNode;
                if (contextServer == nullptr) break;

                // 2. Check if a private query tree node already exists for this person
                ChannelTreeItem* queryNode = FindChannelNode(contextServer, targetNick);
                
                if (!queryNode) {
                    // Create a brand-new workspace window tab leaf node for this user
                    queryNode = new ChannelTreeItem(targetNick.String(), 
                                                   contextServer->GetIndex(), 
                                                   contextServer->IsCustom());

                    fChannelTree->AddUnder(queryNode, contextServer); 
                    fChannelTree->Expand(contextServer);
                    
                    // Instantiate their local channel room message buffer caches
                    LogToItemBuffer(queryNode, BString("--- Started Private Conversation with ") << targetNick << "\n");
                    fChannelUsers[queryNode] = new BObjectList<UserListItem, true>(20);
                }

                // 3. Automatically swap the active workspace panel view directly over to the new chat tab
                fActiveBufferItem = queryNode;
                if (fCustomChatLog != nullptr) {
                    fCustomChatLog->SetActiveChannel(fActiveBufferItem);
                }

                // Update UI text bars instantly
                fTopicView->SetText(BString("Private query with ") << targetNick);
                
                // Trigger a full layout redraw to update lists and selection boxes cleanly
                RefreshUserListUI();
            }
            break;
        }


        // 1. CONTEXT CLICK HANDLER: Intercepts row interactions to show the menu
        case MSG_USER_LIST_CONTEXT_CLICK: {
            BPoint mousePoint;
            uint32 mouseBtn = 0;
            
            // Revert back to direct mouse polling checks to eliminate message filter interference
            fUserList->GetMouse(&mousePoint, &mouseBtn);
            
            // Only continue if the secondary mouse button (right click) is actively held down
            if ((mouseBtn & B_SECONDARY_MOUSE_BUTTON) == 0) {
                break;
            }
            
            // Find the item directly under the translated coordinates
            int32 clickedIdx = fUserList->IndexOf(mousePoint);
            if (clickedIdx < 0) break;

            // Visual Polish: Force the visual selection matrix to snap instantly to our target
            if (fUserList->CurrentSelection() != clickedIdx) {
                fUserList->Select(clickedIdx);
            }

            UserListItem* clickedItem = dynamic_cast<UserListItem*>(fUserList->ItemAt(clickedIdx));
            if (clickedItem == nullptr) break;

            BString cleanNick = GetCleanNickname(clickedItem->Text());
            BPopUpMenu* contextMenu = new BPopUpMenu("UserContext", false, false);

			// CONDITION A: You right-clicked OWN nickname handle
			if (cleanNick == fMyNick) {
			    const char* statusText = clickedItem->IsAway() ? "Set Status: Back" : "Set Status: Away";
			    
			    // Create the message
			    BMessage* awayMsg = new BMessage(MSG_CONTEXT_SET_AWAY);
			    
			    // --- ROBUST INJECTION: Find and attach the exact server context ---
			    ServerTreeItem* parentServer = nullptr;
			    ChannelTreeItem* activeChan = dynamic_cast<ChannelTreeItem*>(fActiveBufferItem);
			    
			    if (activeChan != nullptr && fChannelTree != nullptr) {
			        BListItem* parentItem = fChannelTree->Superitem(activeChan);
			        parentServer = dynamic_cast<ServerTreeItem*>(parentItem);
			    }
			    if (parentServer == nullptr) {
			        parentServer = fCurrentServerNode; // Fallback to current if not a channel
			    }
			    
			    // Attach the server pointer directly to the menu action item
			    awayMsg->AddPointer("context_server", parentServer);
			    
			    contextMenu->AddItem(new BMenuItem(statusText, awayMsg));
			} 

            // CONDITION B: You right-clicked SOMEONE ELSE's nickname handle
            else {
                BString menuLabel;
                menuLabel << "Private Message " << cleanNick;
                
                BMessage* pmMsg = new BMessage(MSG_CONTEXT_PRIVMSG);
                pmMsg->AddString("target_nick", cleanNick);
                contextMenu->AddItem(new BMenuItem(menuLabel.String(), pmMsg));
                
                // --- NEW: DYNAMIC IGNORE / UNIGNORE INJECTION ---
                ServerTreeItem* parentServer = nullptr;
                ChannelTreeItem* activeChan = dynamic_cast<ChannelTreeItem*>(fActiveBufferItem);
                
                // Backtrack from the active channel row to find its parent server context node
                if (activeChan != nullptr && fChannelTree != nullptr) {
                    BListItem* parentItem = fChannelTree->Superitem(activeChan);
                    if (parentItem != nullptr) {
                        parentServer = dynamic_cast<ServerTreeItem*>(parentItem);
                    }
                }

                if (parentServer != nullptr) {
                    bool isIgnored = false;
                    for (const auto& ignoredNick : parentServer->fRuntimeIgnoreList) {
                        if (cleanNick.ICompare(ignoredNick.c_str()) == 0) {
                            isIgnored = true;
                            break;
                        }
                    }

                    // --- NEW: INJECT NICKNAME COLOR ASSIGNMENT RIGHT ABOVE IGNORE ---
                    BString colorLabel;
                    colorLabel << "Add Color to " << cleanNick;
                    BMessage* colorMsg = new BMessage(MSG_CONTEXT_ADD_COLOR);
                    colorMsg->AddString("target_nick", cleanNick);
                    colorMsg->AddPointer("context_server", parentServer);
                    contextMenu->AddItem(new BMenuItem(colorLabel.String(), colorMsg));
                    // -----------------------------------------------------------------

                    BString ignoreLabel;
                    BMessage* ignoreMsg = nullptr;

                    if (isIgnored) {
                        ignoreLabel << "Unignore " << cleanNick;
                        ignoreMsg = new BMessage('igrm'); 
                    } else {
                        ignoreLabel << "Ignore " << cleanNick;
                        ignoreMsg = new BMessage('igad'); 
                    }

                    ignoreMsg->AddString("target_nick", cleanNick);
                    ignoreMsg->AddPointer("context_server", parentServer); 
                    contextMenu->AddItem(new BMenuItem(ignoreLabel.String(), ignoreMsg));

                    // DCC: offer this user a file
                    contextMenu->AddSeparatorItem();
                    BString sendFileLabel;
                    sendFileLabel << "Send File to " << cleanNick << "\xE2\x80\xA6";
                    BMessage* sendFileMsg = new BMessage(MSG_DCC_PICK_FILE);
                    sendFileMsg->AddString("target_nick", cleanNick);
                    sendFileMsg->AddPointer("context_server", parentServer);
                    contextMenu->AddItem(new BMenuItem(sendFileLabel.String(), sendFileMsg));

                    BString chatLabel;
                    chatLabel << "DCC Chat with " << cleanNick;
                    BMessage* chatMsg = new BMessage(MSG_DCC_OFFER_CHAT);
                    chatMsg->AddString("target_nick", cleanNick);
                    chatMsg->AddPointer("context_server", parentServer);
                    contextMenu->AddItem(new BMenuItem(chatLabel.String(), chatMsg));
                }

                
                // DYNAMIC VISIBILITY: Scan the channel cache to see if WE hold operator status (@)
                bool iamOperator = false;
                
                if (activeChan != nullptr && fChannelUsers.count(activeChan) > 0) {
                    BObjectList<UserListItem, true>* userList = fChannelUsers[activeChan];
                    if (userList != nullptr) {
                        for (int32 i = 0; i < userList->CountItems(); i++) {
                            UserListItem* user = userList->ItemAt(i);
                            if (user != nullptr && user->Text() != nullptr) {
                                BString userText(user->Text());
                                BString cleanUserNick = GetCleanNickname(userText);
                                
                                // Check if this specific row represents nickname profile
                                if (fMyNick.ICompare(cleanUserNick) == 0) {
                                    if (userText.StartsWith("@")) {
                                        iamOperator = true;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }

                // Only generate and inject the Channel Modes submenu option if user is an Operator
                if (iamOperator) {
                    contextMenu->AddSeparatorItem();
                    
                    BMenu* modesMenu = new RoundSubMenu("Channel Modes");
                    struct {
                        const char* label;
                        uint32 command;
                    } opActions[] = {
                        { "Op", MSG_CONTEXT_OP },
                        { "Deop", MSG_CONTEXT_DEOP },
                        { "Voice", MSG_CONTEXT_VOICE },
                        { "Devoice", MSG_CONTEXT_DEVOICE },
                        { "Kick", MSG_CONTEXT_KICK }
                    };

                    for (const auto& action : opActions) {
                        BMessage* actionMsg = new BMessage(action.command);
                        actionMsg->AddString("target_nick", cleanNick);
                        modesMenu->AddItem(new BMenuItem(action.label, actionMsg));
                    }

                    modesMenu->SetTargetForItems(this);
                    contextMenu->AddItem(modesMenu);
                }
            }

            contextMenu->SetTargetForItems(this);
            
            // Open the menu asynchronously so it doesn't block the app message loop
            { BPoint where = fUserList->ConvertToScreen(mousePoint); RoundMenus::BeginPopup(contextMenu, where); contextMenu->Go(where, true, true, true); }
            break;
        }

		
		
		case MSG_CONTEXT_SET_AWAY: {
		    if (fActiveBufferItem != nullptr) {
		        void* serverPtr = nullptr;
		        ServerTreeItem* targetedServer = nullptr;
		
		        // Step A: Grab the direct pointer attached during right-click execution
		        if (message->FindPointer("context_server", &serverPtr) == B_OK) {
		            targetedServer = dynamic_cast<ServerTreeItem*>(static_cast<BListItem*>(serverPtr));
		        }
		
		        // Step B: Fallback chain mirroring your robust color selection code
		        if (targetedServer == nullptr) {
		            if (fChannelTree != nullptr) {
		                int32 selectedRow = fChannelTree->CurrentSelection();
		                if (selectedRow >= 0) {
		                    BListItem* activeItem = fChannelTree->ItemAt(selectedRow);
		                    ChannelTreeItem* activeChan = dynamic_cast<ChannelTreeItem*>(activeItem);
		                    if (activeChan != nullptr) {
		                        BListItem* parentItem = fChannelTree->Superitem(activeChan);
		                        targetedServer = dynamic_cast<ServerTreeItem*>(parentItem);
		                    } else {
		                        targetedServer = dynamic_cast<ServerTreeItem*>(activeItem);
		                    }
		                }
		            }
		        }
		
		        // Step C: Absolute final safety fallbacks
		        if (targetedServer == nullptr) {
		            targetedServer = (fCurrentServerNode != nullptr) ? fCurrentServerNode : fLiberaNode;
		        }
		
		        // Double check we have a valid server context before executing network actions
		        if (targetedServer == nullptr) break;
		
		        // Extract your true runtime server name dynamically from the tab text
		        BString activeMyNick = targetedServer->Text();
		        int32 spacePos = activeMyNick.FindFirst(" ");
		        if (spacePos != B_ERROR) activeMyNick.Truncate(spacePos);
		        activeMyNick.Trim();
		
		        // Lookup secure pipe handle via tracking maps
		        SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(targetedServer)];
		
				if (activeSslHandle != nullptr) {
				    BString outgoingPayload;
				    bool currentlyAway = false;
				
				    // Use LockLooper to protect thread-safety while iterating a live BListView
				    if (LockLooper()) {
				        for (int32 i = 0; i < fUserList->CountItems(); i++) {
				            UserListItem* uiUser = dynamic_cast<UserListItem*>(fUserList->ItemAt(i));
				            if (uiUser != nullptr) {
				                // Look for your own username using your established clean nick string
				                if (uiUser->GetCleanNick() == fMyNick) {
				                    currentlyAway = uiUser->IsAway();
				                    break;
				                }
				            }
				        }
				        UnlockLooper();
				    }
				
				    // Toggle execution logic
				    if (currentlyAway) {
				        outgoingPayload << "AWAY\r\n"; // Sends the /back command
				    } else {
				        outgoingPayload << "AWAY :" << cfg.awayMessage.c_str() << "\r\n"; // Sends the /away command
				    }
				    
				    SSL_write(activeSslHandle, outgoingPayload.String(), outgoingPayload.Length());
				}

		    }
		    break;
		}




        
          case MSG_TOPIC_CHANGED: {
            if (fActiveBufferItem != nullptr) {
                // Strip activity tag markers out of the channel text if present before checking prefix notation
                BString channelName = fActiveBufferItem->Text();
                int32 tagPos = channelName.FindFirst(" [");
                if (tagPos != B_ERROR) channelName.Truncate(tagPos);

                if (channelName.StartsWith("#") || channelName.StartsWith("&")) {
                    BString newlyTypedTopic = fTopicView->Text();
                    newlyTypedTopic.Trim();

                    if (newlyTypedTopic.Length() > 0) {
                        // 1. MULTI-SERVER: Climb the tree hierarchy safely to find the 
                        // exact parent server node that owns this specific channel.
                        ServerTreeItem* targetedServer = nullptr;
                        BListItem* parentItem = fChannelTree->Superitem(fActiveBufferItem);
                        
                        if (parentItem != nullptr) {
                            targetedServer = dynamic_cast<ServerTreeItem*>(parentItem);
                        }

                        // Fallback tracking point if the hierarchy traversal is unmapped
                        if (targetedServer == nullptr) {
                            targetedServer = fCurrentServerNode;
                        }

                        // =========================================================================
                        // OPENSSL MAPPING UPDATE: Lookup secure pipe handle via tracking maps
                        // =========================================================================
                        SSL* activeSslHandle = nullptr;
                        if (targetedServer != nullptr) {
                            activeSslHandle = gServerSslHandles[static_cast<void*>(targetedServer)];
                        }

                        // 3. Dispatch the payload instructions securely over the wire
                        if (activeSslHandle != nullptr) {
                            BString topicCommand;
                            topicCommand << "TOPIC " << channelName << " :" << newlyTypedTopic << "\r\n";
                            
                            // Secure OpenSSL transmission instead of raw socket write
                            SSL_write(activeSslHandle, topicCommand.String(), topicCommand.Length());
                        } else {
                            BString warning;
                            warning.SetToFormat("System Error: Cannot update topic. The server context is disconnected.\n");
                            LogToItemBuffer(fActiveBufferItem, warning);
                        }
                    }
                }
            }
            break;
        }




		case MSG_TOGGLE_CUSTOM_DRAW: {
			bool initialBootPass = false;
			message->FindBool("initial_boot_pass", &initialBootPass);

			// 1. Locate the active server config instance
			size_t activeIdx = (size_t)selectedConfig;
			ServerConfig* activeSrv = nullptr;
			
			if (activeIdx < cfg.servers.size()) {
				activeSrv = &cfg.servers[activeIdx];
			} else {
				size_t customIdx = activeIdx - cfg.servers.size();
				if (customIdx < cfg.customServers.size()) {
					activeSrv = &cfg.customServers[customIdx];
				}
			}

			// 2. Flip the state contextually
			if (!initialBootPass && activeSrv != nullptr) {
				activeSrv->useCustomDrawFunction = !activeSrv->useCustomDrawFunction;
				save_config();
			}

			// 3. Resolve active visibility constraints state
			bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;

			void* sourcePtr = nullptr;
			if (message->FindPointer("source", &sourcePtr) == B_OK) {
				BMenuItem* clickedItem = static_cast<BMenuItem*>(sourcePtr);
				if (clickedItem != nullptr) {
					clickedItem->SetMarked(drawEngineActive);
				}
			}

			if (fChatLog == nullptr || fCustomChatLog == nullptr || fChatContainer == nullptr)
				break;

			BView* chatScroll = fChatLog->Parent();       
			BView* customScroll = fCustomChatLog->Parent(); 
			BLayout* layout = fChatContainer->GetLayout();

			if (layout == nullptr)
				break;

			// Swap layout hierarchies using contextual state profile choice
			if (drawEngineActive) {
				if (chatScroll && chatScroll->Parent() == fChatContainer) {
					layout->RemoveView(chatScroll);
				}
				if (customScroll && customScroll->Parent() != fChatContainer) {
					layout->AddView(customScroll);
				}
			} else {
				if (customScroll && customScroll->Parent() == fChatContainer) {
					layout->RemoveView(customScroll);
				}
				if (chatScroll && chatScroll->Parent() != fChatContainer) {
					layout->AddView(chatScroll);
				}
			}
    
			if (fCustomChatLog) {
				fCustomChatLog->SetExplicitMinSize(BSize(100.0f, 100.0f));
				fCustomChatLog->SetExplicitMaxSize(BSize(B_SIZE_UNSET, B_SIZE_UNSET));
				fCustomChatLog->SetExplicitPreferredSize(BSize(B_SIZE_UNSET, B_SIZE_UNSET));
				fCustomChatLog->ClearAllLines();

				if (activeSrv != nullptr) {
					fCustomChatLog->SetLineHeight(activeSrv->chatLogFontSize + 4.0f);

					if (!activeSrv->backgroundImagePath.empty()) {
						fCustomChatLog->SetBackgroundImage(PictureToShow(*activeSrv));
						fCustomChatLog->SetBackgroundDimming(activeSrv->backgroundOpacity);
					} else {
						fCustomChatLog->SetBackgroundImage(nullptr);
					}
				}
			}

			this->RebuildActiveChannelBuffer();
			
			fChatContainer->InvalidateLayout(true);
			this->InvalidateLayout(true);
			break;
		}




        case MSG_DISCONNECT_SERVER: {
            ServerTreeItem* srvItem = nullptr;
            if (message->FindPointer("server_item", (void**)&srvItem) == B_OK && srvItem != nullptr) {
                
                // Enforce proper thread-safe local window lock boundaries
                Lock();
                if (fServerSockets.count(srvItem) > 0 && fServerSockets[srvItem] != nullptr) {

                    // Mark this drop as user-requested so the background thread's own
                    // end-of-connection cleanup doesn't treat it as an unexpected loss
                    // and fire auto-reconnect right back on top of a deliberate disconnect.
                    srvItem->fUserRequestedDisconnect = true;

                    // 1. Send an optional quick QUIT message down the live OpenSSL context if available
                    SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(srvItem)];
                    if (activeSslHandle != nullptr) {
                        BString quitPayload = "QUIT :Disconnecting from client\r\n";
                        SSL_write(activeSslHandle, quitPayload.String(), quitPayload.Length());
                    } else {
                        BString quitPayload = "QUIT :Disconnecting from client\r\n";
                        fServerSockets[srvItem]->Send(quitPayload.String(), quitPayload.Length());
                    }
                    
                    // 2. Forcefully close the network pipe descriptor to wake up background loops
                    fServerSockets[srvItem]->Close();
                    
                    // =========================================================================
                    //  INSTANT COMPREHENSIVE MAP PURGE (PREVENTS RACING CONTEXT MENUS)
                    // =========================================================================
                    // Erasing these pointers here guarantees the context menu updates instantly!
                    fServerSockets.erase(srvItem);
                    gServerSslHandles.erase(static_cast<void*>(srvItem));
                    gServerRawSockets.erase(static_cast<void*>(srvItem));
                    
                    // Sync legacy stock wrapper pointer alignments
                    if (srvItem == fLiberaNode) fLiberaSocket = nullptr;
                    if (srvItem == fOftcNode)   fOftcSocket = nullptr;
                    // =========================================================================
                    
                    // 3. Print a clean disconnection status notice locally
                    BStringItem* serverLog = FindServerLogNode(srvItem);
                    if (serverLog != nullptr) {
                        LogToItemBuffer(serverLog, "--- Disconnected from server by user choice.\n");
                    } else {
                        LogToItemBuffer(static_cast<BStringItem*>(srvItem), "--- Disconnected from server by user choice.\n");
                    }

                    // 4. Recalibrate Selected Config Index Mappings
                    size_t srvConfigIndex = srvItem->GetIndex();
                    if (srvItem->IsCustom()) {
                        selectedConfig = (int)(cfg.servers.size() + srvConfigIndex);
                    } else {
                        selectedConfig = (int)srvConfigIndex;
                    }

                    // Force an immediate visual refresh pass on sidebar panel widgets
                    if (fChannelTree != nullptr) {
                        fChannelTree->InvalidateItem(fChannelTree->IndexOf(srvItem));
                        fChannelTree->Invalidate();
                    }
                }
                Unlock();
            }
            break;
        }



		//@needsupdating
        case 'dlcs': { // Delete Custom Server Message
            ServerTreeItem* srvItem = nullptr;
            if (message->FindPointer("server_item", (void**)&srvItem) != B_OK || srvItem == nullptr) {
                break;
            }

            size_t targetIndex = srvItem->GetIndex();
            
            // Check bounds against configuration memory spaces safely
            if (srvItem->IsCustom() && targetIndex < cfg.customServers.size()) {
                
                // 1. Thread Cleanup Stage (No blocking wait loops inside UI lock space)
                Lock();
                thread_id tid = (fServerThreads.count(srvItem) > 0) ? fServerThreads[srvItem] : -1;
                BNetEndpoint* socketPtr = (fServerSockets.count(srvItem) > 0) ? fServerSockets[srvItem] : nullptr;
                
                if (socketPtr != nullptr) {
                    BString quitPayload;
                    quitPayload << "QUIT :Server entry deleted by user\r\n";
                    socketPtr->Send(quitPayload.String(), quitPayload.Length());
                    socketPtr->Close(); 
                }

                // Clean the internal key trackers immediately to prevent reuse conflicts
                fServerThreads.erase(srvItem);
                fServerSockets.erase(srvItem);
                Unlock();

                // 2. Kill the socket thread cleanly without freezing the window interaction thread
                if (tid >= 0) {
                    // Signal the Haiku kernel to kill the thread if it fails to exit smoothly on disconnect
                    kill_thread(tid); 
                }

                // 3. Remove item out of global configurations vector array
                cfg.customServers.erase(cfg.customServers.begin() + targetIndex);
                
                // 4. Cleanly strip all nested channel child nodes under this server to prevent dangling sub-views
                int32 srvTreePos = fChannelTree->IndexOf(srvItem);
                if (srvTreePos != B_ERROR) {
                    // Iterate and remove children until we hit another server item or out-of-bounds layout limit
                    while (srvTreePos + 1 < fChannelTree->CountItems()) {
                        BListItem* nextItem = fChannelTree->ItemAt(srvTreePos + 1);
                        // If it's a ServerTreeItem, we reached the next network bracket; stop deleting
                        if (dynamic_cast<ServerTreeItem*>(nextItem) != nullptr) {
                            break;
                        }
                        // It is a subchannel item node (like a BStringItem/ChannelItem) — strip it safely
                        BListItem* removedChild = fChannelTree->RemoveItem(srvTreePos + 1);
                        delete removedChild;
                    }
                }

                // 5. Remove the actual server item node from visual container
                if (gDccManager != nullptr)
                    gDccManager->ForgetServer(srvItem);
                fChannelTree->RemoveItem(srvItem);
                delete srvItem;

                // 6. Fix internal indexes across remaining custom layout slots safely
                for (int32 i = 0; i < fChannelTree->CountItems(); i++) {
                    ServerTreeItem* current = dynamic_cast<ServerTreeItem*>(fChannelTree->ItemAt(i));
                    if (current != nullptr && current->IsCustom()) {
                        size_t curIdx = current->GetIndex();
                        if (curIdx > targetIndex) {
                            current->SetIndex(curIdx - 1); 
                        }
                    }
                }

                // 7. Commit changes to persistent system disk storage
                save_config();
                
                // Force active view adjustments to re-paint tree nodes
                fChannelTree->Invalidate();
            }
            break;
        }



        case 'adcs': {            
            AddServerWindow* dlg = new AddServerWindow(this);
            dlg->Show(); 
            break;
        }

        case MSG_ADD_CUSTOM_SERVER_SUBMIT: {
            BString name, host, nick, pass;
            BString altNick, altNick2; 
            int32 port;

            if (message->FindString("name", &name) == B_OK &&
                message->FindString("host", &host) == B_OK &&
                message->FindInt32("port", &port) == B_OK &&
                message->FindString("nick", &nick) == B_OK) {
                
                message->FindString("altNick", &altNick);
                message->FindString("altNick2", &altNick2);
                message->FindString("pass", &pass); // Can remain blank safely

                // 1. Build the data structure block matching settings scheme
                ServerConfig customSrv;
                customSrv.name = name.String();
                customSrv.host = host.String();
                customSrv.port = static_cast<uint16>(port);
                customSrv.nick = nick.String();
                
                // Assign the extracted alternate strings, applying safe defaults if left blank in the form
                customSrv.altNick = (altNick.Length() > 0) ? altNick.String() : BString(nick).Append("+").String();
                customSrv.altNick2 = (altNick2.Length() > 0) ? altNick2.String() : BString(nick).Append("__").String();
                
                customSrv.pass = pass.String();
                customSrv.autoConnect = false;
                customSrv.autoReconnect = false;
                customSrv.hideStatusMessages = false;

                // 2. Append directly to the config struct vector array and save file changes
                cfg.customServers.push_back(customSrv);
                save_config();

                // 3. Update the UI tree instantly on screen without restarting!
                size_t newIndex = cfg.customServers.size() - 1;
                
                // Keeping precise signature fields exactly the same
                ServerTreeItem* customNode = new ServerTreeItem(customSrv.name.c_str(), newIndex, false, true);
                
                fChannelTree->AddItem(customNode);
                fChannelTree->Invalidate(); 
            }
            break;
        }




        	
    case 'rmch': { // Remove Channel action handler
        ChannelTreeItem* chanItem = nullptr;
        
        if (message->FindPointer("channel_item", (void**)&chanItem) != B_OK || chanItem == nullptr) {
            break;
        }
        
        // 1. Clean dynamic tracking tags (like) from raw labels
        BString targetChanName(chanItem->Text());
        int32 tagPos = targetChanName.FindFirst(" [");
        if (tagPos != B_ERROR) {
            targetChanName.Truncate(tagPos);
        }
        targetChanName.Trim();

        // ====================================================================
        // ROBUST CHANNEL PREFIX CHECK (Supports ##trivia, &channels, etc)
        // ====================================================================
        // IRC Standards (RFC 2811) allow #, &, +, and !. We check the first char.
        bool isActualIrcChannel = false;
        if (targetChanName.Length() > 0) {
            char c = targetChanName.ByteAt(0);
            if (c == '#' || c == '&' || c == '!' || c == '+') {
                isActualIrcChannel = true;
            }
        }

        ServerTreeItem* parentServer = static_cast<ServerTreeItem*>(fChannelTree->Superitem(chanItem));

        // Closing a "=nick" buffer hangs up that DCC CHAT.
        if (parentServer != nullptr && targetChanName.StartsWith("=") && gDccManager != nullptr) {
            BString chatNick(targetChanName);
            chatNick.Remove(0, 1);
            gDccManager->CloseChat(parentServer, chatNick);
        }
        
        if (parentServer != nullptr && isActualIrcChannel) {
            // =========================================================================
            // SECURE OPENSSL TRANSMITTER FOR PART COMMANDS
            // =========================================================================
            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(parentServer)];
            int activeFd = gServerRawSockets[static_cast<void*>(parentServer)];

            BString partCmd;
            partCmd << "PART " << targetChanName << " :Channel removed by user\r\n";

            if (activeSslHandle != nullptr && activeFd >= 0) {
                // Secure path down the live OpenSSL context pipe
                SSL_write(activeSslHandle, partCmd.String(), partCmd.Length());
            } else {
                // Fallback for unmanaged sockets
                BNetEndpoint* activeSocket = GetActiveSocket(parentServer);
                if (activeSocket != nullptr) {
                    activeSocket->Send(partCmd.String(), partCmd.Length());
                }
            }
        }
			
			
        // 3. UI Cleanup
        if (fCustomChatLog) fCustomChatLog->RemoveLinesFor(chanItem);
        if (fActiveBufferItem == chanItem) {
            fActiveBufferItem = nullptr;
            fChatLog->SetText("");
            if (fCustomChatLog) {
                fCustomChatLog->SetActiveChannel(nullptr);
            }
            // Use RemoveItem only to avoid double-free crashes
            while (fUserList->CountItems() > 0) {
                fUserList->RemoveItem((int32)0);
            }
            fTopicView->SetText("No active channel buffer targeted.");
        }
        
        // 4. Memory Purge
        DropChatPane(chanItem);
        fTextBuffers.erase(chanItem);
        fChannelTopics.erase(chanItem);
        if (fChannelUsers.count(chanItem) > 0) {
            delete fChannelUsers[chanItem];
            fChannelUsers.erase(chanItem);
        }

        // 5. Drop from Tree
        fChannelTree->RemoveItem(chanItem);
        delete chanItem; 
        
        if (fActiveBufferItem == nullptr && fChannelTree->CountItems() > 0) {
            fChannelTree->Select(0);
        }

        save_config();
        break;
    }




        	
      case 'wpvw': {
        // the settings window tries a picture or a dimming out: it shows on the server that is on screen
        const char* name = nullptr;
        const char* path = nullptr;
        int32 dim = 30;
        message->FindString("server", &name);
        message->FindString("path", &path);
        message->FindInt32("dim", &dim);
        if (name == nullptr || path == nullptr) break;
        ServerTreeItem* shown = nullptr;
        if (fChannelTree != nullptr && fActiveBufferItem != nullptr) {
            BListItem* top = fChannelTree->Superitem(fActiveBufferItem);
            shown = dynamic_cast<ServerTreeItem*>(top != nullptr ? top : fActiveBufferItem);
        }
        if (fCustomChatLog != nullptr && shown != nullptr && BString(shown->Text()) == BString(name)) {
            fCustomChatLog->SetBackgroundImage(path[0] != '\0' ? path : nullptr);
            fCustomChatLog->SetBackgroundDimming(dim);
            fCustomChatLog->Invalidate();
        }
        break;
      }

      case 'wtmc': {
        // the picture turned out to be light or dark, so the text colors changed: draw everything with them
        WallpaperChanged();
        if (fCustomChatLog != nullptr) fCustomChatLog->Invalidate();
        for (size_t i = 0; i < fRoundFrames.size(); i++) fRoundFrames[i]->Invalidate();
        break;
      }

      case 'wpms':
        delete fMoveSettle;
        fMoveSettle = nullptr;
        gWall.dragHide = false;
        WallpaperMoved();
        break;

      case 'dkpl':
        if (gWall.capture && fCustomChatLog != nullptr)
            fCustomChatLog->RefreshDesktopWallpaper();
        break;

      case 'wptk': {
        // a profile that changes its wallpaper is due when its interval has passed, or when it has no picture (any more)
        std::vector<ServerConfig*> all;
        for (size_t i = 0; i < cfg.servers.size(); i++) all.push_back(&cfg.servers[i]);
        for (size_t i = 0; i < cfg.customServers.size(); i++) all.push_back(&cfg.customServers[i]);
        const time_t now = time(nullptr);
        for (size_t i = 0; i < all.size(); i++) {
            ServerConfig* srv = all[i];
            if (!srv->wallpaperOn || !srv->wallpaperShow || srv->wallpaperCapture || fWallpaperBusy.count(srv->name) > 0) continue;
            const std::vector<int>& minutes = CricketWallpaper::IntervalMinutes();
            int32 at = srv->wallpaperInterval;
            if (at < 0) at = 0;
            if (at >= (int32)minutes.size()) at = (int32)minutes.size() - 1;
            const std::string& shown = srv->backgroundImagePath;
            const bool missing = shown.empty() || access(shown.c_str(), R_OK) != 0;
            std::map<std::string, time_t>::iterator last = fWallpaperLast.find(srv->name);
            if (last == fWallpaperLast.end()) {
                // (first look: the picture on show stays until the interval has passed)
                fWallpaperLast[srv->name] = now;
                if (!missing) continue;
            } else if (!missing && now - last->second < (time_t)minutes[at] * 60) {
                continue;
            } else if (missing && now - last->second < 60) {
                continue;
            }
            fWallpaperLast[srv->name] = now;
            fWallpaperBusy.insert(srv->name);
            CricketWallpaper::Settings w;
            w.sources = srv->wallpaperSources;
            w.folders = srv->wallpaperFolders;
            w.random = srv->wallpaperRandom;
            w.index = srv->wallpaperIndex;
            BMessenger me(this);
            const std::string name = srv->name, current = srv->backgroundImagePath;
            std::thread([me, w, name, current]() {
                CricketWallpaper::Result r = CricketWallpaper::PickOne(w, current);
                BMessage done('wpdn');
                done.AddString("server", name.c_str());
                done.AddBool("ok", r.ok);
                done.AddString("path", r.path.c_str());
                done.AddString("error", r.error.c_str());
                done.AddInt32("next", r.nextIndex);
                BMessenger target(me);
                target.SendMessage(&done);
            }).detach();
        }
        break;
      }

      case 'wpdn': {
        const char* name = nullptr;
        message->FindString("server", &name);
        if (name == nullptr) break;
        fWallpaperBusy.erase(name);
        bool ok = false;
        message->FindBool("ok", &ok);
        if (!ok) {
            const char* error = nullptr;
            message->FindString("error", &error);
            if (cfg.debugEnable) fprintf(stderr, "wallpaper (%s): %s\n", name, error != nullptr ? error : "");
            break;
        }
        const char* path = nullptr;
        int32 next = 0;
        message->FindString("path", &path);
        message->FindInt32("next", &next);
        if (path == nullptr) break;
        ServerConfig* target = nullptr;
        for (size_t i = 0; i < cfg.servers.size() && target == nullptr; i++)
            if (cfg.servers[i].name == name) target = &cfg.servers[i];
        for (size_t i = 0; i < cfg.customServers.size() && target == nullptr; i++)
            if (cfg.customServers[i].name == name) target = &cfg.customServers[i];
        if (target == nullptr || !target->wallpaperOn) break;
        target->backgroundImagePath = path;
        target->wallpaperIndex = next;
        save_config();
        // (the picture shows at once when this server is the one on screen)
        // (the server on screen is the one of the selected line of the list: fCurrentServerNode is also set to the server
        // that a message came from last, so while you look at one server it can name another)
        ServerTreeItem* shown = nullptr;
        if (fChannelTree != nullptr && fActiveBufferItem != nullptr) {
            BListItem* top = fChannelTree->Superitem(fActiveBufferItem);
            shown = dynamic_cast<ServerTreeItem*>(top != nullptr ? top : fActiveBufferItem);
        }
        if (fCustomChatLog != nullptr && shown != nullptr
            && BString(shown->Text()) == BString(name)) {
            fCustomChatLog->SetBackgroundImage(target->wallpaperCapture ? kDesktopPicture : (target->wallpaperShow ? path : nullptr));
            fCustomChatLog->SetBackgroundDimming(target->backgroundOpacity);
            fCustomChatLog->Invalidate();
        }
        break;
      }

      case 'mscf': {
        save_config(); 
        PostMessage('wptk');
        ApplyRoundedEdges();
        // Options the wrapping reads (emoticons, colour codes, nick colours) may have changed
        if (fCustomChatLog != nullptr) {
            fCustomChatLog->InvalidateWrapCache();
            fCustomChatLog->RecalculateAllLineWraps();
        }

        size_t activeIdx = (size_t)selectedConfig;
        ServerConfig* activeSrv = nullptr;
        
        if (activeIdx < cfg.servers.size()) {
            activeSrv = &cfg.servers[activeIdx];
        } else {
            size_t customIdx = activeIdx - cfg.servers.size();
            if (customIdx < cfg.customServers.size()) {
                activeSrv = &cfg.customServers[customIdx];
            }
        }

        int32 targetServerListFontSize = activeSrv ? activeSrv->serverListFontSize : cfg.serverListFontSize;
        int32 targetChatLogFontSize    = activeSrv ? activeSrv->chatLogFontSize : cfg.chatLogFontSize;
        int32 targetUserListFontSize   = activeSrv ? activeSrv->userListFontSize : cfg.userListFontSize;

        // 1. Update Server List Font AND recalculate item heights (Left panel)
        BFont treeFont;
        fChannelTree->GetFont(&treeFont);
        treeFont.SetSize(targetServerListFontSize);
        fChannelTree->SetFont(&treeFont);

        int32 treeCount = fChannelTree->CountItems();
        for (int32 i = 0; i < treeCount; i++) {
            BListItem* item = fChannelTree->ItemAt(i);
            if (item != nullptr) {
                // Keep existing layout/height updates intact
                item->Update(fChannelTree, &treeFont);

                // ---  LIVE [A] AUTOJOIN FLAG RECALCULATION ROUTINE ---
                ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(item);
                if (chanNode != nullptr && activeSrv != nullptr) {
                    ServerTreeItem* parentSrv = dynamic_cast<ServerTreeItem*>(fChannelTree->Superitem(chanNode));
                    if (parentSrv != nullptr && BString(parentSrv->Text()) == activeSrv->name.c_str()) {
                        
                        // Extracts the pure channel name from Text() since [A] is only added during rendering
                        BString chanName = chanNode->Text(); 
                        bool currentlyInAutojoin = false;

                        for (const auto& aChan : activeSrv->autojoin) {
                            if (chanName.ICompare(aChan.c_str()) == 0) {
                                currentlyInAutojoin = true;
                                break;
                            }
                        }

                        // Update the internal tracker flag using existing public setter: SetAutoJoin()
                        chanNode->SetAutoJoin(currentlyInAutojoin);
                        fChannelTree->InvalidateItem(i); // Force Haiku to repaint this specific row
                    }
                }
                // ----------------============================== ---
            }
        }
        fChannelTree->InvalidateLayout();
        fChannelTree->Invalidate(); 

        // 2. Update Topic View Bar Font Size
        BFont topicFont;
        fTopicView->GetFont(&topicFont);
        topicFont.SetSize(targetChatLogFontSize);
        fTopicView->SetFont(&topicFont);
        
        if (fTopicView->TextView()) {
            fTopicView->TextView()->SetFontAndColor(&topicFont, B_FONT_SIZE);
        }
        fTopicView->InvalidateLayout();
        fTopicView->Invalidate();

        // 3. Update BTextView history without erasing formatted style loops (Center panel)
        BFont chatFont;
        fChatLog->GetFont(&chatFont);
        chatFont.SetSize(targetChatLogFontSize);
        fChatLog->SetFont(&chatFont);
        fChatLog->SetFontAndColor(&chatFont, B_FONT_SIZE); 
        fChatLog->Invalidate();

        // 4. Update User List Font AND recalculate item heights (Right panel)
        BFont userFont;
        fUserList->GetFont(&userFont);
        userFont.SetSize(targetUserListFontSize);
        fUserList->SetFont(&userFont);

        int32 userCount = fUserList->CountItems();
        for (int32 i = 0; i < userCount; i++) {
            BListItem* item = fUserList->ItemAt(i);
            if (item != nullptr) {
                item->Update(fUserList, &userFont);
            }
        }
        fUserList->InvalidateLayout();
        fUserList->Invalidate();

        // 5. Live Resize and Recalculate Custom Draw Engine Layout Geometry
        if (fCustomChatLog != nullptr) {
            fCustomChatLog->SetLineHeight(targetChatLogFontSize + 4.0f);
            
            std::string bgPath = "";
            int32 dimmingLevel = 30;
            
            if (activeSrv != nullptr) {
                bgPath = activeSrv->backgroundImagePath;
                dimmingLevel = activeSrv->backgroundOpacity;
            }

            if (bgPath.empty()) {
                fCustomChatLog->SetBackgroundImage(nullptr);
            } else {
                fCustomChatLog->SetBackgroundImage(activeSrv != nullptr ? PictureToShow(*activeSrv) : bgPath.c_str());
            }

            fCustomChatLog->SetBackgroundDimming(dimmingLevel);
            fCustomChatLog->RecalculateAllLineWraps();
            fCustomChatLog->Invalidate();
        }

        break;
    }



        case 'clch': {
            void* nodePtr = nullptr;
            if (message->FindPointer("active_node", &nodePtr) == B_OK && nodePtr != nullptr) {
                BStringItem* targetNode = static_cast<BStringItem*>(nodePtr);
                
                // 1. Purge the text buffer memory map cache for this specific room node
                // This stops RebuildActiveChannelBuffer() from re-populating text on tab switches
                if (fTextBuffers.find(targetNode) != fTextBuffers.end()) {
                    fTextBuffers[targetNode] = ""; 
                }
                
                // 2. Also clear out channel history user topics cache maps if tracked here
                if (fChannelTopics.find(targetNode) != fChannelTopics.end()) {
                    fChannelTopics[targetNode] = "";
                }
            }
            break;
        }





    	case MSG_CONTEXT_CONFIGURE_SERVER: {
        	ServerTreeItem* item = nullptr;
        	if (message->FindPointer("server_item", (void**)&item) == B_OK && item != nullptr) {
            
            	size_t matchingIndex = item->GetIndex(); // Extract the true index directly from the item!
            	bool isCustom = item->IsCustom();        // Extract whether it is custom or default
            
            	// Pass the custom flag as a new 4th argument to the dialog window constructor
            	ServerConfigWindow* configWin = new ServerConfigWindow(this, item, matchingIndex, isCustom);
            	configWin->Show();
        	}
        	break;
    	}


            case MSG_RECONNECT_SERVER: {
                void* ptr;
                if (message->FindPointer("server_item", &ptr) == B_OK) {
                    ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(ptr);
                    if (serverItem != nullptr) {
                        BString textNotice;
                        textNotice << "--- [Auto-Reconnect] Connection lost. Attempting to reconnect to " << serverItem->Text() << "...\n";
                        LogToItemBuffer(FindServerLogNode(serverItem), textNotice);
                        
                        // --- DEFENSIVE ENGINE RESET ---
                        // Force volatile layout indices back to safe default zones 
                        // so incoming packets from a dying thread can't write to wrong active buffers
                        fHistoryIndex = 0; 
                        fActiveBufferItem = FindServerLogNode(serverItem); 
                        
                        // =========================================================================
                        //  RECONNECTION HANDSHAKE MATRIX RESETTER
                        // =========================================================================
                        // Clears out stale parameters from the old session so the incoming 
                        // connection passes through the capabilities loop seamlessly!
                        serverItem->fHasFinalizedCap = false;          // Unlocks CAP engine gate
                        serverItem->fSASLSuccess = false;              // Resets SASL flag metrics
                        serverItem->fHasIdentifiedThisSession = false; // Unlocks NickServ text backup script
                        
                        if (serverItem->fSupportedCaps.Length() > 0) {
                            serverItem->fSupportedCaps.Truncate(0);    // Flushes old capabilities string
                        }
                        
                        if (cfg.debugEnable) {
                            printf("[DEBUG_RECONN] [%s] Session flags reset for fresh loop reload.\n", serverItem->Text());
                        }
                        // =========================================================================

                        // Fire up the native connection runner cleanly
                        ConnectToServer(serverItem);
                    }
                }
                break;
            }




            case MSG_TOGGLE_AUTORECONNECT: {
                void* ptr;
                if (message->FindPointer("server_item", &ptr) == B_OK) {
                    ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(ptr);
                    if (serverItem != nullptr) {
                        size_t idx = serverItem->GetIndex();
                        
                        bool newState = !serverItem->IsAutoReconnect();
                        serverItem->SetAutoReconnect(newState);
                        cfg.servers[idx].autoReconnect = newState;
                        
                        save_config();
                        fChannelTree->InvalidateItem(fChannelTree->IndexOf(serverItem));
                    }
                }
                break;
            }


            case MSG_CONTEXT_ABOUT: {
                // Formulate the informational message body text
                BString aboutText;
                aboutText <<  AppInfo::VERSION_STRING << "\n" 
                		  << "By Kris Beazley (ablyss)\n"
                		  << "Copyright 2026 The MIT License\n\n"

                          << "A multi-server IRC client built natively "
                          << "for the Haiku Operating System.\n\n"
                          << "Enjoy!";

                // Instantiate a native Haiku informational dialog modal box
                BAlert* aboutAlert = new BAlert("About Cricket", aboutText.String(), "OK", 
                                                nullptr, nullptr, B_WIDTH_AS_USUAL, B_INFO_ALERT);
                
                // Instruct the alert modal box to float asynchronously so it doesn't freeze the main app loop
                aboutAlert->Go();
                break;
            }

        	
		    case MSG_TOGGLE_HIDE_JOINPART: {
        		ChannelTreeItem* chanItem = nullptr;
        		if (message->FindPointer("chan_item", (void**)&chanItem) == B_OK && chanItem != nullptr) {
            		ServerTreeItem* item = dynamic_cast<ServerTreeItem*>(fChannelTree->Superitem(chanItem));
            		if (item == nullptr) break;
            		BString chanName(chanItem->Text());
            		int32 chanTag = chanName.FindFirst(" [");
            		if (chanTag != B_ERROR) chanName.Truncate(chanTag);
            		chanName.Trim();
            		size_t targetIndex = item->GetIndex();
            		std::vector<ServerConfig>& list = item->IsCustom() ? cfg.customServers : cfg.servers;
            		if (targetIndex < list.size()) {
            		    std::vector<std::string>& hidden = list[targetIndex].hideStatusChannels;
            		    bool found = false;
            		    for (size_t h = 0; h < hidden.size(); h++) {
            		        if (strcasecmp(hidden[h].c_str(), chanName.String()) == 0) {
            		            hidden.erase(hidden.begin() + h);
            		            found = true;
            		            break;
            		        }
            		    }
            		    if (!found) hidden.push_back(chanName.String());
            		    save_config();
            		}
        		}
        		break;
    		}

		    case MSG_TOGGLE_HIDE_STATUS: {
        		ServerTreeItem* item = nullptr;
        		if (message->FindPointer("server_item", (void**)&item) == B_OK && item != nullptr) {
            		// 1. Flip the state inside the visible UI tree item element
            		bool newStatus = !item->IsHideStatus();
            		item->SetHideStatus(newStatus);
            
            		size_t targetIndex = item->GetIndex();

            		// 2. Directly target the correct array vector index using properties
            		if (item->IsCustom()) {
                        if (targetIndex < cfg.customServers.size()) {
                            cfg.customServers[targetIndex].hideStatusMessages = newStatus;
                        }
            		} else {
                        if (targetIndex < cfg.servers.size()) {
                            cfg.servers[targetIndex].hideStatusMessages = newStatus;
                        }
            		}
            		
            		// 3. Commit changes to CricketConfig.txt JSON file instantly
            		save_config(); 
        		}
        		break;
    		}
        	
        	
            case MSG_CONTEXT_CHAN_LIST: {
                void* ptr = nullptr;
                if (message->FindPointer("server_item", (void**)&ptr) != B_OK || ptr == nullptr) {
                    break;
                }

                ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(ptr);
                
                // MULTI-SERVER: Trust dynamic socket array map completely. 
                // This cleanly accommodates unlimited concurrent custom network servers!
                BNetEndpoint* activeSocket = nullptr;
                auto it = fServerSockets.find(serverItem);
                if (it != fServerSockets.end()) {
                    activeSocket = it->second;
                }
                
                // Verify the socket is both present AND actively allocated/connected
                if (activeSocket != nullptr) {
                    if (fActiveListWindow == nullptr) {
                        fActiveListWindow = new IRCChannelListWindow(this, activeSocket, serverItem, &fActiveListWindow);
                        fActiveListWindow->Show();
                    } else {
                        if (fActiveListWindow->Lock()) {
                            fActiveListWindow->Activate(true);
                            fActiveListWindow->Unlock();
                        }
                    }
                } else {
                    // Inform the user dynamically based on the explicit server name they right-clicked
                    BString warning;
                    warning.SetToFormat("System Error: You must connect to '%s' first before requesting a channel list.\n", 
                                        serverItem->Text());
                    LogToItemBuffer(fActiveBufferItem, warning);
                }
                break;
            }




        	
           case 'cldc':
                fActiveListWindow = nullptr;
                break;

        	
            case MSG_TOGGLE_AUTOCONNECT: {
                void* ptr;
                // Cast to (void**)&ptr to comply with the Haiku FindPointer API signature
                if (message->FindPointer("server_item", (void**)&ptr) == B_OK) {
                    ServerTreeItem* serverItem = static_cast<ServerTreeItem*>(ptr);
                    if (serverItem != nullptr) {
                        size_t idx = serverItem->GetIndex();
                        
                        // Invert state value
                        bool newState = !serverItem->IsAutoConnect();
                        serverItem->SetAutoConnect(newState);
                        
                        // Route the configuration assignment to the correct target profile vector
                        if (serverItem->IsCustom()) {
                            if (idx < cfg.customServers.size()) {
                                cfg.customServers[idx].autoConnect = newState;
                            }
                        } else {
                            if (idx < cfg.servers.size()) {
                                cfg.servers[idx].autoConnect = newState;
                            }
                        }
                        
                        // Flush to settings file and force immediate sidebar graphic redraw loop pass
                        save_config();
                        fChannelTree->InvalidateItem(fChannelTree->IndexOf(serverItem));
                    }
                }
                break;
            }

            
            case B_COLORS_UPDATED: {
                fChatColorGen++;     // the views of the other channels take the colors when shown
                for (size_t i = 0; i < fRoundFrames.size(); i++) fRoundFrames[i]->Invalidate();
                {
                    auto pit = fChatPanes.find(fActiveBufferItem);
                    if (pit != fChatPanes.end() && pit->second.text == fChatLog) pit->second.colorGen = fChatColorGen;
                }
                // 1. Fetch the newly selected color vectors
                rgb_color newBgColor = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
                rgb_color newTextColor = ui_color(B_DOCUMENT_TEXT_COLOR);
                rgb_color panelBgColor = ui_color(B_PANEL_BACKGROUND_COLOR);
                rgb_color panelTextColor = ui_color(B_PANEL_TEXT_COLOR);

                // 2. Clear and update the standard BTextView layout tree properties
                if (fChatLog) {
                    fChatLog->SetViewColor(newBgColor);
                    fChatLog->SetLowColor(newBgColor);
                    
                    // Force BTextView's internal styling loop to flag a full redraw
                    fChatLog->SetStylable(true);
                    
                    // Safely update text run foregrounds without altering custom bold/underlines
                    fChatLog->SetFontAndColor(nullptr, 0, &newTextColor);

                    // Ascend through parent wrappers (like BScrollView) to wipe out sticky backgrounds
                    BView* parentView = fChatLog->Parent();
                    while (parentView != nullptr && parentView != fChatContainer) {
                        parentView->SetViewColor(newBgColor);
                        parentView->SetLowColor(newBgColor);
                        parentView->Invalidate();
                        parentView = parentView->Parent();
                    }
                    
                    fChatLog->Invalidate();
                }

                // 3. Explicitly propagate theme updates down to Custom Draw Engine View ---
                if (fCustomChatLog) {
                    // Update the custom drawing view base parameters
                    fCustomChatLog->SetViewColor(newBgColor);
                    fCustomChatLog->SetLowColor(newBgColor);
                    
                    // Route the message directly into the view's own MessageReceived handler 
                    // so it updates its system backgrounds and repaints!
                    fCustomChatLog->MessageReceived(message);
                    fCustomChatLog->Invalidate();
                }
                
                // 4. Update the global channel Topic text view layout blocks
                if (fTopicView) {
                    fTopicView->SetViewColor(panelBgColor);
                    fTopicView->SetLowColor(panelBgColor);
                    
                    BTextView* topicText = fTopicView->TextView();
                    if (topicText) {
                        topicText->SetViewColor(panelBgColor);
                        topicText->SetLowColor(panelBgColor);
                        topicText->SetFontAndColor(be_plain_font, B_FONT_ALL, &panelTextColor);
                        topicText->Invalidate();
                    }
                    fTopicView->Invalidate();
                    WallpaperChanged();
                }

                // 5. Instruct the layout engine to completely refresh container structures
                if (fChatContainer) {
                    fChatContainer->InvalidateLayout(true);
                    fChatContainer->Invalidate();
                }
                
                // 6. Fall back to base class processing safely at the end ---
                // This lets the window route the event down to all other standard panels naturally
                BWindow::MessageReceived(message); 
                break;
            }

        	
            case MSG_TOGGLE_AUTOJOIN: {
                void* ptr;
                // Cast to (void**)&ptr to comply with the Haiku FindPointer API signature
                if (message->FindPointer("chan_item", (void**)&ptr) == B_OK) {
                    ChannelTreeItem* chanItem = static_cast<ChannelTreeItem*>(ptr);
                    if (chanItem != nullptr) {
                        size_t srvIdx = chanItem->GetServerIndex();
                        std::string targetChan = chanItem->Text();
                        
                        // Route data manipulation to customServers or servers using the item flag
                        if (chanItem->IsCustom()) {
                            if (srvIdx < cfg.customServers.size()) {
                                auto& vec = cfg.customServers[srvIdx].autojoin;
                                if (chanItem->IsAutoJoin()) {
                                    // Deactivate: Remove the string leaf value from our configuration vector
                                    vec.erase(std::remove(vec.begin(), vec.end(), targetChan), vec.end());
                                    chanItem->SetAutoJoin(false);
                                } else {
                                    // Activate: Append string into configuration profile
                                    vec.push_back(targetChan);
                                    chanItem->SetAutoJoin(true);
                                }
                            }
                        } else {
                            if (srvIdx < cfg.servers.size()) {
                                auto& vec = cfg.servers[srvIdx].autojoin;
                                if (chanItem->IsAutoJoin()) {
                                    // Deactivate: Remove the string leaf value from our configuration vector
                                    vec.erase(std::remove(vec.begin(), vec.end(), targetChan), vec.end());
                                    chanItem->SetAutoJoin(false);
                                } else {
                                    // Activate: Append string into configuration profile
                                    vec.push_back(targetChan);
                                    chanItem->SetAutoJoin(true);
                                }
                            }
                        }
                        
                        // Flush the changes instantly onto the hard disk and force row graphics updates
                        save_config();
                        fChannelTree->InvalidateItem(fChannelTree->IndexOf(chanItem));
                    }
                }
                break;
            }


        	
        case 'slch': {
            // 1. Declare the safe scope target variables right at the top
            int32 targetServerListFontSize = cfg.serverListFontSize;
            int32 targetChatLogFontSize    = cfg.chatLogFontSize;
            int32 targetUserListFontSize   = cfg.userListFontSize;

            int32 selectedIdx = fChannelTree->CurrentSelection();
            if (selectedIdx >= 0) {
                BListItem* rawItem = fChannelTree->ItemAt(selectedIdx);
                BStringItem* selectedItem = dynamic_cast<BStringItem*>(rawItem);
                
                if (selectedItem != nullptr && selectedItem != fActiveBufferItem) {
                    const bigtime_t tSwitch = TimingNow();
                    bigtime_t tPhase = tSwitch;
                    DisableUpdates();   // one redraw at the end, not one per change
                    
                    fActiveBufferItem = selectedItem;
                    
                    // === CONTEXT POINTER SYNCHRONIZATION ===
                    BListItem* superItem = fChannelTree->Superitem(rawItem);
                    if (superItem != nullptr) {
                        ServerTreeItem* parentServer = dynamic_cast<ServerTreeItem*>(superItem);
                        if (parentServer != nullptr) {
                            fCurrentServerNode = parentServer;
                        }
                    } else {
                        ServerTreeItem* clickedServer = dynamic_cast<ServerTreeItem*>(rawItem);
                        if (clickedServer != nullptr) {
                            fCurrentServerNode = clickedServer;
                        }
                    }
                    // =========================================================================
                    
                    // === DYNAMIC BACKGROUND SEPARATION PASS ===
                    if (fCustomChatLog != nullptr && fCurrentServerNode != nullptr) {
                        BString currentServerName(fCurrentServerNode->Text());
                        bool bgFound = false;

                        for (const auto& srv : cfg.servers) {
                            if (BString(srv.name.c_str()) == currentServerName) {
                                fCustomChatLog->SetBackgroundImage(PictureToShow(srv));
                                fCustomChatLog->SetBackgroundDimming(srv.backgroundOpacity);
                                bgFound = true;
                                break;
                            }
                        }

                        if (!bgFound) {
                            for (const auto& srv : cfg.customServers) {
                                if (BString(srv.name.c_str()) == currentServerName) {
                                    fCustomChatLog->SetBackgroundImage(PictureToShow(srv));
                                    fCustomChatLog->SetBackgroundDimming(srv.backgroundOpacity);
                                    break;
                                }
                            }
                        }
                        
                        fCustomChatLog->Invalidate();
                    }
                    // =========================================================================

                    // --- INSERTION POINT: ADD THE NEW RE-RESOLVE CONTEXT CODE HERE ---
                    if (fCurrentServerNode != nullptr) {
                        BString currentServerName(fCurrentServerNode->Text());
                        bool foundIndex = false;

                        for (size_t i = 0; i < cfg.servers.size(); i++) {
                            if (BString(cfg.servers[i].name.c_str()) == currentServerName) {
                                selectedConfig = (int32)i;
                                foundIndex = true;
                                break;
                            }
                        }

                        if (!foundIndex) {
                            for (size_t i = 0; i < cfg.customServers.size(); i++) {
                                if (BString(cfg.customServers[i].name.c_str()) == currentServerName) {
                                    selectedConfig = (int32)(cfg.servers.size() + i);
                                    foundIndex = true;
                                    break;
                                }
                            }
                        }

                        ServerConfig* activeSrv = nullptr;
                        if (foundIndex) {
                            activeSrv = (selectedConfig < (int32)cfg.servers.size()) 
                                ? &cfg.servers[selectedConfig] 
                                : &cfg.customServers[selectedConfig - cfg.servers.size()];
                        }

                        if (activeSrv != nullptr) {
                            targetServerListFontSize = activeSrv->serverListFontSize;
                            targetChatLogFontSize    = activeSrv->chatLogFontSize;
                            targetUserListFontSize   = activeSrv->userListFontSize;
                        }
                        TimingLog("context + background", tPhase); tPhase = TimingNow();

                        // The chat view of the channel (BTextView engine) is put in place first,
                        // so the font changes below reach it and not the view of the last channel
                        ChatPane* chatPane = ChatEngineIsCustom() ? nullptr : EnsureChatPane(fActiveBufferItem);
                        TimingLog("chat view swap", tPhase); tPhase = TimingNow();

                        // --- LIVE RESIZE CHAT VIEWS (only what differs from the last channel's) ---
                        BFont tempFont;
                        fChannelTree->GetFont(&tempFont);
                        if ((int32)tempFont.Size() != targetServerListFontSize) {
                            tempFont.SetSize(targetServerListFontSize);
                            fChannelTree->SetFont(&tempFont, B_FONT_SIZE);
                            for (int32 i = 0; i < fChannelTree->CountItems(); i++) {
                                BListItem* it = fChannelTree->ItemAt(i);
                                if (it) it->Update(fChannelTree, &tempFont);
                            }
                            fChannelTree->Invalidate();
                        }

                        if (chatPane != nullptr && chatPane->fontSize != targetChatLogFontSize) {
                            fChatLog->GetFont(&tempFont);
                            tempFont.SetSize(targetChatLogFontSize);
                            fChatLog->SetFont(&tempFont, B_FONT_SIZE);
                            fChatLog->SetFontAndColor(&tempFont, B_FONT_SIZE);
                            chatPane->fontSize = targetChatLogFontSize;
                        }

                        if (fCustomChatLog != nullptr) {
                            fCustomChatLog->SetLineHeight(targetChatLogFontSize + 4.0f);
                        }

                        fTopicView->GetFont(&tempFont);
                        if ((int32)tempFont.Size() != targetChatLogFontSize) {
                            tempFont.SetSize(targetChatLogFontSize);
                            fTopicView->SetFont(&tempFont, B_FONT_SIZE);
                            if (fTopicView->TextView()) {
                                fTopicView->TextView()->SetFontAndColor(&tempFont, B_FONT_SIZE);
                            }
                        }

                        fUserList->GetFont(&tempFont);
                        if ((int32)tempFont.Size() != targetUserListFontSize) {
                            tempFont.SetSize(targetUserListFontSize);
                            fUserList->SetFont(&tempFont, B_FONT_SIZE);
                        }
                        TimingLog("fonts", tPhase); tPhase = TimingNow();
                    }
                    // =========================================================================

                    if (fCustomChatLog != nullptr) {
                        fCustomChatLog->SetActiveChannel(fActiveBufferItem);
                    }

                    ChannelTreeItem* chanItem = dynamic_cast<ChannelTreeItem*>(selectedItem);
                    if (chanItem != nullptr && chanItem->HasUnread()) {
                        chanItem->SetUnread(false);
                        fChannelTree->InvalidateItem(selectedIdx);
                    }
                    
                    // (the chat view is not cleared: the channel's own view is shown below)
                    for (int32 i = fUserList->CountItems() - 1; i >= 0; i--) {
                        delete fUserList->RemoveItem(i);
                    }
                    TimingLog("unread + user list clear", tPhase); tPhase = TimingNow();

                    fTopicView->SetText("No topic set.");

                    ServerTreeItem* isServerRootNode = dynamic_cast<ServerTreeItem*>(selectedItem);
                    BString itemText(selectedItem->Text());
                    
                    if (isServerRootNode != nullptr) {
                        fTopicView->SetText("Network connection logs status feed.");
                    } else {
                        BString cleanedItemText = itemText;
                        cleanedItemText.Trim();
                        while (cleanedItemText.StartsWith("@") || cleanedItemText.StartsWith("+")) {
                            cleanedItemText.Remove(0, 1);
                        }

                        if (cleanedItemText.StartsWith("#") || cleanedItemText.StartsWith("&")) {
                            bool topicFoundInCache = false;
                            for (auto it = fChannelTopics.begin(); it != fChannelTopics.end(); ++it) {
                                if (it->first != nullptr) {
                                    BString cachedNodeText = it->first->Text();
                                    cachedNodeText.Trim();
                                    while (cachedNodeText.StartsWith("@") || cachedNodeText.StartsWith("+")) {
                                        cachedNodeText.Remove(0, 1);
                                    }

                                    if (cachedNodeText == cleanedItemText) {
                                        fTopicView->SetText(it->second.String());
                                        topicFoundInCache = true;
                                        break;
                                    }
                                }
                            }

                            if (!topicFoundInCache) {
                                fTopicView->SetText("No topic set.");
                            }
                        }

                        if (fChannelUsers.find(fActiveBufferItem) != fChannelUsers.end()) {
                            BObjectList<UserListItem, true>* userVector = fChannelUsers[fActiveBufferItem];
                            
                            if (userVector != nullptr) {
                                BFont userListFont;

                                fUserList->GetFont(&userListFont);
                                userListFont.SetSize(cfg.userListFontSize);

                                BFont componentUserFont;
                                fUserList->GetFont(&componentUserFont);
                                // Crucial: Use our target size calculated in the synchronization pass
                                componentUserFont.SetSize(targetUserListFontSize);

                                // The items are made first and added in one call (one layout of the list)
                                BList newUserItems((int32)userVector->CountItems());
                                for (int32 i = 0; i < userVector->CountItems(); i++) {
                                    UserListItem* cachedItem = userVector->ItemAt(i);
                                    if (cachedItem != nullptr) {
                                        bool userIsAway = cachedItem->IsAway();
                                        UserListItem* newUserItem = new UserListItem(cachedItem->Text(), userIsAway);
                                        newUserItems.AddItem(newUserItem);
                                    }
                                }
                                fUserList->AddList(&newUserItems);
                                for (int32 i = 0; i < newUserItems.CountItems(); i++) {
                                    static_cast<UserListItem*>(newUserItems.ItemAt(i))->Update(fUserList, &componentUserFont);
                                }
                                // Sort Channel Operators
                                fUserList->SortItems(SortUsersByRank); 
                                
                                fUserList->InvalidateLayout();
                                fUserList->Invalidate();
                            }
                        }
                    }

                    TimingLog("topic + user list", tPhase); tPhase = TimingNow();

                    // 3. Bring the chat log panel up to date (only the text that arrived since it was last shown)
                    if (fTextBuffers.find(fActiveBufferItem) != fTextBuffers.end()) {
                        this->RebuildActiveChannelBuffer();
                    } else {
                        fChatLog->SetText("");
                        if (fCustomChatLog != nullptr) {
                            fCustomChatLog->RemoveLinesFor(fActiveBufferItem);
                            fCustomChatLog->SetActiveChannel(fActiveBufferItem);
                        }
                    }
                    TimingLog("chat log", tPhase); tPhase = TimingNow();
                    
                    // --- NEW: DYNAMIC PICKER PANEL TOOLBAR SYNCHRONIZATION ---
                    if (fEmoticonGrid != nullptr && fCurrentServerNode != nullptr) {
                        bool emotesActive = true;
                        BString currentServerName(fCurrentServerNode->Text());

                        // 1. Scan standard servers array
                        for (const auto& srv : cfg.servers) {
                            if (BString(srv.name.c_str()) == currentServerName) {
                                emotesActive = srv.enableEmoticons;
                                break;
                            }
                        }

                        // 2. Scan custom servers array if not found
                        for (const auto& srv : cfg.customServers) {
                            if (BString(srv.name.c_str()) == currentServerName) {
                                emotesActive = srv.enableEmoticons;
                                break;
                            }
                        }

                        // 3. Resolve active custom draw engine state for this network item pass
                        ServerConfig* activeSrv = nullptr;
                        if (selectedConfig < (int32)cfg.servers.size()) {
                            activeSrv = &cfg.servers[selectedConfig];
                        } else if ((size_t)(selectedConfig - cfg.servers.size()) < cfg.customServers.size()) {
                            activeSrv = &cfg.customServers[selectedConfig - cfg.servers.size()];
                        }
                        bool drawEngineActive = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;

                        // 4. ROBUST VISIBILITY CHECK: Hide if emotes are off OR if the draw engine itself is disabled
                        bool buttonChanged = false;
                        if (emotesActive && drawEngineActive) {
                            if (fIconToggleButton->IsHidden()) {
                                fIconToggleButton->Show();
                                buttonChanged = true;
                            }
                        } else {
                            if (!fIconToggleButton->IsHidden()) {
                                fIconToggleButton->Hide();
                                buttonChanged = true;
                            }
                        }

                        // 5. The window is laid out again only when the toolbar changed
                        if (buttonChanged) {
                            this->InvalidateLayout(true);
                            this->Layout(true);
                        }
                    }
                    TimingLog("toolbar", tPhase); tPhase = TimingNow();
                    // --- END OF PICKER PANEL RE-FLOW PATCH ---

                    
                    
                    // =========================================================================
                    // --- INSERTION POINT: DYNAMIC DRAW ENGINE VIEW SWAPPING PASS ---
                    // =========================================================================
                    // 1. Resolve our exact server state profile target pointer
                    ServerConfig* activeSrv = nullptr;
                    if (selectedConfig < (int32)cfg.servers.size()) {
                        activeSrv = &cfg.servers[selectedConfig];
                    } else if ((size_t)(selectedConfig - cfg.servers.size()) < cfg.customServers.size()) {
                        activeSrv = &cfg.customServers[selectedConfig - cfg.servers.size()];
                    }

                    bool currentDrawState = activeSrv ? activeSrv->useCustomDrawFunction : cfg.useCustomDrawFunction;
                    
                    BView* standardChatScroll = fChatLog->Parent();       
                    BView* customChatScroll = fCustomChatLog->Parent(); 
                    BLayout* containerLayout = fChatContainer->GetLayout();

                    if (containerLayout != nullptr && standardChatScroll != nullptr && customChatScroll != nullptr) {
                        if (currentDrawState) {
                            if (standardChatScroll->Parent() == fChatContainer) {
                                containerLayout->RemoveView(standardChatScroll);
                            }
                            if (customChatScroll->Parent() != fChatContainer) {
                                containerLayout->AddView(customChatScroll);
                            }
                        } else {
                            if (customChatScroll->Parent() == fChatContainer) {
                                containerLayout->RemoveView(customChatScroll);
                            }
                            if (standardChatScroll->Parent() != fChatContainer) {
                                containerLayout->AddView(standardChatScroll);
                            }
                        }
                        fChatContainer->InvalidateLayout(true);
                    }
                    // =========================================================================


                    // Force the standard scrollbar viewport directly back down to the bottom
                    // MODIFIED: Uses contextual engine choice variable instead of global config flag
                    if (!currentDrawState) {
                        int32 newLength = fChatLog->TextLength();
                        fChatLog->Select(newLength, newLength);
                        fChatLog->ScrollToSelection();
                    } else if (fCustomChatLog != nullptr) {
                        fCustomChatLog->Invalidate();
                    }
                    EnableUpdates();
                    TimingLog("view swap + finish", tPhase);
                    TimingLog("TOTAL channel switch", tSwitch);
                }
            }
            break;
        }






            case MSG_CONNECT_CUSTOM_SERVER: { 
                ServerTreeItem* customNode = nullptr;
                if (message->FindPointer("server_item", (void**)&customNode) == B_OK && customNode != nullptr) {
                    ConnectToServer(customNode);
                }
                break;
            }        	
        	
            case MSG_CONNECT_LIBERA:
                ConnectToServer(fLiberaNode);
                break;

            case MSG_CONNECT_OFTC:
                ConnectToServer(fOftcNode);
                break;

            case MSG_START_SIRC:
                ConnectToServer(fOftcNode); 
                break;

    case MSG_SEND_MESSAGE: {
    	
            int32 reason = 0;
            // Haiku natively injects "be:reason" when a BTextControl auto-invokes.
            // B_REASON_LOST_FOCUS (typically value 2) indicates a focus-loss drop.
            if (message->FindInt32("be:reason", &reason) == B_OK) {
                // If the message was fired strictly because focus was lost, discard it!
                if (reason == 2 /* B_REASON_LOST_FOCUS */) {
                    break;
                }
            }
            
            BString text = fInputControl->Text();
            if (text.Length() > 0) {
                
                // Verify we don't accidentally duplicate the exact same message back-to-back
                bool isDuplicate = false;
                int32 totalHistory = fHistoryList.CountItems();
                if (totalHistory > 0) {
                    BString* lastItem = fHistoryList.ItemAt(totalHistory - 1);
                    if (lastItem != nullptr && text == *lastItem) {
                        isDuplicate = true;
                    }
                }

                // If it's a fresh sentence, save it to our historical memory database heap
                if (!isDuplicate) {
                    fHistoryList.AddItem(new BString(text));
                }

                // Snap the history index indicator straight to the total array item length.
                // This resets the position marker so the very next Up Arrow starts at the message you just sent.
                fHistoryIndex = fHistoryList.CountItems();

                BString activeTarget = "";
                ServerTreeItem* contextServer = nullptr;
                bool isServerLogTab = false; // Tracks if we are looking at a server status feed

                int32 selectedIdx = fChannelTree->CurrentSelection();
                if (selectedIdx >= 0) {
                    BStringItem* selectedItem = dynamic_cast<BStringItem*>(fChannelTree->ItemAt(selectedIdx));
                    if (selectedItem != nullptr) {
                        BString itemText(selectedItem->Text());
                        
                        // --- Strip out dynamic activity suffix tags before matching IRC parameters ---
                        int32 tagPos = itemText.FindFirst(" [");
                        if (tagPos != B_ERROR) itemText.Truncate(tagPos);

                        // Extract custom class types directly from the selected sidebar tree item
                        ChannelTreeItem* chanItem = dynamic_cast<ChannelTreeItem*>(selectedItem);
                        ServerTreeItem* servItem = dynamic_cast<ServerTreeItem*>(selectedItem);

                        if (chanItem != nullptr) {
                            // CONDITION 1: It is either a #channel OR a private message query leaf node
                            activeTarget = itemText; 
                            isServerLogTab = false; // Private chats are NOT server status logs!

                            // Climb the tree safely to find the parent server connection context pointer
                            BListItem* parentItem = fChannelTree->Superitem(selectedItem);
                            if (parentItem != nullptr) {
                                contextServer = dynamic_cast<ServerTreeItem*>(parentItem);
                            }
                        } else if (servItem != nullptr || itemText.FindFirst(".") != B_ERROR) {

                            activeTarget = ""; 
                            isServerLogTab = true; // This IS a server status log view node!
                            contextServer = servItem;

                            // Fallback safety if checking old dot-notated server strings
                            if (contextServer == nullptr) {
                                BListItem* parentItem = fChannelTree->Superitem(selectedItem);
                                if (parentItem != nullptr) {
                                    contextServer = dynamic_cast<ServerTreeItem*>(parentItem);
                                }
                            }
                        }
                    }
                }

                // 1. MULTI-SERVER: Use dynamic fallback tracking rather than hardcoded global nodes
                if (contextServer == nullptr) {
                    contextServer = fCurrentServerNode;
                }

                // =========================================================================
                // DCC CHAT buffers ("=nick"): text and /me go over the direct connection,
                // not to the IRC server. Other /commands still go to the server below.
                // =========================================================================
                if (activeTarget.StartsWith("=") && activeTarget.Length() > 1 && gDccManager != nullptr
                    && (!text.StartsWith("/") || text.ICompare("/me ", 4) == 0)) {
                    BString chatNick(activeTarget);
                    chatNick.Remove(0, 1);
                    bool isAction = text.ICompare("/me ", 4) == 0;
                    BString body(text);
                    if (isAction)
                        body.Remove(0, 4);
                    if (body.Length() > 0) {
                        if (gDccManager->ChatSend(contextServer, chatNick, body, isAction)) {
                            BString echo;
                            if (isAction)
                                echo << "* " << fMyNick << " " << body << "\n";
                            else
                                echo << "<" << fMyNick << "> " << body << "\n";
                            LogToItemBuffer(fActiveBufferItem, echo);
                        } else {
                            LogToItemBuffer(fActiveBufferItem,
                                "--- [DCC] This DCC CHAT isn't connected. Use /dcc chat <nick> to start a new one.\n");
                        }
                    }
                    fInputControl->SetText("");
                    fInputControl->MakeFocus(true);
                    break;
                }
                
                // 2. MULTI-SERVER: Trust dynamic socket array map completely
                BNetEndpoint* activeSocket = nullptr;
                if (contextServer != nullptr) {
                    auto it = fServerSockets.find(contextServer);
                    if (it != fServerSockets.end()) {
                        activeSocket = it->second;
                    }
                }
                
                if (activeSocket != nullptr) {
                    BString rawPayload;
                    
                    // =========================================================================
                    // SLASH COMMAND INTERPRETER ENGINE
                    // =========================================================================
                    if (text.StartsWith("/")) {
                        BString commandLine = text;
                        commandLine.Remove(0, 1); // strip the '/'                            
                        
                        if (commandLine.ICompare("clear", 5) == 0) {
                            if (fActiveBufferItem != nullptr) {
                                fTextBuffers[fActiveBufferItem] = "";
                                fChatLog->SetText("");
                                {
                                    auto pit = fChatPanes.find(fActiveBufferItem);
                                    if (pit != fChatPanes.end()) pit->second.bytes = 0;
                                }
                                
                                // --- Clear custom text row canvas vectors instantly ---
                                if (fCustomChatLog != nullptr) {
                                    fCustomChatLog->RemoveLinesFor(fActiveBufferItem);
                                    fCustomChatLog->Invalidate();
                                }
                            }
                        }
                        
                        else if (commandLine.ICompare("me ", 3) == 0) {
                            commandLine.Remove(0, 3); // strip "me " keyword and space
                            
                            if (activeTarget.Length() > 0 && commandLine.Length() > 0) {
                                rawPayload << "PRIVMSG " << activeTarget << " :" "\x01" "ACTION " << commandLine << "\x01\r\n";
                                
                                BString timestampPrefix = "";
                                bigtime_t currentTime = real_time_clock_usecs();
                                bigtime_t thirtyMinutesInUsecs = (bigtime_t)30 * 60 * 1000000;
                                BStringItem* targetNode = fActiveBufferItem;

                                if (targetNode != nullptr) {
                                    bool needsTimestamp = (fLastTimestampTime.count(targetNode) == 0);
                                    if (!needsTimestamp) {
                                        bigtime_t lastTime = fLastTimestampTime.find(targetNode)->second;
                                        if ((currentTime - lastTime) >= thirtyMinutesInUsecs) {
                                            needsTimestamp = true;
                                        }
                                    }

                                    if (needsTimestamp) {
                                        fLastTimestampTime[targetNode] = currentTime;
                                        time_t rawTime = (time_t)(currentTime / 1000000);
                                        struct tm* timeInfo = localtime(&rawTime);
                                        if (timeInfo != nullptr) {
                                            char timeBuffer[32];
                                            strftime(timeBuffer, sizeof(timeBuffer), "[%H:%M] ", timeInfo);
                                            timestampPrefix = timeBuffer;
                                        }
                                    }
                                }

                                BString echoStr;
                                echoStr << timestampPrefix << "* " << fMyNick << " " << commandLine << "\n";
                                LogToItemBuffer(fActiveBufferItem, echoStr);
                            } else {
                                BString warning = "System Error: You can only use /me actions inside a channel room leaf node.\n";
                                LogToItemBuffer(fActiveBufferItem, warning);
                            }
                        }
                        
                        else if (commandLine.ICompare("topic ", 6) == 0) {
                            commandLine.Remove(0, 6); // strip "topic " keyword and space
                            commandLine.Trim();

                            if (activeTarget.StartsWith("#") || activeTarget.StartsWith("&")) {
                                if (commandLine.Length() > 0) {
                                    rawPayload << "TOPIC " << activeTarget << " :" << commandLine << "\r\n";
                                } else {
                                    BString warning = "Usage: /topic <New channel topic content string>\n";
                                    LogToItemBuffer(fActiveBufferItem, warning);
                                }
                            } else {
                                BString warning = "System Error: You can only set a topic inside a channel room leaf node.\n";
                                LogToItemBuffer(fActiveBufferItem, warning);
                            }
                        }

                        else if (commandLine.ICompare("msg ", 4) == 0) {
                            commandLine.Remove(0, 4); // strip "msg " keyword
                            int32 firstSpace = commandLine.FindFirst(" ");
                            
                            if (firstSpace != B_ERROR) {
                                BString dmTarget, msgBody;
                                commandLine.CopyInto(dmTarget, 0, firstSpace);
                                commandLine.CopyInto(msgBody, firstSpace + 1, commandLine.Length() - (firstSpace + 1));
                                
                                rawPayload << "PRIVMSG " << dmTarget << " :" << msgBody << "\r\n";
                                
                                BString echoStr;
                                echoStr << "-> To " << dmTarget << ": " << msgBody << "\n";
                                LogToItemBuffer(fActiveBufferItem, echoStr);
                            }
                        } else if (commandLine.ICompare("dcc", 3) == 0
                                   && (commandLine.Length() == 3 || commandLine[3] == ' ')) {
                            // /dcc               -> open the transfers window
                            // /dcc send nick [path]  (no path: choose one in a file panel)
                            BString dccArgs = commandLine;
                            dccArgs.Remove(0, 3);
                            dccArgs.Trim();
                            if (dccArgs.Length() == 0 || dccArgs.ICompare("list") == 0
                                || dccArgs.ICompare("transfers") == 0) {
                                if (gDccManager != nullptr)
                                    gDccManager->ShowTransfersWindow();
                            } else if (dccArgs.ICompare("send ", 5) == 0) {
                                dccArgs.Remove(0, 5);
                                dccArgs.Trim();
                                BString dccNick = dccArgs, dccPath;
                                int32 dccSpace = dccArgs.FindFirst(' ');
                                if (dccSpace >= 0) {
                                    dccArgs.CopyInto(dccNick, 0, dccSpace);
                                    dccArgs.CopyInto(dccPath, dccSpace + 1, dccArgs.Length() - dccSpace - 1);
                                    dccPath.Trim();
                                }
                                if (dccNick.Length() == 0) {
                                    LogToItemBuffer(fActiveBufferItem, "Usage: /dcc send <nick> [file path]\n");
                                } else if (dccPath.Length() == 0) {
                                    BMessage pick(MSG_DCC_PICK_FILE);
                                    pick.AddString("target_nick", dccNick);
                                    pick.AddPointer("context_server", contextServer);
                                    PostMessage(&pick);
                                } else if (gDccManager != nullptr) {
                                    if (dccPath.StartsWith("~/")) {
                                        BPath home;
                                        if (find_directory(B_USER_DIRECTORY, &home) == B_OK) {
                                            dccPath.Remove(0, 1);
                                            dccPath.Prepend(home.Path());
                                        }
                                    }
                                    gDccManager->OfferFile(contextServer, dccNick, dccPath);
                                }
                            } else if (dccArgs.ICompare("chat", 4) == 0) {
                                dccArgs.Remove(0, 4);
                                dccArgs.Trim();
                                if (dccArgs.Length() == 0 || dccArgs.FindFirst(' ') >= 0)
                                    LogToItemBuffer(fActiveBufferItem, "Usage: /dcc chat <nick>\n");
                                else if (gDccManager != nullptr)
                                    gDccManager->OfferChat(contextServer, dccArgs);
                            } else {
                                LogToItemBuffer(fActiveBufferItem,
                                    "Usage: /dcc  (transfers)  |  /dcc send <nick> [file]  |  /dcc chat <nick>\n");
                            }
                        } else if (commandLine.ICompare("list", 4) == 0) {
                            bool windowIsValid = false;
                            if (fActiveListWindow != nullptr) {
                                BMessenger messenger(fActiveListWindow);
                                if (messenger.IsValid()) {
                                    windowIsValid = true;
                                } else {
                                    fActiveListWindow = nullptr;
                                }
                            }

                            if (fActiveListWindow == nullptr || !windowIsValid) {
                                fActiveListWindow = new IRCChannelListWindow(this, activeSocket, contextServer, &fActiveListWindow);
                                fActiveListWindow->Show();
                            } else {
                                if (fActiveListWindow->Lock()) {
                                    fActiveListWindow->Activate(true);
                                    fActiveListWindow->Unlock();
                                }
                            }
                        } else {
                            rawPayload << commandLine << "\r\n";
                        }
                    } else {
                        // =========================================================================
                        // REGULAR CHAT TEXT ROUTING ENGINE (PLAIN CHAT SUBMISSION)
                        // =========================================================================
                        if (isServerLogTab) {
                            BString warning = "System Error: Use slash commands (like /JOIN) when typing inside the server status log.\n";
                            LogToItemBuffer(fActiveBufferItem, warning);
                        } else if (activeTarget.Length() > 0) {

                            // =========================================================================
                            // OUTBOUND LIVE TRANSLATION GATE
                            // =========================================================================
                            ServerConfig* outSrv = nullptr;
                            if (contextServer != nullptr) {
                                bool custom = contextServer->IsCustom();
                                size_t idx = contextServer->GetIndex();
                                if (custom) {
                                    if (idx < cfg.customServers.size()) outSrv = &cfg.customServers[idx];
                                } else {
                                    if (idx < cfg.servers.size()) outSrv = &cfg.servers[idx];
                                }
                            }

                            bool isReviewedResend = (fPendingReviewedTranslation.Length() > 0 && text == fPendingReviewedTranslation);

                            if (cfg.debugEnable) {
                                printf("[DEBUG_OUTTRANS] Gate check for text '%s' -> isReviewedResend=%d pending='%s' outSrv=%p enabled=%d hasKey=%d translatorAlive=%d\n",
                                    text.String(), (int)isReviewedResend, fPendingReviewedTranslation.String(), (void*)outSrv,
                                    outSrv ? (int)outSrv->enableOutboundTranslation : -1,
                                    outSrv ? (int)!outSrv->geminiApiKey.empty() : -1,
                                    (int)(gTranslatorService != nullptr));
                            }

                            if (!isReviewedResend && outSrv != nullptr && outSrv->enableOutboundTranslation
                                && !outSrv->geminiApiKey.empty() && gTranslatorService != nullptr) {

                                BMessage queueMsg(MSG_TRANSLATE_OUTBOUND_QUEUE);
                                queueMsg.AddString("original_text", text);
                                queueMsg.AddString("target_name", activeTarget);
                                queueMsg.AddPointer("server_config", (void*)outSrv);
                                queueMsg.AddPointer("server_node", (void*)contextServer);
                                queueMsg.AddPointer("window_looper", this);
                                queueMsg.AddBool("auto_send", outSrv->autoSendTranslatedOutbound);
                                gTranslatorService->PostMessage(&queueMsg);

                                // Leave the typed text visible while translation runs in the
                                // background; MSG_OUTBOUND_TRANSLATION_COMPLETE takes it from here.
                                fInputControl->MakeFocus(true);
                                break;
                            }

                            fPendingReviewedTranslation = "";
                            // =========================================================================

                            rawPayload << "PRIVMSG " << activeTarget << " :" << text << "\r\n";

                            BString timestampPrefix = "";
                            bigtime_t currentTime = real_time_clock_usecs();
                            bigtime_t thirtyMinutesInUsecs = (bigtime_t)30 * 60 * 1000000;
                            BStringItem* targetNode = fActiveBufferItem;

                            if (targetNode != nullptr) {
                                bool needsTimestamp = (fLastTimestampTime.count(targetNode) == 0);
                                if (!needsTimestamp) {
                                    bigtime_t lastTime = fLastTimestampTime.find(targetNode)->second;
                                    if ((currentTime - lastTime) >= thirtyMinutesInUsecs) {
                                        needsTimestamp = true;
                                    }
                                }

                                if (needsTimestamp) {
                                    fLastTimestampTime[targetNode] = currentTime;
                                    time_t rawTime = (time_t)(currentTime / 1000000);
                                    struct tm* timeInfo = localtime(&rawTime);
                                    if (timeInfo != nullptr) {
                                        char timeBuffer[32];
                                        strftime(timeBuffer, sizeof(timeBuffer), "[%H:%M] ", timeInfo);
                                        timestampPrefix = timeBuffer;
                                    }
                                }
                            }

                            BString echoStr;
                            echoStr << timestampPrefix << "<" << fMyNick << "> " << text << "\n";
                            LogToItemBuffer(fActiveBufferItem, echoStr);
                        }
                    }

                    // =========================================================================
                    // UNIFIED OPENSSL STREAM TEXT ROUTER ENGINE (MULTI-SERVER GATE)
                    // =========================================================================
                    if (rawPayload.Length() > 0) {
                        //  Safely cast the key to void* to match the top map signatures perfectly!
                        SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(contextServer)];
                        int activeFd = gServerRawSockets[static_cast<void*>(contextServer)];

                        if (activeSslHandle != nullptr && activeFd >= 0) {
                            //  If an OpenSSL stream handle is live, write straight down it!
                            // This ensures manual slash commands and texts pass safely even with SASL/CertFP off.
                            SSL_write(activeSslHandle, rawPayload.String(), rawPayload.Length());
                            
                            if (cfg.debugEnable) {
                                printf("[DEBUG_TEXT] Transmitted text data payload safely over live OpenSSL context on FD %d.\n", activeFd);
                            }
                        } else if (activeSocket != nullptr) {
                            // Legacy native path for unmanaged stock connections
                            activeSocket->Send(rawPayload.String(), rawPayload.Length());
                        }

                        if (cfg.debugEnable) {
                            LogDebugStream(contextServer->Text(), "OUTGOING", rawPayload.String(), rawPayload.Length());
                        }
                    }
                } else {
                    BString warning = "System Error: Selected server connection is offline. Message transmission aborted.\n";
                    LogToItemBuffer(fActiveBufferItem, warning);
                }
            }
            fInputControl->SetText("");
            fInputControl->MakeFocus(true);
            break;
        }


	    case MSG_TRANSLATION_COMPLETE: {
	        BString translatedLine;
	        void* nodePtr = nullptr;

	        if (message->FindString("translated_line", &translatedLine) == B_OK &&
	            message->FindPointer("server_node", &nodePtr) == B_OK) {

	            ServerTreeItem* targetNode = static_cast<ServerTreeItem*>(nodePtr);

	            // Hand the fully translated text line straight to your renderer!
	            ParseAndDisplayIRC(translatedLine, targetNode);
	        }
	        break;
	    }

	    case MSG_OUTBOUND_TRANSLATION_COMPLETE: {
	        bool success = false;
	        BString originalText, targetName, translatedText;
	        bool autoSend = false;
	        void* nodePtr = nullptr;

	        message->FindBool("success", &success);
	        message->FindString("original_text", &originalText);
	        message->FindString("target_name", &targetName);
	        message->FindBool("auto_send", &autoSend);
	        message->FindPointer("server_node", &nodePtr);
	        message->FindString("translated_text", &translatedText);

	        ServerTreeItem* srcNode = static_cast<ServerTreeItem*>(nodePtr);

	        if (cfg.debugEnable) {
	            printf("[DEBUG_OUTTRANS] Reply received -> success=%d autoSend=%d original='%s' translated='%s'\n",
	                (int)success, (int)autoSend, originalText.String(), translatedText.String());
	        }

	        if (!success) {
	            BString warning = "System Error: Outbound translation failed; your message was not sent. "
	                "Edit and press Enter to try again, or turn off outbound translation to send as-is.\n";
	            LogToItemBuffer(fActiveBufferItem, warning);
	            fInputControl->SetText(originalText.String());
	            fInputControl->MakeFocus(true);
	            break;
	        }

	        if (autoSend) {
	            // Send the translated text through the same connection this request was queued against.
	            BString rawPayload;
	            rawPayload << "PRIVMSG " << targetName << " :" << translatedText << "\r\n";

	            SSL* activeSslHandle = gServerSslHandles[static_cast<void*>(srcNode)];
	            int activeFd = gServerRawSockets[static_cast<void*>(srcNode)];

	            if (activeSslHandle != nullptr && activeFd >= 0) {
	                SSL_write(activeSslHandle, rawPayload.String(), rawPayload.Length());
	            } else {
	                auto it = fServerSockets.find(srcNode);
	                if (it != fServerSockets.end() && it->second != nullptr) {
	                    it->second->Send(rawPayload.String(), rawPayload.Length());
	                }
	            }

	            if (cfg.debugEnable) {
	                LogDebugStream(srcNode != nullptr ? srcNode->Text() : "?", "OUTGOING", rawPayload.String(), rawPayload.Length());
	            }

	            BString echoStr;
	            echoStr << "<" << fMyNick << "> " << translatedText << "\n";
	            LogToItemBuffer(fActiveBufferItem, echoStr);

	            fInputControl->SetText("");
	        } else {
	            // Review mode: hand the translation back for the user to look over or edit.
	            // Pressing Enter on this exact text sends it verbatim (see fPendingReviewedTranslation);
	            // editing it or typing something else instead goes through translation again.
	            fPendingReviewedTranslation = translatedText;
	            fInputControl->SetText(translatedText.String());
	        }

	        fInputControl->MakeFocus(true);
	        break;
	    }


        // =========================================================================
        // DCC FILE TRANSFERS (the transfer logic lives in dcc.cpp)
        // =========================================================================
        case MSG_DCC_SEND_CTCP: {
            // DccManager asks us to send a CTCP DCC line on one of our connections.
            void* serverPtr = nullptr;
            BString target, ctcp;
            if (message->FindPointer("server", &serverPtr) != B_OK || serverPtr == nullptr
                || message->FindString("target", &target) != B_OK
                || message->FindString("ctcp", &ctcp) != B_OK)
                break;
            ServerTreeItem* server = static_cast<ServerTreeItem*>(serverPtr);
            if (!fChannelTree->HasItem(server))
                break;  // server entry was removed meanwhile
            // Never let a nick or file name smuggle in extra protocol lines.
            if (target.FindFirst(' ') >= 0 || target.FindFirst('\r') >= 0 || target.FindFirst('\n') >= 0)
                break;
            ctcp.RemoveAll("\r");
            ctcp.RemoveAll("\n");
            ctcp.RemoveAll("\x01");

            BString payload;
            payload << "PRIVMSG " << target << " :\x01" << ctcp << "\x01\r\n";
            SSL* sslHandle = gServerSslHandles[static_cast<void*>(server)];
            if (sslHandle != nullptr) {
                SSL_write(sslHandle, payload.String(), payload.Length());
            } else {
                BNetEndpoint* socket = GetActiveSocket(server);
                if (socket != nullptr)
                    socket->Send(payload.String(), payload.Length());
                else
                    LogToItemBuffer(FindServerLogNode(server),
                        "--- [DCC] Not connected; the DCC request could not be sent.\n");
            }
            if (cfg.debugEnable)
                LogDebugStream(server->Text(), "OUTGOING", payload.String(), payload.Length());
            break;
        }

        case MSG_DCC_LOG: {
            // Show DCC status in the buffer being viewed when it's on the same
            // network, otherwise in that network's server log.
            void* serverPtr = nullptr;
            BString text;
            if (message->FindString("text", &text) != B_OK)
                break;
            message->FindPointer("server", &serverPtr);
            ServerTreeItem* server = static_cast<ServerTreeItem*>(serverPtr);
            if (server != nullptr && !fChannelTree->HasItem(server))
                server = nullptr;

            BStringItem* target = fActiveBufferItem;
            if (server != nullptr) {
                bool activeIsOnServer = fActiveBufferItem != nullptr
                    && (fActiveBufferItem == server || fChannelTree->Superitem(fActiveBufferItem) == server);
                if (!activeIsOnServer)
                    target = FindServerLogNode(server);
            }
            if (target != nullptr) {
                text << "\n";
                LogToItemBuffer(target, text);
            }
            break;
        }

        case MSG_DCC_SHOW_TRANSFERS:
            if (gDccManager != nullptr)
                gDccManager->ShowTransfersWindow();
            break;

        case MSG_DCC_PICK_FILE: {
            BString nick;
            void* serverPtr = nullptr;
            if (message->FindString("target_nick", &nick) != B_OK
                || message->FindPointer("context_server", &serverPtr) != B_OK || serverPtr == nullptr)
                break;
            if (fDccFilePanel == nullptr) {
                fDccFilePanel = new BFilePanel(B_OPEN_PANEL, new BMessenger(this), nullptr,
                    B_FILE_NODE, true);
            }
            BMessage chosen(MSG_DCC_FILE_CHOSEN);
            chosen.AddString("target_nick", nick);
            chosen.AddPointer("context_server", serverPtr);
            fDccFilePanel->SetMessage(&chosen);
            if (fDccFilePanel->Window()->Lock()) {
                BString title;
                title << "Cricket: Send File to " << nick;
                fDccFilePanel->Window()->SetTitle(title.String());
                fDccFilePanel->Window()->Unlock();
            }
            fDccFilePanel->SetButtonLabel(B_DEFAULT_BUTTON, "Send");
            fDccFilePanel->Show();
            break;
        }

        case MSG_DCC_FILE_CHOSEN: {
            BString nick;
            void* serverPtr = nullptr;
            if (gDccManager == nullptr || message->FindString("target_nick", &nick) != B_OK
                || message->FindPointer("context_server", &serverPtr) != B_OK || serverPtr == nullptr)
                break;
            if (!fChannelTree->HasItem(static_cast<ServerTreeItem*>(serverPtr)))
                break;
            entry_ref ref;
            for (int32 i = 0; message->FindRef("refs", i, &ref) == B_OK; i++) {
                BEntry entry(&ref, true);
                BPath path;
                if (entry.GetPath(&path) == B_OK)
                    gDccManager->OfferFile(serverPtr, nick, path.Path());
            }
            break;
        }

        case MSG_DCC_OFFER_CHAT: {
            BString nick;
            void* serverPtr = nullptr;
            if (gDccManager == nullptr || message->FindString("target_nick", &nick) != B_OK
                || message->FindPointer("context_server", &serverPtr) != B_OK || serverPtr == nullptr)
                break;
            gDccManager->OfferChat(serverPtr, nick);
            break;
        }

        case MSG_DCC_CHAT_OPENED:
        case MSG_DCC_CHAT_LINE:
        case MSG_DCC_CHAT_CLOSED: {
            void* serverPtr = nullptr;
            BString nick;
            if (message->FindPointer("server", &serverPtr) != B_OK || serverPtr == nullptr
                || message->FindString("nick", &nick) != B_OK)
                break;
            ServerTreeItem* server = static_cast<ServerTreeItem*>(serverPtr);
            if (!fChannelTree->HasItem(server))
                break;

            // Find or create the "=nick" buffer under this server.
            BString bufferName("=");
            bufferName << nick;
            ChannelTreeItem* chatNode = FindChannelNode(server, bufferName);
            if (chatNode == nullptr) {
                if (message->what == MSG_DCC_CHAT_CLOSED)
                    break;  // nothing was ever shown for it
                chatNode = new ChannelTreeItem(bufferName.String(), server->GetIndex(), server->IsCustom());
                fChannelTree->AddUnder(chatNode, server);
                fChannelTree->Expand(server);
                fChannelUsers[chatNode] = new BObjectList<UserListItem, true>(20);
            }

            BString line;
            if (message->what == MSG_DCC_CHAT_OPENED) {
                line << "--- DCC CHAT with " << nick << " connected. Messages here go directly to "
                     << nick << ", not through the IRC server.\n";
            } else if (message->what == MSG_DCC_CHAT_CLOSED) {
                BString reason;
                message->FindString("reason", &reason);
                line << "--- DCC CHAT with " << nick << " closed (" << reason << ").\n";
            } else {
                BString text;
                bool action = false;
                message->FindString("text", &text);
                message->FindBool("action", &action);
                if (action)
                    line << "* " << nick << " " << text << "\n";
                else
                    line << "<" << nick << "> " << text << "\n";
            }
            LogToItemBuffer(chatNode, line);

            if (fActiveBufferItem != chatNode) {
                chatNode->SetUnread(true);
                int32 idx = fChannelTree->IndexOf(chatNode);
                if (idx >= 0)
                    fChannelTree->InvalidateItem(idx);
            }
            break;
        }

        case MSG_IRC_RECEIVED: {   	        	
            BString rawLine;
            // 1. Intercept incoming raw text payload line
            if (message->FindString("text", &rawLine) == B_OK) {
                
                void* nodePtr = nullptr;
                ServerTreeItem* targetServerNode = nullptr;

                if (message->FindPointer("server_node", (void**)&nodePtr) == B_OK && nodePtr != nullptr) {
                    targetServerNode = static_cast<ServerTreeItem*>(nodePtr);
                    fCurrentServerNode = targetServerNode; 
                } else {
                    targetServerNode = fCurrentServerNode != nullptr ? fCurrentServerNode : fLiberaNode;
                }
                
                bool showCodesForThisServer = false;
                if (targetServerNode != nullptr) {
                    showCodesForThisServer = targetServerNode->fEnableColorCodes;
                }

                // ===================================================================
                // --- ROBUST PREFIX-LOCKED NICKNAME COLOR INJECTOR ---
                // ===================================================================
                if (targetServerNode != nullptr) {
                    int32 cmdIdx = rawLine.FindFirst(" PRIVMSG ");
                    if (cmdIdx == B_ERROR) cmdIdx = rawLine.FindFirst(" NOTICE ");

                    // SAFETY FILTER: Only process lines that are public channel streams (contain '#')
                    // and ensure it's a real user message rather than a server log connection frame
                    // (DCC requests are left alone: their sender nick must stay unmodified.)
                    if (cmdIdx != B_ERROR && rawLine.FindFirst("#") != B_ERROR
                        && rawLine.FindFirst(" :\x01" "DCC ") == B_ERROR) {
                        BString senderNick = "";
                        
                        // 1. Cleanly isolate the protocol routing block before PRIVMSG/NOTICE
                        BString prefixBlock;
                        rawLine.CopyInto(prefixBlock, 0, cmdIdx);
                        prefixBlock.Trim();

                        if (prefixBlock.StartsWith(":")) {
                            prefixBlock.Remove(0, 1);
                        }

                        // 2. Extract nickname cleanly right before the userhost exclamation mask
                        int32 exclamIdx = prefixBlock.FindFirst("!");
                        
                        // CRITICAL SIDEBAR PROTECTION: Only colorize if it contains '!' (a real human user)
                        // Server daemons and automated core services do not have exclamation hostmasks.
                        if (exclamIdx != B_ERROR) {
                            prefixBlock.Truncate(exclamIdx);
                            senderNick = prefixBlock;
                            senderNick.Trim();

                            // 3. Clear away user status privileges (~, &, %, @, +)
                            while (senderNick.Length() > 0 && 
                                   (senderNick.StartsWith("~") || senderNick.StartsWith("&") || 
                                    senderNick.StartsWith("%") || senderNick.StartsWith("@") || 
                                    senderNick.StartsWith("+"))) {
                                senderNick.Remove(0, 1);
                            }

                            // 4. Run matching loops with zero structural fragmentation
                            if (senderNick.Length() > 0) {
                                int32 matchedColorIndex = -1;
                                int32 serverIdx = targetServerNode->GetIndex();
                                bool isCustomServer = targetServerNode->IsCustom();

                                if (serverIdx >= 0) {
                                    const auto& colorNicks = (!isCustomServer) ? cfg.servers[serverIdx].nickColors 
                                                                               : cfg.customServers[serverIdx].nickColors;
                                    const auto& colorVals  = (!isCustomServer) ? cfg.servers[serverIdx].nickColorValues 
                                                                               : cfg.customServers[serverIdx].nickColorValues;

                                    for (size_t k = 0; k < colorNicks.size(); k++) {
                                        if (MatchWildcard(senderNick.String(), colorNicks[k].c_str())) {
                                            rgb_color targetColor = colorVals[k];
                                            
                                            // Standard mIRC 16-color configuration palette
                                            rgb_color ircPalette[] = {
                                                { 255, 255, 255, 255 }, { 0,   0,   0,   255 }, { 0,   0,   127, 255 }, { 0,   127, 0,   255 },
                                                { 255, 0,   0,   255 }, { 127, 0,   0,   255 }, { 127, 0,   127, 255 }, { 255, 127, 0,   255 },
                                                { 255, 255, 0,   255 }, { 0,   255, 0,   255 }, { 0,   127, 127, 255 }, { 0,   255, 255, 255 },
                                                { 0,   0,   255, 255 }, { 255, 0,   255, 255 }, { 127, 127, 127, 255 }, { 192, 192, 192, 255 }
                                            };
                                            
                                            int32 bestIdx = 4; // Fallback index default to Red
                                            uint32 minDistance = 0xFFFFFFFF;
                                            for (int32 p = 0; p < 16; p++) {
                                                int32 dr = targetColor.red - ircPalette[p].red;
                                                int32 dg = targetColor.green - ircPalette[p].green;
                                                int32 db = targetColor.blue - ircPalette[p].blue;
                                                uint32 dist = (dr*dr) + (dg*dg) + (db*db);
                                                if (dist < minDistance) {
                                                    minDistance = dist;
                                                    bestIdx = p;
                                                }
                                            }
                                            matchedColorIndex = bestIdx;
                                            break;
                                        }
                                    }
                                }

	                            // A nickname none of the patterns matches gets a color of its own, the same every time.
	                            BString autoColorCode;
	                            if (matchedColorIndex == -1 && showCodesForThisServer) {
	                                const rgb_color doc = ui_color(B_DOCUMENT_BACKGROUND_COLOR);
	                                const bool darkBackground = (0.2126f * doc.red + 0.7152f * doc.green + 0.0722f * doc.blue) < 128.0f;
	                                const rgb_color auto_ = AutoNickColor(senderNick, darkBackground);
	                                autoColorCode.SetToFormat("[C:#%02X%02X%02X][B]", auto_.red, auto_.green, auto_.blue);
	                            }

	                            // --- TARGETED PREFIX-LOCKED ENCAPSULATION ---
	                            if (matchedColorIndex != -1 || autoColorCode.Length() > 0) {
	                                BString colorOpenCode, colorCloseCode;
	                                if (matchedColorIndex != -1)
	                                    colorOpenCode.SetToFormat("[C:%d][B]", matchedColorIndex);
	                                else
	                                    colorOpenCode = autoColorCode;
	                                colorCloseCode = "[R]";
	
	                                // Find exactly where the clean sender nickname starts inside the REAL rawLine buffer
	                                int32 nickStartPos = rawLine.FindFirst(senderNick);
	                                
	                                // Safety check: ensure we are modifying within the prefix boundary
	                                if (nickStartPos != B_ERROR && nickStartPos < cmdIdx) {
	                                    // Insert the reset code right after the nick length (before the '!')
	                                    // This forces it to stay bound to the nick token when ParseAndDisplayIRC splits it
	                                    rawLine.Insert(colorCloseCode, nickStartPos + senderNick.Length());
	                                    
	                                    // Insert the opening style code right before the nickname start
	                                    rawLine.Insert(colorOpenCode, nickStartPos);
	                                }
	                            }
                            }
                        }
                    }
                }
                // ===================================================================

                // A. Process variable-length color indicators (ASCII 3)
                while (true) {
                    int32 colorIdx = rawLine.FindFirst((char)3);
                    if (colorIdx == B_ERROR) break;

                    int32 stripLength = 1; 
                    int32 searchPos = colorIdx + 1;
                    BString colorNumbers = "";

                    if (searchPos < rawLine.Length() && isdigit(rawLine.ByteAt(searchPos))) {
                        colorNumbers.Append((char)rawLine.ByteAt(searchPos), 1);
                        stripLength++;
                        searchPos++;
                        if (searchPos < rawLine.Length() && isdigit(rawLine.ByteAt(searchPos))) {
                            colorNumbers.Append((char)rawLine.ByteAt(searchPos), 1);
                            stripLength++;
                            searchPos++;
                        }
                    }
                    if (searchPos < rawLine.Length() && rawLine.ByteAt(searchPos) == ',') {
                        int32 bgCheck = searchPos + 1;
                        if (bgCheck < rawLine.Length() && isdigit(rawLine.ByteAt(bgCheck))) {
                            colorNumbers.Append(",", 1);
                            colorNumbers.Append((char)rawLine.ByteAt(bgCheck), 1);
                            stripLength += 2; 
                            bgCheck++;
                            if (bgCheck < rawLine.Length() && isdigit(rawLine.ByteAt(bgCheck))) {
                                stripLength++;
                            }
                        }
                    }

                    rawLine.Remove(colorIdx, stripLength);

                    if (showCodesForThisServer) {
                        BString blockMarker;
                        if (colorNumbers.Length() > 0) {
                            blockMarker << "[C:" << colorNumbers << "]";
                        } else {
                            blockMarker = "[C:Reset]";
                        }
                        rawLine.Insert(blockMarker, colorIdx);
                    }
                }

                // B. Process single-byte toggle markers (Bold, Reset, Underline, Reverse)
                if (showCodesForThisServer) {
                    rawLine.ReplaceAll("\x02",  "[B]");
                    rawLine.ReplaceAll("\x0F",  "[R]");
                    rawLine.ReplaceAll("\x1F",  "[U]");
                    rawLine.ReplaceAll("\x16",  "[REV]");
                } else {
                    rawLine.ReplaceAll("\x1F",  "");
                    rawLine.ReplaceAll("\x16",  "");
                }
                
                // ===================================================================
                // --- STABLE BACKGROUND TRANSLATION QUEUE & NATIVE FALLBACK ---
                // ===================================================================
                ServerTreeItem* treeItem = static_cast<ServerTreeItem*>(targetServerNode);
                ServerConfig* srvPtr = nullptr;

                if (treeItem != nullptr) {
                    bool custom = treeItem->IsCustom();
                    size_t idx = treeItem->GetIndex(); 

                    if (custom) {
                        if (idx < cfg.customServers.size()) {
                            srvPtr = &cfg.customServers[idx];
                        }
                    } else {
                        if (idx < cfg.servers.size()) {
                            srvPtr = &cfg.servers[idx];
                        }
                    }
                }

                // Checked per-server values instead of old global tags
                // DCC requests are never sent for translation (it would garble them).
                if (srvPtr != nullptr && srvPtr->enableInboundTranslation && !srvPtr->geminiApiKey.empty() 
                    && rawLine.FindFirst(" PRIVMSG ") != B_ERROR && rawLine.FindFirst(" :\x01" "DCC ") == B_ERROR
                    && gTranslatorService != nullptr) {
                    
                    BMessage queueMsg(MSG_TRANSLATE_LINE_QUEUE);
                    queueMsg.AddString("raw_line", rawLine);
                    
                    // --- CHANGED HERE ---
                    // 1. Pass the underlying config pointer so the thread can fetch api keys/models
                    queueMsg.AddPointer("server_config", (void*)srvPtr); 
                    
                    // 2. Keep passing the original UI item layout token so display code can find the tab
                    queueMsg.AddPointer("server_node", (void*)targetServerNode);
                    
                    queueMsg.AddPointer("window_looper", this);

                    gTranslatorService->PostMessage(&queueMsg);
                } else {
                    ParseAndDisplayIRC(rawLine, targetServerNode);
                }
                // ===================================================================








                
            }
            break;
        }

        
        
        
        

            default:
                BWindow::MessageReceived(message);
                break;
        }
    }


private:

	BString
	GetCleanNickname(const char* rawNick)
	{
	    BString cleanNick(rawNick);
	    while (cleanNick.StartsWith("~") || cleanNick.StartsWith("&") || 
	           cleanNick.StartsWith("%") || cleanNick.StartsWith("@") || 
	           cleanNick.StartsWith("+")) {
	        cleanNick.Remove(0, 1);
	    }
	    return cleanNick;
	}

	
	
	BNetEndpoint*
	GetActiveSocket(ServerTreeItem* contextServer)
	{
	    if (contextServer == nullptr)
	        return nullptr;
	
	    // 1. Check if the socket is actively registered inside the multi-server tracking map
	    if (fServerSockets.count(contextServer) > 0) {
	        return fServerSockets[contextServer];
	    }
	    
	    // 2. Fallback check specifically for hardcoded primary default nodes
	    if (contextServer == fOftcNode) {
	        return fOftcSocket;
	    }
	    if (contextServer == fLiberaNode) { // Make sure you use fLiberaNode variable tracking reference here
	        return fLiberaSocket;
	    }
	    
	    // 3. ROBUST GUARD: If it's a custom server and not active yet, return nullptr safely
	    return nullptr;
	}



	void WriteLogToFile(BStringItem* itemNode, const BString& rawLineText) {
	    if (itemNode == nullptr || rawLineText.Length() == 0) return;
	
	    // 1. Resolve the profile of the server the line belongs to: the item's own server in the tree (a channel's parent, or
	    // the item itself when it is a server), not the server that happens to be selected, which is another one when the
	    // line arrives on a network in the background
	    BListItem* owner = fChannelTree != nullptr ? fChannelTree->Superitem(itemNode) : nullptr;
	    const char* serverName = (owner != nullptr ? static_cast<BStringItem*>(owner) : itemNode)->Text();
	    ServerConfig* activeSrv = nullptr;
	    for (auto& srv : cfg.servers) {
	        if (srv.name == serverName) { activeSrv = &srv; break; }
	    }
	    if (activeSrv == nullptr) {
	        for (auto& srv : cfg.customServers) {
	            if (srv.name == serverName) { activeSrv = &srv; break; }
	        }
	    }
	
	    // Fast return if logging is completely turned off for this specific server context
	    if (activeSrv == nullptr || !activeSrv->logChatsToFile) return;
	
	    // 2. Build and guarantee that the 'cricket/logs/' settings directory exists layout safely
	    BPath path;
	    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK) return;
	    
	    path.Append("cricket/logs");
	    create_directory(path.Path(), 0755); // Native Haiku folder generator utility
	
	    // 3. Clean up the target filename string safely 
	    // Replaces network name slash blocks or special channel tags to create clean filenames
	    BString serverNameClean = activeSrv->name.c_str();
	    serverNameClean.ReplaceAll("/", "_");
	    serverNameClean.ReplaceAll(" ", "_");
	
	    BString channelNameClean = itemNode->Text();
	    channelNameClean.ReplaceAll("/", "_"); // Strip illegal path tokens
	
	    BString fullFileName;
	    fullFileName.SetToFormat("%s_%s.log", serverNameClean.String(), channelNameClean.String());
	    path.Append(fullFileName.String());
	
	    // 4. Generate a clean [YYYY-MM-DD HH:MM:SS] timestamp tag
	    time_t now = time(nullptr);
	    struct tm* tstruct = localtime(&now);
	    char timeBuffer[40];
	    strftime(timeBuffer, sizeof(timeBuffer), "[%Y-%m-%d %H:%M:%S] ", tstruct);
	
	    // 5. Open and append the stream data straight onto disk
	    std::ofstream logFile(path.Path(), std::ios_base::app);
	    if (logFile.is_open()) {
	        BString cleanedText = rawLineText;
	        cleanedText.Trim(); // Remove trailing system returns before storing
	        
	        logFile << timeBuffer << cleanedText.String() << "\n";
	        logFile.close();
	    }
	}



	void UpdateMyGlobalAwayState(ServerTreeItem* contextServer, bool isAway)
	{
	    if (contextServer == nullptr) return;
	
	    // 1. Resolve our exact per-server nickname state straight from config profiles
	    std::string targetServerName = contextServer->Text();
	    BString localNickToCheck = fMyNick; // Fallback baseline
	    
	    for (auto& srv : cfg.servers) {
	        if (srv.name == targetServerName) {
	            localNickToCheck = srv.nick.c_str();
	            break;
	        }
	    }
	    for (auto& srv : cfg.customServers) {
	        if (srv.name == targetServerName) {
	            localNickToCheck = srv.nick.c_str();
	            break;
	        }
	    }
	
	    bool activeViewWasModified = false;
	
	    // 2. Loop through all active channel buffers safely
	    for (auto it = fChannelUsers.begin(); it != fChannelUsers.end(); ++it) {
	        ChannelTreeItem* chanNode = dynamic_cast<ChannelTreeItem*>(it->first);
	        if (chanNode != nullptr) {
	            // Safety check: ensure we only update channels that belong to the current server
	            if (fChannelTree->Superitem(chanNode) != contextServer) continue;
	            
	            // Pass our securely resolved context-driven local nickname string
	            UpdateUserAwayState(chanNode, localNickToCheck.String(), isAway);
	            
	            // Mark true if we modified the channel the user is currently staring at
	            if (fActiveBufferItem == chanNode) {
	                activeViewWasModified = true;
	            }
	        }
	    }
	    
	    // 3. CONCURRENCY REPAINT CONTROL
	    // Instantly refresh the right-hand nickname list panel ONLY if we modified the active view frame!
	    if (activeViewWasModified && LockLooper()) {
	        RefreshUserListUI();
	        if (fUserList != nullptr) {
	            fUserList->SortItems(SortUsersByRank);
	            fUserList->Invalidate();
	        }
	        UnlockLooper();
	    }
	}
	
	
	    BOutlineListView* fChannelTree;
	    ServerTreeItem*   fLiberaNode;
	    ServerTreeItem*   fOftcNode;
	    ServerTreeItem*   fCurrentServerNode; 
	    BString           fMyNick;
	    BStringItem*      fActiveBufferItem;
	    
	    std::map<BStringItem*, BString> fTextBuffers;
	    std::map<BStringItem*, ChatPane> fChatPanes;
	    std::vector<RoundedFrame*> fRoundFrames;
	    int32 fChatColorGen = 0;
	    std::map<BStringItem*, BString> fChannelTopics;
	    
	    std::map<ServerTreeItem*, BObjectList<BString, true>*> fServerBanHarvests;
	
	    std::map<BStringItem*, BObjectList<UserListItem, true>*> fChannelUsers;
	    std::map<BStringItem*, bigtime_t> fLastTimestampTime;
	    // Holds the exact text of the last translation placed in fInputControl for review.
	    // At send time, translation is skipped ONLY if the current input text still matches
	    // this exactly -- any edit, or an unrelated fresh message, goes through translation
	    // again instead of silently going out untranslated. Empty = nothing pending review.
	    BString fPendingReviewedTranslation;
	    std::map<ServerTreeItem*, thread_id> fServerThreads;
	    std::map<ServerTreeItem*, BNetEndpoint*> fServerSockets;
	    BFilePanel* fDccFilePanel = nullptr;   // "Send File…" chooser for DCC
		std::map<ServerTreeItem*, int32> fNickAttempts;
	
		BTextControl*     fTopicView;
	    BTextView*        fChatLog;
	    BListView*        fUserList;
	    BTextControl*     fInputControl;
	    
	    thread_id         fLiberaThread;
	    thread_id         fOftcThread;
	    BNetEndpoint*     fLiberaSocket;
	    BNetEndpoint*     fOftcSocket;
	    
	    IRCChannelListWindow* fActiveListWindow;
	
	    BMenuField*         fServerListFontMenu;
	    BMenuField*         fChatLogFontMenu;
	    BMenuField*         fUserListFontMenu;
	
	    BMenuField*         CreateFontMenu(const char* label, int32 currentSize);
		BCheckBox*          fHideStatusCheck;	
	
	    BView*           fChatContainer; 
	    CustomChatView*  fCustomChatLog; 
	    bool fIsLoadingHistory = false; 
	
		BObjectList<BString, true> fAutoOpList;
		BObjectList<BString, true> fCurrentBanHarvest;
		BObjectList<PermanentOpRule, true> fPermanentOpList; 
		
	 	BGridView*    fEmoticonGrid;
	    BButton*    fIconToggleButton;  
	    bigtime_t   fIconPopupClosedByButtonAt = 0;
		BWindow*    fActiveIconPopup; 
	
		ChannelModesDialog* fActiveModesDialog;
		BString             fActiveModesChannel;
		
	    BObjectList<BString, true> fHistoryList;  
	    int32                      fHistoryIndex; 
	    BString                fPendingFocusChannel; 
	    ServerTreeItem*        fPendingFocusServer = nullptr; 
	    
	    size_t                        fServerIdx;
   		bool                          fIsCustom;
   		
   		
	
}; 

int32 CricketWindow::GetServerIndexFromNode(BStringItem* node)
{
    if (node == nullptr) return -1;

    // 1. If the active node is a channel leaf, crawl up the tree layout to isolate the parent server
    ServerTreeItem* serverItem = nullptr;
    if (fChannelTree != nullptr) {
        BListItem* parentItem = fChannelTree->Superitem(node);
        if (parentItem != nullptr) {
            serverItem = dynamic_cast<ServerTreeItem*>(parentItem);
        } else {
            // It's already a root level server node item
            serverItem = dynamic_cast<ServerTreeItem*>(node);
        }
    }

    if (serverItem == nullptr) return -1;

    // 2. Direct hardcoded fast-track lookup paths
    if (serverItem == fLiberaNode) return 0;
    if (serverItem == fOftcNode)   return 1;

    // 3. Fallback traversal matching loop across custom servers array configurations
    for (size_t i = 0; i < cfg.customServers.size(); i++) {
        // Match custom servers by evaluating their server vector index positions
        if (serverItem->IsCustom() && serverItem->GetIndex() == i) {
            return static_cast<int32>(cfg.servers.size() + i);
        }
    }

    // Fallback standard index mapping match via custom tracker property ID
    return static_cast<int32>(serverItem->GetIndex());
}


class Cricket : public BApplication {
public:
    Cricket() : BApplication("application/x-vnd.cricket") {}
    void ReadyToRun() override {
        CricketWindow* window = new CricketWindow();
        window->Show();
    }
};

int main() {
    // curl_global_init() is not thread-safe against other threads that may already be
    // running, so it is called explicitly here, once, at the very start of main() --
    // this avoids an implicit lazy global init racing with the background update
    // checker thread (or any other libcurl user) started later.
    curl_global_init(CURL_GLOBAL_DEFAULT);

    Cricket app;
    app.Run();

    curl_global_cleanup();
    return 0;
}
