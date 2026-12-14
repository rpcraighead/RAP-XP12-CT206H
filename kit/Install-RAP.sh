#!/bin/sh
set -eu
cd "$(dirname "$0")"
if ! command -v python3 >/dev/null; then echo "Install Python 3.10 or newer." >&2; exit 1; fi
sha256sum --quiet -c SHA256SUMS || { echo "Incomplete or changed RAP files. Extract a fresh copy of RC1." >&2; exit 1; }
exec python3 -B ./install.py "$@"
