#!/bin/sh
# Builds Gematria Analyzer and wraps it in an RPM for Fedora.
#
#     packaging/build-rpm.sh
#     packaging/build-rpm.sh 0.4.1
#
# Without a version it uses the one in the About box.
# Needs: sudo dnf install qt6-qtbase-devel gcc-c++ make rpm-build
# Output: packaging/dist. Install it with: sudo dnf install packaging/dist/ganalyzer-*.rpm
set -eu

root=$(cd "$(dirname "$0")/.." && pwd)
build="$root/build-release"
stage="$build/stage"
dist="$root/packaging/dist"

# The line that sets the About box text, not the old one commented out above it.
version="${1:-$(sed -n 's/^[^/]*setText(tr("Version \([0-9][0-9.]*\) <br>.*/\1/p' "$root/mainwindow.cpp" | head -n 1)}"
case "$version" in
    *[!0-9.]*|"") echo "Version '$version' must be numeric, like 0.4.1." >&2; exit 1 ;;
esac

qmake=""
for q in qmake6 qmake-qt6 qmake; do
    if command -v "$q" >/dev/null; then qmake=$q; break; fi
done
[ -n "$qmake" ] || { echo "qmake was not found. Install it with: sudo dnf install qt6-qtbase-devel" >&2; exit 1; }
command -v rpmbuild >/dev/null || { echo "rpmbuild was not found. Install it with: sudo dnf install rpm-build" >&2; exit 1; }

echo "Gematria Analyzer $version"
mkdir -p "$build"
(cd "$build" && "$qmake" "$root/gana8.pro" CONFIG+=release PREFIX=/usr >/dev/null && make -j"$(nproc)")

rm -rf "$stage"
(cd "$build" && make install INSTALL_ROOT="$stage" >/dev/null)

# A package without these installs and then has no menu entry or no lists.
for f in usr/bin/gana8 usr/bin/ganalyzer-launch usr/share/applications/ganalyzer.desktop \
         usr/share/icons/hicolor/256x256/apps/ganalyzer.png usr/share/ganalyzer/history.txt; do
    [ -e "$stage/$f" ] || { echo "Staging is missing $f - not packaging it." >&2; exit 1; }
done

mkdir -p "$dist"
rpmbuild -bb "$root/packaging/linux/ganalyzer.spec" \
    --define "ga_version $version" --define "ga_stage $stage" \
    --define "_topdir $build/rpmbuild" --define "_rpmdir $dist" \
    --define "_rpmfilename %%{NAME}-%%{VERSION}-%%{RELEASE}.%%{ARCH}.rpm" >/dev/null

rpm=$(ls -t "$dist"/ganalyzer-"$version"-*.rpm | head -n 1)
echo
echo "$rpm  ($(du -h "$rpm" | cut -f1))"
echo "SHA-256: $(sha256sum "$rpm" | cut -d' ' -f1)"
echo "Install: sudo dnf install $rpm"
