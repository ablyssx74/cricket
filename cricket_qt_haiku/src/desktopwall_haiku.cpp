// Cricket IRC Client - the desktop's wallpaper, as the desktop shows it (Haiku)
// Distributed under the terms of the MIT license.
#include "desktopwall.h"

#ifdef __HAIKU__

#include <Bitmap.h>
#include <Directory.h>
#include <File.h>
#include <Entry.h>
#include <FindDirectory.h>
#include <Message.h>
#include <Node.h>
#include <Path.h>
#include <Screen.h>
#include <TranslationUtils.h>
#include <View.h>
#include <fs_attr.h>
#include <InterfaceDefs.h>
#include <OS.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace DesktopWallpaper {

namespace {

// how Tracker's Backgrounds preferences place the picture (the numbers it writes into "be:bgndimginfomode")
enum { kAtOffset = 0, kCentered = 1, kScaledToFit = 2, kTiled = 3 };

struct Info {
    std::string path;       // empty: no picture
    int32 mode;
    BPoint offset;
    Info() : mode(kScaledToFit), offset(0.0f, 0.0f) {}
};

// The picture the Desktop shows on the workspace shown: the entry of Tracker's list that holds the workspace, or, if no entry
// does, the first one with a picture. (As hDesktop reads it.)
Info ActiveInfo()
{
    Info result;
    BPath desktopPath;
    if (find_directory(B_DESKTOP_DIRECTORY, &desktopPath) != B_OK)
        return result;
    BNode desktop(desktopPath.Path());
    attr_info info;
    if (desktop.InitCheck() != B_OK || desktop.GetAttrInfo("be:bgndimginfo", &info) != B_OK || info.size <= 0)
        return result;
    char* buffer = new char[info.size];
    if (desktop.ReadAttr("be:bgndimginfo", info.type, 0, buffer, info.size) == info.size) {
        BMessage container;
        if (container.Unflatten(buffer) == B_OK) {
            const uint32 here = 1u << current_workspace();
            Info fallback;
            bool haveFallback = false;
            for (int32 index = 0;; index++) {
                int32 workspaces = 0;
                if (container.FindInt32("be:bgndimginfoworkspaces", index, &workspaces) != B_OK)
                    break;
                Info entry;
                bool valid = false;
                const char* path = nullptr;
                if (container.FindString("be:bgndimginfopath", index, &path) == B_OK && path != nullptr && path[0] != '\0') {
                    BEntry file(path);
                    if (file.Exists() && !file.IsDirectory()) {
                        valid = true;
                        entry.path = path;
                        int32 mode = kScaledToFit;
                        container.FindInt32("be:bgndimginfomode", index, &mode);
                        entry.mode = mode;
                        BPoint offset(0.0f, 0.0f);
                        container.FindPoint("be:bgndimginfooffset", index, &offset);
                        entry.offset = offset;
                    }
                }
                // (an entry that holds this workspace is the answer, with a picture or without one)
                if ((static_cast<uint32>(workspaces) & here) != 0) {
                    delete[] buffer;
                    return entry;
                }
                if (valid && !haveFallback) {
                    fallback = entry;
                    haveFallback = true;
                }
            }
            result = fallback;
        }
    }
    delete[] buffer;
    return result;
}

}   // namespace


std::string key()
{
    const Info info = ActiveInfo();
    BScreen screen(B_MAIN_SCREEN_ID);
    const rgb_color ground = screen.DesktopColor(current_workspace());
    time_t changed = 0;
    if (!info.path.empty())
        BEntry(info.path.c_str()).GetModificationTime(&changed);
    const BRect frame = screen.Frame();
    char text[96];
    snprintf(text, sizeof(text), "|%ld|%d|%g,%g|%d|%02x%02x%02x|%dx%d", (long)changed, (int)info.mode, info.offset.x,
        info.offset.y, (int)current_workspace(), ground.red, ground.green, ground.blue, (int)frame.Width(),
        (int)frame.Height());
    return info.path + text;
}


static BBitmap* renderBitmap()
{
    const Info info = ActiveInfo();
    BScreen screen(B_MAIN_SCREEN_ID);
    const BRect frame = screen.Frame();
    const int32 width = (int32)frame.Width() + 1, height = (int32)frame.Height() + 1;
    if (width < 2 || height < 2)
        return nullptr;

    BBitmap* picture = nullptr;
    if (!info.path.empty())
        picture = BTranslationUtils::GetBitmap(info.path.c_str());

    BRect all(0, 0, width - 1, height - 1);
    BBitmap* screenPicture = new BBitmap(all, B_RGB32, true);
    if (screenPicture->InitCheck() != B_OK || !screenPicture->Lock()) {
        delete screenPicture;
        delete picture;
        return nullptr;
    }
    BView* view = new BView(all, "desktop", B_FOLLOW_NONE, 0);
    screenPicture->AddChild(view);
    // the colour behind the picture, as the Desktop has it; the picture over it, placed as the Desktop places it
    view->SetHighColor(screen.DesktopColor(current_workspace()));
    view->FillRect(all);
    if (picture != nullptr && picture->IsValid()) {
        const float sw = (float)width, sh = (float)height;
        const float iw = picture->Bounds().Width() + 1.0f, ih = picture->Bounds().Height() + 1.0f;
        view->SetDrawingMode(B_OP_ALPHA);
        view->SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        if (info.mode == kCentered) {
            const float x = floorf((sw - iw) / 2.0f), y = floorf((sh - ih) / 2.0f);
            view->DrawBitmap(picture, BPoint(x, y));
        } else if (info.mode == kAtOffset) {
            view->DrawBitmap(picture, info.offset);
        } else if (info.mode == kTiled) {
            // (the tiles run from the centred one outwards)
            float x0 = fmodf(floorf((sw - iw) / 2.0f), iw), y0 = fmodf(floorf((sh - ih) / 2.0f), ih);
            if (x0 > 0) x0 -= iw;
            if (y0 > 0) y0 -= ih;
            for (float y = y0; y < sh; y += ih)
                for (float x = x0; x < sw; x += iw)
                    view->DrawBitmap(picture, BPoint(x, y));
        } else {
            // scaled to fit: as the Desktop draws it, the picture covers the screen, its middle in the middle
            const float scale = std::max(sw / iw, sh / ih);
            const float w = iw * scale, h = ih * scale;
            const float x = (sw - w) / 2.0f, y = (sh - h) / 2.0f;
            view->DrawBitmap(picture, picture->Bounds(), BRect(x, y, x + w - 1.0f, y + h - 1.0f),
                B_FILTER_BITMAP_BILINEAR);
        }
        view->SetDrawingMode(B_OP_COPY);
    }
    view->Sync();
    screenPicture->Unlock();
    delete picture;
    return screenPicture;
}

bool compositedDragTransparent()
{
    // (looked at again every 2 seconds at most)
    static bigtime_t checked = 0;
    static bool value = false;
    if (checked != 0 && system_time() - checked < 2000000)
        return value;
    checked = system_time();
    value = false;
    BPath path;
    if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK || path.Append("system/app_server/appearance") != B_OK)
        return false;
    BFile file(path.Path(), B_READ_ONLY);
    BMessage settings;
    if (file.InitCheck() != B_OK || settings.Unflatten(&file) != B_OK)
        return false;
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


bool render(int& width, int& height, std::vector<unsigned char>& bgra)
{
    BBitmap* picture = renderBitmap();
    if (picture == nullptr)
        return false;
    width = (int)picture->Bounds().Width() + 1;
    height = (int)picture->Bounds().Height() + 1;
    bgra.resize((size_t)width * height * 4);
    const unsigned char* bits = (const unsigned char*)picture->Bits();
    const int32 stride = picture->BytesPerRow();
    for (int y = 0; y < height; y++)
        memcpy(&bgra[(size_t)y * width * 4], bits + (size_t)y * stride, (size_t)width * 4);
    for (size_t i = 3; i < bgra.size(); i += 4)
        bgra[i] = 255;
    delete picture;
    return true;
}

}   // namespace DesktopWallpaper

#endif   // __HAIKU__
