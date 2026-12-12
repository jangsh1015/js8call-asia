#!/usr/bin/env bash
# Assemble a self-contained Windows application folder (dist/app) for the installer.
set -euo pipefail

cd "$(dirname "$0")/.."

MINGW_PREFIX="${MINGW_PREFIX:-/ucrt64}"
APP="dist/app"
EXE="build/js8call.exe"

if [ ! -f "$EXE" ]; then
  echo "js8call.exe not found at $EXE" >&2
  exit 1
fi

rm -rf dist
mkdir -p "$APP"

cp "$EXE" "$APP/"

# Localised setup guides, license
if [ -d doc ]; then
  cp -r doc "$APP/doc"
fi
cp COPYING "$APP/" 2>/dev/null || true

# Qt libraries, platform/style/imageformats/multimedia plugins and Qt translations
windeployqt \
  --release \
  --no-quick-import \
  --no-system-d3d-compiler \
  --no-opengl-sw \
  --compiler-runtime \
  --translations \
  --dir "$APP" \
  "$APP/js8call.exe"

# Qt's own translations (standard dialog buttons etc.); windeployqt does not
# always pick them up from the MSYS2 layout, so copy the ones we load.
TRDIR="$MINGW_PREFIX/share/qt6/translations"
if [ -d "$TRDIR" ]; then
  mkdir -p "$APP/translations"
  for f in "$TRDIR"/qt_ko.qm "$TRDIR"/qt_ja.qm "$TRDIR"/qt_zh_CN.qm "$TRDIR"/qt_zh_TW.qm \
           "$TRDIR"/qtbase_ko.qm "$TRDIR"/qtbase_ja.qm "$TRDIR"/qtbase_zh_CN.qm "$TRDIR"/qtbase_zh_TW.qm; do
    if [ -f "$f" ]; then
      cp -v "$f" "$APP/translations/"
    fi
  done
fi

# Everything else the binary and the deployed DLLs link against (Hamlib, FFTW,
# GCC runtime, FFmpeg for Qt Multimedia ...) is copied from the MSYS2 tree.
copy_missing_deps () {
  local f dep base
  while IFS= read -r f; do
    ldd "$f" 2>/dev/null | awk -v p="$MINGW_PREFIX/bin/" '/=> \/ucrt64\/bin\/|=> \/mingw64\/bin\// {print $3}' | while IFS= read -r dep; do
      base=$(basename "$dep")
      if [ ! -f "$APP/$base" ]; then
        cp -v "$dep" "$APP/"
      fi
    done
  done < <(find "$APP" -maxdepth 3 \( -name '*.exe' -o -name '*.dll' \))
}

for _ in 1 2 3 4; do
  copy_missing_deps
done

echo "---- staged files ----"
ls -la "$APP"
