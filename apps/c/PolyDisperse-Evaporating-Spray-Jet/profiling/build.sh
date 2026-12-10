#!/usr/bin/env bash
set -euo pipefail

APP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OPS_ROOT="$(cd "$APP_DIR/../../.." && pwd)"
OPS_VENV="$OPS_ROOT/ops_translator/ops_venv"
export OPS_INSTALL_PATH="$OPS_ROOT/ops"
export OPS_COMPILER=gnu

target=pdesj_dev_seq
run=0
for arg in "$@"; do
    case "$arg" in
        pdesj_dev_seq|pdesj_seq) target="$arg" ;;
        run) run=1 ;;
        clean)
            make -C "$APP_DIR" clean
            exit 0
            ;;
        *)
            echo "Usage: $0 [pdesj_dev_seq|pdesj_seq] [run|clean]" >&2
            exit 2
            ;;
    esac
done

if [[ ! -x "$OPS_VENV/bin/python3" ]]; then
    echo "OPS translator environment not found: $OPS_VENV" >&2
    echo "Set it up with ops_translator/setup_venv.sh first." >&2
    exit 1
fi

source "$OPS_VENV/bin/activate"

if [[ -z "${LIBCLANG_PATH:-}" ]]; then
    LIBCLANG_PATH="$(find "$OPS_VENV" -name 'libclang*.so*' -print -quit)"
    if [[ -z "$LIBCLANG_PATH" ]]; then
        echo "libclang shared library not found in $OPS_VENV." >&2
        echo "Install libclang==16.0.6 in the OPS virtual environment or set LIBCLANG_PATH." >&2
        exit 1
    fi
    export LIBCLANG_PATH
elif [[ ! -f "$LIBCLANG_PATH" ]]; then
    echo "LIBCLANG_PATH does not point to a library file: $LIBCLANG_PATH" >&2
    exit 1
fi

make -C "$OPS_INSTALL_PATH/c" seq
make -C "$APP_DIR" "$target"

if [[ "$run" -eq 1 ]]; then
    (cd "$APP_DIR" && "./$target")
fi
