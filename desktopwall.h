// Cricket IRC Client - the desktop's wallpaper, as the desktop shows it (Haiku)
// Distributed under the terms of the MIT license.
//
// "Capture desktop wallpaper": Cricket shows the picture the Desktop has, in the place it has it on the screen, behind its
// panes, so that the window looks as if it were see-through. Tracker keeps what the Desktop shows (the picture's file, how it
// is placed, for which workspaces) in an attribute of the Desktop folder; the colour behind it is the screen's.
#ifndef CRICKET_DESKTOP_WALLPAPER_H
#define CRICKET_DESKTOP_WALLPAPER_H

#include <string>

class BBitmap;

namespace CricketDesktopWallpaper {

// What the Desktop shows now, in a word: it changes when the picture, its file, how it is placed, the colour behind it, the
// workspace or the screen's size does. Cheap: ask for it every second.
std::string Key();

// The Desktop as it is now, as big as all screens together (the caller deletes it); nullptr when it cannot be made.
BBitmap* Render();

}   // namespace CricketDesktopWallpaper

#endif
