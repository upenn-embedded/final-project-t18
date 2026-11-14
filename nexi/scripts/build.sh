#!/usr/bin/env bash
# Build the nexi CubeIDE project from the command line (used by the VS Code tasks).
# Runs the same managed build as the hammer button in STM32CubeIDE.
#
#   scripts/build.sh            build Debug
#   scripts/build.sh Release    build Release
#   scripts/build.sh clean      clean Debug
set -euo pipefail

CUBEIDE="${CUBEIDE:-$HOME/tool/stm32cubeide_2.2.0}"
PROJ_DIR="$(cd "$(dirname "$0")/.." && pwd)"
# Separate workspace so this works while the CubeIDE GUI is open
WS="${NEXI_HEADLESS_WS:-$HOME/.cache/nexi-cubeide-headless-ws}"

cfg="Debug"
action="-build"
case "${1:-}" in
    clean) action="-cleanBuild" ;;
    Release) cfg="Release" ;;
esac

if [ ! -x "$CUBEIDE/headless-build.sh" ]; then
    echo "STM32CubeIDE not found at $CUBEIDE (set CUBEIDE=...)" >&2
    exit 1
fi

out=$("$CUBEIDE/headless-build.sh" -data "$WS" -import "$PROJ_DIR" "$action" "nexi/$cfg" 2>&1) || true
# Show compiler output, hide the Eclipse start-up noise
echo "$out" | grep -E "^(arm-none-eabi|\.\./|In file|.*(warning|error)[: ]|Finished building target|.*Build Finished|   text|  *[0-9]+\s+[0-9]+)" || true

if echo "$out" | grep -qE "Build Finished\. 0 errors"; then
    exit 0
fi
echo "$out" | tail -20
exit 1
