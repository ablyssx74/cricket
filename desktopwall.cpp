// Cricket IRC Client - the desktop's wallpaper, as the desktop shows it (Haiku)
// Distributed under the terms of the MIT license.
#include "desktopwall.h"

#include <Bitmap.h>
#include <Directory.h>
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
#include <Region.h>

#include <cmath>
#include <cstdio>

namespace CricketDesktopWallpaper {

namespace {

// The frames of the screens, and in _desktop the part of the desktop they cover, from its top left corner: a window on any
// screen is a place in it. (The Desktop places its picture on every screen by itself, so that is done here too.)
const int32 kMaxScreens = 16;

int32 ScreenFrames(BRect* frames, BRect* _desktop)
{
    BScreen screen(B_MAIN_SCREEN_ID);
    int32 count = 0;
    BRect desktop(0, 0, 0, 0);
    do {
        frames[count] = screen.Frame();
        desktop = desktop | frames[count];
        count++;
    } while (count < kMaxScreens && screen.SetToNext() == B_OK);
    *_desktop = desktop;
    return count;
}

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


std::string Key()
{
    const Info info = ActiveInfo();
    BScreen screen(B_MAIN_SCREEN_ID);
    const rgb_color ground = screen.DesktopColor(current_workspace());
    time_t changed = 0;
    if (!info.path.empty())
        BEntry(info.path.c_str()).GetModificationTime(&changed);
    char text[96];
    snprintf(text, sizeof(text), "|%ld|%d|%g,%g|%d|%02x%02x%02x", (long)changed, (int)info.mode, info.offset.x,
        info.offset.y, (int)current_workspace(), ground.red, ground.green, ground.blue);
    std::string key = info.path + text;
    BRect frames[kMaxScreens], desktop;
    const int32 count = ScreenFrames(frames, &desktop);
    for (int32 i = 0; i < count; i++) {
        snprintf(text, sizeof(text), "|%g,%g,%g,%g", frames[i].left, frames[i].top, frames[i].right, frames[i].bottom);
        key += text;
    }
    return key;
}


BBitmap* Render()
{
    const Info info = ActiveInfo();
    BScreen screen(B_MAIN_SCREEN_ID);
    BRect frames[kMaxScreens], desktop;
    const int32 count = ScreenFrames(frames, &desktop);
    const int32 width = (int32)desktop.Width() + 1, height = (int32)desktop.Height() + 1;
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
        const float iw = picture->Bounds().Width() + 1.0f, ih = picture->Bounds().Height() + 1.0f;
        view->SetDrawingMode(B_OP_ALPHA);
        view->SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
        for (int32 i = 0; i < count; i++) {
            const BRect here = frames[i];
            const float sw = here.Width() + 1.0f, sh = here.Height() + 1.0f;
            BRegion clip(here);
            view->ConstrainClippingRegion(&clip);
            if (info.mode == kCentered) {
                const BPoint at(floorf((sw - iw) / 2.0f), floorf((sh - ih) / 2.0f));
                view->DrawBitmap(picture, here.LeftTop() + at);
            } else if (info.mode == kAtOffset) {
                view->DrawBitmap(picture, here.LeftTop() + info.offset);
            } else if (info.mode == kTiled) {
                // (the tiles run from the centred one outwards)
                float x0 = fmodf(floorf((sw - iw) / 2.0f), iw), y0 = fmodf(floorf((sh - ih) / 2.0f), ih);
                if (x0 > 0) x0 -= iw;
                if (y0 > 0) y0 -= ih;
                for (float y = y0; y < sh; y += ih)
                    for (float x = x0; x < sw; x += iw)
                        view->DrawBitmap(picture, here.LeftTop() + BPoint(x, y));
            } else {
                // scaled to fit: as the Desktop draws it, the picture covers the screen, its middle in the middle
                const float scale = std::max(sw / iw, sh / ih);
                const float w = iw * scale, h = ih * scale;
                const float x = here.left + (sw - w) / 2.0f, y = here.top + (sh - h) / 2.0f;
                view->DrawBitmap(picture, picture->Bounds(), BRect(x, y, x + w - 1.0f, y + h - 1.0f),
                    B_FILTER_BITMAP_BILINEAR);
            }
        }
        view->ConstrainClippingRegion(nullptr);
        view->SetDrawingMode(B_OP_COPY);
    }
    view->Sync();
    screenPicture->Unlock();
    delete picture;
    return screenPicture;
}

}   // namespace CricketDesktopWallpaper
