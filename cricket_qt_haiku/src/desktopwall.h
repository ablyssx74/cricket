// Cricket IRC Client (Qt) - the desktop's wallpaper, as the desktop shows it (Haiku)
// Distributed under the terms of the MIT license.
//
// "Capture desktop wallpaper": the picture the Desktop has, in the place it has it on the screen, behind the panes, so that the window
// looks see-through. Tracker keeps what the Desktop shows (the picture's file, how it is placed, for which workspaces) in an attribute
// of the Desktop folder; the colour behind it is the screen's. This file has no Qt in it (it is the native Cricket's reading of it).
#ifndef CRICKET_DESKTOPWALL_H
#define CRICKET_DESKTOPWALL_H

#include <string>
#include <vector>

namespace DesktopWallpaper {

#ifdef __HAIKU__
// What the Desktop shows now, in a word: it changes when the picture, its file, how it is placed, the colour behind it, the
// workspace or the screen's size does. Cheap: ask for it every second.
std::string key();
// The Desktop as it is now, as big as the screen: width * height pixels of blue, green, red, alpha (rows with no padding).
bool render(int& width, int& height, std::vector<unsigned char>& bgra);
inline bool available() { return true; }
#else
inline std::string key() { return std::string(); }
inline bool render(int&, int&, std::vector<unsigned char>&) { return false; }
inline bool available() { return false; }
#endif

}   // namespace DesktopWallpaper

#endif
