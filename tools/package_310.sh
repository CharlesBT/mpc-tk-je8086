#!/usr/bin/env bash
# The plugin folder in the MPC OS plugin folder format (no MPC.settings entry, no root): copy the folder into "VST2 Plugins" at the root
# of a drive, turn on Preferences > Enhancements (Beta) > Enable Enhancements and VST2 Support, and it is listed under External VST
# Plugins. Format: the MPC plugin SDK's docs/plugin-folder-format.md (plugin.json, VST/<slug>-arm64.so, Plugin Skins/, version.xml).
#   tools/package_310.sh <version>     -> dist/VST2 Plugins/TK - VST - JE8086/ and dist/0-TK-JE8086-<version>-VST2-Plugins.zip
# Run ./build-sdk.sh first to build the ARM64 SDK release.
set -euo pipefail
cd "$(dirname "$0")/.."
VER="${1:?usage: tools/package_310.sh <version>}"
NAME="TK - VST - JE8086"
SRC="build/sdk/$NAME"
OUT="dist/VST2 Plugins/$NAME"
ASSET="0-TK-JE8086-$VER-VST2-Plugins.zip"
source tools/sdk-path.sh
python3 tools/validate_sdk.py "$SDK" "$SRC" --strict
python3 - "$SRC/plugin.json" "$VER" <<'PY'
import json
import sys
with open(sys.argv[1], encoding="utf-8") as file:
    manifest = json.load(file)
if manifest["version"] != sys.argv[2] or manifest["uid"] != "JE86":
    sys.exit("Build the requested release version before packaging")
PY
if [ ! -d "$SRC/je8086/roms" ] || [ ! -d "$SRC/je8086/banks" ] || [ -e "$SRC/VST/je8086" ]; then
    echo "expected je8086/roms and je8086/banks at the package root" >&2
    exit 1
fi
if find "$SRC/je8086" -type f ! -name 'PUT_*_HERE.txt' | grep -q .; then
    echo "refusing: private files in je8086/" >&2
    exit 1
fi
if find "$SRC" -type f \( -iname '*.mid' -o -iname '*.bin' -o -iname '*.syx' -o -iname '*.rom' -o -iname '*.dat' \) | grep -q .; then
    echo "refusing: a ROM-like file is in the folder" >&2
    exit 1
fi
rm -rf "$OUT"
mkdir -p "$(dirname "$OUT")"
cp -r "$SRC" "$OUT"
(cd dist && python3 -m zipfile -c "$ASSET" "VST2 Plugins/$NAME")
echo "ok: $OUT, dist/$ASSET"
