#!/usr/bin/env bash
# Run the pdesj plotting scripts with the Python that has numpy/matplotlib.
# (The Python first on the MSYS2 PATH is the MSYS2 one, which has neither.)
#
# Usage (from Git Bash or the MSYS2 MinGW64 shell):
#   ./plot.sh --all --noshow    PNG per saved step plus img/flow.gif
#   ./plot.sh 10                plot step 10 in a window
#   ./plot.sh clean             delete old output files, images and the gif
# Any other arguments are passed to plot_flow.py (see ./plot.sh --help).

set -euo pipefail

PY=/dcs/24/u5604126/OPS/OPS-Particles/ops_translator/ops_venv/bin/python3
APP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ ! -x "$PY" ] && [ ! -x "$PY.exe" ]; then
    echo "Python not found at $PY - edit PY at the top of plot.sh" >&2
    exit 1
fi

if [ "${1:-}" = clean ]; then
    shift
    exec "$PY" "$APP_DIR/clean_output.py" "$@"
fi

exec "$PY" "$APP_DIR/plot_flow.py" "$@"
