#!/usr/bin/env bash
# Wrapper around idf.py. The build directory is kept on an ASCII-only path
# because ESP-IDF v6.1 cannot build from a path that contains CJK characters.
#   IDF_PATH=~/esp/esp-idf-v6.1 scripts/idf.sh --preview set-target esp32s31
#   scripts/idf.sh build
#   scripts/idf.sh -p /dev/cu.usbmodemXXXX flash monitor
set -e
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export IDF_PATH="${IDF_PATH:-$HOME/esp/esp-idf-v6.1}"
. "$IDF_PATH/export.sh" >/dev/null
BUILD_DIR="${MOSAICO_BUILD_DIR:-$HOME/.cache/s31-build/mosaico_base}"
mkdir -p "$BUILD_DIR"
cd "$ROOT/firmware"
exec idf.py -B "$BUILD_DIR" "$@"
