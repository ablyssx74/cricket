#!/bin/sh
# Builds cricket-irc_<version>_amd64.deb (run make -f Makefile.vitruvian first).
# The folder it assembles the package in is left in /tmp.
set -e
cd "$(dirname "$0")"
ver=$(sed -n 's/.*\([0-9][0-9]*\.[0-9][0-9]*\.[0-9][0-9]*\).*/\1/p' VERSION | head -1)-3
vos=$(dpkg-query -W -f='${Version}' vos)
root=$(mktemp -d)
chmod 755 "$root"
mkdir -p "$root/DEBIAN" "$root/system/apps" "$root/usr/share/doc/cricket-irc"
install -m 755 out-vitruvian/cricket "$root/system/apps/cricket"
cp LICENSE portmapper/LICENSE-NOTICE.txt "$root/usr/share/doc/cricket-irc/"
cat > "$root/DEBIAN/postinst" <<'END'
#!/bin/sh
# a .deb carries no file attributes, and icons and signatures are looked up in them: copied from the resources
resattr -O -o /system/apps/cricket /system/apps/cricket || true
mimeset -f /system/apps/cricket || true
END
chmod 755 "$root/DEBIAN/postinst"
# the entry in the Deskbar's Applications menu
mkdir -p "$root/system/data/deskbar/menu/Applications"
ln -s /system/apps/cricket "$root/system/data/deskbar/menu/Applications/Cricket"
cat > "$root/DEBIAN/control" <<EOC
Package: cricket-irc
Version: $ver
Architecture: amd64
Maintainer: ablyssx74 <noreply@users.noreply.github.com>
Depends: vos (>= 0.7.0+git250), vos (<< 0.8~), libcurl4t64, libssl3t64, libaspell15, aspell-en
Section: net
Priority: optional
Description: Cricket, a multi-server IRC client, for Vitruvian
 The Haiku Cricket: several servers at once, SASL and CertFP sign-in, spell checking, highlights and ignores, emoticons.
EOC
dpkg-deb --root-owner-group --build "$root" "cricket-irc_${ver}_amd64.deb"
