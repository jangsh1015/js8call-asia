#!/usr/bin/env bash
# Build JS8Call Asia for Windows inside MSYS2 (UCRT64) and produce the installer.
#
# Everything the build needs is installed from here, so the GitHub Actions
# workflow only has to check out the source and run this script.
set -euo pipefail

cd "$(dirname "$0")/.."

MINGW_PREFIX="${MINGW_PREFIX:-/ucrt64}"
HAMLIB_VERSION="${HAMLIB_VERSION:-4.7.2}"
JOBS="$(nproc)"

# The runner shell is started without the toolchain on PATH.
export PATH="$MINGW_PREFIX/bin:/usr/bin:$PATH"
export MSYSTEM=UCRT64
export PKG_CONFIG_PATH="$MINGW_PREFIX/lib/pkgconfig:${PKG_CONFIG_PATH:-}"

echo "== packages =="
pacman -S --noconfirm --needed --overwrite '*' \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-boost \
  mingw-w64-ucrt-x86_64-fftw \
  mingw-w64-ucrt-x86_64-qt6-base \
  mingw-w64-ucrt-x86_64-qt6-multimedia \
  mingw-w64-ucrt-x86_64-qt6-serialport \
  mingw-w64-ucrt-x86_64-qt6-tools \
  mingw-w64-ucrt-x86_64-qt6-translations \
  mingw-w64-ucrt-x86_64-nsis \
  mingw-w64-ucrt-x86_64-readline \
  mingw-w64-ucrt-x86_64-libusb \
  make curl tar zip diffutils

echo "== toolchain =="
gcc --version | head -1
cmake --version | head -1
pkg-config --version

echo "== hamlib ${HAMLIB_VERSION} =="
if [ ! -f "$MINGW_PREFIX/lib/pkgconfig/hamlib.pc" ]; then
  curl -fL -o /tmp/hamlib.tar.gz \
    "https://github.com/Hamlib/hamlib/releases/download/${HAMLIB_VERSION}/hamlib-${HAMLIB_VERSION}.tar.gz"
  tar -xzf /tmp/hamlib.tar.gz -C /tmp
  (
    cd "/tmp/hamlib-${HAMLIB_VERSION}"
    CFLAGS="-O2 -std=gnu17 -include assert.h -Wno-error=implicit-function-declaration" \
    ./configure \
      --prefix="$MINGW_PREFIX" \
      --disable-static \
      --without-cxx-binding \
      --without-python-binding \
      --without-tcl-binding \
      --without-perl-binding
    make -j"$JOBS"
    make install
  )
fi
pkg-config --modversion hamlib

echo "== configure js8call =="
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_FLAGS="-std=gnu17" \
  -DJS8_ASIA_NO_OMNIRIG=ON \
  -DWSJT_CREATE_WINMAIN=ON

echo "== build =="
cmake --build build --parallel "$JOBS"

echo "== stage =="
bash installer/stage.sh

echo "== installer =="
MAKENSIS="$MINGW_PREFIX/bin/makensis.exe"
if [ ! -x "$MAKENSIS" ]; then
  MAKENSIS="$MINGW_PREFIX/bin/makensis"
fi
# keep MSYS2 from rewriting /D paths as unix paths
export MSYS2_ARG_CONV_EXCL="*"
"$MAKENSIS" -V2 \
  "-DSTAGE=$(cygpath -w "$PWD/dist/app")" \
  "-DOUTFILE=$(cygpath -w "$PWD/dist/JS8Call-Asia-Setup.exe")" \
  installer/js8call-asia.nsi
ls -l dist/JS8Call-Asia-Setup.exe

echo "== portable zip =="
(cd dist/app && zip -q -r ../JS8Call-Asia-portable.zip .)
ls -lh dist/*.exe dist/*.zip
