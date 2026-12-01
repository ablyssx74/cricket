#!/bin/sh
# Builds cricket_qt and packages it as an hpkg. Run on Haiku, in this folder.
#   needs: qt6_base_devel, cmake, aspell_devel (and g++; Haiku's default clang lacks ld.lld)
set -e
cd "$(dirname "$0")"
version=$(sed -n 's/.*\([0-9][0-9]*\.[0-9][0-9]*\.[0-9][0-9]*\).*/\1/p' ../VERSION | head -1)
revision=${REVISION:-1}
arch=$(uname -m | sed 's/BePC/x86_gcc2/; s/x86_64/x86_64/')
out=build/package

CXX=g++ CC=gcc cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCRICKET_WITH_DBUS=OFF
cmake --build build -j"$(nproc)"

# app signature, version and icon go into the program's resources
major=$(echo "$version" | cut -d. -f1); middle=$(echo "$version" | cut -d. -f2); minor=$(echo "$version" | cut -d. -f3)
sed -e "s/@V_MAJOR@/$major/" -e "s/@V_MIDDLE@/$middle/" -e "s/@V_MINOR@/$minor/" -e "s/@VERSION@/$version/g" packaging/cricket_qt.rdef > build/cricket_qt.version.rdef
rc -o build/cricket_qt.rsrc build/cricket_qt.version.rdef
cp build/cricket build/cricket_qt
xres -o build/cricket_qt build/cricket_qt.rsrc
mimeset -f build/cricket_qt

# the download window for a newer version (a program of Haiku's own kit, not Qt)
case "$(uname -m)" in BePC) helper_cxx=g++-x86;; *) helper_cxx=g++;; esac
$helper_cxx -std=c++17 -O2 -Wall -I../compat -I/boot/system/develop/headers/private/interface \
	-I/boot/system/develop/headers/private/shared -o build/cricketUpdateHelper ../update_helper.cpp -lbe -lshared -lcurl
rc -o build/update_helper.rsrc ../update_helper.rdef
xres -o build/cricketUpdateHelper build/update_helper.rsrc
mimeset -f build/cricketUpdateHelper

rm -rf "$out"
mkdir -p "$out/apps" "$out/bin" "$out/data/deskbar/menu/Applications" "$out/data/documentation/packages/cricket_qt"
cp build/cricket_qt "$out/apps/cricket_qt"
mkdir -p "$out/data/cricket_qt"
cp build/cricketUpdateHelper "$out/data/cricket_qt/cricketUpdateHelper"
ln -s ../apps/cricket_qt "$out/bin/cricket_qt"
ln -s ../../../../apps/cricket_qt "$out/data/deskbar/menu/Applications/cricket_qt"
cp ../LICENSE "$out/data/documentation/packages/cricket_qt/LICENSE"
sed -e "s/@VERSION@/$version/g" -e "s/@REVISION@/$revision/g" -e "s/@YEAR@/$(date +%Y)/" packaging/cricket_qt.tpl > "$out/.PackageInfo"
rm -f "build/cricket_qt-$version-$revision-$arch.hpkg"
package create -C "$out" "build/cricket_qt-$version-$revision-$arch.hpkg"
echo "built build/cricket_qt-$version-$revision-$arch.hpkg"
