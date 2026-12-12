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

# Hamlib's rigctl/rigctld are useful for diagnostics and "rigctl" style control
for tool in rigctl rigctld; do
  if [ -f "$MINGW_PREFIX/bin/$tool.exe" ]; then
    cp "$MINGW_PREFIX/bin/$tool.exe" "$APP/${tool}-local.exe"
  fi
done

echo "---- staged files ----"
ls -la "$APP"
