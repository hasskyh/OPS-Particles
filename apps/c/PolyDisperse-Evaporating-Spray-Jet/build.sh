#!/usr/bin/env bash
# Configure (first time only), build and optionally run a pdesj target.
#
# Usage (from Git Bash or the MSYS2 MinGW64 shell, NOT PowerShell):
#   ./build.sh                  build pdesj_dev_seq
#   ./build.sh run              build pdesj_dev_seq and run it
#   ./build.sh pdesj_seq run    build the translated sequential target and run it
#   ./build.sh clean            delete the build dir so the next call reconfigures
#
# Targets: pdesj_dev_seq (no code generation, best for development),
#          pdesj_seq, pdesj_openmp, pdesj_tiled (go through the OPS translator)

set -euo pipefail

MINGW=/c/MSYS2/mingw64/bin
# mingw64 must come before clang64, or cmake picks Clang, which has no OpenMP
export PATH="$MINGW:$PATH"

APP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OPS_ROOT="$(cd "$APP_DIR/../../.." && pwd)"
BUILD_DIR="$OPS_ROOT/build_gcc"
APP_BUILD="$BUILD_DIR/apps/c/PolyDisperse-Evaporating-Spray-Jet"

target=pdesj_dev_seq
run=0
for arg in "$@"; do
    case "$arg" in
        clean) rm -rf "$BUILD_DIR"; echo "removed $BUILD_DIR"; exit 0 ;;
        run)   run=1 ;;
        *)     target="$arg" ;;
    esac
done

# The OPS cmake setup copies the app sources into build_gcc/.../tmp and runs
# the translator at configure time, so we must reconfigure on every build or
# edits are silently ignored. Compilers are cached on first configure; if it
# picked the wrong one, run "./build.sh clean" and try again.
if [ ! -f "$BUILD_DIR/Makefile" ]; then
    cmake -S "$OPS_ROOT" -B "$BUILD_DIR" -G "MinGW Makefiles" \
        -DCMAKE_BUILD_TYPE=Debug \
        -DCMAKE_C_COMPILER=C:/MSYS2/mingw64/bin/gcc.exe \
        -DCMAKE_CXX_COMPILER=C:/MSYS2/mingw64/bin/g++.exe \
        -DCMAKE_Fortran_COMPILER=C:/MSYS2/mingw64/bin/gfortran.exe \
        -DBUILD_OPS_APPS=ON \
        -DLEGACY_CODEGEN=ON
else
    cmake "$BUILD_DIR" > /dev/null
fi

mingw32-make -C "$BUILD_DIR" -j4 "$target"

if [ "$run" -eq 1 ]; then
    cd "$APP_BUILD"
    "./$target.exe"
fi
